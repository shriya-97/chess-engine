# Chess Engine in C++

A chess game written in C++ with its own engine. Play against the computer in a graphical window, or play two-player in the terminal. 

![Chess engine windo](Screenshot.png)

## Features
- Full chess rules, including castling, en passant, promotion, check, checkmate and stalemate
- Draws by threefold repetition, the fifty-move rule and insufficient material
- Computer opponent using minimax with alpha-beta pruning (depth 4)
- Evaluation based on material, plus position bonuses for knights and pawns
- SFML window with click-to-move and legal move highlighting

## Build and run
Needs g++ and SFML 2.6.

Window (play against the computer):
```
g++ -std=c++17 gui.cpp board.cpp engine.cpp -o chess_gui -lsfml-graphics -lsfml-window -lsfml-system
./chess_gui
```

Terminal (set `computerPlays` to `false` in `main.cpp` for two players):
```
g++ -std=c++17 main.cpp board.cpp engine.cpp -o chess
./chess
```

## Controls
- Click a piece, then a highlighted square
- R: new game
- On promotion: press Q, R, B or N

## Testing
Move generation checked with perft from the starting position:

| Depth | Positions |
|-------|-----------|
| 1 | 20 |
| 2 | 400 |
| 3 | 8,902 |
| 4 | 197,281 |

## What I learned
- **Legal moves are more than piece rules.** A move can look valid but leave the king in check, so the engine tries it on a copy of the board first.
- **Testing with perft.** Counting all possible positions and comparing with known values checks move generation far better than playing games by hand.
- **Detecting repetition.** A position is more than where the pieces are: turn, castling rights and en passant matter too.
- **Separating logic from display.** The terminal game and the window share the same engine code.

## Limitations and next steps
- The computer only looks a few moves ahead
- Its positional understanding is basic