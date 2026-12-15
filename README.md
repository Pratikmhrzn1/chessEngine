# Chess Engine

### Team Name: GG
### Team Members: Pratik, Swornima and Pravash

## Summary
A small C++ chess engine that communicates with chess GUIs using the Universal Chess Interface (UCI) protocol. It generates legal moves, searches possible move sequences, evaluates positions, and returns a move. It also includes a small built-in opening book.

This repository contains the engine source code and a beginner-friendly [code explanation](explanation.md). It does not include a graphical chessboard.

## Build

You need a C++ compiler with C++17 support, such as `g++` or `clang++`. From the project root, run:

```sh
g++ -std=c++17 -O2 -pthread \
  src/main.cpp \
  src/ai/book.cpp src/ai/eval.cpp src/ai/search.cpp \
  src/fundamentals/board.cpp src/fundamentals/move.cpp src/fundamentals/movegen.cpp \
  -o engine
```

This creates an executable named `engine` in the project root. On macOS or Linux, start it with:

```sh
./engine
```

On Windows, run the resulting executable from a terminal or connect it to a UCI-compatible chess GUI.

## Use from a terminal

The engine reads one UCI command per line. For example:

```text
uci
isready
position startpos
go depth 6
```

It reports search information and then a `bestmove` line, such as `bestmove e2e4`. To exit, send `quit`.

To analyze a position after moves, send the starting position and moves in UCI format:

```text
position startpos moves e2e4 e7e5 g1f3
go depth 8
```

To load a custom position, use FEN:

```text
position fen <FEN string>
go depth 8
```

## Search limits

- `go depth N` searches to depth `N` plies (half-moves). Without a time limit or explicit depth, the program uses depth 6.
- The search code caps requested depth at 126 plies; actual searches may stop sooner when a time limit is reached or a forced mate is found.
- `go movetime MS` asks the engine to think for a set number of milliseconds.
- UCI clock commands such as `go wtime MS btime MS winc MS binc MS` are supported.
- `go infinite` searches until it receives `stop`.
- `go perft N` counts legal move sequences to depth `N`; this is useful for checking move generation.

The engine also accepts `setoption name Hash value N` to set the transposition-table size in megabytes. A new game can be started with `ucinewgame`.

## Project layout

```text
src/
├── main.cpp                    # UCI command handling and program entry point
├── ai/
│   ├── book.cpp                # Fixed opening lines
│   ├── eval.cpp                # Position evaluation
│   └── search.cpp              # Search, move ordering, and transposition table
└── fundamentals/
    ├── board.cpp               # Position setup, move/undo, checks, and draw detection
    ├── move.cpp                # Move formatting
    └── movegen.cpp             # Pseudo-legal and legal move generation
```

The engine's search and evaluation are described in more detail in [explanation.md](explanation.md).
