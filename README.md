*This project has been created as part of the 42 curriculum by elikavak.*

# so_long

## Description

`so_long` is a small 2D game written in C with MiniLibX (Linux version). The player moves a character through a top-down map, collects every collectible, and then leaves through the exit. The goal of the project is to practice the basics of graphics programming: opening a window, loading textures, handling keyboard and window events, and drawing a map tile by tile. It also practices careful memory management and error handling.

### Overview

- The map is read from a `.ber` file given as the only argument.
- Before any window is opened, the map is validated. If anything is wrong, the program prints `Error` followed by a message and exits without leaking memory.
- A flood fill from the player's position checks that every collectible and the exit can be reached, so every accepted map can be finished.
- The exit unlocks only after all collectibles are collected. The final move onto the exit is counted too.
- Each tile is a 32x32 `.xpm` image (`textures/`: wall, floor, player, collectible, exit).

### Map format

A map is a rectangular grid of these characters:

| Char | Meaning |
|------|---------|
| `1`  | Wall |
| `0`  | Empty floor |
| `P`  | Player start position (exactly one) |
| `E`  | Exit (exactly one) |
| `C`  | Collectible (at least one) |

Rules checked by the program:

- The file name ends in `.ber`.
- The map is rectangular (all lines have the same length).
- The map is surrounded by walls (`1`) on all four sides.
- It has exactly one `P`, exactly one `E`, and at least one `C`.
- It contains no other characters.
- A valid path exists from `P` to every `C` and to `E`.

Example (`maps/ok.ber`):

```
111111111111111
1E0C0000C0000C1
100000C0000P001
100001111110001
1000000C0000001
1000C0000C000C1
100000000000001
111111111111111
```

### Project structure

| File | Role |
|------|------|
| `main.c` | Entry point and error reporting |
| `map_read.c` | Reads the `.ber` file into a 2D array |
| `map_validate.c` | Checks shape, walls, characters, and `P`/`E`/`C` counts |
| `path_check.c` | Flood fill to check reachability |
| `window.c` | Window creation and the event loop |
| `graphics.c` | Texture loading and map drawing |
| `movement.c` | Key handling, move counting, collecting, and exit logic |

## Instructions

### Requirements

Linux with X11, a C compiler (`cc`), `make`, and the MiniLibX dependencies (`libxext-dev`, `libx11-dev`, `libbsd-dev`). MiniLibX is included in `minilibx-linux/` and is built automatically.

### Compilation

```sh
make        # build the game (also builds MiniLibX)
make clean  # remove object files
make fclean # remove object files and the binary
make re     # rebuild everything
```

The project is compiled with `-Wall -Wextra -Werror`.

### Execution

```sh
./so_long maps/ok.ber
```

### Controls

| Key | Action |
|-----|--------|
| `W` / `Up arrow` | Move up |
| `A` / `Left arrow` | Move left |
| `S` / `Down arrow` | Move down |
| `D` / `Right arrow` | Move right |
| `Esc` or window close button | Quit |

The terminal shows the move count and the number of remaining collectibles after each move.

## Resources

- [MiniLibX Linux documentation](minilibx-linux/README.md)
- Linux manual pages (`man 2 open`, `man 2 read`, `man 3 malloc`)
### AI usage

AI (Claude) was used as a helper for the following tasks. All generated code was read, understood, tested, and adjusted by me before being kept.

- **Map creation and test maps:** generating example `.ber` maps, both valid ones (`so_long_maps_test/maps_valid`) and invalid ones (`so_long_maps_test/maps_err`). The invalid maps cover a non-rectangular shape, missing or duplicated `P`/`E`, no collectible, a broken wall border, unknown characters, and an unreachable exit or collectible. They were used to test the parser, `map_validate.c`, and the flood fill in `path_check.c`.
- **Usage examples:** writing the usage section of this README, such as how to build and run the game with a map (`./so_long maps/ok.ber`).
- **Bug fixes:** finding and fixing bugs, such as memory leaks, missing `free` calls on error paths, malloc and graphics error handling, and the exit and final move count logic.
- **Drafts:** first drafts of the Makefile and parts of the game code, and the structure of this README.
