# Push_Swap

Sort signed 32-bit integers using two linked-list stacks and the eleven
push_swap instructions. Normal stdout contains instructions only; diagnostics
and optional benchmark statistics go to stderr.

## Build and use

```sh
make
./push_swap 3 2 1
./push_swap --chunk "4 -2 8 0"
./push_swap --radix --bench 4 -2 8 0
./push_swap --help
```

`make clean` removes objects, `make fclean` also removes the executable.
Objects depend on the public header; repeated `make` does not relink.

The default invocation retains the 42 interface: `./push_swap INTEGER...`.
It uses specialized routines through five integers and chunk sorting above
five. Values remain in linked-list stacks; rank assignment compares nodes
without a temporary sorted array. Only stack operations move values during
sorting. There is no checked-in project subject, so verify your campus's exact
subject and flag policy before submission. Flags are optional extensions;
the unflagged mode emits only standard operations and uses malloc, free,
write and exit. C sources and the header are checked with Norminette.

## Options and validation

Choose at most one algorithm, before the integers:

| Flag | Behavior | Operation tradeoff |
| --- | --- | --- |
| `--adaptive` | Default: small sorts, then chunks | Practical general choice |
| `--simple-bubble` | Compare adjacent values, swap and rotate, restore each pass | O(n²) operations; educational |
| `--simple-insertion` | Insert each A value into descending B, restore B, push back | O(n²) operations; educational |
| `--simple-selection` | Rotate the nearest minimum to A's top, push to B, push back | O(n²) worst-case operations |
| `--chunk` | Push rank windows to B, extract maxima using shorter rotations | Input-dependent; good measured counts |
| `--radix` | Stable binary partitions of nonnegative ranks | O(n log n) operations; predictable |

Legacy aliases remain: `--simple` for bubble, `--medium` for chunk,
`--complex` for radix. `--bench` may appear once alongside an algorithm and
reports the algorithm actually used, disorder and instruction counts on stderr.
`--help` succeeds only as a standalone argument and prints usage to stdout.

No arguments succeeds silently. Already sorted input emits no instructions
with every algorithm. Empty or space-only arguments, missing integers after
options, unknown/repeated/conflicting flags, options after integers, malformed
numbers, duplicates (including `0 -0`) and values outside [-2147483648,
2147483647] produce exactly `Error\n` on stderr, no stdout, and exit status 1.
Successful invocations return 0. Signs and leading zeros are accepted.
Each argument can contain multiple integers separated by ASCII spaces;
tabs and other embedded whitespace are rejected.

Instruction complexity is distinct from CPU complexity: rank assignment is
O(n²), and rotations scan a linked list for the tail. Thus radix's O(n log n)
instruction bound is not an O(n log n) runtime claim for this implementation.
Chunks use windows of 15 ranks through 100 integers and 30 above 100;
no universal subquadratic worst-case claim is made.

## Reproducible verification

```sh
make test
make benchmark
# Optional sanitizer build, independent of Makefile object files:
clang -Wall -Wextra -Werror -Iinclude -g -fsanitize=address,undefined \
  -fno-omit-frame-pointer $(find src -name '*.c') -o /tmp/push_swap_asan
PUSH_SWAP=/tmp/push_swap_asan ASAN_OPTIONS=detect_leaks=1 \
  python3 tests/check.py --quick
norminette src include
```

Python 3 is needed only for tests. The checker models stacks independently with
Python lists, rejects any unknown instruction, replays stdout, and requires
ascending A and empty B. The full suite covers every permutation through six
integers for every algorithm, integer boundaries, invalid input, sorted,
reverse and rotated inputs, and ten random samples per size (7, 10, 31, 100,
500; seed 42). Benchmark tests also verify stderr counts against stdout.
`--quick` reduces permutations to four integers and random samples to two.
GitHub Actions runs the full suite and the quick sanitizer suite.

Measured operation counts on 2026-12-18: ten identical random samples per
algorithm and size, seed 20261218, unique integers drawn from [-1000000,
999999]. These are observations, not guaranteed scoring thresholds.

| Algorithm | 100 min / mean / max | 500 min / mean / max |
| --- | --- | --- |
| Default / chunk | 537 / 577.0 / 612 | 4919 / 5053.6 / 5190 |
| Bubble | 18709 / 20147.5 / 21835 | 525796 / 540492.9 / 555692 |
| Insertion | 4677 / 5012.7 / 5458 | 117072 / 126101.1 / 131292 |
| Selection | 1304 / 1466.1 / 1622 | 31067 / 31965.0 / 32916 |
| Radix | 1084 / 1084.0 / 1084 | 6784 / 6784.0 / 6784 |

## Instructions

`sa` / `sb`: swap the top two values; `ss`: both swaps.
`pa` / `pb`: push from B to A / A to B.
`ra` / `rb`: move the top to the bottom; `rr`: both rotations.
`rra` / `rrb`: move the bottom to the top; `rrr`: both reverse rotations.
An operation on an insufficiently populated stack has no effect on that stack.

## Author and assistance

raaalali — 42 Irbid. AI assistance was used to review and implement CLI,
algorithm, validation, documentation and regression-testing improvements.
Verification commands and reproducible measurements are provided above.
