
#include "engine.h"

#include <iostream>
#include <filesystem>


int main(int argc, char *argv[]) {
    Engine engine;
    std::filesystem::current_path(std::string(PROJECT_SOURCE_DIR) + "/cmake-build-debug");

    while (!engine.shouldClose()) {
        engine.processInput();
        engine.update();
        engine.render();
    }

    glfwTerminate();
    return 0;
}
