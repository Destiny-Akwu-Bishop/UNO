#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "unoCard.hpp"
#include "unoDeck.hpp"
#include "Game.hpp"
#include "Exceptions.hpp"

int main() {
    std::cout << "=== ENSC 251 UNO ===\n";

    int numPlayers = 0;
    while (numPlayers < 2 || numPlayers > 10) {
        std::cout << "Enter number of players (2-10): ";
        if (!(std::cin >> numPlayers)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    std::vector<std::string> players;
    for (int i = 0; i < numPlayers; ++i) {
        std::string name;
        std::cout << "Enter name for Player " << (i + 1) << ": ";
        std::cin >> name;
        players.push_back(name);
    }

    Game game(players);
    game.start(game);

    while (!game.isGameOver()) {
        std::string currentPid = game.getCurrentPlayerId();
        std::vector<std::string> allIds = game.getPlayerIds();
        int currentIndex = 0;
        for (size_t i = 0; i < allIds.size(); ++i) {
            if (allIds[i] == currentPid) {
                currentIndex = static_cast<int>(i);
                break;
            }
        }

        std::cout << "\n----------------------------------------\n";
        std::cout << "Top Card:\n";
        UnoCard top = game.getTopCard();
        top.printColour(std::cout);
        top.printValue(std::cout);

        std::cout << "\n" << currentPid << "'s Hand:\n";
        std::vector<UnoCard> hand = game.getPlayerHand(currentIndex);
        for (size_t i = 0; i < hand.size(); ++i) {
            std::cout << "[" << i << "] ";
            hand[i].printColour(std::cout);
            std::cout << "    ";
            hand[i].printValue(std::cout);
        }

        std::cout << "\nEnter card index to play (or -1 to draw a card): ";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        try {
            if (choice == -1) {
                game.submitDraws(currentPid);
                std::cout << currentPid << " drew a card.\n";
            }
            else if (choice >= 0 && choice < static_cast<int>(hand.size())) {
                UnoCard chosenCard = game.getPlayerCard(currentPid, choice);
                int declaredColor = chosenCard.getColour();

                if (chosenCard.isWild() || chosenCard.getColour() == 4) {
                    declaredColor = -1;
                    while (declaredColor < 0 || declaredColor > 3) {
                        std::cout << "Choose a colour (0 = Blue, 1 = Yellow, 2 = Green, 3 = Red): ";
                        if (!(std::cin >> declaredColor)) {
                            std::cin.clear();
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            declaredColor = -1;
                        }
                    }
                }

                game.submitPlayerCard(currentPid, chosenCard, declaredColor);
            }
            else {
                std::cout << "Invalid card index. Try again.\n";
            }
        }
        catch (const InvalidPlayerTurnException& ex) {
            std::cout << "Turn error: " << ex.what() << "\n";
        }
        catch (const InvalidColorSubmissionException& ex) {
            std::cout << "Invalid colour! " << ex.what() << "\n";
        }
        catch (const InvalidValueSubmissionException& ex) {
            std::cout << "Invalid value! " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << "\n";
        }
    }

    std::cout << "\n=== GAME OVER ===\n";
    return 0;
}