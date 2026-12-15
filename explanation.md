# How This Chess Engine Works

This project is a small chess-playing program written in C++. Its job is to keep track of a chess game, find legal moves, look ahead at possible replies, and choose a move it thinks is good.

You do not need to know chess-engine vocabulary to follow the big picture:

1. The engine receives the current board position.
2. It lists moves allowed by the rules.
3. It tries moves and possible replies on a temporary board.
4. It scores the resulting positions and picks a move.

## The main flow

```mermaid
flowchart TD
    GUI[Chess GUI or user] -->|UCI commands| MAIN[src/main.cpp\nReads commands and sets up a game]
    MAIN -->|position and search request| POS[src/fundamentals/\nPosition and board rules]
    POS --> GEN[movegen.cpp\nGenerate candidate and legal moves]
    GEN --> SEARCH[search.cpp\nLook ahead through move and reply sequences]
    SEARCH -->|evaluate leaf positions| EVAL[eval.cpp\nEstimate which side is better]
    SEARCH <-->|remember earlier positions| TT[Transposition table\nCache inside search.cpp]
    SEARCH -->|best move| MAIN
    MAIN -->|UCI bestmove| GUI
    MAIN -.->|opening move, if available| BOOK[book.cpp\nSmall list of opening lines]
```

The GUI is the chessboard application that talks to the engine. UCI is the text-based protocol they use to exchange commands such as “here is the position” and “start thinking.”

## What each part does

| File | In plain language |
| --- | --- |
| `src/main.cpp` | Coordinates the program. Reads UCI commands, loads a position, starts or stops the search, and sends back the selected move. It also has `perft`, a way to count legal move sequences for checking move generation. |
| `src/fundamentals/headers/types.hpp` | Defines the engine’s shared building blocks: pieces, moves, board positions, and search limits. The board uses a compact square numbering scheme; `onboard` detects squares that fall off the board. |
| `src/fundamentals/board.cpp` | Sets up positions from FEN, makes moves, and can undo them. It also checks attacks and check, tracks repeated positions, and detects some drawn positions. |
| `src/fundamentals/movegen.cpp` | Creates possible moves for the side to move. It checks each candidate by temporarily making it, then rejects it if that side’s king is left in check. |
| `src/fundamentals/move.cpp` | Converts a move to UCI text, such as `e2e4`. |
| `src/ai/eval.cpp` | Estimates the position using piece values and features such as piece placement, pawn structure, mobility, and king safety. The score is expressed from the player-to-move’s point of view. |
| `src/ai/search.cpp` | Searches through moves and replies, uses evaluation at the ends of those lines, and chooses a move. It also orders promising moves early and saves useful search results in a transposition table. |
| `src/ai/book.cpp` | Holds a short, fixed list of opening lines. If the game follows one, the engine can play the next listed move without searching. |

## How choosing a move works

Imagine the engine is deciding between two moves. It considers what it could play, what the opponent could reply, and what it could play after that. It scores the positions it reaches and works those scores back up the move tree. In this project, `search.cpp` does that with a negamax-style search: when the turn changes, a good score for one player is a bad score for the other.

```mermaid
flowchart TD
    A[Current position] --> B[Engine move 1]
    A --> C[Engine move 2]
    B --> D[Opponent reply A]
    B --> E[Opponent reply B]
    C --> F[Opponent reply C]
    C --> G[Opponent reply D]
    D --> H[Evaluate position]
    E --> I[Evaluate position]
    F --> J[Evaluate position]
    G --> K[Evaluate position]
    H --> L[Assume opponent chooses their best reply]
    I --> L
    J --> M[Assume opponent chooses their best reply]
    K --> M
    L --> N[Choose the move with the best result]
    M --> N
```

The full tree grows too quickly to inspect every possible game. The search therefore uses **alpha-beta pruning** to skip lines that cannot affect the choice, and a **transposition table** to reuse results when the same position is reached in different ways. It searches one depth at a time and uses **quiescence search** to keep examining captures at the search boundary, so it is less likely to stop in the middle of a capture sequence.

## Concepts to research

These topics explain the important ideas used by `eval.cpp` and `search.cpp`. Search these phrases on YouTube or in beginner chess-programming articles:

1. **Minimax / negamax** — how a program compares its move with the opponent’s best reply.
2. **Alpha-beta pruning** — how it avoids searching lines that cannot change the decision.
3. **Chess evaluation function** — how material, piece placement, mobility, pawn structure, and king safety become a score.
4. **Quiescence search** — why the engine continues examining captures after reaching its normal search depth.
5. **Transposition table and Zobrist hashing** — how the engine recognizes positions it has already searched.

Useful search phrases: “chess engine minimax and alpha beta explained” and “chess engine evaluation function explained.” Learn minimax and evaluation first; the remaining topics build on those ideas.

## A few terms

- **Position:** the board plus information needed for the rules, such as whose turn it is, castling rights, and the en-passant square.
- **Evaluation:** a numeric estimate of how favorable a position is. It is an estimate, not a guarantee of a win.
- **Search depth:** how many half-moves (one move by one player) the engine looks ahead.
- **Move ordering:** trying likely-good moves first so pruning can save more work.
- **Make and undo:** temporarily change the board to explore a line, then restore it to consider another line.
