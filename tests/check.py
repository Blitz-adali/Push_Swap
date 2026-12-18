#!/usr/bin/env python3
"""Independent list-based instruction replay and deterministic CLI regression suite."""
import argparse
import itertools
import os
import random
import re
import statistics
import subprocess

ALGORITHMS = [None, "--simple-bubble", "--simple-insertion",
              "--simple-selection", "--radix", "--chunk"]
BINARY = os.environ.get("PUSH_SWAP", "./push_swap")
RUNS = 0


def invoke(args):
    global RUNS
    RUNS += 1
    return subprocess.run([BINARY, *args], capture_output=True, text=True,
                          timeout=30, check=False)


def replay(values, output):
    a, b = list(values), []
    assert not output or output.endswith("\n"), "unterminated instruction"
    for op in output.splitlines():
        assert op in {"sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr",
                      "rra", "rrb", "rrr"}, repr(op)
        if op in ("sa", "ss") and len(a) > 1:
            a[0], a[1] = a[1], a[0]
        if op in ("sb", "ss") and len(b) > 1:
            b[0], b[1] = b[1], b[0]
        if op == "pa" and b:
            a.insert(0, b.pop(0))
        if op == "pb" and a:
            b.insert(0, a.pop(0))
        if op in ("ra", "rr") and a:
            a.append(a.pop(0))
        if op in ("rb", "rr") and b:
            b.append(b.pop(0))
        if op in ("rra", "rrr") and a:
            a.insert(0, a.pop())
        if op in ("rrb", "rrr") and b:
            b.insert(0, b.pop())
    assert a == sorted(values) and not b, (values, a, b)
    return len(output.splitlines())


def check(values, algorithm=None, quoted=False, bench=False):
    args = ([algorithm] if algorithm else []) + (["--bench"] if bench else [])
    args += [" ".join(map(str, values))] if quoted else list(map(str, values))
    result = invoke(args)
    assert result.returncode == 0, (args, result.stderr)
    count = replay(values, result.stdout)
    if values == sorted(values):
        assert count == 0, args
    if bench:
        assert re.search(r"^ops: " + str(count) + r"$", result.stderr, re.M)
        counts = re.findall(r"(?:^| )(?:sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr) (\d+)",
                            result.stderr, re.M)
        assert sum(map(int, counts)) == count
    else:
        assert result.stderr == "", result.stderr
    return count


def invalid(args):
    result = invoke(args)
    assert result.returncode == 1 and result.stdout == "", args
    assert result.stderr == "Error\n", (args, result.stderr)


def cli():
    result = invoke(["--help"])
    assert result.returncode == 0 and "Usage:" in result.stdout and not result.stderr
    for algorithm in ALGORITHMS:
        prefix = [algorithm] if algorithm else []
        for args in [[""], [" "], ["1", ""], ["+"], ["-"], ["1x"], ["1.0"],
                     ["2147483648"], ["-2147483649"], ["9" * 1000],
                     ["-" + "9" * 1000], ["18446744073709551616"],
                     ["0", "-0"], ["1", "+1"], ["1 2", "2"], ["1\t2"],
                     ["3", "--radix"], ["--unknown"]]:
            invalid(prefix + args)
        check([-2147483648, 2147483647, 0, -1], algorithm, True, True)
        check([0, 1, 2], algorithm, bench=True)
    for a in ALGORITHMS[1:] + ["--adaptive"]:
        invalid([a])
        for b in ALGORITHMS[1:] + ["--adaptive"]:
            invalid([a, b, "2", "1"])
    for args in [["--bench"], ["--help", "1"], ["--bench", "--help"],
                 ["--bench", "--bench", "1"], ["--", "1"]]:
        invalid(args)
    for alias in ["--simple", "--medium", "--complex", "--adaptive"]:
        check([5, 0, -3, 9, 2, 1], alias, bench=True)
    check([0], quoted=True)
    result = invoke(["00000000000000000000001", "-00000000000000000002"])
    assert result.returncode == 0 and not result.stderr
    replay([1, -2], result.stdout)


def suite(quick):
    cli()
    rng = random.Random(42)
    for algorithm in ALGORITHMS:
        check([], algorithm) if algorithm is None else None
        for n in range(1, 5 if quick else 7):
            for values in itertools.permutations(range(n)):
                check(list(values), algorithm)
        for n in [7, 10, 31, 100, 500]:
            for values in [list(range(n)), list(reversed(range(n))),
                           list(range(1, n)) + [0]]:
                check(values, algorithm)
            for _ in range(2 if quick else 10):
                check(rng.sample(range(-100000, 100000), n), algorithm)
    print(f"PASS: {RUNS} independent CLI/replay checks")


def benchmark():
    rng = random.Random(20261218)
    print("algorithm,n,min,mean,max (10 samples; seed 20261218)")
    for n in [100, 500]:
        samples = [rng.sample(range(-1000000, 1000000), n) for _ in range(10)]
        for algorithm in ALGORITHMS:
            counts = [check(values, algorithm, bench=True) for values in samples]
            print(f"{algorithm or 'default'},{n},{min(counts)},"
                  f"{statistics.mean(counts):.1f},{max(counts)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--quick", action="store_true")
    parser.add_argument("--benchmark", action="store_true")
    args = parser.parse_args()
    benchmark() if args.benchmark else suite(args.quick)
