# Princess Escape

A small C++ game built with SFML. A knight has to reach the princess through a graph of castles, and the game finds the shortest path with two classic algorithms and compares them:

- Dijkstra's algorithm
- Floyd-Warshall algorithm

The window shows the graph, the knight, the princess and the path each algorithm finds, with the cost and the running time of each one.

## Controls

- Space: run the algorithms and show the path
- R: reset
- Esc: quit

## Build and run

Requires a C++17 compiler and SFML 3.

```bash
g++ -std=c++17 main.cpp -o princess -lsfml-graphics -lsfml-window -lsfml-system
./princess
```

Note: the font path in `main.cpp` is the macOS one (`/System/Library/Fonts/Helvetica.ttc`). On Windows or Linux, change it to a font file that exists on your system.

## Files

- `main.cpp`: the whole game
- `run.sh`: helper script to launch the game
