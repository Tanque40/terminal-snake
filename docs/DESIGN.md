# Design

The game logic knows nothing about the terminal, so it is tested without a screen, clock or randomness.

| File (`TerminalSnake/Src`) | Responsibility | Tests |
|---|---|---|
| `Game` | Rules: movement, food, collisions, score | Unit |
| `Settings` | Difficulties, board sizes and their values | Unit |
| `Obstacles` | Choose random cells for obstacles | Unit |
| `Records` | Best scores, reading and saving them | Unit |
| `Menu` | Menu selection, options and screens | Unit |
| `MenuRenderer` | Turn the menu into text | Unit |
| `KeyParser` | Turn bytes into keys | Unit |
| `Renderer` | Turn the game into text | Unit |
| `Speed` | Time between steps for a given score | Unit |
| `Terminal` | No-echo mode, timed reads, writing | Manual |
| `Main` | Menu and game loops, signals | Manual |

While playing, `Main` waits for a key until the next tick at most. Keys are read
immediately, but the snake only moves when its current interval ends.

## Decisions

- **Queue of two turns.** If you press up and left within the same tick, they apply on
  successive ticks. With a single direction variable, one turn would be lost, or the snake
  would make a U-turn and hit itself. Holding down an arrow does not fill the queue.
- **The snake's tail does not count as a collision**, because it leaves its cell on that tick.
- **Food is chosen by an injected function** (`FoodPicker`) that receives the free cells.
  The game uses a random one; the tests use fixed positions.
- **Two arrow formats.** Depending on its mode, the terminal sends `ESC [ A` or `ESC O A`.
  `KeyParser` accepts both and keeps state in case the bytes arrive separately.
- **The body is drawn as one line.** `Renderer` picks each glyph (`━ ┃ ┏ ┓ ┗ ┛`, or a half
  line for the tail) from the sides on which a segment touches its neighbors. Cells are two
  columns wide, so the second column holds `━` when the body continues to the right.
- **Only single-width glyphs, no emoji**, because terminals disagree on how wide emoji are.
- **Basic ANSI colors only**, so the game follows the terminal's own palette. Shapes also
  tell every element apart, so color is never required. `renderFrame` returns plain text by
  default, which keeps layout tests readable; `Main` turns color on unless `NO_COLOR` is set.
  Bold is avoided because it can change the thickness of the snake's line near the head.
- **Gradual speed.** The snake starts at the speed set by the difficulty and gains 0.1 cells per
  second with each food, up to about 14 (70 ms per step). Subtracting a fixed time per food was
  tried first, but the shorter the interval, the bigger each jump in speed felt. Starting
  speeds are in `Settings.cpp`; the gain and the limit, in `Speed.cpp`.
- **Pausing is a game state**, so `Game` itself ignores steps and arrows while paused. Resuming
  waits a full interval before the first step.
- **Obstacles never touch each other or the walls**, not even diagonally. That alone rules out
  dead ends and closed-off areas, with no need to search for paths. The starting row is left
  free so the snake never begins facing an obstacle.
- **One record per difficulty and board**, since scores from different settings are not
  comparable. The file is plain text, and invalid lines are ignored. It is written to a copy
  and then swapped in, so a failure cannot leave it half-written.
- **Always restore the terminal.** `Terminal` does it in its destructor. Termination signals
  only set a variable so that the loop ends normally. Ctrl-Z is disabled because it would
  suspend the game without restoring the terminal.
- **No dependencies.** ANSI codes are used instead of ncurses, and `Tests/MiniTest.h`
  instead of an external framework.
- **Makefile and CMake.** The Makefile builds the project without installing CMake. It picks
  up `.cpp` files automatically; in `CMakeLists.txt` they must be added by hand.

## Known limits

- It does not run natively on Windows (it uses `termios` and `poll`).
- It needs a UTF-8 terminal; there is no ASCII fallback.
- Terminals set to draw ambiguous-width characters as double width will misalign the board.
- The terminal size is only checked at startup and before each game.
- The chosen difficulty and board are not remembered between runs.
