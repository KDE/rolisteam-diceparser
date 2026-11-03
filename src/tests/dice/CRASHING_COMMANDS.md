# Crashing / hanging commands found in the Discord corpus

## Context

`discord_clean.log` (a ~32.8M-line Discord bot log) contains 8,428,620 dice
commands (`cmd: ...` lines). Deduplicated, that is **426,819 unique commands**,
stored in [`discord_commands.txt`](discord_commands.txt).

Every unique command was pushed through a fresh `DiceParser`
(`parseLine()` → `start()` → `finalStringResult()`) to find inputs that crash
or hang the library.

## Findings

### 3 hanging commands (fixed)

Three commands (indices 856–858, 0-based, of the sorted unique corpus) never
returned. They are all variants of the same macro:

| index (0-based) | command |
|---|---|
| 856 | `(10+0);(0);1d[-4..-4];$3i:[=20]{25};$4i:[=-4]{(0-99)}` |
| 857 | `(10+0);(0);1d[-4..-4];$3i:[=20]{25};$4i:[=-4]{(0-99)};(($1*$5)*(66/10));(($6-($2*15/10));$7S[>0]{"* Enemy took $6 damage!"}[<=0]{"* But it missed..."};` |
| 858 | `(10+0);(0);1d[-4..-4];$3i:[=20]{25};$4i:[=-4]{(0-99)};(($1*$5)*(66/10));($6-($2*15/10));$7S[>0]{"* Enemy took $6 damage!"}[<=0]{"* But it missed..."};` |

**Minimal reproducer** (the first line of the macro):

```
(10+0);(0);1d[-4..-4];$3i:[=20]{25};$4i:[=-4]{(0-99)}
```

Required ingredients (each alone is harmless):

- `1d[-4..-4]` — a die whose result is *always* `-4`;
- two chained scalar `i` (if) instructions, the second one **true** for that
  value (`$4i:[=-4]{...}`), with a non-empty true branch `{(0-99)}`.

If the roll were not `-4`, the (empty) false branch would be taken and no
hang occurs — which is why the range `[-4..-4]` (start == end) is what makes
this deterministic.

### Root cause

Two bugs combine into an infinite loop:

1. **`IfNode::run()` — `OnScalar` branch executed the shared branch in place.**
   The `OnEach` / `OneOfThem` / `AllOfThem` branches all execute
   `m_true->getCopy()` / `m_false->getCopy()`, but the `OnScalar` branch used
   the raw `m_true` / `m_false` node. `IfNode` then stored it as its
   `m_nextNode`, so the generic `ExecutionNode::execute()` ran the **same**
   `(0-99)` subtree a second time (once inside `run()`, once by
   `m_nextNode->execute(this)`).

2. **Re-executing a shared subtree corrupts the `Result` "previous" chain.**
   `NumberNode::run()` and `ScalarOperatorNode::run()` mutate shared results
   (`m_result->setPrevious(previous->getResult())`). The second pass linked:
   `N0.result.previous → Sub.result`, while `Sub.result.previous →
   N99.result` and `N99.result.previous → N0.result` — a **cycle** in the
   result chain.

3. **Result-chain walks are unbounded.** `ParsingToolBox::hasResultOfType()`
   (called from `finalStringResult()`) walks `result->getPrevious()` with
   `while (result != nullptr)` — with a cyclic chain this never terminates.
   The hang happens *after* `start()` returns, inside
   `finalStringResult()`.

### Fix (in this commit)

- `src/libparser/node/ifnode.cpp` — the `OnScalar` branch now executes
  `getCopy()` of the taken branch, like every other condition type. This
  removes the double execution of the shared subtree (root cause).
- `src/libparser/node/executionnode.{h,cpp}` — new
  `walkResultPreviousChain()` helper that walks a `Result` chain with a
  visited set and stops (returning `true`) if a result is seen twice.
- All result-chain walks now use it and report
  `Dice::ERROR_CODE::ENDLESS_LOOP_ERROR` instead of looping forever:
  `parsingtoolbox_result.cpp` (`hasResultOfType`,
  `scalarResultsFromEachInstruction`, `sumOfDiceResult`,
  `finalDiceResultFromInstruction`, `allDiceResultFromInstruction`),
  `ifnode.cpp` (`getFirstDiceResult`), `mergenode.cpp` (the `m_startList`
  walk; `bind.cpp` already had an equivalent visited-set guard).

With the fix, the three commands parse, execute and produce a result
(`10,0,-4,-4,-99` for the minimal reproducer) in milliseconds.

### 2 aborting commands (fixed)

A full scan of the 426,819-command corpus (in 20,000-command chunks, each
under a `timeout`) found exactly two commands that **abort** the process with
`SIGABRT`, both from the same missing-bounds-check class in the
substitution code:

#### Abort 1 — out-of-range `@N` placeholder (index 71473)

| index (0-based) | command (abridged) |
|---|---|
| 71473 | `1d20+16+1;1d20+16+1;1d20+16+1;1d20+16+1;1d20+16+1;1d20+16+1;1d20+16+1;"Attack Rolls:\n\n== Bite == \n$3 - 1d20(@3)+17\n\n== Claw == \n$4 - 1d20(@4)+17\n$5 - 1d20(@5)+17\n\n== Talon == \n$6 - 1d20(@6)+17\n$7 - 1d20(@7)+17\n\n== Gore == \n$8 - 1d20(@8)+17\n\n== Stinging Tail == \n$9 - 1d20(@9)+17\n\n"` (the full line also carries a trailing `# comment`) |

The abort is a Qt assertion:

```
ASSERT failure in QList::operator[]: "index out of range",
    file .../QtCore/qlist.h, line 484
```

Backtrace (abbreviated):

```
QList<QString>::operator[](i=8)
ParsingToolBox::replacePlaceHolderToValue  (parsingtoolbox_substitution.cpp:236)
ParsingToolBox::finalStringResult          (parsingtoolbox_result.cpp:311)
DiceParser::finalStringResult
```

**Root cause.** The macro has **8** `;`-separated instructions (seven
`1d20+16+1` rolls plus one long string) but its string body references
`@3`…`@9`. `@N` is a *placeholder* that is substituted with the result of the
N-th instruction. `@9` therefore points past the end of the result list. In
`replacePlaceHolderToValue()` the substitution did

```cpp
auto val= resultList[index - 1];   // index == 9, resultList has 8 entries
```

with **no bounds check**, so `QList::operator[](8)` tripped Qt's
`Q_ASSERT` and aborted the process. (The sibling `replaceVariableToValue()`
for `$N` variables *did* have a bounds check and an `INVALID_INDEX` error —
the placeholder path simply never got one.) `replacePlaceHolderFromJson()`
had the same unchecked `resultList[ref.resultIndex() - 1]`.

**Minimal reproducer** (no `$N`, so the `$N` guard is not reached and the
`@N` path is exercised on its own):

```
1d6;1d6;"Result: @9"
```

### Fix (in this commit)

- `src/libparser/parsingtoolbox_substitution.cpp` —
  `replacePlaceHolderToValue()` now computes the target index first and, if it
  is out of range, records `Dice::ERROR_CODE::INVALID_INDEX` and leaves the
  placeholder untouched instead of indexing `QList` out of bounds.
  `replacePlaceHolderFromJson()` gets the same guard.
- `src/libparser/include/diceparser/parsingtoolbox.h` —
  `replacePlaceHolderToValue()` gains a `QMap<Dice::ERROR_CODE, QString>&
  errorMap` parameter (mirroring `replaceVariableToValue()`); the single call
  site in `finalStringResult()` passes its existing map.

With the fix, index 71473 no longer aborts: it returns
`No valid value at index: $9` (the `$9` variable is caught first by
`replaceVariableToValue()`), and the `@`-only reproducer returns
`Result: @9` (the out-of-range placeholder is left intact). Both are clean,
non-crashing results.

#### Abort 2 — `$0` variable (negative index, index 273545)

| index (0-based) | command (abridged) |
|---|---|
| 273545 | `8d10;$1c[>6];$1c1;$2-$3;$4i:[=0]{"Fail $0 [%2]"}{$4i:[>0]{">0Success[%2]"}` (the full line also carries a trailing `# comment`) |

Same abort signature as above (`ASSERT failure in
QList::operator[]: "index out of range"`), but a **different site and a
different flaw**:

```
QList<QString>::operator[](i=-1)
ParsingToolBox::replaceVariableToValue  (parsingtoolbox_substitution.cpp:54)
ParsingToolBox::finalStringResult
```

**Root cause.** The string body contains **`$0`**. `replaceVariableToValue()`
*did* have a bounds check, but it only rejected indices that were **too
large**:

```cpp
if(ref.resultIndex() > values.size())   // 0 > 5 is false -> slips through
    ...
auto val= values[ref.resultIndex() - 1];  // values[0 - 1] == values[-1] -> abort
```

`$0` (and any `$-N`) has `resultIndex() <= 0`, passes the `> size` test, and
then indexes the list with `0 - 1 = -1`. Variables are 1-based (`$1` is the
first instruction), so any index `< 1` is invalid.

**Minimal reproducer:**

```
1d6;"Fail $0 [%2]"
```

**Fix.** The guard in `replaceVariableToValue()` now rejects both ends:

```cpp
if(ref.resultIndex() < 1 || ref.resultIndex() > values.size())
```

With the fix, index 273545 and the minimal reproducer return
`No valid value at index: $0` (`INVALID_INDEX`) instead of aborting. All four
list-indexing sites in `parsingtoolbox_substitution.cpp` are now bounds
guarded.

### 2 commands that would hang, now detected as errors

The defensive `walkResultPreviousChain()` guard (see the hang fix above) also
catches a second class of input: commands that still build a cyclic `Result`
"previous" chain through other code paths. Without the guard these would hang
forever in `finalStringResult()`; with it, the library reports
`Dice::ERROR_CODE::ENDLESS_LOOP_ERROR` and returns a result. Two such commands
appear in the first 10,000 of the corpus:

| command | note |
|---|---|
| `10d4e(2)[3]R[<1>` | explode (`e(2)`) + filter (`[3]`) + reroll (`R`) + condition (`[<1]`) |
| `10d6mts` | `mts` modifier on a plain roll |

These are reported (not fixed at the root) — the exact node combination that
re-links the result chain is still open. The guard guarantees they cannot
hang the process, which is what the corpus test asserts.

### Intermittent hangs: unbounded random-roll loops (fixed)

Full-corpus scans (426,819 commands) **intermittently** timed out — 600 s,
900 s, 1800 s — stalling at *different* positions each time (progress markers
at 138500, 318000, 318500). A deterministic hang would stall at the same
command every run; a moving stall point is the signature of a loop whose
iteration count depends on the **random dice outcomes**. The same command
finishes in microseconds on a lucky roll and takes minutes on an unlucky
streak.

**Root cause.** Four loops roll a die "until a condition is met", and none of
them had a hard iteration cap:

| node | loop | why it is unbounded |
|---|---|---|
| `ExplodeDiceNode::run` | `do … while(hasExploded)` | an explode **without** an explicit limit (`e` / `e()`) re-rolls as long as the roll keeps matching; bounded only by the random rolls |
| `RerollDiceNode::run` | `while(hasValid && !finished)` | a reroll/keep whose condition is not guaranteed to become false re-rolls forever on an unlucky streak (the instruction branch can even *append* dice) |
| `ListSetRollNode::getValueFromDie` (range path) | `while(!found)` | the die's range spans up to the **largest range end**, but only values inside a valid range are accepted. If the valid ranges are *sparse* relative to that span (e.g. `[1..1]` and `[100000000..100000000]`), each roll has a tiny acceptance probability → ~50 M rolls |
| `ListSetRollNode::getValueFromDie` (unique path) | `while(m_unique && rollResult.contains(str))` | if more unique values are requested than the list can produce, the re-roll never lands on a new value |

The first two are the ones the corpus actually trips (the intermittent
timeouts); the last two are **latent** — no corpus command is sparse enough to
trigger them (the largest `L[]` range end in the corpus is 999, and it is
dense) — but they are the same bug class and would hang on a crafted input.

**Minimal reproducer** (sparse-range, deterministic hang without the cap):

```
1L[a[1..1],b[100000000..100000000]]
```

**Fix.** Each loop now has a generous iteration cap (no legitimate command
comes anywhere near it) and reports
`Dice::ERROR_CODE::ENDLESS_LOOP_ERROR` instead of hanging:

- `src/libparser/node/explodedicenode.cpp` — `kMaxExplodeRounds = 10000`
- `src/libparser/node/rerolldicenode.cpp` — `kMaxRerolls = 10000`
- `src/libparser/node/listsetrollnode.cpp` — `kMaxRolls = 100000` (range
  path) and `kMaxUniqueRolls = 100000` (unique path, which also gained an
  out-of-bounds guard on the re-rolled value)

With the caps, full-corpus runs are **deterministic**: four consecutive runs
of all 426,819 commands each finish in ~8 minutes with exit 0 and no timeout.

### "Hang" that is not a loop: exponential `getExecutionErrorMap()` (fixed)

A full-corpus ASan sweep stalled at 233 000 with 100 % CPU for 20+ minutes.
Bisecting the stalled window down to a single command (roll-dependent: it
hangs on ~1 run in 5) gives:

| index (0-based) | command |
|---|---|
| 233393 | `4d6k3;4d6k3;4d6k3;4d6k3;4d6k3;4d6k3mR[>69];$1+$2+$3+$3+$4+$5+$6;"$1\n$2\n$3\n$4\n$5\n$6\nBST $7"` |

**Diagnosis.** A `SIGUSR1` self-stack-dump of the stalled process showed the
CPU spinning inside `ExecutionNode::getExecutionErrorMap()` /
`ScalarOperatorNode::getExecutionErrorMap()` (called from
`DiceParser::errorMap()` after `start()` returned). The first hypothesis was a
*cycle* in the `m_nextNode` chain created during execution. It is not:

- a deterministic parse-time cycle detector (3-color DFS over main, internal
  and branch chains) found **0 cycles** in the whole stalled window;
- a post-execution walker (parse → `start()` → walk with a visited set) found
  **0 cycles** in 200 runs of the reproducer.

The real root cause is an **exponential re-walk** in
`ExecutionNode::getExecutionErrorMap()`:

```cpp
auto const& keys= m_nextNode->getExecutionErrorMap().keys();   // full walk #1
for(auto& key : keys)
    m_errors.insert(key, m_nextNode->getExecutionErrorMap().value(key));
    //                      ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^ full walk per key!
```

Every node down the chain is re-walked **once per distinct error code** the
subtree reports. If a node carries `k` distinct codes, the work multiplies by
`(1+k)` per level — exponential in the chain depth. The stack dump's clusters
of `+0x448` frames (the per-key `.value()` calls) are exactly these
re-recursions. The reproducer's 7-term scalar expression
(`$1+$2+$3+$3+$4+$5+$6`) gives a ~13-node chain; when the rolls make several
nodes report 2–5 distinct error codes, the call count reaches
10^9–10^12 — a "hang" that is actually legitimate (but astronomical)
computation. That is also why:

- it is **roll-dependent** (the set of error codes depends on the dice
  outcomes — 4 prior non-ASan full runs passed the same commands),
- ASan made it far worse (2–5× slower per call),
- no cycle detector can ever find it (there is no cycle).

**Fix.** `getExecutionErrorMap()` now walks the downstream chain **exactly
once per node**:

- `src/libparser/node/executionnode.{h,cpp}` — new
  `mergeSubtreeErrors(QSet<const ExecutionNode*>& onPath)`: recurses into
  `m_nextNode` once, then merges the (already populated) child error map with
  a single map iteration. The `onPath` set is a visited-set on the recursion
  path: if a node is met a second time while on the path, the chain is
  genuinely cyclic (only possible if the tree was corrupted at runtime) and
  the walk stops, reporting `Dice::ERROR_CODE::ENDLESS_LOOP_ERROR` instead of
  recursing forever. `getExecutionErrorMap()` seeds the set with `this` and
  returns `m_errors`.
- `src/libparser/node/scalaroperatornode.{h,cpp}` — the override merges the
  **internal expression chain** with the same cycle guard, then delegates to
  the base class for the `m_nextNode` chain.
- `src/libparser/node/executionnode.h` — new `getErrors()` accessor
  (`m_errors` is protected, a sibling node cannot read another node's map
  directly).

Semantics are preserved: the same keys are inserted into the same maps in the
same bottom-up order; only the number of walks changed from exponential to
linear.

**Defensive hardening (same commit).** The same audit pass added cycle guards
to every remaining unbounded node-chain walk:

- `src/libparser/node/mergenode.cpp` — `findDistance()` and
  `getLatestNode()` walk `m_nextNode` chains with a visited set (a cycle not
  passing through the merge node used to spin them forever);
- `src/libparser/parsingtoolbox.cpp` — `getNode<T>()` (the
  `m_previousNode` walk) is visited-set guarded;
- `src/libparser/node/jumpbackwardnode.cpp` — the `m_previousNode` walk in
  `run()` is visited-set guarded;
- `src/libparser/node/forloopnode.{h,cpp}` — `run()` used to pass a
  **stack-local** `MockNode` (and a stack-local `DiceResult`) as the
  `previous` node to the internal chain; every internal node stores that
  pointer in its `m_previousNode`, leaving dangling pointers after `run()`
  returned. They are now stable members (`m_mockNode` /
  `m_mockDiceResult`), `~ForLoopNode()` clears the mock's result pointer
  before `~ExecutionNode()` would delete it, the leaf search walk is
  visited-set guarded, and a null internal result is reported as
  `NO_VALID_RESULT` instead of dereferencing.

**Verification.** 250/250 clean runs of the reproducer (previously ~20 % of
runs stalled); 10/10 clean runs of the previously stalled 500-command window
(3–6 s each); `test_dice` 206/206; `test_coverage` 102/102; and a
**full-corpus ASan sweep of all 426,819 commands: exit 0, no crash, no
hang** (previously the sweep stalled at ~233 000 for 20+ minutes at 100 %
CPU).

> **Watchdog gotcha.** Running the full corpus through
> `test_coverage discordCorpusTest` on a coverage-instrumented build takes
> longer than QtTest's default 300 s *per-test-function* watchdog, which
> kills the process with a stack trace that looks exactly like a crash
> (SIGABRT, "Backtrace:", whatever instruction the main thread was on).
> Set `QTEST_FUNCTION_TIMEOUT=1800000` (ms) when running the full corpus:
>
> ```sh
> QTEST_FUNCTION_TIMEOUT=1800000 DICE_CORPUS_FILE=src/tests/dice/discord_commands.txt \
>   ./test_coverage discordCorpusTest
> ```

## How to reproduce / verify

```sh
# full corpus scan (see src/tests/dice/CMakeLists.txt for the test wiring)
DICE_CORPUS_FILE=src/tests/dice/discord_commands.txt \
    ./build/coverage/src/tests/dice/test_coverage discordCorpusTest
```

The `discordCorpusTest` slot runs every command through a fresh `DiceParser`
and reports: total, parse failures, execution errors and endless-loop
detections. A parse failure is *expected* for a large fraction of real-world
input (the corpus is full of free text); a crash or hang is not.
