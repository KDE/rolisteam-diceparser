# DiceParser Manual

![Logo](https://invent.kde.org/rolisteam/rolisteam/-/raw/master/resources/rolisteam/logo/256-icone.png)

## Table of Contents

* [What is DiceParser?](#what-is-diceparser)
* [About examples in this documentation](#about-examples-in-this-documentation)
* [How to roll a die](#how-to-roll-a-die)
    * [Roll dice in range](#roll-dice-in-range)
    * [Instructions](#instructions)
    * [Computation between instructions](#computation-between-instructions)
* [List of operators](#list-of-operators)
    * [Keep](#keep)
    * [Explode and Keep](#explode-and-keep)
    * [Keep lower dice](#keep-lower-dice)
    * [Sort](#sort)
    * [Count](#count)
    * [Reroll](#reroll)
    * [Reroll until](#reroll-until)
    * [Explode](#explode)
    * [Add](#add)
    * [Occurrence](#occurrence)
    * [Backward jump](#backward-jump)
    * [Paint](#paint)
    * [Filter](#filter)
    * [Merge](#merge)
    * [Spread](#spread)
    * [All the same](#all-the-same)
    * [Unique](#unique)
    * [Value list](#value-list)
    * [Bind](#bind)
    * [if](#if)
    * [Group](#group)
    * [Switch case](#switch-case)
    * [Comment](#comment)
    * [Transform](#transform)
* [Functions](#functions)
    * [Repeat](#repeat)
    * [Floor](#floor)
    * [Ceil](#ceil)
    * [Round](#round)
* [The output](#the-output)
    * [Shortcuts](#shortcuts)
    * [Final result](#final-result)
    * [Dice result](#dice-result)
    * [New line](#new-line)
* [Arithmetic](#arithmetic)
* [Arithmetic and Dice](#arithmetic-and-dice)
* [Validator](#validator)
    * [Scalar](#scalar)
    * [Range](#range)
    * [Boolean condition](#boolean-condition)
    * [Compare methods](#compare-methods)
    * [Operation condition](#operation-condition)
    * [Composite validator](#composite-validator)
* [List operator](#list-operator)
    * [Text values](#text-values)
    * [Getting unique values](#getting-unique-values)
    * [Remove comma between values](#remove-comma-between-values)
    * [Unique with no comma](#unique-with-no-comma)
    * [Number values](#number-values)
    * [Text and number at the same time](#text-and-number-at-the-same-time)
    * [Change the odd](#change-the-odd)
* [Miscellaneous examples](#miscellaneous-examples)
* [Adding macro and order](#adding-macro-and-order)
* [Best practices](#best-practices)
* [Platform specific documentation](#platform-specific-documentation)
    * [Roll dice on each platform](#roll-dice-on-each-platform)
    * [Known limitations](#known-limitations)
* [Discord bot](#discord-bot)
* [Bug report and new features](#bug-report-and-new-features)

## What is DiceParser?

DiceParser is a software component dedicated to rolling dice through simple commands.
It is available on several platforms: as a component included in Rolisteam, as a Discord bot, on Twitter, and as a command line application.

## Roll dice on each platform

| platform | start character(s) | more information |
|---|---|---|
| Discord | `/r` | Wait for discord to show you the command menu, then type your command: `/r 2d6`. To install DiceParser on your server [http://www.rolisteam.org/discord.html](http://www.rolisteam.org/discord.html) |
| Rolisteam | `!` | [Documentation](https://doc.rolisteam.org/21_dice_roller/) |
| dice | nothing | dice is a command line application to roll dice: `dice "2d6"` |

## About examples in this documentation

To keep things clear, the examples in this documentation do not show the start up prefix.
Please remember to add the proper prefix where you run the dice command: Rolisteam, Discord, IRC…
(see previous chapter).

## How to roll a die

It is really simple, you just have to call:

```
1d6
```

The first number is the count of dice you want to roll, the second one is the number of faces of the die.

### Examples

```
1d6
```

Roll one six sided die.

```
1d10
```

Roll one ten sided die.

```
5d10
```

Roll five ten sided dice.

```
777d6
```

Roll 777 six sided dice.

Thanks to the several operations and options described further, you can fine tune your rolling command: see [List of operators](#list-of-operators).

### Roll dice in range

```
4d[-1..1]
```

Rolls 4 dice with values between -1 and 1 (Fudge/Fate system).

```
3d[0..9]
```

Rolls 3 dice with 10 faces starting at 0.

```
3d[-20..-9]
```

Rolls 3 dice, values are between -20 and -9.

### Instructions

Adding results from two (or more) kinds of dice is easy:

```
1d10+1d8
```

To display all results without making any operation between them, use `;` to mark several instructions.

```
1d10;1d6 # 2 instructions
```

or

```
5d6;1d10;4d100;3d20  # 4 instructions
```

Like this, you will be able to do some computation depending on the result of the first instruction, and so on.
For example, if you want to roll an attack, the second instruction will be the damages; in the third instruction, you can compare the result of the attack and check whether the attack is valid. You can display:

[see more](#computation-between-instructions)

If instead you want to treat all the results as a single dice pool (for instance to keep the highest die among a d6 and a d8), use the merge operator: [Merge](#merge).

### Computation between instructions

Thanks to the variable system, it is possible to reference the result of a specific instruction.

* To reference the first instruction: `$1`
* To reference the second instruction: `$2`
* To reference the third instruction: `$3`
* etc… the number of instructions is not limited.

```
8d10;$1c[>6];$1c1;$2-$3
```

* The first instruction rolls 8 ten sided dice
* The second instruction counts how many dice are higher than 6
* The third instruction counts how many dice are equal to 1
* The fourth instruction subtracts the result of the third instruction from the result of the second one

## List of operators

The dice rolls themselves use `d` (e.g. `2d6`); lists use `L` (see [List operator](#list-operator)).
The following operators tune a roll or a result:

| Operator | Name | Description |
|---|---|---|
| `k` | [Keep](#keep) | Keeps the X higher dice |
| `K` | [Explode and keep](#explode-and-keep) | Explodes on the maximum value, then keeps the X higher dice |
| `kl` | [Keep lower](#keep-lower-dice) | Keeps the X lowest dice |
| `s` | [Sort](#sort) | Sorts the dice list (`sl` sorts it in ascending order) |
| `c` | [Count](#count) | Counts the dice which fit a validator |
| `r` | [Reroll](#reroll) | Rerolls the dice which fit a validator |
| `R` | [Reroll until](#reroll-until) | Rerolls the dice which fit a validator until they do not fit it anymore |
| `e` | [Explode](#explode) | Explodes the dice which fit a validator |
| `a` | [Add](#add) | Rerolls a die which fits a validator and adds the new value, once |
| `o` | [Occurrence](#occurrence) | Counts and sorts the occurrences of each value |
| `@` | [Backward jump](#backward-jump) | Applies the following operator to the nearest preceding dice pool |
| `p` | [Paint](#paint) | Paints dice |
| `f` | [Filter](#filter) | Removes the dice which fit a validator |
| `m` | [Merge](#merge) | Gathers several instructions into one dice result |
| `b` | [Bind](#bind) | Gathers several instructions while keeping the instruction references |
| `i` | [if](#if) | Runs one instruction if a condition is true, another one otherwise |
| `g` | [Group](#group) | Groups the dice (Seven Sea system) |
| `S` | [Switch case](#switch-case) | Transforms a value into text |
| `T` | [Transform](#transform) | Transforms the dice values according to conditions |
| `t` | [All the same](#all-the-same) | Rerolls and adds while all dice show the same value (Tunnels & Trolls) |
| `y` | [Spread](#spread) | Turns each exploded die into separate dice |
| `u` | [Unique](#unique) | Removes the duplicate values |
| `;` | [Next instruction](#instructions) | Separates two instructions |
| `#` | [Comment](#comment) | Ignores everything after the `#` |

### Keep

```
kX
```

The option sorts the resulting die list (in descending order) and keeps the X higher dice.

### Explode and Keep

```
KX
```

The dice explode when their value is at the die **maximum**, then the option sorts the resulting die list and keeps the X higher dice.

#### Examples

```
6d10K4
```

Rolls 6 ten sided dice, each 10 explodes, so the value of exploded dice is greater than 10.
Possible result: `40` with details `23 [10,10,3],9,5,3,1,1`. The four higher dice are kept: `23 + 9 + 5 + 3 = 40`.

Another way to write this command is:

```
6d10e10k4
```

This way allows you to change the explode threshold.

In order to compute the number of dice you want to keep, the `k` operator manages variables. You can't put a computation directly behind the `k`, but you can refer to a previous computation.

```
# Good
5-3;10d10k$1
```

```
# Bad
10d10k5-3
```

```
# Bad
10d10k(5-3)
```

The two bad commands produce a warning and the end of the command is ignored.

### Keep lower dice

```
klX
```

The option sorts the resulting die list and keeps the X lowest dice.

```
3D10kl2
```

Rolls 3 ten sided dice and keeps the 2 lowest ones.

### Sort

```
3D10s
```

The dice list is sorted in descending order.

```
10d6sl
```

It rolls 10 dice with 6 faces and sorts them in ascending order.

### Count

```
3D10c[Validator]
```

Counts how many dice respect the condition and displays the number (see [Validator](#validator) for more details about the syntax).
By default, each die is tested on its rolled value; see [Compare methods](#compare-methods) to change what is tested.

### Reroll

```
3D10r[Validator]
```

Rerolls a die if its previous value fits the validator (see [Validator](#validator) for more details about the syntax).

### Reroll until

```
3D10R[Validator]
```

Works like "Reroll", but continues to roll the dice until the condition is false.

### Explode

```
3D10e[Validator]
```

Explodes while the value fits the validator (see [Validator](#validator) for more details about the syntax).

```
3D10e(3)[Validator]
```

The explode node can have a limit on the number of times the die explodes.

```
3D10e(1d10)[Validator]
```

The limit is an expression.

#### Examples

```
3D10e10
```

While the dice value is equal to 10, the die is rolled again and its result is added to the previous dice value.
> Possible result: `49` with details `8, 12 [10,2], 29 [10,10,9]`

```
3D10e[>8]
```

While the dice value is greater than 8, the die is rolled again and its result is added to the previous dice value.
> Possible result: `35` with details `3, 27 [9,10,8], 5`

### Add

```
3D10a[Validator]
```

Rerolls the die if its value fits the validator and adds the new value to the previous one. It does that only once.

### Occurrence

```
10d10o
```

Counts and sorts the occurrences of each value.
Example result: `3x1,1x2,3x4,2x9,1x10 - [1,1,1,2,4,4,4,9,9,10]`

```
10d10o2,7
```

Counts and sorts the occurrences when they occur at least 2 times and the value is 7 or more.
Example result: `2x8 - [1,2,3,5,6,7,8,8,9,10]`

```
10d10o2[<6]
```

Counts and sorts the occurrences when they occur at least 2 times and the value respects the validator (here, less than 6).
Example result: `2x3,2x5 - [3,3,5,5,6,6,6,7,7,8]`

#### Errors

```
10d10o[<6]
```

This command triggers a warning. The occurrence operator can take 0 or 2 parameters, but a single validator is unsupported yet.

### Backward jump

This operator applies the operator which follows it to the **nearest preceding dice pool**, that is the pool rolled the most recently before the `@`.

```
8D10c[>=7]+@c[=10]
```

In this command, `@c[=10]` counts the number of 10s in the result of the `8D10` pool. If you remove the `@`, the parser would try to count the 10s in the result of `c[>=7]`, which is a scalar number (0 to 8); it is not a dice list.

More examples:

```
8D10c[>=6]-@c[=1]
```

Counts the dice greater than or equal to 6, then subtracts the number of 1s rolled in the same `8D10` pool (Old World of Darkness system).

```
17d6c[=7]+1d6c[=1]+@c[=1]
```

The `@` jumps to the **nearest** pool, which is the `1d6` pool, not the `17d6` one: it adds 1 when the d6 shows 1.

Parenthesized pools are also reachable:

```
(17d6c[=7]+1d6c[=1])+@c[=1]
```

The `@` finds the pool rolled last inside the parentheses (here the `1d6` pool) and counts its 1s a second time.

Jump chains are allowed, and the result of a `@` jump is itself a dice list, so a second `@` applies its operator to the same pool again:

```
10d10c[>=6]-@c[=1]-@c[=1]
```

#### Errors

```
@c[=1]
```

When no dice pool precedes the `@` operator, the command reports the error: "The @ operator expects dice result. Please check the documentation to fix your command."
When the `@` appears in a pure arithmetic expression with no dice pool at all (e.g. `1+2+@c[=1]`), it simply contributes nothing.

### Paint

```
8D10p[1:blue]
```

Paints the first die of the list in blue.

```
8d10p[2:blue]
```

Paints the two first dice of the list in blue.

https://gist.github.com/obiwankennedy/62101383d411e55d205e44df78aa5299

The amount of colors is up to the client application of DiceParser:

* With Rolisteam, you may set any Qt color's name or the hex code of your color: `#ff28AC`.
* The CLI application supports a few colors: black, white, blue, red, green, yellow.

### Filter

The filter operator allows you to ignore some dice results according to a validator.

```
4d6f[!=6]
```

Removes the dice equal to 6 from the result. If the roll is `3, 4, 6, 5`, the result is `12` with details `3, 4, 5`: the 6 is ignored, it is removed both from the sum and from the dice list.

### Merge

The merge operator gathers several dice rolls of different die types into one dice result, then you may apply any kind of operator.

```
1d6;1d8mk1
```

This command merges the results of the d6 and the d8, then applies the `k` operator on the whole result to keep the best die.
Be careful, this operator merges the instruction list: instruction references (such as `$1` etc.) won't work after a merge operator.

### Spread

It turns each exploded die into separate dice. The operator is triggered by `y` and takes no parameter.

```
4d6e6yk3
```

First result: `10 [6, 4], 3, 3, 2`
Result after spread: `6, 4, 3, 3, 2`
Final result with `k3`: `6 + 4 + 3 = 13`

### All the same

This operator is temporary. It is dedicated to answer an issue about the Tunnels and Trolls system. It is why the operator is `t`.

While all the dice show the same value, all the dice are rerolled and the new values are added to the previous ones. This repeats until the dice no longer all show the same value.

```
2d6t
```

> # The dice matched twice (2,2 then 3,3), so they exploded twice
Result: `12 - details:[2d6t (5 [2,1,2], 7 [2,1,4])]`

> # The dice did not match, nothing happened
Result: `10 - details:[2d6t (4, 6)]`

The operator requires more than one die: `1d6t` reports the error "T operator must operate on more than 1 die".

### Unique

It removes the duplicate values from the result. The operator is `u`.

```
6d6u
```

If the roll is `2, 3, 3, 3, 2, 3`, only one `2` and one `3` are kept: the final result is `5`.

It combines well with the other operators:

```
4d6e6u
```

Explodes on 6, then removes the duplicate values.

### Value list

Build your own value list and apply any dice operator.

```
[10,25,43,8]k1
```

Keeps the higher score of the list: `43`.

You may also build a list from the results of several instructions:

```
1d10;2d6+9;1d20;[$1,$2,$3]k1
```

Each value is transformed into a die. With `1d10` → 5, `2d6+9` → 14 and `1d20` → 19, the final result is `19`, the highest of the three.

### Bind

Bind works like merge but keeps the instruction array untouched.

```
2d8;2d12b;$2k2;$2k2kl1;"your total is $3 with lowest: $4"
```

Roll two 8-sided dice and two 12-sided dice, then bind their results. Using this final result, keep the 2 higher dice, then isolate the lowest of the two highest.
At the end, the results are displayed inside a sentence:

> your total is 15 with lowest: 7

### if

The if operator allows you to do one thing if a condition is true, and another thing otherwise.
The if operator has 2 mandatory parameters:

* The condition (see [Validator](#validator))
* The instruction to run when it is true

There are also 2 optional parameters:

* The compare method
* The instruction to run when it is false

> i*[]{}{}

* `*`: the compare method
* `[]`: the validator
* `{}`: the true instruction
* `{}`: the false instruction

#### Compare method

There are 5 different methods:

* **On Each** (default): the condition is tested on each die from the previous part of the command.
* **On Each value** `?`: the condition is tested on each final value of the die, exploded totals included.
* **All Of Them** `*`: all dice must fit the condition to trigger the true instruction. If all dice do not fit the condition, the false instruction is run.
* **One Of Them** `.`: at least one die must fit the condition to trigger the true instruction. If no die fits the condition, the false instruction is run.
* **On Scalar** `:`: the condition is evaluated on the scalar result (the sum) of the dice roll.

#### Examples

```
1d6i[<4]{3}
```

If the value of the die is less than 4, the die value becomes 3 (so 1, 2, 3 become 3).

```
4d6i[=4]{-4}
```

If a die has 4 as its value, it becomes -4, which removes it from the total (Kuro system).

```
4d6i.[=6]{+1d6}
```

If at least one die is equal to 6, roll another d6 and add it to the result.

```
4d6i*[=6]{+1d6}
```

If all dice are equal to 6, roll another d6 and add it to the result.

```
2d10i:[>15]{"Success"}{"Fail"}
```

If the sum of the two dice is greater than 15, it displays "Success", otherwise it displays "Fail".

```
2d10i:[>15]{"Success %1"}{"Fail %1"}
```

Same as above, but the final result is displayed beside Success or Fail.

```
2d10i:[>15]{"Success %1 [%2]"}{"Fail %1 [%2]"}
```

Same as above, but the result of each die is also displayed inside square brackets.

### Group

Groups the dice, then counts the number of groups (Seven Sea system). The operator is `g`.

#### Complex output

The group operator can take a parameter to activate the complex output.
This output shows each group and the values left aside, if any.
To activate this output, add an `s` just after the `g`, as shown in the example below.

#### Example

```
3d20g10
```

This rolls 3 dice and then tries to group them to make groups of 10. If you get `9 9 2`, you can only create one group whose value is greater than or equal to ten (`{9,2}`, the second `9` being "wasted").

The `g` operator is allowed to re-order dice to create groups. When rolling `4d20g10`, if you get `7 4 3 6`, the result will be `2` (`{7,3}` and `{6,4}`).

```
5d10gs10
```

Then the final output will be:

```
3 ({10},{10},{9,1} - [6])
```

`{10}`, `{10}` and `{9,1}` are the groups, and `[6]` is left aside.

### Switch case

The switch case operator (S) allows you to transform a number value into text.
Its goal is to make it easier than using several ifs. As you may expect, its syntax is close to the if one.

```
1d100S[<50]{"Low"}[>=50]{"High"}
```

You may also add a default option:

```
1d4S[=1]{"Low"}[=2]{"small"}[=3]{"medium"}{"big"}
```

Exclusive mode:
This mode is enabled when a `^` follows the `S`:

```
1d100S^[<25]{"Low"}[<50]{"small"}[<75]{"medium"}[>=75]{"big"}
```

### Comment

```
2D6 # Sword attack
```

DiceParser ignores everything after the `#`. The whole part is treated as one comment.
So DiceParser can answer the question:

```
1L[yes,no] # Am I evil ?
```

> Am I evil ?
yes

### Transform

Transforms the dice values according to a condition.

```
5d10T[>5]{15}
```

Rolls 5 ten sided dice, then replaces all values greater than 5 with 15.

> (6, 9, 7, 5, 2) => (15, 15, 15, 5, 2)

This operator accepts several conditions: `T[=5]{15}[=6]{16}`

> (6, 9, 7, 5, 2) => (16, 9, 7, 15, 2)

You can also add a final expression to change the value of all dice which don't fit any condition: `T[>5]{15}{0}`

> (6, 9, 7, 5, 2) => (15, 15, 15, 0, 0)

## Functions

DiceParser provides functions to deal with instructions.
Some functions will come soon (e.g. max, min). They will allow managing several commands at once.

### Repeat

> repeat(1d10,5)

Rolls the instruction 5 times and outputs each result:

```
2 - Details [2]
8 - Details [8]
3 - Details [3]
1 - Details [1]
10 - Details [10]
```

Be careful, `repeat` does not behave well with multiple instruction commands.

### Floor

* 15/7 = 2.14286
* floor(15/7) = 2

The command:

> 15/7;floor($1);ceil($1);round($1)

> result: 2.14286,**2**,3,2

### Ceil

* 15/7 = 2.14286
* ceil(15/7) = 3

The command:

> 15/7;floor($1);ceil($1);round($1)

> result: 2.14286,2,**3**,2

### Round

* 15/7 = 2.14286
* round(15/7) = 2

The command:

> 15/7;floor($1);ceil($1);round($1)

> result: 2.14286,2,3,**2**

## The output

DiceParser provides features to let you control the command output.
The final instruction must be a string instruction. A string instruction starts with `"` and ends with `"`.

Rolling:

> `"result"`

Output:

`result`

You can set a string instruction inside the if operator:

> 1d6i:[>3]{"Success"}{"Fail"}

Output:

`Success` or `Fail`

It offers a quick answer, but sometimes you need to see the rolled values.
DiceParser can replace some special tags in order to display values, computation results, and whatever else.

### Shortcuts

There are 3 shortcut tags:

* `%1`: the scalar result of **each** instruction, comma separated (e.g. `6,3,2`).
* `%2`: all dice results, comma separated.
* `%3`: the scalar result of the **last** instruction.

The default output is `%1 details[%2]`.
So it shows the last scalar result of each instruction and the dice results.

`%1` and `%3` are equivalent when there is only one instruction (no `;`).

They are really useful, but with many instructions the output can become a bit messy.

Note: the `dice` command line tool percent-decodes its command argument before passing it to the parser. As `%1` is not a valid percent-encoding, it would be replaced by the replacement character. To use these tags with the `dice` tool, percent-encode them: write `%251` for `%1`, `%252` for `%2` and `%253` for `%3`.

### Final result

It is also possible to set a reference to the final value of a specific instruction (the result should be a number or a string).

* To reference the first instruction: `$1`
* To reference the second instruction: `$2`
* To reference the third instruction: `$3`

There is no limit on the instruction number.

#### String as final result

You can reference a sub result of a string result by adding `[x]` after the instruction reference.
Let's see an example, it will be easier to understand.

```
2Lu[cats,dogs,rats,rabbits,bats,squirrels]
```

The default result looks like this:

> cats,bats

Now we want to make a sentence with this text:

```
2Lu[cats,dogs,rats,rabbits,bats,squirrels];"You love $1 and you are afraid of $1"
```

As `$1` refers to "**cats,bats**", it will show:

> You love cats,bats and you are afraid of cats,bats

So it is not really useful. To make it better, we must add some sub-indexes.

```
2Lu[cats,dogs,rats,rabbits,bats,squirrels];"You love $1[0] and you are afraid of $1[1]"
```

Then we have a proper output:

> You love cats and you are afraid of bats

#### Let's see some examples

```
8d10;$1c[>6];$1c1;$2-$3
```

The default output displays: `45,4,0,4 details[4,3,10,7,2,2,7,10]`

```
8d10;$1c[>6];$1c1;$2-$3i:[>0]{"%3 Success[%2]"}{i:[<0]{"Critical fail %3 [%2]"}{"Fail %3 [%2]"}}
```

Here, some output examples:

* `4 Success[4,3,10,7,2,2,7,10]`
* `Fail 0 [10,3,1,1,2,2,7,5]` (2 successes - 2 fails = 0)
* `Critical fail -2 [1,3,1,1,2,2,7,5]` (1 success - 3 fails = -2)

In this example, the critical fail happens when there are more fails than successes.
In the next example, the critical fail happens when there was no success and at least one fail.

```
8d10;$1c[>6];$1c1;$2-$3;$4i:[=0]{"Fail $4 [%2]"}{$4i:[>0]{"$2 Success[%2]"}{$2i:[=0]{"Critical Fail $4 [%2]"}{"Fail $4 [%2]"}}}
```

Another example, to show how to combine string and dice results:

```
1d6+1;1L[gold coins,spell scrolls,weapons];"You found $1 $2"
```

> You found 5 gold coins

### Dice result

DiceParser provides tags to display dice results (and each rolled value from a specific instruction).

To show the dice values from a specific instruction, add `@` followed by the instruction's number (e.g. `@1`).

```
2d6;3d8;"Result $2 - d8:[@2] - d6:[@1]"
```

The output:

> Result 15 - d8:[7,4,4] - d6:[3,6]

As for string results, you can pick a sub value with an index: `@1[0]`.

Note: inside a string instruction, `@N` is a **reference** to the dice result of the instruction N. It is different from the `@` [operator](#backward-jump) which applies an operator to the nearest preceding dice pool.

### New line

You may need to display your result on several lines. It is really easy:

```
1d100;1d10;"Attack: $1\nDamage: $2"
```

This command will display:

> Attack: 31
Damage: 7

## Arithmetic

DiceParser is able to compute primary arithmetic operations such as `+`, `-`, `*`, `/` and `**`. It manages the operator priority and the parentheses.

```
8+8+8
```

> Result: 24

```
24-4
```

> Result: 20

```
(3+4)*2
```

> Result: 14

```
7/2
```

> Result: 3.5

```
(3+2D6)D10
```

> Rolls 2 dice, adds 3 to their sum, then the result is used as the number of dice to roll.

```
15|6
```

> Result: 2 (`|` is the integer division)

```
15/6
```

> Result: 2.5 (`/` and `÷` are the floating point divisions)

## Arithmetic and Dice

It is possible to use arithmetic operations on dice. Please note that the default operation to translate a dice list to a scalar is the sum.
So if you roll `3d6`, the result will be a list with 3 values, e.g. `{2, 5, 1}`. Now, let's change the command to `3d6+4`: it is resolved like this: `{2, 5, 1}` = 8; `8 + 4` = 12. The final result is 12.

```
3d6+4
```

> Rolls 3 dice, sums the result, and adds 4

```
10D10-2
```

> Rolls 10 dice, sums the result, and subtracts 2

```
87-1D20
```

> Subtracts the result of 1 die from 87

```
(6-4)D10
```

> Subtracts 4 from 6, then rolls 2 dice

```
1D10/2
```

> Divides the result of 1 die by 2

```
(2+2)**2
```

> Result: 16 (`**` is the power operator)

```
1d10**2
```

> Rolls 1d10 then multiplies the result by itself

```
15|2
```

> Integer division of 15 by 2. Result: 7

```
15/2
```

> Division of 15 by 2. Result: 7.5

## Validator

There are five kinds of validator:

* Scalar
* Range
* Boolean expression
* Operation condition
* Composite

Any operator which requires a validator (such as `a`, `r`, `R`, `e`, `c`, `f`) can use them.

### Scalar

The scalar value sets the validator on equality between the dice value and the validator.

```
4d10e10
```

This command means: roll 4 dice and they explode on 10.

### Range

The range is defined as two bounds. You have to use square brackets and the two bounds are separated by `..`.

```
4d10c[8..10]
```

The command counts how many dice have values between 8 and 10.

```
1d[-1..8]
```

### Boolean condition

```
4d10c[>7]
```

The command counts how many dice are above 7.

#### Compare operators

DiceParser allows you to use several logic operators:

* Equal: `=`
* Greater or equal: `>=`
* Lesser or equal: `<=`
* Lesser: `<`
* Greater: `>`
* Different: `!=`

### Compare methods

As the `if` operator, you can specify the compare method.

* **On Each** (default): the condition is tested on each die's rolled value.
* **On Each value** `?`: the condition is tested on each die's final value, exploded totals included.
* **All Of Them** `*`: all dice must fit the condition.
* **One Of Them** `.`: at least one die must fit the condition.
* **On Scalar** `:`: the condition is evaluated on the scalar result (the sum) of the dice roll.

##### Examples

```
5d6e6sc[>=8]
```

The default method (On Each) tests each die on its rolled value. A d6 face never reaches 8, so the result is 0, even when a die exploded to a total greater than 8 (e.g. `15 [6,6,3]`): the exploded total is not what is tested here.

```
5d6e6sc[?>=8]
```

The On Each value method (`?`) tests each die on its final value, exploded total included. A die like `8 [6,2]` counts while `5`, `4` and `1` do not. Output: `1` for the dice list `8 [6,2], 5, 4, 4, 1`.

```
5d6e6sc[:>=8]
```

The On Scalar method (`:`) evaluates the condition on the sum of all dice. When the sum is greater than or equal to 8, the result is the sum itself (e.g. `26`); otherwise it is `0`.

```
2d6c[:>20]
```

The sum of 2 dice can never be greater than 20, so the result is always `0`.

### Operation condition

This validator offers the modulo as operation and a boolean condition to validate the value:

```
4d10c[%2=0]
```

Counts how many even numbers have been rolled.

```
4d10c[%2=1]
```

Counts how many odd numbers have been rolled.

Here, `%2` is the modulo by 2; it is unrelated to the `%2` output tag. See [modulo](https://en.wikipedia.org/wiki/Modulo_operation).

### Composite validator

A validator can be the result of several validators.

```
4d10c[>4&%2=0]
```

Counts all dice greater than 4 and even, i.e. 6, 8, 10.

Composite validators support 3 logical operations:

* AND: `&`
* OR: `|`
* Exclusive OR: `^`

A composite validator accepts as many validators as you need:

```
9d100c[=1|=3|=5|=7|=11|=13|=17|=19|=23|=29|=31|=37|=41|=43|=47|=53|=59|=61|=67|=71|=73|=79|=83|=89|=97]
```

This command counts how many dice show a prime value.

## List operator

* [Text values](#text-values)
* [Number values](#number-values)
* [Change the odd](#change-the-odd)

### Text values

The `L` (or `l`) operator (meaning list) provides a way to pick a value from a list.

```
1L[sword,bow,knife,gun,shotgun]
```

With a comment:

```
1L[yes,no] # Am I evil ?
```

> Am I evil ?
yes

### Getting unique values

The `u` parameter asks for unique values.

```
2Lu[yes,no]
```

This command can return `yes,no` or `no,yes`. The `u` makes it impossible to return `yes,yes` or `no,no`.

### Remove comma between values

By default, results are displayed with a comma between each value. You can remove the comma with the parameter `n`.

```
2Ln[to,kyo]
```

This command can return `toto`, `kyokyo`, `tokyo`, `kyoto`.

### Unique with no comma

```
2Lun[to,kyo]
```

or

```
2Lnu[to,kyo]
```

Those commands can return `tokyo` or `kyoto`.

### Number values

If the value is a number, it is treated as well and you can do computation on it or use any operator.

```
1L[-1,0,1,2,3,4]+7
```

### Text and number at the same time

It is not recommended to use text and numbers in the same list operator.
Currently, the behavior changes depending on the result: if the chosen value is a number, you can do other computations; otherwise, the result is displayed directly without any control on it.

The behavior will change in a future release to be based on the data set: if the data set only contains numbers, computation is possible; otherwise, it will be treated as a string result.

### Change the odd

There are 2 main ways to control the odds of the pickup in the list.

#### The ant method

Repeat a value as many times as you want it to be likely:

```
1L[2,2,3,3,3,3,4,4,4,5]
```

or

```
1L[arm,arm,leg,leg,chest,chest,chest,head]
```

#### The lazy method

By range:

```
1L[1,2,3,4,5,6[6..10]]
```

The value `6` is picked for values between 6 and 10.

By weight:

```
1L[1[2],2[2],3[4]]
```

Several possible results:

```
1
3
1
2
2
1
2
3
1
2
3
2
2
3
```

## Miscellaneous examples

```
3D100
```

Rolls 3 dice with 100 faces.

```
10D10e[=10]s
```

Rolls 10 dice with 10 faces, 10 explodes, and sorts the result.

```
100291D66666666s
```

Rolls 100291 dice with 66666666 faces and sorts the result.

```
15D10c[>7]
```

Rolls 15 dice with 10 faces and counts the number of dice which are above 7.

```
1D8+2D6+7
```

Rolls 1 die with 8 faces, adds the result to 2 dice with 6 faces, and adds 7.

```
D25
```

Rolls 1 die with 25 faces.

```
88-1D20
```

88 minus the value of 1 die with 20 faces.

```
8+8+8
```

Computes: 24.

```
1L[sword,bow,knife,gun,shotgun]
```

One of these words will be picked.

```
8D10c[Validator1]-@c[Validator2]
```

Rolls 8 dice with 10 faces, counts how many dice respect Validator1, subtracts the number of dice which respect Validator2 in the same pool (the backward jump `@`), and displays the number (see [Validator](#validator) for more details about the syntax).

```
8D10c[>=6]-@c[=1]
```

Old World of Darkness system.

```
8D10c[>=7]+@c[=10]
```

Exalted 2nd edition system.

## Adding macro and order

Let's say we want to define 2 macros: `a` and `aa`.
I must add them from the most complex name to the simplest.

### Bad

1. `a` => 1d10
2. `aa` => 2d10

Running `aa`:
The macro system will compare `aa` with the first macro `a`, and that matches.
First evaluation: `aa` => `1d10a`
Second evaluation: `1d10a` => `1d101d10`
Final command to be executed: `1d101d10`

### Good

1. `aa` => 2d10
2. `a` => 1d10

When I run the command `aa`:
The macro system will compare `aa` with `aa`: match.
First evaluation: `aa` => `2d10`
Final command to be executed: `2d10`

### Some rules

1. Use regular expressions to add constraints about text substitution
2. Use completely different names
3. Avoid macro patterns which are included into another macro pattern

Then you should be fine.

## Best practices

As DiceParser provides more and more features, you may find several ways to do the same thing. Here we explain the difference between those approaches, so you will be able to use the right one.

### Roll several kinds of dice and sum them

**Bad**

```
2d8;2d10m
```

**Good**

```
2d8+2d10
```

The merge operator is useful when you want to use a dice operator on all rolled dice.

**Bad**

```
1d20K1+1d10K1
```

**Good**

```
1d20+1d10
```

The `k` operator to keep as many dice as you roll is pretty useless because it is the default behavior.

## Platform specific documentation

### Known limitations

| platform | descriptions |
|---|---|
| Rolisteam | no support for comments yet. Rolisteam is a big software. You may not have all the most recent features from DiceParser. |
| Discord | If the command takes too much time, it is canceled. |
| Twitter | The result should be short. No aliases. |
| dice | The command argument is percent-decoded: write `%251` to get `%1` in the output (see [Shortcuts](#shortcuts)). |

# Discord Bot

The documentation of the bot is now inline with the bot.

## Documentation

> /help global

## Macro documentation

> /help macro

[Examples and more information](https://invent.kde.org/rolisteam/rolisteam-diceparser/-/blob/master/community_macro.md)

## Alias documentation

> /help alias

## Conf documentation

> /help conf

## Difference between aliases and macros

Aliases are a feature of the bot; macros are a feature of the dice system behind the bot.
An alias is a way to run several commands at once.

A macro is a way to run a huge command by typing a few letters. Macros may have parameters (such as dice number, threshold for success, or whatever).

# Bug report and new features

Please fulfill a ticket in our [Bug tracker](https://bugs.kde.org/enter_bug.cgi?product=Rolisteam) system (account needed).
Or contact us on [discord](https://discordapp.com/invite/MrMrQwX) or any [other ways](https://rolisteam.org/03_contact/)
