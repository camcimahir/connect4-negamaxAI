# Connect Four With Negamax AI

I built a Connect 4 game with AI using Dear ImGui, C++, and the prebuilt boardgame building class system by Professor Graeme Devine. I built my AI using Negamaz with alpha-beta pruning. I am using bitboard operations to optimize the speed of calculations so that I can use higher depth which is set to 12 at the moment. I am also using an opening book for the first two plays and for some specific scenarios to increase accuracy and speed up the initial decision making by AI.

## System & Tools
* **OS:** Windows 10/11
* **Language:** C++
* **Dependencies:** Dear ImGui, CMake

## Game
* **Gameplay:** classic connect four rules
* **Modes:** two human player mode, AI vs Human mode (AI plays first), Human vs AI mode (Human plays first)


### Win/Draw Detection
* Unlike TicTacToe Connect 4 has many ways for an end game, so checking arrays to determine winner is too slow. I implemented bit Boards (using 64-bit integers) to represent the board.
* I am using bitwise shift operations to check detect wins. I am checking for all 69 possible winning combinations. Which O(1) speed.

### AI
For my main algorithm, I am using the Negamax algorithm with Alpha-Beta Pruning.  the game logic utilizes  strings to work however, the AI converts the board into bit boards at the root of the search. The bit boards allow for a very fast win check optimizing the AI.

The AI searches at most 12 moves ahead. This value can be easily changed however I found that this is the highest depth we can choose at a playable speed.

The Negamax algorithm evaluates moves starting from the center column and moving outward (`3, 2, 4, 1, 5, 0, 6`). This way the alpha-beta Pruning is able to cut off branches earlier which makes it more effiecent.

Since the depth at the earlier stages never really reaches any end games, the AI would tend to play to most left. To sovle this problem I created a Score Table which gives the AI priority spaces to take if they are available. How it works is that if the search reaches the depth limit without a winner, the board is scored using a positional lookup table (Score Table). This table assigns higher points to centers (higher value spaces).

I implemented "Perfect Play" opening for the first 2 turns that the AI plays, which are hardcoded so that we make sure the AI doesn't make a simple mistake before the board has set.