//
// Created by Carly Wohlrab on 11/12/26.
//

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <ostream>
#include <tuple>
#include "glm/glm.hpp"
#include "../shader/shader.h"
#include "../util/color.h"
#include "rect.h"


using std::vector, glm::vec2, glm::vec3, glm::vec4, glm::mat4, glm::translate, glm::scale;


#ifndef CONFETTI_BUTTON_CARD_H
#define CONFETTI_BUTTON_CARD_H

enum class CardColor { Red, Yellow, Green, Blue, Wild };
enum class CardType { Zero, One, Two, Three, Four, Five, Six, Seven, Eight, Nine, Skip, Reverse, DrawTwo, Wild, WildDrawFour };

class Card : public Rect {
public:
    CardColor color;
    CardType type;

    Card(Shader& shader, vec2 pos, vec2 size, CardColor c, CardType t)
        : Rect(shader, pos, size, {0,0,0,0}) {
        this->color = c;
        this->type = t;
    }

    /*Card& operator=(const Card& other)
    {
        if (this == &other)
            return *this;

        Rect::operator=(other);

        color = other.color;
        type = other.type;

        return *this;
    }*/

    CardColor getColor() const;
    CardType getType() const;
    void draw(unsigned int textureID) const;

    bool operator<(const Card& other) const {
        {
            if (color != other.color)
                return color < other.color;

            return type < other.type;
        }
    }

    bool operator==(const Card& other) const {
        return color == other.color && type == other.type;
    }


};


#endif //CONFETTI_BUTTON_CARD_H