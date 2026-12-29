//
// Created by Carly Wohlrab on 11/17/26.
//
#define STB_IMAGE_IMPLEMENTATION
#include "../../stb_image.h"

#include "unoCard.h"

unoCard::unoCard() {
    this->textureID;
    this->imagePath;
}
unoCard::unoCard(const std::string& path) {
    this->textureID = 0;
    this->imagePath = path;

    int width, height, nrChannels;
    unsigned char* data = stbi_load(imagePath.c_str(), &width, &height, &nrChannels, 0);

    if (data) {
    // Determines PNG vs JPG
    GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
    // generate texture
    glGenTextures(1, &this->textureID);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, this->textureID);

        glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data
    );
        stbi_image_free(data);
    }

    else {
        std::cout << "Failed to load card image: " << imagePath << std::endl;
    }

    // set texture options
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

}


unsigned int unoCard::getID() const {
    return textureID;
}