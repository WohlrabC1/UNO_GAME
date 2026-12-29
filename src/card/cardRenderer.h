//
// Created by Carly Wohlrab on 11/17/26.
//

#ifndef CONFETTI_BUTTON_CARDRENDERER_H
#define CONFETTI_BUTTON_CARDRENDERER_H

#include "../shader/shaderManager.h"
#include "../shader/shader.h"
#include "unoCard.h"
#include "../engine.h"

class CardRenderer {
    public:
        CardRenderer(Shader& shader, int imageSize);
        ~CardRenderer();

        void initTextures(const std::map<std::pair<CardColor, CardType>, std::string>& cardImages);
        void renderCard(const std::vector<Card>& cards,float x,float y,const glm::mat4 projection,float scale,bool showBack, float screenWidth, bool hand);
        void renderUserCards(const std::vector<Card>& cards);
        void renderComputerCards(const std::vector<Card>& cards);

        unoCard cardBackTexture;
    private:
    /**
         * @brief The shader to use
         */
    Shader shader;

    /**
     * @brief The VAO and VBO associated with the font renderer
     */
    GLuint VAO, VBO;

    std::vector<Card> user_cards;
    std::map<Card, unoCard> cardTextures;


    /**
     * @brief Initializes and configures the buffer and vertex attributes
     */
    void initRenderData();
    std::string getCardImagePath(const Card& card);
    void initTextures(const std::map<Card, std::string>& cardImages);
    };


#endif //CONFETTI_BUTTON_CARDRENDERER_H