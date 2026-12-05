# 1A2B (Bulls and Cows)

[中文](README.md) · [English](README_en.md)

> A terminal 1A2B guessing game in C++20. No third-party dependencies, runs on Windows / Linux / macOS.

Guess the secret 4-digit number in as few turns as possible. After every guess the program answers in `xAyB` form:

- **A** — right digit, right position
- **B** — right digit, wrong position

---

## Table of Contents

- [Overview](#overview)
- [Quick Start](#quick-start)
- [How to Play](#how-to-play)
- [Implementation](#implementation)
- [Project Layout](#project-layout)
- [Building](#building)
- [Known Issues](#known-issues)
- [Contributing](#contributing)
- [License](#license)

---

## Overview

1A2B (known in English as *Bulls and Cows*, mechanically the number version of *Mastermind*) is a small pure-CLI game. On startup the program picks a secret number, then loops: read a guess, print `xAyB` feedback, until the player hits `4A0B`.

Example session (secret `1356`):

```
====================================
1A2B CLI (input "/help" for help)
====================================
[1] You: 1234 - 1A1B
[2] You: 1356 - 4A0B

====================================
  🎉 恭喜通关！
  答案: 1356
  尝试: 2 次
====================================

按回车键退出...
```

The win banner is Chinese-only; everything else is language-neutral.

### Features

- **Uniform secret generation** — shuffle-style sampling with `std::sample`: 4 distinct digits, no leading zero
- **Colored feedback** — A in green, B in yellow, win banner bold green, via ANSI escapes
- **Built-in help screen** — `/help` opens the rules on the alternate screen, `ESC` returns, no turn consumed
- **Cross-platform terminal control** — `conio.h` on Windows, `termios` + `read(2)` on Unix-likes
- **Zero external dependencies** — C++ standard library only
- **Works out of the box** — CMake copies `Config/` next to the executable

---

## Quick Start

```bash
git clone https://github.com/qym81/1A2B.git
cd 1A2B
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/Release/bin/1A2B.exe
```

> Swap the generator for your platform (Visual Studio users: `"Visual Studio 17 2022"`; Linux/macOS can drop `-G`).
> See [Building](#building) for the full details and where the binary actually lands.

---

## How to Play

### Rules

| Item | Detail |
| --- | --- |
| Secret | 4 digits, **all distinct**, first digit non-zero (`1056` is valid, `0123` never occurs) |
| Secret count | 9 × 9 × 8 × 7 = **4536** possible answers |
| Guess input | 4 digits, 1000–9999, **repeats allowed** (`1122` is a legal guess) |
| Feedback | `xAyB` — A: digit and position correct; B: digit correct, position wrong |
| Win | `4A0B` wins immediately. No turn limit, no losing state |

The full ruleset lives in [`Config/rules.txt`](Config/rules.txt) — which is also the exact text `/help` renders in-game.

### Controls

| Input | Effect |
| --- | --- |
| `1234` + Enter | Submit a guess |
| `/help` | Open the rules on the alternate screen; `ESC` returns; **does not count as a turn** |
| Invalid input | Prints an "input invalid" message; **does not count as a turn** |
| `Ctrl+C` | Force quit |

Invalid means: not 4 digits, contains a non-digit, or starts with `0` (e.g. `0999`).

---

## Implementation

One file — [`main.cpp`](main.cpp), roughly 200 lines — with four core pieces.

### 1. Secret generation: `generateNum()`

```cpp
std::sample(pool.begin() + 1, pool.end(), res.begin(), 1, gen);     // pick the leading digit from 1-9
std::swap(pool[0], *it);                                            // move it into pool[0]
std::sample(pool.begin() + 1, pool.end(), res.begin() + 1, 3, gen); // pick the other 3 from the remaining 9
```

The trick is **drawing the leading digit separately**: take it from `1..9`, swap it into `pool[0]` (which holds digit 0), then sample the remaining three from the untouched `pool[1..9]`. This enforces both "no leading zero" and "all distinct" in one pass, and every valid secret stays equally likely. The engine is `std::mt19937`, seeded from `std::random_device`.

### 2. Scoring: A and B are counted separately

```cpp
// Pass 1: same digit at same index -> A; otherwise tally each side's leftovers
for (size_t i = 0; i < 4; i++) {
    if (inputArr[i] == target[i]) A++;
    else { ++cntA[inputArr[i]]; ++cntB[target[i]]; }
}
// Pass 2: sum min() per digit -> "right digit, wrong position"
for (size_t i = 0; i < 10; i++) B += std::min(cntA[i], cntB[i]);
```

**Positions already scored as A must be excluded before counting B**, otherwise a digit sitting in its correct slot gets double-counted as a B. This is the classic pitfall in 1A2B scoring. Counters are `int[10]` rather than hash maps — O(1) lookup, O(4 + 10) total, independent of the number of turns.

### 3. Terminal behavior

- **Color** — four `constexpr const char*` in namespace `Color`: ANSI green / yellow / bold / reset.
- **Help screen** — enter the alternate screen (`\033[?1049h`), print `Config/rules.txt`, wait for `ESC`, leave (`\033[?1049l`). The game screen is restored intact.
- **Waiting for ESC** — Windows blocks on `_getch()`; Unix-likes clear `ICANON | ECHO` in `termios` and `read()` a single byte, restoring the original attributes before returning.

### 4. Input validation

Check token length is 4 and every char is a digit, then convert and require `1000 <= x <= 9999`. Together these reject `0999`, `12a4`, `12345`, and `abc`. The `attempts` counter increments only after validation, so garbage input never costs a turn.

### Build-time behavior (`CMakeLists.txt`)

- C++20, `CXX_EXTENSIONS OFF` — no compiler extensions required
- Output forced into `build/<config>/bin` (see the next section)
- Platform macros: `WIN32_LEAN_AND_MEAN` / `NOMINMAX` / `_CRT_SECURE_NO_WARNINGS` on Windows, `_DARWIN_C_SOURCE` on Apple, `_GNU_SOURCE` on other Unix
- Under MinGW, `-static-libgcc -static-libstdc++ -static` is appended, so the binary **depends on no MinGW runtime DLLs**
- A `POST_BUILD` step copies the whole `Config/` directory beside the executable so `rules.txt` is always present

---

## Project Layout

```
1A2B/
├── main.cpp            # all game logic (single translation unit)
├── CMakeLists.txt      # build, platform macros, static linking, Config copy
├── Config/
│   └── rules.txt       # rules text, also the data source for /help
├── README.md           # Chinese documentation
├── README_en.md        # English documentation (this file)
├── LICENSE             # MIT
└── .gitignore          # ignores build/, out/, bin/, .vscode/, *.exe, ...
```

There is also an untracked `.vscode/tasks.json` providing a default build task (invokes MinGW's CMake to build the `1A2B` target). It is ignored by `.gitignore` and counts as local developer configuration.

---

## Building

### Prerequisites

| Dependency | Version | Notes |
| --- | --- | --- |
| CMake | 3.16+ (`cmake_minimum_required` caps at 4.0) | verified with 4.4.2 |
| C++ compiler | C++20 support | verified with MinGW-w64 g++ 16.2.0 (UCRT, posix, SEH) |
| Terminal | ANSI escape support | required for colors and the alternate screen |

For MSVC, the `CMP0141` policy is set so Edit-and-Continue debug info works; `CMakeLists.txt` already handles it.

### Option 1: CMake (recommended)

```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Visual Studio generator (multi-config, so `CMAKE_BUILD_TYPE` is ignored):

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Linux / macOS:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### Where the binary lands: one rule

The output directory is pinned to `build/$<CONFIG>/bin`, therefore:

| Generator | `CMAKE_BUILD_TYPE` set? | Executable path |
| --- | --- | --- |
| MinGW Makefiles / Ninja / Unix Makefiles | yes (e.g. `Release`) | `build/Release/bin/1A2B.exe` |
| MinGW Makefiles / Ninja / Unix Makefiles | no | `build/bin/1A2B.exe` |
| Visual Studio (multi-config) | n/a | `build/<Configuration>/bin/1A2B.exe` |

In other words, when `$<CONFIG>` expands to nothing that directory level simply does not exist. `Config/` is copied into the same folder, so `/help` works when launched from there.

### Option 2: manual compile (not recommended; quick checks only)

```bash
g++ -std=c++20 -O2 main.cpp -o 1A2B.exe
```

This bypasses the `-static` flags in `CMakeLists.txt`, so the binary **depends on `libstdc++-6.dll` and `libgcc_s_seh-1.dll`** (verified with `objdump -p`). Ship those alongside it, or add `-static` yourself. `Config/` is not copied either, so `/help` fails to open the file.

### Running

```bash
# Windows
.\build\Release\bin\1A2B.exe

# Linux / macOS
./build/Release/bin/1A2B
```

**Note:** `Config/rules.txt` is opened as a path **relative to the current working directory**, not to the executable. Launching from elsewhere plays fine, but `/help` reports that it cannot open the file. Either start from the project root or copy `Config/` into your working directory.

---

## Known Issues

1. **Infinite loop once stdin reaches EOF (high priority)**
   `std::cin >> token` keeps failing at EOF; `clear()` followed by `ignore()` has nothing left to discard, so the loop reprints "invalid input" and retries immediately forever. Piping empty stdin (`"" | 1A2B.exe`) produced nearly 9000 lines in a few seconds without stopping. Affects scripted/redirected usage; interactive play is unaffected.
   Fix: inside the `if (!(std::cin >> token))` branch, check `std::cin.eof()` and exit.

2. **Rules path depends on the working directory**
   See "Running" above. Resolving `"Config/rules.txt"` against the executable path (`std::filesystem` + `argv[0]`) would remove this entirely.

3. **Mojibake when stdout is redirected**
   On Windows the program runs `chcp 65001` at startup, but that only switches the console code page. With stdout piped to a file, Chinese text is written in the OEM code page and shows up as `杈撳叆鏃犳晥`. Fine in a terminal; redirected output needs conversion.

4. **Alternate screen requires ANSI support**
   `/help` uses `\033[?1049h`. Works in ANSI-capable terminals (Windows Terminal, MinGW bash); older terminals render the escapes literally or garble the screen, and redirected output receives the escape bytes verbatim. **This has not been verified across a terminal matrix** — the mechanism is recorded, not exhaustively tested.

5. **`Ctrl+C` during `/help` does not restore the terminal**
   No signal handler is installed; leaving the alternate screen only happens on the normal return path. The terminal may stay on the alternate screen or keep raw input mode — run `reset` or reopen the terminal. (Inferred from the code; not individually verified.)

6. **Manually compiled binaries are awkward to distribute**
   See "Option 2". A CMake + MinGW build statically links the runtime, so the single executable can be copied anywhere.

7. **No automated tests and no CI**
   Verification is manual play-testing; `CMakeLists.txt` contains no `enable_testing()` / CTest setup.

---

## Contributing

Repository: <https://github.com/qym81/1A2B>

### Sending changes

1. Fork and clone the repository
2. Branch off `main`: `git checkout -b fix/eof-loop`
3. Commit: `git commit -m "fix: exit on EOF instead of spinning"`
4. Push and open a Pull Request describing the **motivation**, the **changes**, and **how you verified** them

### Checklist before submitting

- [ ] Builds with at least one generator (MinGW Makefiles or Visual Studio) with no new warnings
- [ ] One full playthrough works: invalid input → valid guess → `/help` and `ESC` round-trip → win banner → Enter to exit
- [ ] If you touched scoring, hand-verify `xAyB` against a known secret (especially the duplicate-counting part of B)
- [ ] If you edited `Config/rules.txt`, the `/help` layout still aligns in a monospace terminal
- [ ] No third-party dependencies; the single file still compiles with C++20 alone

### Code style

- C++20, no compiler extensions (matching `CXX_EXTENSIONS OFF`)
- 4-space indent, braces on their own line (matching the existing code)
- Player-facing strings are Chinese; keep code comments brief
- Put new logic in named functions and keep `main()` readable

### Good first issues

- [ ] Fix the EOF loop and support scripted input plus `--seed` for reproducibility
- [ ] Locate `Config/` via `std::filesystem` to drop the working-directory dependency
- [ ] Extract a pure `judge(guess, answer) -> (A, B)` and cover it with CTest
- [ ] Difficulty options: digit count, allow repeats, allow leading zero
- [ ] Persist match history and best-turn statistics
- [ ] Optional non-interactive mode (`--play 1234`) for one-shot scoring, handy for automation

---

## License

Released under the [MIT License](LICENSE).

```
MIT License

Copyright (c) 2026 qym81

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## Acknowledgments

- Rules derived from the classic *Bulls and Cows* / *Mastermind* family
- Alternate screen and color codes from ANSI escape sequences (ECMA-48)
- Build script follows CMake's documented `POST_BUILD` and `CMP0141` usage
