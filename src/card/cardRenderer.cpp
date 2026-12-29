//
// Created by Carly Wohlrab on 11/17/26.
//

#include "cardRenderer.h"


CardRenderer::CardRenderer(Shader& shader, int) {
    this->shader = shader;
    this->initRenderData();
}
CardRenderer::~CardRenderer() {

}
void CardRenderer::renderCard(
    const std::vector<Card>& cards,
    float x,
    float y,
    const glm::mat4 projection,
    float scale,
    bool showBack,
    float screenWidth, bool hand) {

    this->shader.use();

    glUniformMatrix4fv(
        glGetUniformLocation(this->shader.ID, "projection"),
        1,
        GL_FALSE,
        glm::value_ptr(projection)
    );

    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(this->VAO);

    if (cards.empty()) {
        return;
    }

    float baseWidth = 100.0f;
    float baseHeight = 150.0f;

    // Leave a margin on both sides of the screen
    float margin = 50.0f;
    float availableWidth = screenWidth - (2 * margin);

    // Calculate card width based on number of cards
    float cardWidth = std::min(
        baseWidth * scale,
        availableWidth / cards.size()
    );

    float cardHeight = baseHeight * (cardWidth / baseWidth);

    // Calculate spacing
    float spacing = 15.0f;

    if (cards.size() > 1) {
        spacing = std::min(
            15.0f,
            (availableWidth - cardWidth) / (cards.size() - 1)
                - cardWidth
        );
    }

    // Calculate total width and center the hand
    float totalWidth = cardWidth +
        (cards.size() - 1) * (cardWidth + spacing);

    if (hand) {
        x = (screenWidth - totalWidth) / 2.0f;
    }

    for (const Card& card : cards) {

        float vertices[6][4] = {
            { x,             y + cardHeight, 0.0f, 0.0f },
            { x,             y,              0.0f, 1.0f },
            { x + cardWidth, y,              1.0f, 1.0f },

            { x,             y + cardHeight, 0.0f, 0.0f },
            { x + cardWidth, y,              1.0f, 1.0f },
            { x + cardWidth, y + cardHeight, 1.0f, 0.0f }
        };

        glBindBuffer(GL_ARRAY_BUFFER, this->VBO);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            sizeof(vertices),
            vertices
        );

        unsigned int textureID;

        if (showBack) {
            textureID = cardBackTexture.getID();
        }
        else {
            textureID = cardTextures.at(card).getID();
        }

        glBindTexture(GL_TEXTURE_2D, textureID);

        glDrawArrays(GL_TRIANGLES, 0, 6);

        x += cardWidth + spacing;
    }

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void CardRenderer::initRenderData() {
    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);
    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

std::string getCardImagePath(const Card& card) {
    std::string color;
    std::string type;

    switch (card.getColor()) {
        case CardColor::Red:    color = "Red"; break;
        case CardColor::Yellow: color = "Yellow"; break;
        case CardColor::Green:  color = "Green"; break;
        case CardColor::Blue:   color = "Blue"; break;
        case CardColor::Wild:   color = "Wild"; break;
    }

    switch (card.getType()) {
        case CardType::Zero:         type = "Zero"; break;
        case CardType::One:          type = "One"; break;
        case CardType::Two:          type = "Two"; break;
        case CardType::Three:        type = "Three"; break;
        case CardType::Four:         type = "Four"; break;
        case CardType::Five:         type = "Five"; break;
        case CardType::Six:          type = "Six"; break;
        case CardType::Seven:        type = "Seven"; break;
        case CardType::Eight:        type = "Eight"; break;
        case CardType::Nine:         type = "Nine"; break;
        case CardType::Skip:         type = "Skip"; break;
        case CardType::Reverse:      type = "Reverse"; break;
        case CardType::DrawTwo:      type = "DrawTwo"; break;
        case CardType::Wild:         type = "Wild"; break;
        case CardType::WildDrawFour: type = "WildDrawFour"; break;
    }

    return std::string(PROJECT_SOURCE_DIR) + "res/images/" + color + "_" + type + ".png";
}
void CardRenderer::renderUserCards(
    const std::vector<Card>& user_cards) {

    float startX = 100.0f;
    float y = 100.0f;
    float spacing = 115.0f;

    for (int i = 0; i < user_cards.size(); i++) {

        // Make a temporary copy so we don't modify the actual hand
        Card card = user_cards[i];

        float x = startX + i * spacing;

        // Set the card's position
        card.setPos(glm::vec2(x, y));

        // Get the correct card texture
        const unoCard& texture = cardTextures.at(card);

        // Draw card
        card.setUniforms();
        card.draw(texture.getID());
    }
}
void CardRenderer::renderComputerCards(
    const std::vector<Card>& computer_cards) {

    float startX = 100.0f;
    float y = 600.0f;
    float spacing = 115.0f;

    for (int i = 0; i < computer_cards.size(); i++) {

        Card card = computer_cards[i];

        float x = startX + i * spacing;

        card.setPos(glm::vec2(x, y));
        //const unoCard& texture = cardTextures.at(card);
        card.setUniforms();
        //card.draw(texture.getID());


       card.draw(cardBackTexture.getID());
    }
}

void CardRenderer::initTextures(const std::map<std::pair<CardColor, CardType>, std::string>& cardImages) {
    for (const auto& [cardPair, path] : cardImages) {
        std::string fullPath = std::string(PROJECT_SOURCE_DIR) + "/" + path;
        Card cardKey(this->shader, vec2{0, 0}, vec2{0, 0}, cardPair.first, cardPair.second);
        cardTextures[cardKey] = unoCard(fullPath);
    }
    std::string backPath =
        std::string(PROJECT_SOURCE_DIR) + "/res/images/Card_Back.png";

    cardBackTexture = unoCard(backPath);
}
