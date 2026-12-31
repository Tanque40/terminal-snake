# terminal-snake
A small snake game for the terminal, written in C++

## Play

You need macOS or Linux and a compiler with C++23 support. The terminal must
be at least 43x21 and use UTF-8, which is the default on both systems.

```bash
make run
```

In the menu, use ↑↓ to select, ←→ to change an option and Enter to accept.

| Difficulty | Starting speed | Obstacles |
|---|---|---|
| Easy | 4 cells per second | None |
| Normal | 5 cells per second | 2% of the board |
| Hard | 7 cells per second | 4% of the board |

| Board | Cells | Terminal needed |
|---|---|---|
| Small | 20x15 | 43x21 |
| Medium | 30x20 | 63x26 |
| Large | 40x25 | 83x31 |

While playing:

| Key | Action |
|---|---|
| Arrows | Move the snake |
| P | Pause or resume |
| R | Restart |
| Q | Back to the menu |
| Ctrl-C | Quit |

```
╭───────────────────╮
│       ◆           │
│   ●━┓             │
│     ┃             │
│     ┗━━━╸         │
╰───────────────────╯
```

Eat `◆` to grow and score points. The snake starts slowly and speeds up with each one. You lose if you hit a wall, an obstacle (`▓▓`) or your own body; the head
then turns from `●` into `╳`.

The best score for each difficulty and board is kept in `~/.local/share/terminal-snake/records.txt`,
or under `$XDG_DATA_HOME` if it is set. Leaving a game halfway through also counts.

To play without colors, run `NO_COLOR=1 make run`.

## Tests

```bash
make test
```

## With CMake

```bash
cmake -S . -B build/cmake
cmake --build build/cmake
ctest --test-dir build/cmake --output-on-failure
./build/cmake/TerminalSnake
```

## Documentation

- [Design](docs/DESIGN.md): how the code is split up and why.
- [TDD log](docs/TDD-LOG.md): what was tested and in what order.
