*This project has been created as part of the 42 curriculum by elikavak.*

# so_long

## Description

`so_long` is a 2D game written in C using MiniLibX for Linux. Collect every item on the map, then reach the exit. Before opening a window, the program validates the `.ber` map and uses flood fill to check that every collectible and the exit are reachable.

## Instructions

On a 42 campus computer, build the game and launch the sample map from the project root.

```sh
make
./so_long maps/ok.ber
```

Use WASD or the arrow keys to move. Press Esc or click the window's close button to quit. The terminal shows the move count and the number of remaining collectibles.

## Resources

- [MiniLibX Linux documentation](minilibx-linux/README.md)
- Linux manual pages (`man 2 open`, `man 2 read`, `man 3 malloc`)
- AI assisted with drafts of the Makefile and game code, suggested bug fixes, and helped design tests for map validation, movement, and memory management.
