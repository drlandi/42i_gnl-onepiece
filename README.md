# get_next_line — 42-inspired

A personal, 42-*inspired* (not curriculum-submitted) implementation of `get_next_line`: a function that reads a text file **one line at a time**, no matter what `BUFFER_SIZE` is used underneath.

> The repo name `onepiece` is a double meaning: the function hands back one line — one piece — of the file per call, *and* the current implementation is deliberately written as one single monolithic function before being split apart.

## Why it's one giant function right now

The textbook approach splits `get_next_line` into several small helpers (a join function, a substring function, a newline finder...). I skipped that on purpose for this first pass. Compartmentalizing before you've felt the full flow of the algorithm in your hands just means memorizing someone else's boundaries. So `get_next_line_onepiece.c` does the read, weld, scan, and cut all in one place — once that's solid and I fully understand *why* each piece exists, the plan is to refactor it into properly separated functions (and possibly add bonus multi-fd support).

## How it works

The function keeps one `static char *reserve` alive between calls — this is the only state that survives across invocations.

1. **Read**: pull up to `BUFFER_SIZE` bytes from `fd` into `bucket`.
2. **Weld**: append `bucket` onto whatever's already sitting in `reserve` from the last call (or start fresh if `reserve` is `NULL`).
3. **Scan**: walk `reserve` looking for `\n`.
4. **Repeat** 1–3 while no `\n` has been found and `read()` is still returning bytes.
5. **Cut**: once a `\n` is found (or the fd is exhausted), split `reserve` into two pieces:
   - everything up to and including the `\n` becomes `line` — the return value.
   - everything after the `\n` becomes `leftovers`, which replaces `reserve` for the next call.
6. If there's no `\n` and no more bytes to read, the remaining `reserve` content is returned as the final line, then `reserve` is freed and reset to `NULL`.

## Usage

Build against the test driver:

```bash
gcc -Wall -Wextra -Werror get_next_line_onepiece.c main.c -o gnl_test
```

Run it against a file:

```bash
./gnl_test difficulty.txt
```

Stress-test with different buffer sizes (this is where most `get_next_line` bugs hide):

```bash
# Byte-by-byte — hardest test for the weld/cut logic
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line_onepiece.c main.c -o gnl_test_b1
./gnl_test_b1 difficulty.txt

# Default (BUFFER_SIZE=5, set in the header)
./gnl_test difficulty.txt

# Oversized buffer — whole file read in one shot
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=9999 get_next_line_onepiece.c main.c -o gnl_test_bmax
./gnl_test_bmax difficulty.txt
```

## Project structure

| File | Purpose |
|---|---|
| `get_next_line_onepiece.c` | The full read → weld → scan → cut implementation, currently in a single function |
| `get_next_line.h` | Prototype and `BUFFER_SIZE` default (`5`, overridable via `-D`) |
| `main.c` | Test driver — opens a file passed as `argv[1]` and prints every line `get_next_line` returns |
| `difficulty.txt` | Hand-built edge-case file: a line with a trailing newline, a line with none, tabs/spaces, a blank line, and an abrupt EOF |

## Known limitations / next steps

- **Single fd at a time.** `reserve` is one shared `static` pointer, so interleaving reads from two different file descriptors will currently cross-contaminate their leftovers. Fixing this (typically via an array or list of reserves keyed by fd) is the natural next milestone — and a good excuse to bring in `ft_lst*` down the line.
- **Not yet split into helper functions.** Intentional for now (see above) — refactor planned once the mechanics are second nature.
- **No malloc failure recovery for `reserve`/`leftovers`** beyond returning early on `bucket` — worth hardening once the core logic is locked in.

## Author

Landi — 42 São Paulo (independent/inspired project, not a graded submission)

## License

MIT License — see [LICENSE](LICENSE) for details.
