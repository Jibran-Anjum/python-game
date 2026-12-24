# Code Review: The RPG Game

## Verdict

It works as a beginner console game, and the Python original is a reasonable first project. However, it is not built in a very maintainable manner: both versions have structural shortcuts that will cause problems as soon as you add features. The C++ port in `theRPG/src-cpp/` in particular has real build and design issues.

## What's decent

- Simple, clear flow: menu -> player name -> explore -> win/loss check, with readable console output.
- The Python side has the right instinct for separating data from logic (`theRPG/src/location.py` holds the location-to-item map).
- No memory-safety issues in C++; `std::vector` and `std::find` are used sensibly.

## Issues

### 1. C++ build structure is broken by design (high priority)

- `theRPG/src-cpp/main.cpp` does `#include "mainmenu.cpp"`, and `mainmenu.cpp` does `#include "theGame.cpp"`. Including `.cpp` files pulls whole translation units into one another; it only works because everything is compiled as a single source file. Adding a second translation unit or a proper build produces duplicate symbols. Use `.h` headers with declarations and compile/link separately.
- `theGame.cpp` has no `#include` directives at all. It only compiles because `main.cpp` happened to include `<vector>`, `<algorithm>`, `<thread>`, and `<chrono>` beforehand. This is very fragile.
- `main.cpp` has unused includes (`<cstdlib>`, `<vector>`, `<algorithm>`, `<thread>`, `<chrono>`).
- There is no build file (`Makefile` / `CMakeLists.txt`) and no build instructions for the C++ version; `README.org` only describes running `main.py`.

### 2. Shared mutable state and questionable class design (Python)

- `Action` inherits from `ItemLocation` purely to read a dictionary. That is not an "is-a" relationship; composition or a module-level configuration would be cleaner.
- `items_collected` (and `current_location`) in `theRPG/src/action.py` are **class attributes**, not instance attributes, so all `Action` instances share the same list. The uncommitted addition of `self.items_collected.clear()` is a workaround for this state leak; initializing `self.items_collected = []` in `__init__` would fix the root cause.
- `current_location` is declared but never used.
- `setName()` / `getName()` is unnecessary boilerplate; pass the name into `__init__` instead.
- `theRPG/src/main.py` executes everything at module level with no `if __name__ == "__main__":` guard and calls `quit()` instead of `sys.exit()` or breaking out of the loop.

### 3. Duplicated logic and hardcoding

- `theRPG/src-cpp/theGame.cpp` repeats the same "find item -> append -> print" block three times with hard-coded strings, then hard-codes all three item names again in the `west` victory check. A single location-to-item map can drive both collection and the required-items check (as the Python version partly does).
- `result` and `location` in `theGame.cpp` are dead variables; the `continue` statements at the end of branches are redundant.

### 4. Input handling is inconsistent and fragile

- Python normalizes input with `.lower()`; C++ only accepts exact lowercase `"north"`, `"start"`, `"quit"`. Capitalized input fails in C++.
- The C++ game tells the player to type `'quit'`, but `quit` is not implemented in the game loop — it falls through to "Invalid input!".
- In C++, `std::cin >> choice` / `std::cin >> move_to` have no stream-state check, so on EOF or closed stdin the loop can spin forever printing "Invalid input".
- `system("clear")` / `system("cls")` in `main.cpp` (and `os.system(...)` in `main.py`) is platform-specific shell execution; avoid it or use ANSI escape codes.

### 5. Limited game mechanics

- Going `west` is a single pass/fail check based on owning three items: no combat, no stats, no randomness, and no way to retry after losing (the game breaks back to the menu).
- There is no real movement graph or notion of current location; revisiting a location silently does nothing.
- Fine for a first exercise, but there is no foundation yet for adding rooms, enemies, or items.

### 6. Repository hygiene

- Compiled `__pycache__/*.pyc` files are tracked in git and show up as modified. Add a `.gitignore` and untrack them.
- A compiled `game` binary sits next to the C++ sources in `theRPG/src-cpp/` (currently untracked); build artifacts should be ignored or placed in a separate build directory.
- The repo contains two independent implementations (Python and C++) without documentation explaining their relationship.

## Suggested direction

Keep the small console-game scope, but make it data-driven:

1. One `locations` table mapping direction -> `{description, item, enemy?}` that drives both item collection and the victory check.
2. One game-state class/struct with `inventory` and `location` as **instance** fields; no shared class-level mutable state.
3. Split the C++ code into `main.cpp` + `game.hpp` / `game.cpp`, compile them separately, and add a `Makefile`.
4. Normalize input to lowercase, implement `quit` consistently in both versions, and check `std::cin` state.
5. Drop `system("clear")`, remove dead variables, and add `.gitignore` entries for `__pycache__/` and `game`.

That reduces the duplicated special cases into a small engine that is much easier to extend with new rooms, items, or combat.
