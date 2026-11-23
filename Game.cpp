// Ensc 251 Project: Uno Gameplay class
// Destiny Akwu-Bishop, Elliot Yang, Bruno Kang, Quinton Ho
//
// This Class is responsible for the gameplay of uno. In charge of the rules, regulation, and flow of the game.

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "unoCard.hpp"
#include "unoDeck.hpp"
#include "Exceptions.hpp"
#include "Game.hpp"

using namespace std;

// Constructor (needs Game:: prefix!)
Game::Game(std::vector<std::string> pids) {
    direction = false;
    deck = UnoDeck();
    deck.shuffle();

    playerIds = pids;
    currentPlayer = 0;

    for (size_t i = 0; i < pids.size(); ++i) {
        std::vector<UnoCard> hand = deck.drawCard(7);
        playerHands.push_back(hand);
    }
}

// Getter for game direction
bool Game::gameDirection() {
    return direction;
}

// Starts the game
void Game::start(Game game) {
    UnoCard card = deck.drawCard();
    validColor = card.getColour();
    validValue = card.getValue();

    // 13 = Wild
    if (card.getValue() == 13) {
        start(game);
        return;
    }

    // 14 = Wild +4, 12 = +2 (Draw Two)
    if (card.getValue() == 14 || card.getValue() == 12) {
        start(game);
        return;
    }

    // 10 = Skip
    if (card.getValue() == 10) {
        std::cout << playerIds[currentPlayer] << " was skipped!" << std::endl;

        if (direction == false) {
            currentPlayer = (currentPlayer + 1) % playerIds.size();
        }
        else if (direction == true) {
            currentPlayer = (currentPlayer - 1) % static_cast<int>(playerIds.size());
            if (currentPlayer == -1) {
                currentPlayer = playerIds.size() - 1;
            }
        }
    }

    // 11 = Reverse
    if (card.getValue() == 11) {
        std::cout << playerIds[currentPlayer] << " The game direction changed!" << std::endl;
        direction ^= true;
        currentPlayer = playerIds.size() - 1;
    }

    stockpile.push_back(card);
}
UnoCard Game::getTopCard() const {
    return UnoCard(validColor, validValue);
}

bool Game::isGameOver() const {
    for (const std::string& player : playerIds) {
        if (hasEmptyHand(player)) {
            return true;
        }
    }
    return false;
}
std::string Game::getCurrentPlayerId() const {
    return playerIds[currentPlayer];
}

std::string Game::getPlayerId(int playerIndex) const {
    return playerIds[playerIndex];
}

std::vector<std::string> Game::getPlayerIds() const {
    return playerIds;
}

std::vector<UnoCard> Game::getPlayerHand(int playerIndex) const {
    return playerHands[playerIndex];
}

int Game::getPlayerHandSize(std::string pid) const {
    for (size_t i = 0; i < playerIds.size(); ++i) {
        if (playerIds[i] == pid) {
            return playerHands[i].size();
        }
    }
    throw std::invalid_argument("Player ID not found");
}
UnoCard Game::getPlayerCard(std::string pid, int cardIndex) const {
    for (size_t i = 0; i < playerIds.size(); ++i) {
        if (playerIds[i] == pid) {
            return playerHands[i][cardIndex];
        }
    }
    throw std::invalid_argument("Player ID not found");
}

bool Game::hasEmptyHand(std::string pid) const {
    for (size_t i = 0; i < playerIds.size(); ++i) {
        if (playerIds[i] == pid) {
            return playerHands[i].empty();
        }
    }
    throw std::invalid_argument("Player ID not found");
}

bool Game::validCardPlay(UnoCard card) const {
    return card.getColour() == validColor || card.getValue() == validValue;
}
void Game::setCardColor(int color) {
    validColor = color;
}
void Game::submitPlayerCard(const std::string& pid, const UnoCard& card, int declaredColor) {
    checkPlayerTurn(pid);

    // Find the player's index so we modify their actual hand in playerHands directly
    int pIndex = -1;
    for (size_t i = 0; i < playerIds.size(); ++i) {
        if (playerIds[i] == pid) {
            pIndex = static_cast<int>(i);
            break;
        }
    }
    if (pIndex == -1) {
        throw std::invalid_argument("Player ID not found");
    }

    std::vector<UnoCard>& pHand = playerHands[pIndex];

    // Check validity of the played card
    if (!validCardPlay(card)) {
        // Colour 4 = Wild / Colourless in unoCard.cpp
        if (card.getColour() == 4) {
            validColor = card.getColour();
            validValue = card.getValue();
        }

        if (card.getColour() != validColor) {
            std::string msg = "Invalid player move, expected color: " + std::to_string(validColor) +
                              " but got color " + std::to_string(card.getColour());
            std::cout << msg << std::endl;
            throw std::invalid_argument(msg); // Replace with your custom exception from Exceptions.hpp if applicable
        }
        else if (card.getValue() != validValue) {
            std::string msg2 = "Invalid player move, expected value: " + std::to_string(validValue) +
                               " but got value " + std::to_string(card.getValue());
            std::cout << msg2 << std::endl;
            throw std::invalid_argument(msg2); // Replace with your custom exception from Exceptions.hpp if applicable
        }
    }

    // Remove the played card from the player's hand
    for (size_t i = 0; i < pHand.size(); ++i) {
        if (pHand[i].getColour() == card.getColour() && pHand[i].getValue() == card.getValue()) {
            pHand.erase(pHand.begin() + i);
            break;
        }
    }

    // Check if the current player won
    if (hasEmptyHand(playerIds[currentPlayer])) {
        std::cout << playerIds[currentPlayer] << " won the game! Thank you for playing!" << std::endl;
        exit(0);
    }

    // Update top card state and stockpile
    validColor = card.getColour();
    validValue = card.getValue();
    stockpile.push_back(card);

    int numPlayers = static_cast<int>(playerIds.size());

    // Advance turn to the next player
    if (direction == false) {
        currentPlayer = (currentPlayer + 1) % numPlayers;
    }
    else if (direction == true) {
        currentPlayer = (currentPlayer - 1) % numPlayers;
        if (currentPlayer == -1) {
            currentPlayer = numPlayers - 1;
        }
    }

    // If Wild (colour 4), apply the declared color
    if (card.getColour() == 4) {
        validColor = declaredColor;
    }

    // 12 = +2 (Draw Two)
    if (card.getValue() == 12) {
        std::string nextPid = playerIds[currentPlayer];
        playerHands[currentPlayer].push_back(deck.drawCard());
        playerHands[currentPlayer].push_back(deck.drawCard());
        std::cout << nextPid << " drew 2 cards!" << std::endl;
    }

    // 14 = Wild +4
    if (card.getValue() == 14) {
        std::string nextPid = playerIds[currentPlayer];
        for (int i = 0; i < 4; ++i) {
            playerHands[currentPlayer].push_back(deck.drawCard());
        }
        std::cout << nextPid << " drew 4 cards!" << std::endl;
    }

    // 10 = Skip
    if (card.getValue() == 10) {
        std::cout << playerIds[currentPlayer] << " was skipped!" << std::endl;
        if (direction == false) {
            currentPlayer = (currentPlayer + 1) % numPlayers;
        }
        else if (direction == true) {
            currentPlayer = (currentPlayer - 1) % numPlayers;
            if (currentPlayer == -1) {
                currentPlayer = numPlayers - 1;
            }
        }
    }

    // 11 = Reverse (completes the cut-off else-if block from the last screenshot)
    if (card.getValue() == 11) {
        std::cout << playerIds[currentPlayer] << " changed the game direction!" << std::endl;
        direction ^= true;
        if (direction == true) {
            currentPlayer = (currentPlayer - 2) % numPlayers;
            if (currentPlayer == -1) {
                currentPlayer = numPlayers - 1;
            }
            if (currentPlayer == -2) {
                currentPlayer = numPlayers - 2;
            }
        }
        else if (direction == false) {
            currentPlayer = (currentPlayer + 2) % numPlayers;
        }
    }
}
void Game::checkPlayerTurn(std::string pid) {
    if (playerIds[currentPlayer] != pid) {
        throw std::invalid_argument("It is not " + pid + "'s turn!"); // Or your custom exception from Exceptions.hpp
    }
}

void Game::submitDraws(std::string pid) {
    checkPlayerTurn(pid);

    // Give 1 card to the current player
    playerHands[currentPlayer].push_back(deck.drawCard());

    // Advance turn to the next player
    int numPlayers = static_cast<int>(playerIds.size());
    if (direction == false) {
        currentPlayer = (currentPlayer + 1) % numPlayers;
    }
    else if (direction == true) {
        currentPlayer = (currentPlayer - 1) % numPlayers;
        if (currentPlayer == -1) {
            currentPlayer = numPlayers - 1;
        }
    }
}