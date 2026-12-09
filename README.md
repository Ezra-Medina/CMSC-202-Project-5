# CMSC-202-Project-5
## Features

- Create and control a named hero
- Navigate between areas using N, E, S, and W directions
- Gather raw materials, natural resources, food, or hunted items
- Load crafting recipes from a data file
- Craft items using resources in the hero's inventory
- View area descriptions and available exits
- Use a templated linked-list `Map` container for key-value storage

## Project Structure

- `proj5.cpp` — Program entry point
- `Game.cpp` / `Game.h` — Main game flow and player actions
- `Area.cpp` / `Area.h` — Area descriptions and movement information
- `Hero.cpp` / `Hero.h` — Hero inventory and gathering behavior
- `Item.cpp` / `Item.h` — Item and crafting data
- `Map.cpp` — Templated sorted linked-list map implementation
- `Node.cpp` — Linked-list node implementation
- `proj5_map1.txt` / `proj5_map2.txt` — Example map files
- `proj5_craft.txt` — Crafting recipes
- `makefile` — Build and test commands

## Technologies

- C++
- Make
- Standard input/output and file streams
- Custom linked-list and map data structures

## Building

```bash
make proj5
```

## Running

```bash
./proj5 proj5_map1.txt proj5_craft.txt
```

Or use the included Make target:

```bash
make run1
```

## Testing the Map

```bash
make mtest
./mtest
```

## Cleaning Build Files

```bash
make clean
```
