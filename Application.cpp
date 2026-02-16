#include "Application.h"
#include "imgui/imgui.h"
#include "classes/TicTacToe.h"
#include "classes/Checkers.h"
#include "classes/Othello.h"
#include "classes/ConnectFour.h"

namespace ClassGame {
        //
        // our global variables
        //
        Game *game = nullptr;
        bool gameOver = false;
        int gameWinner = -1;
        bool connectFourSetupMode = false;

        //
        // game starting point
        // this is called by the main render loop in main.cpp
        //
        void GameStartUp() 
        {
            game = nullptr;
        }

        //
        // game render loop
        // this is called by the main render loop in main.cpp
        //
        void RenderGame() 
        {
                ImGui::DockSpaceOverViewport();

                //ImGui::ShowDemoWindow();

                ImGui::Begin("Settings");

                if (gameOver) {
                    ImGui::Text("Game Over!");
                    if (gameWinner == -1) {
                        ImGui::Text("It's a draw!");
                    } else if (gameWinner == 0) {
                        ImGui::Text("Winner: Red Player");
                    } else if (gameWinner == 1) {
                        ImGui::Text("Winner: Yellow Player");
                    }
                    if (ImGui::Button("Reset Game")) {
                        game->stopGame();
                        game->setUpBoard();
                        gameOver = false;
                        gameWinner = -1;
                    }
                    if (ImGui::Button("Return to Main Menu")) {
                        delete game;
                        game = nullptr;
                        gameOver = false;
                        gameWinner = -1;
                        connectFourSetupMode = false;
                    }
                }
                if (!game) {
                    if (ImGui::Button("Start Tic-Tac-Toe")) {
                        game = new TicTacToe();
                        game->setUpBoard();
                    }
                    if (ImGui::Button("Start Checkers")) {
                        game = new Checkers();
                        game->setUpBoard();
                    }
                    if (ImGui::Button("Start Othello")) {
                        game = new Othello();
                        game->setUpBoard();
                    }
                    

                    if (!connectFourSetupMode) {
                        if (ImGui::Button("Start Connect Four")) {
                            connectFourSetupMode = true;
                        }
                    } else {
                        ImGui::Text("Select Connect Four Game Mode:");
                        
                        if (ImGui::Button("Human vs Human")) {
                            game = new ConnectFour();
                            game->setNumberOfPlayers(2);
                            game->setUpBoard();
                            connectFourSetupMode = false;
                        }
                        
                        if (ImGui::Button("AI vs Human (AI starts")) {
                            game = new ConnectFour();
                            game->setNumberOfPlayers(2);
                            game->setAIPlayer(0); // AI stars the game
                            game->setUpBoard();
                            connectFourSetupMode = false;
                        }
                        
                        if (ImGui::Button("Human vs AI (AI is second)")) {
                            game = new ConnectFour();
                            game->setNumberOfPlayers(2);
                            game->setAIPlayer(1); // AI is second
                            game->setUpBoard();
                            connectFourSetupMode = false;
                        }
                        
                        if (ImGui::Button("Cancel")) {
                            connectFourSetupMode = false;
                        }
                    }
                } else {
                    ImGui::Text("Current Player Number: %d", game->getCurrentPlayer()->playerNumber());
                    ImGui::Text("Current Board State: %s", game->stateString().c_str());
                }
                ImGui::End();

                ImGui::Begin("GameWindow");
                if (game) {
                    game->drawFrame();
                    if (game->gameHasAI() && (game->getCurrentPlayer()->isAIPlayer() || game->_gameOptions.AIvsAI))
                    {
                        game->updateAI();
                    }
                }
                ImGui::End();
        }

        //
        // end turn is called by the game code at the end of each turn
        // this is where we check for a winner
        //
        void EndOfTurn() 
        {
            Player *winner = game->checkForWinner();
            if (winner)
            {
                gameOver = true;
                gameWinner = winner->playerNumber();
            }
            if (game->checkForDraw()) {
                gameOver = true;
                gameWinner = -1;
            }
        }
}
