#pragma once
#include "glad.h"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_ttf.h>
#include <glm/ext/vector_int2.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <vector>
struct CachedText {
    GLuint textureID;
    int width;
    int height;
};
using namespace std;
class UIShader {
  private:
    // Shader para lineas
    unsigned int shaderProgram;
    unsigned int modelLoc, viewLoc, projLoc;
    unsigned int colorLoc;
    static unsigned int linesVAO;
    static unsigned int linesVBO;
    // Shader para UI
    unsigned int uiShaderProgram;
    unsigned int uiModelLoc, uiViewLoc, uiProjLoc;
    unsigned int uiTextureLoc, uiColorLoc;
    unsigned int uiVAO, uiVBO, uiEBO;
    // Fuente
    TTF_Font* fontBase = nullptr;
    void loadFont(string path, int size);
    unordered_map<string, CachedText> textCache;
    // Textura de la hotbar
    unsigned int hotbarTextureID;
    unsigned int selectorTextureID;
    // Texturas Icono
    unordered_map<int, unsigned int> iconTexturesID;
    // Textura creativeInventory
    unsigned int tabItemsTextureID;
    unsigned int tabItemSearchTextureID;
    unsigned int tabCreativeInventoryTextureID;
    unsigned int tabTopUnselectedTextureID;
    unsigned int tabBotUnselectedTextureID;
    unsigned int tabBotSelectedMidTextureID;
    unsigned int tabBotSelectedLeftTextureID;
    unsigned int tabBotSelectedRightTextureID;
    unsigned int tabTopSelectedRightTextureID;
    unsigned int tabTopSelectedLeftTextureID;
    unsigned int tabTopSelectedMidTextureID;
    unsigned int scrollerTextureID;

    //
    int alturaVieja = 0;

  public:
    UIShader();
    void setModelMatrix(const float* matrix) {
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, matrix);
    }

    void setViewMatrix(const float* matrix) {
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, matrix);
    }

    void setProjectionMatrix(const float* matrix) {
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, matrix);
    }
    void drawDebugAxes(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition);
    void drawChunk(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition);
    void drawDebugMenu(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition);
    void drawOutline(int x, int y, int z, const glm::mat4& view, const glm::mat4& projection);
    void drawCrosshair(int screenWidth, int screenHeight, int size = 10, float r = 1.0f, float g = 1.0f, float b = 1.0f);
    void drawHotbar(int windowWidth, int windowHeight, int hotbarNumSelected, vector<int> blockTypes);
    void drawBlockClicked(int type, float posX, float posY, int width, int height);
    void drawText(std::string text, glm::ivec2 position, int windowWidth, int windowHeight, SDL_Color textColor, int fontSize);
    void drawCreativeInventory(int windowWidth, int windowHeight, vector<int> itemsInInventory, int tabTopSelected, vector<int> blocksInHotbar, int scrollInv,
                               int cantMaxScroll);
    void loadTexture(const string& path, unsigned int& textureID);
    void setColor(float r, float g, float b) {
        glUniform3f(colorLoc, r, g, b);
    }
    unsigned int getProgram() const {
        return shaderProgram;
    }
    ~UIShader();
};
