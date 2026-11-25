// Ensc 251 Project: Uno Gameplay class header file
// Destiny Akwu-Bishop, Elliot Yang, Bruno Kang, Quinton Ho
//
// This Class is responsible for the gameplay of uno. In charge of the rules, regulation, and flow of the game.

#ifndef GAME_HPP
#define GAME_HPP

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "unoCard.hpp"
#include "unoDeck.hpp"
#include "Exceptions.hpp"

class Game {
private:
    int currentPlayer; // current player
    std::vector<std::string> playerIds; // array of player names

    UnoDeck deck; // deck of cards

    std::vector<std::vector<UnoCard>> playerHands; // array of player hands
    std::vector<UnoCard> stockpile; // array of cards in the stockpile

    int validColor;
    int validValue;
    bool direction; // true = reverse/counter-clockwise, false = standard/clockwise

    // Helper: Reshuffles the stockpile back into the deck if the draw pile runs out
    void reshuffleStockpile();

public:
    // Precondition: none
    // Postcondition: Allows you to know the direction of gameplay
    bool gameDirection() const;

    // Precondition: has to be a valid string vector of player IDs
    // Postcondition: Puts whatever is in pids into playerIds, resets/shuffles deck, and deals 7 cards per player
    Game(std::vector<std::string> pids);

    // Precondition: game must be a valid initialized Game object
    // Postcondition: Starts the game, draws initial top card, and handles special starting cards
    void start(Game& game);

    // Precondition: validColor and validValue must be initialized and valid
    // Postcondition: Returns a new UnoCard using these values; object state is unchanged
    UnoCard getTopCard() const;

    // Precondition: none
    // Postcondition: Returns true if the game is over (i.e., if any player has no cards left)
    bool isGameOver() const;

    // Precondition: currentPlayer must be initialized and valid
    // Postcondition: Returns the ID of the current player; object state is unchanged
    std::string getCurrentPlayerId() const;

    // Precondition: playerIndex must be a valid index in the playerIds vector
    // Postcondition: Returns the ID of the player at the specified index; object state is unchanged
    std::string getPlayerId(int playerIndex) const;

    // Precondition: none
    // Postcondition: Returns a vector of all player IDs; object state is unchanged
    std::vector<std::string> getPlayerIds() const;

    // Precondition: playerIndex must be a valid index in the playerHands vector
    // Postcondition: Returns a vector of UnoCards representing the hand of the player at the specified index
    std::vector<UnoCard> getPlayerHand(int playerIndex) const;

    // Precondition: pid must be a valid player ID
    // Postcondition: Returns the number of cards in the hand of the player with the specified ID
    int getPlayerHandSize(std::string pid) const;

    // Precondition: pid must be a valid player ID, and cardIndex must be a valid index in the player's hand
    // Postcondition: Returns the UnoCard at the specified index in the hand of the player
    UnoCard getPlayerCard(std::string pid, int cardIndex) const;

    // Precondition: pid must be a valid player ID
    // Postcondition: Returns true if the player with the specified ID has no cards left
    bool hasEmptyHand(std::string pid) const;

    // Precondition: card must be a valid UnoCard
    // Postcondition: Returns true if the specified card can be played on the current top card
    bool validCardPlay(UnoCard card) const;

    // Precondition: pid must be a valid player ID
    // Postcondition: Checks if it's the turn of the player with the specified ID; throws InvalidPlayerTurnException if invalid
    void checkPlayerTurn(std::string pid);

    // Precondition: pid must be a valid player ID
    // Postcondition: Draws a card from the deck and adds it to the hand of the player; updates turn
    void submitDraws(std::string pid);

    // Precondition: color must be a valid colour integer (0-3)
    // Postcondition: Sets the validColor to the specified color
    void setCardColor(int color);

    // Precondition: pid must be a valid player ID, card must be a valid UnoCard, and declaredColor must be valid (0-3)
    // Postcondition: Submits the specified card for the player, validates rules, and updates game state
    void submitPlayerCard(const std::string& pid, const UnoCard& card, int declaredColor);
};

#endif // GAME_HPP