# TDD log

In each cycle the tests were written first and seen to fail (red), and then the code was
written to make them pass (green).

| Cycle | Behavior | Red | Green |
|---|---|---|---|
| 1 | Starting position and movement | 0/2 | 2/2 |
| 2 | Turns, U-turns, quick turns | 3/6 | 6/6 |
| 3 | Food, growth, score | 6/8 | 8/8 |
| 4 | Collisions, winning, invalid board | 9/14 | 14/14 |
| 5 | Arrows, Q and R | 15/20 | 20/20 |
| 6 | Rendering and messages | 20/23 | 23/23 |
| 7 | On-screen text in English instead of Spanish | 20/23 | 23/23 |
| 8 | Unicode walls, food and connected snake | 22/27 | 27/27 |
| 9 | Colors that leave the layout unchanged | 27/30 | 30/30 |
| 10 | Speed that increases with each food | 30/33 | 33/33 |
| 11 | Pause | 33/38 | 38/38 |
| 12 | Constant speed gain per food | 36/38 | 38/38 |
| 13-14 | Difficulty, board sizes and obstacles | 40/48 | 48/48 |
| 15-17 | Records, menu and their screens | 48/67 | 67/67 |

Some new tests already passed at the red stage: `ignores_180_degree_turns` (cycle 2),
`can_enter_the_cell_the_tail_is_leaving` (cycle 4) and `ignores_other_keys_and_sequences`
(cycle 5). The code did not yet turn, detect collisions or recognize keys. They are kept
because they protect those cases against later changes.

## Testing the full game

`Terminal` and `Main` have no unit tests. They were tested on 2026-12-30 on macOS with a
temporary script, not included in the repository, on a pseudo-terminal:

- A game played with the arrows: 8 pieces of food, a crash and a restart, at about 121 ms per tick
  (the speed was fixed at the time).
- Since cycle 10, the measured time per tick follows the score.
- Since cycle 11, P freezes the board, arrows are ignored meanwhile, and P resumes the game.
- Since cycle 17, the script also covers the menu: every screen, a full game with a new record
  that is still there on the next run, hard mode on the large board, a board that does not fit,
  and a folder where records cannot be saved.
- Q, Ctrl-C and SIGTERM quit and leave the terminal as it was. Ctrl-Z does not suspend the game.
- A small terminal or non-interactive input shows a clear error.
- The same checks and the unit tests pass with AddressSanitizer and UBSan.

The CMake build has not been tested: CMake was not installed on that machine.

## Adding a behavior

1. Write a `TEST` in `TerminalSnake/Tests`.
2. Run `make test` and check that it fails for the expected reason.
3. Write the minimum code, run `make test` again, and clean up while the tests are green.
