# C++ Advent of code solutions

## Setup

The build uses CMake (+ Ninja). On NixOS/with Nix, the dev shell provides everything
(gcc, cmake, ninja, gdb, clangd, curl):

```sh
direnv allow        # once; loads the flake dev shell whenever you cd into C++/
# or, without direnv:
nix develop
```

> Flakes only see files tracked by git, so `flake.nix`/`flake.lock` must be committed (or at least `git add`ed).

On Windows, Visual Studio can open the `C++/` folder directly ("Open Folder") and will pick up `CMakeLists.txt`.

## Daily workflow

```sh
./scripts/new_day.sh            # scaffold today's puzzle (US Eastern date) and fetch its input
./scripts/new_day.sh 2026 3     # ...or a specific day

# paste the example from the puzzle text into Resources/<year>/day_<day>/example.txt

./scripts/run.sh -e             # build + run latest day on example.txt
./scripts/run.sh                # build + run latest day on input.txt
```

`new_day.sh` creates `src/<year>/Day<N>/Day<N>.{h,cpp}` from `templates/`. Each solution registers
itself with `AOC_REGISTER(year, day, Class)` at the bottom of its `.cpp`, and every `.cpp` under `src/`
is built automatically, so there is no need to touch `main.cpp` or CMake.

In a solution, `m_input` holds the input as lines and `m_rawInput` the whole file (`\r` stripped).

### Running

```
aoc                 Run the most recent registered solution
aoc <day>           Run <day> of the most recent year
aoc <year> <day>    Run a specific day
-e, --example       Use example.txt instead of input.txt
-eN                 Use exampleN.txt (e.g. -e2 for example2.txt)
-i, --input FILE    Use FILE as input
-l, --list          List registered solutions
```

`scripts/run.sh` passes its arguments straight to `aoc`. It uses the `debug` preset (AddressSanitizer +
UBSan, which catch out-of-bounds indexing and leaks) by default. Use `AOC_PRESET=release ./scripts/run.sh`
for optimised builds. Each part's runtime is printed.

### Building manually

```sh
cmake --preset debug   && cmake --build --preset debug     # -> Build/debug/aoc
cmake --preset release && cmake --build --preset release   # -> Build/release/aoc
```

### VS Code

Open the `C++/` folder. IntelliSense reads `compile_commands.json`, which CMake symlinks into
`C++/` on every configure (`cmake --preset debug`, `scripts/run.sh` and `scripts/new_day.sh` all do
this). It contains absolute compiler paths, so it works even if VS Code wasn't started from the dev
shell. If a file shows squiggles everywhere, it's probably not configured yet. Re-run `cmake --preset debug`.

The **Debug AoC** launch config prompts for arguments (e.g. `2026 3 -e`). Building/debugging from
VS Code via CMake Tools needs the Nix toolchain on PATH: start VS Code from inside the dev shell
(`code .`) or install the recommended `direnv` extension.

## Input data

Inputs live in `Resources/<year>/day_<day>/input.txt` (gitignored; please don't commit puzzle inputs).
The path is baked in at build time, so the binary works from any working directory (override with
`AOC_RESOURCE_DIR`).

`scripts/fetch_input.sh [year] [day]` downloads an input using your adventofcode.com session cookie,
taken from `$AOC_SESSION` or `Resources/session.txt`. Grab the cookie named `session` from your
browser's dev tools after logging in. Existing inputs are never re-downloaded. Set `AOC_USER_AGENT` to
something with your contact info, as AoC requests for automated tools.

## Notes

The 2021/2022 solutions predate the current layout (definitions in headers) and are excluded from the build.
