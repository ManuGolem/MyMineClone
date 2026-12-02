#include "../include/FontShader.h"
void FontShader::loadFont(std::string path, int size) {
    if (fontBase) {
        TTF_CloseFont(fontBase);
    }
    fontBase = TTF_OpenFont(path.c_str(), size);
}
FontShader::FontShader() {
    loadFont("../assets/fonts/CommitMono-400-Regular.otf", 24);
}
void FontShader::drawText(std::string text, glm::ivec2 position, SDL_Color color, int fontSize) {
}
