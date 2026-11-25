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

void Game::reshuffleStockpile() {
    if (deck.isEmpty()) {
        if (stockpile.size() <= 1) {
            throw std::runtime_error("No cards left in deck or stockpile to draw!");
        }
        UnoCard topCard = stockpile.back();
        stockpile.pop_back();
        deck.replaceDeckWith(stockpile);
        deck.shuffle();
        stockpile.clear();
        stockpile.push_back(topCard);
    }
}

Game::Game(std::vector<std::string> pids) {
    direction = false;
    deck = UnoDeck();
    deck.reset();
    deck.shuffle();

    playerIds = pids;
    currentPlayer = 0;

    for (size_t i = 0; i < pids.size(); ++i) {
        std::vector<UnoCard> hand = deck.drawCard(7);
        playerHands.push_back(hand);
    }
}

bool Game::gameDirection() const {
    return direction;
}

void Game::start(Game& game) {
    reshuffleStockpile();
    UnoCard card = deck.drawCard();
    validColor = card.getColour();
    validValue = card.getValue();

    // 13 = Wild, 14 = Wild +4, 12 = +2 (Draw Two) cannot start the discard pile
    if (card.getValue() == 13 || card.getValue() == 14 || card.getValue() == 12) {
        stockpile.push_back(card);
        start(game);
        return;
    }

    int numPlayers = static_cast<int>(playerIds.size());

    // 10 = Skip
    if (card.getValue() == 10) {
        std::cout << playerIds[currentPlayer] << " was skipped!" << std::endl;

        if (direction == false) {
            currentPlayer = (currentPlayer + 1) % numPlayers;
        }
        else {
            currentPlayer = (currentPlayer - 1) % numPlayers;
            if (currentPlayer < 0) {
                currentPlayer += numPlayers;
            }
        }
    }

    // 11 = Reverse
    if (card.getValue() == 11) {
        std::cout << playerIds[currentPlayer] << " The game direction changed!" << std::endl;
        direction ^= true;
        currentPlayer = numPlayers - 1;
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
            return static_cast<int>(playerHands[i].size());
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
    return card.isWild() || card.getColour() == validColor || card.getValue() == validValue;
}

void Game::setCardColor(int color) {
    validColor = color;
}

void Game::checkPlayerTurn(std::string pid) {
    if (playerIds[currentPlayer] != pid) {
        throw InvalidPlayerTurnException("It is not " + pid + "'s turn!", pid);
    }
}

void Game::submitDraws(std::string pid) {
    checkPlayerTurn(pid);

    reshuffleStockpile();
    playerHands[currentPlayer].push_back(deck.drawCard());

    int numPlayers = static_cast<int>(playerIds.size());
    if (direction == false) {
        currentPlayer = (currentPlayer + 1) % numPlayers;
    }
    else {
        currentPlayer = (currentPlayer - 1) % numPlayers;
        if (currentPlayer < 0) {
            currentPlayer += numPlayers;
        }
    }
}

void Game::submitPlayerCard(const std::string& pid, const UnoCard& card, int declaredColor) {
    checkPlayerTurn(pid);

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

    // Validate card play (Wild cards are always valid)
    if (!validCardPlay(card)) {
        if (card.getColour() != validColor) {
            std::string msg = "Invalid player move, expected color: " + std::to_string(validColor) +
                              " but got color " + std::to_string(card.getColour());
            throw InvalidColorSubmissionException(msg, validColor, card.getColour());
        }
        else {
            std::string msg2 = "Invalid player move, expected value: " + std::to_string(validValue) +
                               " but got value " + std::to_string(card.getValue());
            throw InvalidValueSubmissionException(msg2, validValue, card.getValue());
        }
    }

    // Remove the played card from the player's hand
    for (size_t i = 0; i < pHand.size(); ++i) {
        if (pHand[i].getColour() == card.getColour() && pHand[i].getValue() == card.getValue()) {
            pHand.erase(pHand.begin() + i);
            break;
        }
    }

    // Update top card state and stockpile
    validColor = card.getColour();
    validValue = card.getValue();
    stockpile.push_back(card);

    // If Wild (colour 4), apply the declared color
    if (card.isWild() || card.getColour() == 4) {
        validColor = declaredColor;
    }

    // Check if the current player won (return cleanly so isGameOver() triggers)
    if (hasEmptyHand(pid)) {
        std::cout << pid << " won the game! Thank you for playing!" << std::endl;
        return;
    }

    int numPlayers = static_cast<int>(playerIds.size());

    // Advance turn to the next player
    if (direction == false) {
        currentPlayer = (currentPlayer + 1) % numPlayers;
    }
    else {
        currentPlayer = (currentPlayer - 1) % numPlayers;
        if (currentPlayer < 0) {
            currentPlayer += numPlayers;
        }
    }

    // 12 = +2 (Draw Two): next player draws 2 cards and loses their turn
    if (card.getValue() == 12) {
        std::string nextPid = playerIds[currentPlayer];
        for (int i = 0; i < 2; ++i) {
            reshuffleStockpile();
            playerHands[currentPlayer].push_back(deck.drawCard());
        }
        std::cout << nextPid << " drew 2 cards and was skipped!" << std::endl;

        if (direction == false) {
            currentPlayer = (currentPlayer + 1) % numPlayers;
        }
        else {
            currentPlayer = (currentPlayer - 1) % numPlayers;
            if (currentPlayer < 0) {
                currentPlayer += numPlayers;
            }
        }
    }

    // 14 = Wild +4: next player draws 4 cards and loses their turn
    if (card.getValue() == 14) {
        std::string nextPid = playerIds[currentPlayer];
        for (int i = 0; i < 4; ++i) {
            reshuffleStockpile();
            playerHands[currentPlayer].push_back(deck.drawCard());
        }
        std::cout << nextPid << " drew 4 cards and was skipped!" << std::endl;

        if (direction == false) {
            currentPlayer = (currentPlayer + 1) % numPlayers;
        }
        else {
            currentPlayer = (currentPlayer - 1) % numPlayers;
            if (currentPlayer < 0) {
                currentPlayer += numPlayers;
            }
        }
    }

    // 10 = Skip
    if (card.getValue() == 10) {
        std::cout << playerIds[currentPlayer] << " was skipped!" << std::endl;
        if (direction == false) {
            currentPlayer = (currentPlayer + 1) % numPlayers;
        }
        else {
            currentPlayer = (currentPlayer - 1) % numPlayers;
            if (currentPlayer < 0) {
                currentPlayer += numPlayers;
            }
        }
    }

    // 11 = Reverse
    if (card.getValue() == 11) {
        std::cout << pid << " changed the game direction!" << std::endl;
        direction ^= true;

        if (numPlayers == 2) {
            // In 2-player Uno, Reverse acts like Skip (returns turn to pid)
            currentPlayer = pIndex;
        }
        else if (direction == true) {
            currentPlayer = (currentPlayer - 2) % numPlayers;
            if (currentPlayer < 0) {
                currentPlayer += numPlayers;
            }
        }
        else {
            currentPlayer = (currentPlayer + 2) % numPlayers;
        }
    }
}