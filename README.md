# terminal-snake
A small snake game for the terminal, written in C++

## Play

You need macOS or Linux and a compiler with C++23 support. The terminal must
be at least 43x21 and use UTF-8, which is the default on both systems.

```bash
make run
```

| Key | Action |
|---|---|
| Arrows | Move the snake |
| P | Pause or resume |
| R | Restart |
| Q or Ctrl-C | Quit |

```
╭───────────────────╮
│       ◆           │
│   ●━┓             │
│     ┃             │
│     ┗━━━╸         │
╰───────────────────╯
```

Eat `◆` to grow and score points. The snake starts slowly and speeds up with each one. You lose if you hit a wall or your own body; the head
then turns from `●` into `╳`.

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
