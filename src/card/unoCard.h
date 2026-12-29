//
// Created by Carly Wohlrab on 11/17/26.
//

#ifndef UNOCARD_H
#define UNOCARD_H

#include "../shapes/Card.h"

class unoCard {
private:
    unsigned int textureID;
    std::string imagePath;
public:
    unoCard();
    unoCard(const std::string& path);

    // getters
    unsigned int getID() const;

};


#endif //CONFETTI_BUTTON_UNOCARD_H