#ifndef UNOCARD_HPP
#define UNOCARD_HPP

#include <ostream>

class UnoCard{
private:
    int colourVal;
    int value;
public:
    //Precondition: None.
    //Postcondition: Initializes colourVal and value to 0, creating a Blue 0 card.
    UnoCard();

    //Precondition: None.
    //Postcondition: Initializes colourVal to c and value to v.
    UnoCard(int c, int v);

    //Precondition: None.
    //Postcondition: Returns the colourVal of the card without modifying the card.
    int getColour() const;

    //Precondition: None.
    //Postcondition: Sets colourVal to c without modifying value.
    void setColour(const int c);

    //Precondition: None.
    //Postcondition: Returns the value of the card without modifying the card.
    int getValue() const;

    //Precondition: None.
    //Postcondition: Sets value to v without modifying colourVal.
    void setValue(const int v);

    //Precondition: None.
    //Postcondition: Returns true if colourVal and value form a valid UNO card. 
    //               Otherwise, returns false.
    //               Does not modify the card.
    bool isValid() const;

    //Precondition: None.
    //Postcondition: Returns true if colourVal is between 0 and 3
    //               and value is between 0 and 12, or if
    //               colourVal is 4 and value is between 13 and 14.
    //               Otherwise, returns false.
    bool canPlayOn(const UnoCard& ctop, int activeColour) const;

    //Precondition: None.
    //Postcondition: Returns true if the card is valid and colourVal is 4. 
    //               Otherwise, returns false.
    //               Does not modify the card.
    bool isWild() const;

    //Precondition: outs is a usable output stream.
    //Postcondition: Outputs the colour of the card as a string.
    //               If the card is invalid, outputs an error message instead. 
    //               Does not modify the card.
    void printColour(std::ostream& outs) const;

    //Precondition: outs is a usable output stream.
    //Postcondition: Outputs the value of the card as a string.
    //               If the card is invalid, outputs an error message instead. 
    //               Does not modify the card.
    void printValue(std::ostream& outs) const;

};

#endif
