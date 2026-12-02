#pragma once
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_ttf.h>
#include <glm/ext/vector_int2.hpp>
#include <string>
class FontShader {
  private:
    TTF_Font* fontBase;
    void loadFont(std::string path, int size);

  public:
    FontShader();
    ~FontShader();
    void drawText(std::string text, glm::ivec2 position, SDL_Color textColor, int fontSize);
};
