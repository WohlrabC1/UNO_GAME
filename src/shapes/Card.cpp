//
// Created by Carly Wohlrab on 11/12/26.
//
#include "Card.h"

    CardColor Card::getColor() const {
        return color;
    }
    CardType Card::getType() const {
        return type;
    }
void Card::draw(unsigned int textureID) const {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);

        Rect::draw();
    }


std::istream& operator>>(std::istream& is, CardColor& color) {
        std::string input;
        if (is >> input) {
            if (input == "red" || input == "RED") {
                color = CardColor::Red;
            } else if (input == "blue" || input == "BLUE") {
                color = CardColor::Blue;
            } else if (input == "green" || input == "GREEN") {
                color = CardColor::Green;
            } else if (input == "yellow" || input == "YELLOW") {
                color = CardColor::Yellow;
            }
        } else {
            // Marks the stream as failed if the user typed an invalid color
            is.setstate(std::ios::failbit);
        }
        return is;
    }

/*
std::ostream& operator>>(ostream os, Card& card) {
        CardColor cardColor = card.getColor();
        CardType cardType = card.getType();
        os >> cardColor >> cardType;

    }*/

