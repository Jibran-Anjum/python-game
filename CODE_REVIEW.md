# Code Review: The RPG Game

## Verdict

It works as a beginner console game, and the Python original is a reasonable first project. However, it is not built in a very maintainable manner: both versions have structural shortcuts that will cause problems as soon as you add features.

The C++ port in `theRPG/src-cpp/` has improved substantially in **build structure**: it is now split into separate translation units with headers and builds cleanly via a `Makefile` (even with `-Wall -Wextra -pedantic`). The remaining C++ problems are **gameplay design** (duplicated, hard-coded item logic) and **input robustness** (no case normalization, no `std::cin` state check, intentional quit exits with a failure status). The Python side has not changed since the last review.

## Progress since the previous review

Of the 21 issue bullets from the previous review:

| Status | Count | What |
| --- | --- | --- |
| Fully fixed | 6 | `.cpp`-in-`.cpp` includes, self-contained `theGame.cpp`, unused includes in `main.cpp`, `Makefile` added, dead variables/redundant `continue` removed, `quit` implemented in the game loop |
| Partially fixed | 3 | Build instructions still missing from `README.org`; `quit` uses `EXIT_FAILURE` and terminates the process; `game` binary untracked but not ignored |
| Still open | 12 | Data-driven logic, input normalization/EOF safety, `system("clear")`, all Python issues, repository hygiene |

Within `src-cpp` specifically, roughly **half of the structural issues are resolved**, but none of the gameplay/input-robustness issues are.

## What's decent

- Simple, clear flow: menu -> player name -> explore -> win/loss check, with readable console output.
- The Python side has the right instinct for separating data from logic (`theRPG/src/location.py` holds the location-to-item map).
- No memory-safety issues in C++; `std::vector` and `std::find` are used sensibly.
- C++ now uses proper headers (`mainmenu.h`, `theGame.h`) with separate compilation and linking, and `theGame.cpp` includes what it needs instead of relying on transitive includes.
- Duplicate collection now prints a helpful `"You've already collected ..."` message instead of silently doing nothing.

## Issues

### 1. C++ build structure (high priority)

- [x] `theRPG/src-cpp/main.cpp` does `#include "mainmenu.cpp"`, and `mainmenu.cpp` does `#include "theGame.cpp"`. Including `.cpp` files pulls whole translation units into one another; it only works because everything is compiled as a single source file. Adding a second translation unit or a proper build produces duplicate symbols. Fixed with `mainmenu.h` / `theGame.h` and separate compilation.
- [x] `theGame.cpp` has no `#include` directives at all. It only compiles because `main.cpp` happened to include `<vector>`, `<algorithm>`, `<thread>`, and `<chrono>` beforehand. Fixed: `theGame.cpp` includes `theGame.h` which supplies those headers.
- [x] `main.cpp` has unused includes (`<cstdlib>`, `<vector>`, `<algorithm>`, `<thread>`, `<chrono>`). Removed.
- [x] There is no build file (`Makefile` / `CMakeLists.txt`) for the C++ version; added `theRPG/src-cpp/Makefile` with separate object targets.
- [ ] There are still no build/run instructions for the C++ version; `README.org` only describes running `main.py`. Add a short `make` / `./game` section.
- [ ] `theGame.h` includes `<vector>`, `<algorithm>`, `<chrono>`, and `<thread>` even though it only declares `void theGame();`. Move implementation-only includes into `theGame.cpp` so the header stays minimal.
- [ ] `Makefile` uses plain `g++` with no compiler/flag variables or warnings (`-Wall -Wextra`), and `make clean` runs `rm *.o game`, which **fails with exit code 2 when no build artifacts exist**. Use `rm -f` and standard variables (`CXX`, `CXXFLAGS`).

### 2. Shared mutable state and questionable class design (Python)

- `Action` inherits from `ItemLocation` purely to read a dictionary. That is not an "is-a" relationship; composition or a module-level configuration would be cleaner.
- `items_collected` (and `current_location`) in `theRPG/src/action.py` are **class attributes**, not instance attributes, so all `Action` instances share the same list. The uncommitted addition of `self.items_collected.clear()` is a workaround for this state leak; initializing `self.items_collected = []` in `__init__` would fix the root cause.
- `current_location` is declared but never used.
- `setName()` / `getName()` is unnecessary boilerplate; pass the name into `__init__` instead.
- `theRPG/src/main.py` executes everything at module level with no `if __name__ == "__main__":` guard and calls `quit()` instead of `sys.exit()` or breaking out of the loop.

### 3. Duplicated logic and hardcoding

- [ ] `theRPG/src-cpp/theGame.cpp` repeats the same "find item -> append -> print" block three times with hard-coded strings, then hard-codes all three item names again in the `west` victory check. A single location-to-item map can drive both collection and the required-items check (as the Python version partly does).
- [x] `result` and `location` in `theGame.cpp` were dead variables; the `continue` statements at the end of branches were redundant. Removed, and duplicate-item branches now give feedback.

### 4. Input handling is inconsistent and fragile

- [ ] Python normalizes input with `.lower()`; C++ only accepts exact lowercase `"north"`, `"south"`, `"east"`, `"west"` and `"quit"` in the game loop (`mainmenu.cpp` accepts only `"quit"`/`"Quit"` and `"start"`/`"Start"`). Capitalized or mixed-case input fails in C++. Use a single `toLower()` helper on every input.
- [x] The C++ game tells the player to type `'quit'`, but `quit` was not implemented in the game loop — it fell through to "Invalid input!". A `quit` branch now exists.
- [ ] **New:** the `quit` branch in `theGame.cpp` calls `std::exit(EXIT_FAILURE)`, so a deliberate quit returns exit status 1 (failure) and kills the whole process instead of returning cleanly to `menu()`. Return from `theGame()` (e.g. `bool theGame()` indicating whether to keep playing) and use `EXIT_SUCCESS` / normal return for exit.
- [ ] In C++, `std::cin >> choice` / `std::cin >> move_to` have no stream-state check, so on EOF or closed stdin the loops spin forever printing "Invalid Input" (measured: >1,000,000 lines in 1 second with `./game < /dev/null`). Check `if (!std::cin)` and break/return.
- [ ] `system("clear")` / `system("cls")` in `main.cpp` (and `os.system(...)` in `main.py`) is platform-specific shell execution; avoid it or use ANSI escape codes.

### 5. Limited game mechanics

- Going `west` is a single pass/fail check based on owning three items: no combat, no stats, no randomness, and no way to retry after losing (the game breaks back to the menu).
- There is no real movement graph or notion of current location; revisiting a location silently does nothing.
- Fine for a first exercise, but there is no foundation yet for adding rooms, enemies, or items.

### 6. Repository hygiene

- [ ] Compiled `__pycache__/*.pyc` files are still tracked in git and show up as modified. `.gitignore` was added, but its pattern `./theRPG/src/__pycache__/` has a leading `./` which git does **not** match (`git check-ignore` confirms it does not ignore those files). Fix the pattern to `theRPG/src/__pycache__/` (or `__pycache__/`), then `git rm --cached theRPG/src/__pycache__/*.pyc`.
- [x] The compiled `game` binary was removed from git tracking.
- [ ] [New] `.gitignore` does not ignore C++ build output: running `make` immediately leaves untracked `theRPG/src-cpp/game` and `*.o` files in the source directory. Add `theRPG/src-cpp/game` and `*.o` (or build into a `build/` directory).
- The repo contains two independent implementations (Python and C++) without documentation explaining their relationship.

## Suggested direction

Keep the small console-game scope, but make it data-driven:

1. [x] Split the C++ code into `main.cpp` + headers/sources, compile separately, and add a `Makefile` — **done**; polish `Makefile` (`-Wall -Wextra`, `rm -f`) and add build instructions to `README.org`.
2. [ ] One `locations` table mapping direction -> `{description, item, enemy?}` that drives both item collection and the victory check (in `theGame.cpp`, replace the three copy-pasted blocks and the hard-coded `west` check).
3. [ ] One game-state class/struct with `inventory` and `location` as **instance** fields; no shared class-level mutable state (Python side too).
4. [ ] Normalize input to lowercase, implement `quit` consistently in both versions (clean return, not `std::exit(EXIT_FAILURE)`), and check `std::cin` state before using input.
5. [ ] Drop `system("clear")`, fix `.gitignore` (remove `./` prefix), untrack `__pycache__` and C++ build artifacts, and document how the Python and C++ versions relate.

That reduces the duplicated special cases into a small engine that is much easier to extend with new rooms, items, or combat.
