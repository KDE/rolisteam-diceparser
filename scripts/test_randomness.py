#!/usr/bin/env python3

import subprocess
import math
import statistics
from collections import Counter

from scipy.stats import chisquare, binomtest


# ============================================================
# Configuration
# ============================================================

DICE_PROGRAM = "/opt/bin/dice"
SAMPLES = 10000
TIMEOUT = 2.0


# ============================================================
# Call the external "dice" program
# ============================================================

def random_generator(parameter):
    """
    Call the external dice program.

    Expected usage:
        ./dice <parameter>

    Expected output:
        A single integer, e.g. 1

    Returns:
        int
    """

    result = subprocess.run(
        [DICE_PROGRAM,"-f",str(parameter)],
        capture_output=True,
        text=True,
        timeout=TIMEOUT,
        check=True
    )

    output = result.stdout.strip()
    #print(output," ", parameter)
    try:
        return int(output)
    except ValueError:
        raise ValueError(
            f"dice returned invalid output: {output!r}"
        )


# ============================================================
# Collect samples
# ============================================================

def generate_samples(parameter, count):
    samples = []

    print(f"Generating {count:,} samples...")

    for i in range(count):
        value = random_generator(parameter)
        samples.append(value)

        if (i + 1) % 100 == 0:
            print(f"  {i + 1:,}/{count:,}")

    return samples


# ============================================================
# Test 1: Range
# ============================================================

def test_range(samples, sides):
    """
    Verify that every result is in the expected range.
    """

    invalid = [
        x for x in samples
        if x < 1 or x > sides
    ]

    passed = len(invalid) == 0

    return {
        "name": "Range test",
        "passed": passed,
        "details": f"{len(invalid)} values outside 1..{sides}"
    }


# ============================================================
# Test 2: Uniformity
# ============================================================

def test_uniformity(samples, sides):
    """
    Chi-square test for a uniform distribution.
    """

    counts = Counter(samples)

    observed = [
        counts.get(i, 0)
        for i in range(1, sides + 1)
    ]

    expected = [len(samples) / sides] * sides

    statistic, p_value = chisquare(
        observed,
        expected
    )

    passed = p_value >= 0.01

    return {
        "name": "Uniformity test",
        "passed": passed,
        "p_value": p_value,
        "statistic": statistic
    }


# ============================================================
# Test 3: Runs test
# ============================================================

def test_runs(samples, sides):
    """
    A simple runs test.

    Convert every value into:
        LOW  = <= median
        HIGH = > median

    A random sequence should not contain an unusual
    number of runs.
    """

    median = (sides + 1) / 2

    binary = [
        0 if x <= median else 1
        for x in samples
    ]

    n0 = binary.count(0)
    n1 = binary.count(1)

    if n0 == 0 or n1 == 0:
        return {
            "name": "Runs test",
            "passed": False,
            "details": "Only one category occurred"
        }

    runs = 1

    for i in range(1, len(binary)):
        if binary[i] != binary[i - 1]:
            runs += 1

    expected_runs = 1 + (2 * n0 * n1) / (n0 + n1)

    variance = (
        2 * n0 * n1 *
        (2 * n0 * n1 - n0 - n1)
        /
        ((n0 + n1) ** 2 * (n0 + n1 - 1))
    )

    if variance <= 0:
        return {
            "name": "Runs test",
            "passed": False
        }

    z = (runs - expected_runs) / math.sqrt(variance)

    # Approximately normal for large samples.
    p_value = math.erfc(abs(z) / math.sqrt(2))

    passed = p_value >= 0.01

    return {
        "name": "Runs test",
        "passed": passed,
        "p_value": p_value,
        "runs": runs,
        "expected_runs": expected_runs
    }


# ============================================================
# Test 4: Serial correlation
# ============================================================

def test_serial_correlation(samples):
    """
    Check whether consecutive values are correlated.
    """

    n = len(samples)

    mean = statistics.mean(samples)

    numerator = sum(
        (samples[i] - mean) *
        (samples[i + 1] - mean)
        for i in range(n - 1)
    )

    denominator = sum(
        (x - mean) ** 2
        for x in samples
    )

    if denominator == 0:
        return {
            "name": "Serial correlation",
            "passed": False,
            "correlation": 1.0
        }

    correlation = numerator / denominator

    # Rough threshold. With 100k samples, random noise
    # should normally make correlation very close to zero.
    threshold = 4 / math.sqrt(n)

    passed = abs(correlation) < threshold

    return {
        "name": "Serial correlation",
        "passed": passed,
        "correlation": correlation,
        "threshold": threshold
    }


# ============================================================
# Test 5: Repetition / adjacent equality
# ============================================================

def test_adjacent_repetitions(samples, sides):
    """
    Check whether consecutive equal values occur at the
    expected rate.

    For a uniform dice with N sides:

        P(X[i] == X[i+1]) = 1/N
    """

    repetitions = sum(
        samples[i] == samples[i + 1]
        for i in range(len(samples) - 1)
    )

    trials = len(samples) - 1

    expected_probability = 1 / sides

    result = binomtest(
        repetitions,
        trials,
        expected_probability
    )

    passed = result.pvalue >= 0.01

    return {
        "name": "Adjacent repetition",
        "passed": passed,
        "p_value": result.pvalue,
        "observed": repetitions / trials,
        "expected": expected_probability
    }


# ============================================================
# Convert tests into a diagnostic score
# ============================================================

def calculate_score(results):
    """
    Calculate a heuristic 0-100 score.

    This is NOT a mathematically rigorous probability
    that the generator is random.
    """

    weights = {
        "Range test": 15,
        "Uniformity test": 35,
        "Runs test": 20,
        "Serial correlation": 20,
        "Adjacent repetition": 10
    }

    score = 0

    for result in results:
        weight = weights[result["name"]]

        if result["passed"]:
            score += weight

    return score


# ============================================================
# Print results
# ============================================================

def print_results(results, score):

    print()
    print("=" * 60)
    print("RANDOMNESS TEST RESULTS")
    print("=" * 60)

    for result in results:

        status = "PASS" if result["passed"] else "FAIL"

        print(f"\n[{status}] {result['name']}")

        for key, value in result.items():

            if key in ("name", "passed"):
                continue

            if isinstance(value, float):
                print(f"    {key}: {value:.8g}")
            else:
                print(f"    {key}: {value}")

    print()
    print("=" * 60)
    print(f"DIAGNOSTIC SCORE: {score}/100")
    print("=" * 60)

    if score == 100:
        print("No problems were detected by these tests.")
    elif score >= 80:
        print("Most tests passed. No obvious statistical problems detected.")
    elif score >= 60:
        print("Some statistical anomalies were detected.")
    elif score >= 40:
        print("Significant statistical anomalies were detected.")
    else:
        print("The generator shows strong evidence of non-random behavior.")

    print()
    print(
        "IMPORTANT: This score is a diagnostic heuristic, "
        "not proof of randomness."
    )


# ============================================================
# Main
# ============================================================

def main():

    # Parameter passed to the dice program.
    #
    # Example:
    #     ./dice 6
    #
    # means "roll a six-sided die".
    sides = "1d6"
    maxvalue = 6

    samples = generate_samples(
        parameter=sides,
        count=SAMPLES
    )

    results = [
        test_range(samples, maxvalue),
        test_uniformity(samples, maxvalue),
        test_runs(samples, maxvalue),
        test_serial_correlation(samples),
        test_adjacent_repetitions(samples, maxvalue)
    ]

    score = calculate_score(results)

    print_results(results, score)


if __name__ == "__main__":
    main()

