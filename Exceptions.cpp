#include <iostream>
#include <string>
#include <vector>
#include "unoCard.hpp"
#include "unoDeck.hpp"
#include "Game.hpp"
#include "Exceptions.hpp"

// 0 = Blue, 1 = Yellow, 2 = Green, 3 = Red, 4 = Colourless (Wild)
constexpr int COLOUR_BLUE = 0;
constexpr int COLOUR_YELLOW = 1;
constexpr int COLOUR_GREEN = 2;
constexpr int COLOUR_RED = 3;
constexpr int COLOUR_WILD = 4;

class GameStage {
public:
    void setPlayerName(const std::string& pid) {
        std::cout << "[GameStage] Current player: " << pid << "\n";
    }

    void setTopCardIcon(const UnoCard& topCard) {
        std::cout << "[GameStage] Top card updated -> ";
        topCard.printColour(std::cout);
        topCard.printValue(std::cout);
    }
};

class PopUp {
public:
    Game* game = nullptr;
    GameStage* gameStage = nullptr;
    int declaredColor = -1;
    bool visible = true;

    PopUp(Game* g, GameStage* stage) : game(g), gameStage(stage) {}

    void dispose() {
        visible = false;
        std::cout << "[PopUp] Disposed\n";
    }
};

class PickColorFrame {
private:
    int wildColor_ = -1;
    bool allow_ = false;
    PopUp* popUp_ = nullptr;
    bool visible_ = false;
    bool resizable_ = false;

    static std::string colourToLabel(int colourCode) {
        switch (colourCode) {
            case COLOUR_BLUE:   return "Blue";
            case COLOUR_YELLOW: return "Yellow";
            case COLOUR_GREEN:  return "Green";
            case COLOUR_RED:    return "Red";
            case COLOUR_WILD:   return "Colourless";
            default:            return "Unknown";
        }
    }

public:
    PickColorFrame() = default;

    explicit PickColorFrame(PopUp* pop) : popUp_(pop) {}

    int chooseColor(const UnoCard& card) {
        if (card.isWild() || card.getColour() == COLOUR_WILD) {
            visible_ = true;
            resizable_ = false;
            std::cout << "[PickColorFrame] Pick the colour of your wild card (resizable=false)\n";
        }
        return card.getColour();
    }

    void onColorSelected(int chosenColour) {
        wildColor_ = chosenColour;
        std::cout << "[Message] The wild card colour is " << colourToLabel(chosenColour) << "\n";

        allow_ = true;
        dispose();

        if (popUp_ != nullptr) {
            popUp_->declaredColor = chosenColour;

            if (popUp_->game != nullptr) {
                popUp_->game->setCardColor(chosenColour);

                if (popUp_->gameStage != nullptr) {
                    popUp_->gameStage->setPlayerName(popUp_->game->getCurrentPlayerId());
                    popUp_->gameStage->setTopCardIcon(popUp_->game->getTopCard());
                }
            }

            popUp_->dispose();
        }
    }

    void onRedButtonClick()    { onColorSelected(COLOUR_RED); }
    void onBlueButtonClick()   { onColorSelected(COLOUR_BLUE); }
    void onGreenButtonClick()  { onColorSelected(COLOUR_GREEN); }
    void onYellowButtonClick() { onColorSelected(COLOUR_YELLOW); }

    bool isAllowed() const { return allow_; }
    int getWildColor() const { return wildColor_; }

    void dispose() {
        visible_ = false;
        std::cout << "[PickColorFrame] Disposed\n";
    }
};

class Menu {
public:
    void setVisible(bool visible) {
        if (visible) {
            std::cout << "[Menu] Main menu opened\n";
        }
    }
};

int main() {
    try {
        Menu menu;
        menu.setVisible(true);

        std::vector<std::string> players = {"P1", "P2"};
        Game game(players);
        GameStage stage;
        PopUp popUp(&game, &stage);
        PickColorFrame picker(&popUp);

        UnoCard wildCard(COLOUR_WILD, 13);
        picker.chooseColor(wildCard);
        picker.onBlueButtonClick();
    } catch (const InvalidPlayerTurnException& ex) {
        std::cerr << "Turn error (" << ex.getPlayerId() << "): " << ex.what() << "\n";
        return 1;
    } catch (const InvalidColorSubmissionException& ex) {
        std::cerr << "Colour error (expected " << ex.getExpected()
                  << ", got " << ex.getActual() << "): " << ex.what() << "\n";
        return 1;
    } catch (const InvalidValueSubmissionException& ex) {
        std::cerr << "Value error (expected " << ex.getExpected()
                  << ", got " << ex.getActual() << "): " << ex.what() << "\n";
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}