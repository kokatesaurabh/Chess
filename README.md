# ♟️ Chess — C++ Desktop Chess Application

<p align="center">
  <strong>A feature-rich desktop chess application built with C++ and SDL2.</strong>
  <br/>
  A native Windows chess experience featuring an AI opponent, Elo rating system, player profiles, and complete game management.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-blue?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/Graphics-SDL2-6A5ACD?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows" />
  <img src="https://img.shields.io/badge/Status-Active-success?style=for-the-badge" />
</p>

---

## 📖 Overview

**Chess** is a native desktop chess application developed in C++ using the Simple DirectMedia Layer (SDL2) framework.

The application combines traditional chess gameplay with an integrated computer opponent, player rating management, and an interactive graphical interface.

It implements core chess mechanics, including legal move generation, check detection, castling, en passant, pawn promotion, checkmate, and draw conditions.

The project also features an Elo-based rating system that tracks player performance across games and maintains a persistent player profile.

## ✨ Features

### ♟️ Chess Gameplay

- Complete chessboard with graphical piece rendering.
- Legal move generation and validation.
- Check and checkmate detection.
- Castling support.
- En passant captures.
- Pawn promotion with piece selection.
- Stalemate detection.
- Threefold repetition draw claims.
- Fifty-move rule draw claims.
- Insufficient material detection.
- Game history and move notation (SAN).
- Board orientation switching.

### 🤖 Artificial Intelligence

Play against an integrated computer opponent with three difficulty levels:

| Difficulty | Estimated Rating |
|---|---:|
| Easy | 600 |
| Medium | 1000 |
| Hard | 1300 |

The AI uses:

- Minimax-style recursive search with alpha-beta pruning.
- Material-based position evaluation.
- Piece-square positional bonuses.
- Center control evaluation.
- Move ordering based on captured piece value.
- Search extensions for tactical captures.

### 📊 Player Rating System

The application includes a player performance tracking system based on the Elo rating model.

Features include:

- Initial rating of 1200.
- Dynamic rating updates after rated games.
- Rating adjustment based on opponent strength.
- K-factor of 40 for the first 30 games.
- K-factor of 20 after the first 30 games.
- Highest rating tracking.
- Win, draw, and loss statistics.
- Recent game history.
- Rating progression visualization.

### 👤 Player Profiles

- Customizable player name.
- Persistent profile information.
- Automatic profile saving.
- Game statistics tracking.
- Rating history and performance visualization.

### 🎮 Game Management

- New game functionality.
- Resignation support.
- Undo functionality in supported game modes.
- Practice and rated game modes.
- Draw offers in two-player mode.
- Draw acceptance.
- Board flipping.
- Move history display.

---

## 🛠️ Technology Stack

| Technology | Implementation |
|---|---|
| C++ | Core application and game logic |
| SDL2 | Window management, rendering and input |
| SDL2_ttf | Text and font rendering |
| DejaVu Sans | Chess piece and interface typography |
| Alpha-Beta Pruning | AI search optimization |
| Elo Rating | Player performance evaluation |
| Git | Version control |

## 📂 Project Structure

```text
Chess/
│
├── source/
│   ├── ai.hpp
│   │   └── AI evaluation and search algorithms
│   │
│   ├── chess.hpp
│   │   └── Chess positions, pieces and legal moves
│   │
│   ├── game.hpp
│   │   └── Game state, history and game management
│   │
│   ├── profile.hpp
│   │   └── Player profiles and Elo rating system
│   │
│   └── main.cpp
│       └── SDL2 interface and application entry point
│
├── chess.exe
├── SDL2.dll
├── SDL2_ttf.dll
├── DejaVuSans.ttf
│
├── README.md
└── LICENSE
```

## 🚀 Getting Started

### Option 1: Run the Windows Executable

The repository includes a precompiled Windows executable.

**Requirements:**

- Windows operating system.
- SDL2 runtime library.
- SDL2_ttf runtime library.
- DejaVuSans.ttf font file.

**Steps:**

1. Clone the repository:

```bash
git clone https://github.com/kokatesaurabh/Chess.git
```

2. Navigate to the project directory:

```bash
cd Chess
```

3. Execute the application:

```powershell
.\chess.exe
```

**Important:** Keep `SDL2.dll`, `SDL2_ttf.dll`, and `DejaVuSans.ttf` in the same directory as `chess.exe`.

### Option 2: Build from Source

**Requirements:**

- C++ compiler with C++11 or later support.
- SDL2 development libraries.
- SDL2_ttf development libraries.
- Compatible SDL2 headers and linker configuration.

The source code is organized into modular header files and a single application entry point.

Compile `source/main.cpp` with the SDL2 and SDL2_ttf include directories and libraries configured for your environment.

Example MinGW build command:

```bash
g++ source/main.cpp -o chess.exe -std=c++11 ^
  -I"path/to/SDL2/include" ^
  -I"path/to/SDL2_ttf/include" ^
  -L"path/to/SDL2/lib" ^
  -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
```

Adjust the paths and linker options according to your SDL2 installation.

---

## 🎯 How to Play

### Game Modes

**1. Player vs Computer**

- Choose to play as White or Black.
- Select an AI difficulty level.
- Play against the integrated computer opponent.

**2. Player vs Player**

- Switch to two-player mode.
- Play chess locally on the same computer.

### Available Controls

| Control | Action |
|---|---|
| Mouse click | Select a chess piece and destination |
| Flip Board | Change board orientation |
| New Game | Start a new match |
| Resign | Resign from the current match |
| Undo | Take back moves in supported modes |
| Difficulty Button | Cycle through AI difficulty levels |
| Rated / Practice | Switch game mode |
| Player Name | Click to edit player name |

### Keyboard Shortcuts

| Key | Action |
|---|---|
| `N` | Start a new game |
| `U` | Undo the previous move |
| `F` | Flip the chessboard |
| `R` | Resign |
| `D` | Claim a draw when eligible |
| `A` | Offer or accept a draw in two-player mode |

---

## 🧠 Architecture

The application follows a modular architecture that separates the chess engine, AI, game management, player profiles, and graphical interface.

### 1. Chess Engine — `chess.hpp`

Responsible for the underlying chess mechanics.

Core responsibilities:

- Board representation using a 64-square position array.
- Piece and position management.
- Pseudo-legal and legal move generation.
- Attack detection.
- King safety validation.
- Special move handling.
- Position evaluation support.
- Repetition position identification.

### 2. AI Engine — `ai.hpp`

Implements the computer opponent.

The evaluation function considers:

- Piece material values.
- Positional bonuses.
- Center control.
- Pawn advancement.
- King positioning.

The recursive search uses alpha-beta pruning to reduce unnecessary search branches.

### 3. Game Manager — `game.hpp`

Manages the complete game lifecycle.

Responsibilities:

- Current game state.
- Move history.
- Algebraic move notation.
- Player turns.
- Promotion selection.
- Game termination.
- Draw and resignation handling.

### 4. Player Profile — `profile.hpp`

Manages player statistics and rating progression.

Implements an Elo-based rating calculation:

\[
R_{\text{new}} = R_{\text{old}} +
K(S-E)
\]

Where:

- \(R_{\text{old}}\): Previous rating.
- \(R_{\text{new}}\): Updated rating.
- \(K\): Rating adjustment factor.
- \(S\): Actual game score.
- \(E\): Expected score.

Expected score:

\[
E = \frac{1}{1+10^{(R_{\text{opp}}-R_{\text{player}})/400}}
\]

### 5. Graphical Interface — `main.cpp`

Uses SDL2 and SDL2_ttf for:

- Window creation and management.
- Chessboard rendering.
- Chess piece rendering.
- Mouse and keyboard input.
- Game controls.
- Player statistics.
- Rating progression visualization.

---

## 🔮 Future Improvements

Potential areas for further development:

- Stronger chess AI with deeper search.
- Opening book integration.
- Transposition tables and Zobrist hashing.
- Advanced move ordering.
- PGN import and export.
- Game replay and analysis.
- Online multiplayer support.
- Stockfish engine integration.
- Improved animations and sound effects.
- Cross-platform builds for Linux and macOS.

## 🤝 Contributing

Contributions, suggestions, and improvements are welcome.

To contribute:

1. Fork this repository.
2. Create a feature branch.
3. Implement your changes.
4. Test your implementation.
5. Submit a pull request.

```bash
git checkout -b feature/your-feature
git commit -m "Add: your feature"
git push origin feature/your-feature
```

## 📜 License

This project is distributed under the terms specified in the [LICENSE](LICENSE) file.

## 👨‍💻 Author

**Saurabh Kokate**

- GitHub: [@kokatesaurabh](https://github.com/kokatesaurabh)
- YouTube: [S3cureByCode](https://www.youtube.com/@S3cureByCode)

---

<p align="center">
  <strong>♟️ Chess — Think. Strategize. Checkmate.</strong>
  <br/><br/>
  Built with C++ and SDL2.
  <br/>
  <sub>Every move matters.</sub>
</p>
