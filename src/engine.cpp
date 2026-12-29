#include "engine.h"
#include <algorithm>
#include <random>
#include "card/cardRenderer.h"
#include <filesystem>
#include <fstream>

enum state {start, play, over};
state screen;

// Colors
color originalFill, hoverFill, pressFill;

Turn currentTurn = Turn::User;
std::istream& operator>>(std::istream& in, CardColor& color);


Engine::Engine() : keys() {
    this->initCardImages();
    this->initWindow();
    this->initShaders();
    this->initShapes();

    originalFill = {1, 0, 0, 1};
    hoverFill.vec = originalFill.vec + vec4{0.5, 0.5, 0.5, 0};
    pressFill.vec = originalFill.vec - vec4{0.5, 0.5, 0.5, 0};
}

Engine::~Engine() {}

void Engine::initCardImages() {

    Engine::cardImages = {
        {{CardColor::Red, CardType::Zero}, "res/images/Red_Zero.png"},
        {{CardColor::Red, CardType::One}, "res/images/Red_One.png"},
        {{CardColor::Red, CardType::Two}, "res/images/Red_Two.png"},
        {{CardColor::Red, CardType::Three}, "res/images/Red_Three.png"},
        {{CardColor::Red, CardType::Four}, "res/images/Red_Four.png"},
        {{CardColor::Red, CardType::Five}, "res/images/Red_Five.png"},
        {{CardColor::Red, CardType::Six}, "res/images/Red_Six.png"},
        {{CardColor::Red, CardType::Seven}, "res/images/Red_Seven.png"},
        {{CardColor::Red, CardType::Eight}, "res/images/Red_Eight.png"},
        {{CardColor::Red, CardType::Nine}, "res/images/Red_Nine.png"},
        {{CardColor::Red, CardType::Reverse}, "res/images/Red_Reverse.png"},
        {{CardColor::Red, CardType::Skip}, "res/images/Red_Skip.png"},
        {{CardColor::Red, CardType::DrawTwo}, "res/images/Red_DrawTwo.png"},
        {{CardColor::Green, CardType::Zero}, "res/images/Green_Zero.png"},
        {{CardColor::Green, CardType::One}, "res/images/Green_One.png"},
        {{CardColor::Green, CardType::Two}, "res/images/Green_Two.png"},
        {{CardColor::Green, CardType::Three}, "res/images/Green_Three.png"},
        {{CardColor::Green, CardType::Four}, "res/images/Green_Four.png"},
        {{CardColor::Green, CardType::Five}, "res/images/Green_Five.png"},
        {{CardColor::Green, CardType::Six}, "res/images/Green_Six.png"},
        {{CardColor::Green, CardType::Seven}, "res/images/Green_Seven.png"},
        {{CardColor::Green, CardType::Eight}, "res/images/Green_Eight.png"},
        {{CardColor::Green, CardType::Nine}, "res/images/Green_Nine.png"},
        {{CardColor::Green, CardType::Reverse}, "res/images/Green_Reverse.png"},
        {{CardColor::Green, CardType::Skip}, "res/images/Green_Skip.png"},
        {{CardColor::Green, CardType::DrawTwo}, "res/images/Green_DrawTwo.png"},
        {{CardColor::Yellow, CardType::Zero}, "res/images/Yellow_Zero.png"},
        {{CardColor::Yellow, CardType::One}, "res/images/Yellow_One.png"},
        {{CardColor::Yellow, CardType::Two}, "res/images/Yellow_Two.png"},
        {{CardColor::Yellow, CardType::Three}, "res/images/Yellow_Three.png"},
        {{CardColor::Yellow, CardType::Four}, "res/images/Yellow_Four.png"},
        {{CardColor::Yellow, CardType::Five}, "res/images/Yellow_Five.png"},
        {{CardColor::Yellow, CardType::Six}, "res/images/Yellow_Six.png"},
        {{CardColor::Yellow, CardType::Seven}, "res/images/Yellow_Seven.png"},
        {{CardColor::Yellow, CardType::Eight}, "res/images/Yellow_Eight.png"},
        {{CardColor::Yellow, CardType::Nine}, "res/images/Yellow_Nine.png"},
        {{CardColor::Yellow, CardType::Reverse}, "res/images/Yellow_Reverse.png"},
        {{CardColor::Yellow, CardType::Skip}, "res/images/Yellow_Skip.png"},
        {{CardColor::Yellow, CardType::DrawTwo}, "res/images/Yellow_DrawTwo.png"},
        {{CardColor::Blue, CardType::Zero}, "res/images/Blue_Zero.png"},
        {{CardColor::Blue, CardType::One}, "res/images/Blue_One.png"},
        {{CardColor::Blue, CardType::Two}, "res/images/Blue_Two.png"},
        {{CardColor::Blue, CardType::Three}, "res/images/Blue_Three.png"},
        {{CardColor::Blue, CardType::Four}, "res/images/Blue_Four.png"},
        {{CardColor::Blue, CardType::Five}, "res/images/Blue_Five.png"},
        {{CardColor::Blue, CardType::Six}, "res/images/Blue_Six.png"},
        {{CardColor::Blue, CardType::Seven}, "res/images/Blue_Seven.png"},
        {{CardColor::Blue, CardType::Eight}, "res/images/Blue_Eight.png"},
        {{CardColor::Blue, CardType::Nine}, "res/images/Blue_Nine.png"},
        {{CardColor::Blue, CardType::Reverse}, "res/images/Blue_Reverse.png"},
        {{CardColor::Blue, CardType::Skip}, "res/images/Blue_Skip.png"},
        {{CardColor::Blue, CardType::DrawTwo}, "res/images/Blue_DrawTwo.png"},
        {{CardColor::Wild, CardType::Wild}, "res/images/Wild_Wild.png"},
        {{CardColor::Wild, CardType::WildDrawFour}, "res/images/Wild_WildDrawFour.png"}
    };
}
unsigned int Engine::initWindow(bool debug) {
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_FALSE);
#endif
    glfwWindowHint(GLFW_RESIZABLE, false);

    window = glfwCreateWindow(width, height, "engine", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    // OpenGL configuration
    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glfwSwapInterval(1);

    return 0;
}
std::string fontPath = "../res/fonts/MxPlus_IBM_BIOS.ttf";
void Engine::initShaders() {
    // load shader manager
    shaderManager = make_unique<ShaderManager>();

    // Load shader into shader manager and retrieve it
    shapeShader = this->shaderManager->loadShader((std::string(PROJECT_SOURCE_DIR) + "/res/shaders/shape.vert").c_str(), (std::string(PROJECT_SOURCE_DIR) + "/res/shaders/shape.frag").c_str(),  nullptr, "shape");

    // Configure text shader and renderer
    textShader = shaderManager->loadShader((std::string(PROJECT_SOURCE_DIR) + "/res/shaders/text.vert").c_str(), (std::string(PROJECT_SOURCE_DIR) + "/res/shaders/text.frag").c_str(), nullptr, "text");
    fontRenderer = make_unique<FontRenderer>(shaderManager->getShader("text"), (std::string(PROJECT_SOURCE_DIR) +"/res/fonts/MxPlus_IBM_BIOS.ttf").c_str(), 24);
    cardShader = shaderManager->loadShader(
        (std::string(PROJECT_SOURCE_DIR) + "/res/shaders/card.vert").c_str(),
        (std::string(PROJECT_SOURCE_DIR) + "/res/shaders/card.frag").c_str(),
        nullptr, "card"
    );
    cardRenderer = make_unique<CardRenderer>(cardShader, 1);
    cardRenderer->initTextures(Engine::cardImages);

    // Set uniforms
    textShader.setVector2f("vertex", vec4(100, 100, .5, .5));
    shapeShader.use();
    shapeShader.setMatrix4("projection", this->PROJECTION);
}

void Engine::initShapes() {
    drawButton = make_unique<Rect>(shapeShader, vec2{width/2,height/2}, vec2{100, 50}, color{1, 0, 0, 1});
    redButton = make_unique<Rect>(shapeShader, vec2{width/2 - 300,height/2+50}, vec2{50, 50}, color{1, 0, 0, 1});
    blueButton = make_unique<Rect>(shapeShader, vec2{width/2 - 250,height/2+50}, vec2{50, 50}, color{0, 0, 1, 1});
    greenButton = make_unique<Rect>(shapeShader, vec2{width/2 - 300,height/2}, vec2{50, 50}, color{0, 1, 0, 1});
    yellowButton = make_unique<Rect>(shapeShader, vec2{width/2 - 250,height/2}, vec2{50, 50}, color{1, 1, 0, 1});
    ColorBtn = make_unique<Rect>(shapeShader, vec2{width-30,height/2+50}, vec2{100, 50}, color{1, 0, 0, 1});
}

void Engine::processInput() {
    glfwPollEvents();

    // Set keys to true if pressed, false if released
    for (int key = 0; key < 1024; ++key) {
        if (glfwGetKey(window, key) == GLFW_PRESS)
            keys[key] = true;
        else if (glfwGetKey(window, key) == GLFW_RELEASE)
            keys[key] = false;
    }

    // Close window if escape key is pressed
    if (keys[GLFW_KEY_ESCAPE])
        glfwSetWindowShouldClose(window, true);

    // Mouse position saved to check for collisions
    glfwGetCursorPos(window, &MouseX, &MouseY);

    if (screen == start && glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        screen = play;
        startGame();
    }


    // Mouse position is inverted because the origin of the window is in the top left corner
    MouseY = height - MouseY; // Invert y-axis of mouse position
    bool buttonOverlapsMouse = drawButton->isOverlapping(vec2(MouseX, MouseY));
    bool mousePressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    if (screen == play) {
        if (currentTurn == Turn::Computer) {
            computerTurn();
        }
        else if (currentTurn == Turn::User) {
            userTurn();
            if (currentTurn == Turn::User) {
                if (mousePressedLastFrame && mousePressed == false) {

                    if (userWild) {
                            if (MouseX >= redButton->getLeft() &&
                                MouseX <= redButton->getRight() &&
                                MouseY >= redButton->getBottom() &&
                                MouseY <= redButton->getTop()) {
                                setNewColor(CardColor::Red);
                                userWild = false;
                                currentTurn = Turn::Computer;
                                return;
                                }
                            if (MouseX >= blueButton->getLeft() &&
                                MouseX <= blueButton->getRight() &&
                                MouseY >= blueButton->getBottom() &&
                                MouseY <= blueButton->getTop()) {
                                setNewColor(CardColor::Blue);
                                userWild = false;
                                currentTurn = Turn::Computer;
                                return;
                                }
                            if (MouseX >= yellowButton->getLeft() &&
                                    MouseX <= yellowButton->getRight() &&
                                    MouseY >= yellowButton->getBottom() &&
                                    MouseY <= yellowButton->getTop()) {
                                setNewColor(CardColor::Yellow);
                                userWild = false;
                                currentTurn = Turn::Computer;
                                return;
                                    }
                            if (MouseX >= greenButton->getLeft() &&
                                    MouseX <= greenButton->getRight() &&
                                    MouseY >= greenButton->getBottom() &&
                                    MouseY <= greenButton->getTop()) {
                                setNewColor(CardColor::Green);
                                userWild = false;
                                currentTurn = Turn::Computer;
                                return;
                                    }
                        }
                    if (MouseX >= drawButton->getLeft() &&
                    MouseX <= drawButton->getRight() &&
                    MouseY >= drawButton->getBottom() &&
                    MouseY <= drawButton->getTop()) {
                        userDraw();
                    }

                    else {
                        int clickedCard = getClickedCard();
                        if (clickedCard != -1) {
                            playCard(clickedCard);

                        }
                    }
                }
            }

                    }
                // End game if user or computer runs out of cards
                if (user_cards.empty() || computer_cards.empty()) {
                    screen = over;
                }
                if (buttonOverlapsMouse && mousePressed == false) {
                    drawButton->setColor(hoverFill);
                }
                else {
                    drawButton->setColor(pressFill);
                }
            }
            if (screen == play && mousePressed == false && buttonOverlapsMouse == false) {
                drawButton->setColor(originalFill);
            }
            if (screen == play && deck.empty()) {
                reshuffleDeck();
            }

            // Save mousePressed for next frame
            mousePressedLastFrame = mousePressed;

        }

void Engine::update() {
    // Calculate delta time
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    if (userUno || computerUno) {
        unoTimer += deltaTime;

        if (unoTimer >= 1.0f) {
            userUno = false;
            computerUno = false;
            unoTimer = 0.0f;
        }
    }

}

void Engine::render() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Set background color
    glClear(GL_COLOR_BUFFER_BIT);

    // Set shader to draw shapes
    shapeShader.use();

    // Render differently depending on screen
    switch (screen) {
        case start: {
            string message = "Press s to start";
            this->fontRenderer->renderText(message, width/2 - (12 * message.length()), height/2, projection, 1, vec3{1, 1, 1});
            break;
        }
        case play: {
            shapeShader.use();

            // draws draw button
            drawButton->setUniforms();
            drawButton->draw();

            if (!deck.empty()) {
                std::vector<Card> deckCard = { deck.back()};
                cardRenderer->renderCard(
                       deckCard,
                        width / 2.0f - 200.0f,
                       height / 2.0f - 50.0f,
                       this->PROJECTION,
                       1.0f,
                       true,
                       width,
                       false
                   );
            }


            if (!discard_pile.empty()) {
                std::vector<Card> topCard = { discard_pile.back() };

                cardRenderer->renderCard(
                    topCard,
                     width / 2.0f + 150.0f,
                    height / 2.0f - 50.0f,
                    this->PROJECTION,
                    1.0f,
                    false,
                    width,
                    false
                );
            }



            // Render font on top of draw button
            fontRenderer->renderText("Draw", drawButton->getPos().x - 30, drawButton->getPos().y - 5, projection, 0.5, vec3{1, 1, 1});
            fontRenderer->renderText(getActiveColor(activeColor), ColorBtn->getPos().x - 30, ColorBtn->getPos().y - 5, projection, 0.5, vec3{1, 1, 1});
            fontRenderer->renderText(getCurrentTurn(currentTurn), ColorBtn->getPos().x - 40, ColorBtn->getPos().y - 15, projection, 0.5, vec3{1, 1, 1});

            // Computer cards (face down)
            cardRenderer->renderCard(computer_cards,100.0f,400.0f,this->PROJECTION,1.0f,true, width, true);

            // User cards (face up)
            cardRenderer->renderCard(user_cards,100.0f,100.0f,this->PROJECTION,1.0f,false, width, true);
            if (userWild) {
                // set color buttons and draw
                shapeShader.use();
                redButton->setUniforms();
                redButton->draw();
                blueButton->setUniforms();
                blueButton->draw();
                greenButton->setUniforms();
                greenButton->draw();
                yellowButton->setUniforms();
                yellowButton->draw();
            }
            if (userUno) {
                fontRenderer->renderText("UNO!",
                    drawButton->getPos().x - 45,
                    drawButton->getPos().y - 200,
                    projection, 1.0, vec3{1.0f, 0.0f, 0.0f});
            }

            if (computerUno) {
                fontRenderer->renderText("UNO!",
                    drawButton->getPos().x - 45,
                    drawButton->getPos().y + 200,
                    projection, 1.0, vec3{1.0f, 0.0f, 0.0f});
            }


            break;
        }
        case over: {
            string message1 = "You win!";
            string message2 = "Computer Wins!";
            if (user_cards.empty()) {
                this->fontRenderer->renderText(message1, width/2 - (12 * message1.length()), height/2, projection, 1, vec3{1, 1, 1});
                break;
            }
            else if (computer_cards.empty()) {
                this->fontRenderer->renderText(message2, width/2 - (12 * message2.length()), height/2, projection, 1, vec3{1, 1, 1});
                break;
            }

        }
    }

    glfwSwapBuffers(window);
}
string Engine::getActiveColor(CardColor activeColor) {
        switch (activeColor) {
            case CardColor::Red: {
                return "red";
            }

            case CardColor::Green: {
                return "green";
            }
            case CardColor::Blue: {
                return "blue";
            }
            case CardColor::Yellow: {
                return "yellow";
            }
            case CardColor::Wild: {
                return "wild";
            }

        }
    }

void Engine::reshuffleDeck() {
    Card topCard = discard_pile.back();
    discard_pile.pop_back();
    std::cout << "Reshuffling Deck" << std::endl;

    for (int i = discard_pile.size(); i > 0; i--) {
        deck.push_back(discard_pile[i]);
        discard_pile.pop_back();
    }
    shuffleDeck();

    discard_pile.push_back(topCard);
}
bool Engine::isValidPlay(const Card& card)
{
    if (discard_pile.empty())
        return true;

    const Card& topCard = discard_pile.back();

    // Wild cards can always be played
    if (card.getColor() == CardColor::Wild) {
        return true;
    }

    // Match color or card type
    else if (card.getColor() == topCard.getColor() ||
           card.getType() == topCard.getType()) {
        return true;
    }
    else if (topCard.getColor() == CardColor::Wild) {
        return card.getColor() == activeColor;
        }
    }

void Engine::dealCards() {
    // Deal 7 cards to user
    for (int i = 0; i < 7 && !deck.empty(); i++)
    {
        user_cards.push_back(deck.back());
        deck.pop_back();
    }
    // Deal 7 cards to the computer
    for (int i = 0; i < 7 && !deck.empty(); i++) {
        computer_cards.push_back(deck.back());
        deck.pop_back();
    }
}
void Engine::userDraw() {

        Card new_card = deck.back();
        user_cards.push_back(new_card);

        deck.pop_back();

        std::cout << "User drew a card!" << std::endl;
        if (isValidPlay(new_card)) {
            playCard(user_cards.size()-1);
        }
        else {
            currentTurn = Turn::Computer;
        }

}
void Engine::computerDraw() {
    Card new_card = deck.back();
    computer_cards.push_back(new_card);
    deck.pop_back();

    std::cout << "Computer drew a card!" << std::endl;
    if (isValidPlay(new_card)) {
        playCard(computer_cards.size() - 1);
    }
    else {
        currentTurn = Turn::User;
    }
    }


void Engine::populateDeck() {
    for (const auto& [cardType, imagePath] : cardImages) {
        if (cardType.second == CardType::Zero) {
            // 1 copy of Zero (4 total)
            deck.emplace_back(shapeShader, glm::vec2(0, 0),
                      glm::vec2(100, 150),
                      cardType.first, cardType.second);
        }
        else if (cardType.first== CardColor::Wild) {
            // 4 copies of Wild and Wild Draw Four (8 total)
            for (int i = 0; i < 4; ++i) {
                deck.emplace_back(shapeShader, glm::vec2(0, 0),
                       glm::vec2(100, 150),
                       cardType.first, cardType.second);
            }
        }
        else {
            // 2 copies of 1-9, Skip, Reverse, and Draw Two (96 total)
            for (int i = 0; i < 2; ++i) {
                deck.emplace_back(shapeShader, glm::vec2(0, 0),
                      glm::vec2(100, 150),
                      cardType.first, cardType.second);
            }
        }

    }
}

void Engine::shuffleDeck() {
    std::random_device rd;
    std::mt19937 rng(rd());

    std::vector<size_t> indices(deck.size());

    std::iota(indices.begin(), indices.end(), 0);

    std::shuffle(indices.begin(), indices.end(), rng);

    std::vector<Card> shuffledDeck;
    shuffledDeck.reserve(deck.size());

    for (size_t i : indices) {
        shuffledDeck.push_back(deck[i]);
    }

    deck = std::move(shuffledDeck);
}
void Engine::renderUserCards() {
    cardRenderer->renderUserCards(user_cards);
}
void Engine::renderComputerCards() {
    cardRenderer->renderComputerCards(computer_cards);
}
void Engine::startGame()
{
    deck.clear();
    user_cards.clear();
    computer_cards.clear();
    discard_pile.clear();

    populateDeck();
    shuffleDeck();
    dealCards();

    if (!deck.empty()) {
        while (true) {
            if (deck.back().getType() != CardType::Skip && deck.back().getType() != CardType::Reverse
        && deck.back().getType() != CardType::DrawTwo && deck.back().getType() != CardType::Wild
        && deck.back().getType() != CardType::WildDrawFour) {
                discard_pile.push_back(deck.back());
                deck.pop_back();
                activeColor = discard_pile.back().getColor();
                break;
            }
            else {
                shuffleDeck();
            }
        }

    }
}
void Engine::playCard(int cardIndex)
{
    if (currentTurn == Turn::User) {

        if (cardIndex < 0 || cardIndex >= user_cards.size()) {
            return;
        }

        Card selectedCard = user_cards[cardIndex];

        if (!isValidPlay(selectedCard)) {
            std::cout << "Invalid card!" << std::endl;
            return;
        }

        // Add card to discard pile
        discard_pile.push_back(selectedCard);
        // Remove card from player's hand
        user_cards.erase(user_cards.begin() + cardIndex);

        //std::cout << "Number of cards left in deck: " << deck.size() << std::endl;
        std::cout << "User Played " << getStringType(selectedCard.getType()) << std::endl;

        if (selectedCard.getType() == CardType::Wild || selectedCard.getType() == CardType::WildDrawFour || selectedCard.getType() == CardType::Skip || selectedCard.getType() == CardType::Reverse) {
            nullCard = false;
        }
        if (user_cards.size() == 1 && !userUno) {
            userUno = true;
            unoTimer = 0.0f;
        }
        if (selectedCard.getType() == CardType::Wild || selectedCard.getType() == CardType::WildDrawFour) {
            userWild = true;
            return;
        }

        if (selectedCard.getType() != CardType::Wild && selectedCard.getType() != CardType::WildDrawFour) {
            activeColor = selectedCard.getColor();
            currentTurn = Turn::Computer;
        }

    }

    else {
        if (cardIndex < 0 || cardIndex >= computer_cards.size()) {
            return;
        }
        Card selectedCard = computer_cards[cardIndex];

        if (!isValidPlay(selectedCard)) {
            std::cout << "Invalid card!" << std::endl;
            return;
        }

        // Add card to discard pile
        discard_pile.push_back(selectedCard);
        if (selectedCard.getType() == CardType::Wild || selectedCard.getType() == CardType::WildDrawFour) {
            wildCard();
        }
        if (selectedCard.getType() == CardType::Wild || selectedCard.getType() == CardType::WildDrawFour || selectedCard.getType() == CardType::Skip || selectedCard.getType() == CardType::Reverse) {
            nullCard = false;
        }
        if (selectedCard.getColor() != CardColor::Wild) {
            activeColor = selectedCard.getColor();
        }

        // Remove card from player's hand
        computer_cards.erase(computer_cards.begin() + cardIndex);

        //std::cout << "Number of cards left in deck: " << deck.size() << std::endl;
        std::cout << " Computer played " << getStringType(selectedCard.getType()) << std::endl;

        if (computer_cards.size() == 1 && !computerUno) {
            computerUno = true;
            unoTimer = 0.0f;
        }
        currentTurn = Turn::User;
    }
}

void Engine::userTurn() {
    if (userWild) {
        return;
    }
    if (discard_pile.back().getType() == CardType::Skip && nullCard == false) {
        nullCard = true;
        currentTurn = Turn::Computer;
        return;
    }
    if (discard_pile.back().getType() == CardType::DrawTwo && nullCard == false) {
        for (int i = 0; i < 2; ++i) {
            user_cards.push_back(deck.back());
            deck.pop_back();
        }
        nullCard = true;
        currentTurn = Turn::Computer;
        return;
    }
    if (discard_pile.back().getType() == CardType::WildDrawFour&& nullCard == false) {
        for (int i = 0; i < 4; ++i) {
            user_cards.push_back(deck.back());
            deck.pop_back();
        }
        nullCard = true;
        currentTurn = Turn::Computer;
    }
}

string Engine::getCurrentTurn(Turn currentTurn) {
    switch (currentTurn) {
        case Turn::User: {
            return "User";
        }
        case Turn::Computer: {
            return "Computer";
        }
    }
}

void Engine::computerTurn() {
    if (currentTurn != Turn::Computer) {
        return;
    }
    if (discard_pile.back().getType() == CardType::Skip && nullCard == false) {
        nullCard = true;
        currentTurn = Turn::User;
        return;
    }
    if (discard_pile.back().getType() == CardType::DrawTwo && nullCard == false) {
        for (int i = 0; i < 2; ++i) {
            computer_cards.push_back(deck.back());
            deck.pop_back();
        }
        nullCard = true;
        currentTurn = Turn::User;
        return;
    }
    if (discard_pile.back().getType() == CardType::WildDrawFour && nullCard == false) {
        for (int i = 0; i < 4; ++i) {
            computer_cards.push_back(deck.back());
            deck.pop_back();
        }
        nullCard = true;
        currentTurn = Turn::User;
        return;
    }

        bool hasValidCard = false;
        for (int i = 0; i < computer_cards.size(); ++i) {
                if (isValidPlay(computer_cards[i]) && computer_cards[i].getColor() != CardColor::Wild) {
                    playCard(i);
                    hasValidCard = true;
                    break;
                }
                if  (isValidPlay(computer_cards[i])) {
                    playCard(i);
                    hasValidCard = true;
                    break;
                }
            }
        if (!hasValidCard) {
            computerDraw();
        }

        }

int Engine::getClickedCard()
{
    if (user_cards.empty())
        return -1;

    float margin = 50.0f;
    float availableWidth = width - 2 * margin;

    float cardWidth = std::min(
        100.0f,
        availableWidth / user_cards.size()
    );

    float cardHeight = 150.0f * (cardWidth / 100.0f);

    float spacing = 15.0f;

    if (user_cards.size() > 1) {
        spacing = std::min(
            15.0f,
            (availableWidth - cardWidth) / (user_cards.size() - 1)
                - cardWidth
        );
    }

    float totalWidth = cardWidth +
        (user_cards.size() - 1) * (cardWidth + spacing);

    float startX = (width - totalWidth) / 2.0f;

    for (int i = 0; i < user_cards.size(); i++) {

        float cardX = startX + i * (cardWidth + spacing);

        if (MouseX >= cardX &&
            MouseX <= cardX + cardWidth &&
            MouseY >= 100.0f &&
            MouseY <= 100.0f + cardHeight) {

            return i;
            }
    }

    return -1;
}
void Engine::wildCard() {
    if (currentTurn == Turn::Computer) {
        int countRed = 0;
        int countGreen = 0;
        int countBlue = 0;
        int countYellow = 0;
        for (Card card : computer_cards) {
            if (card.getColor() == CardColor::Red) {
                countRed++;
            }
            else if (card.getColor() == CardColor::Green) {
                countGreen++;
            }
            else if (card.getColor() == CardColor::Blue) {
                countBlue++;
            }
            else if (card.getColor() == CardColor::Yellow) {
                countYellow++;
            }
        }
        int maxCount = std::max({countRed, countGreen, countYellow, countBlue});

        if (countRed == maxCount) {
            setNewColor(CardColor::Red);
        }
        else if (countYellow == maxCount) {
            setNewColor(CardColor::Yellow);
        }
        else if (countBlue == maxCount) {
            setNewColor(CardColor::Blue);
        }
        else {
            setNewColor(CardColor::Green);
        }
    }
}

void Engine::setNewColor(CardColor color) {
    activeColor = color;
}

string Engine::getStringType(CardType type) {
    switch (type) {
        case CardType::Zero: {
            return "Zero";
        }
        case CardType::One: {
            return "One";
        }
        case CardType::Two: {
            return "Two";
        }
        case CardType::Three: {
            return "Three";
        }
        case CardType::Four: {
            return "Four";
        }
        case CardType::Five: {
            return "Five";
        }
        case CardType::Six: {
            return "Six";
        }
        case CardType::Seven: {
            return "Seven";
        }
        case CardType::Eight: {
            return "Eight";
        }
        case CardType::Nine: {
            return "Nine";
        }
        case CardType::Skip: {
            return "Skip";
        }
        case CardType::Reverse: {
            return "Reverse";
        }
        case CardType::DrawTwo: {
            return "DrawTwo";
        }
        case CardType::Wild: {
            return "Wild";
        }
        case CardType::WildDrawFour: {
            return "Wild Draw FOur";
        }
    }
}
bool Engine::shouldClose() {
    return glfwWindowShouldClose(window);
}

GLenum Engine::glCheckError_(const char *file, int line) {
    GLenum errorCode;
    while ((errorCode = glGetError()) != GL_NO_ERROR) {
        string error;
        switch (errorCode) {
            case GL_INVALID_ENUM:                  error = "INVALID_ENUM"; break;
            case GL_INVALID_VALUE:                 error = "INVALID_VALUE"; break;
            case GL_INVALID_OPERATION:             error = "INVALID_OPERATION"; break;
            case GL_STACK_OVERFLOW:                error = "STACK_OVERFLOW"; break;
            case GL_STACK_UNDERFLOW:               error = "STACK_UNDERFLOW"; break;
            case GL_OUT_OF_MEMORY:                 error = "OUT_OF_MEMORY"; break;
            case GL_INVALID_FRAMEBUFFER_OPERATION: error = "INVALID_FRAMEBUFFER_OPERATION"; break;
        }
        cout << error << " | " << file << " (" << line << ")" << endl;
    }
    return errorCode;
}