#include "../include/UIShader.h"
#include "../include/blocksRegistry.h"
#include "../include/stb_image.h"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_ttf.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <iostream>
#include <string.h>
unsigned int UIShader::linesVAO = 0;
unsigned int UIShader::linesVBO = 0;

UIShader::UIShader() {
    // Este shader usa texturas (para componentes ui)
    const char* uiVertexSrc = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec2 aTexCoord;
    
    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    
    out vec2 TexCoord;
    
    void main() {
        gl_Position = projection * view * model * vec4(aPos, 1.0);
        TexCoord = aTexCoord;
    }
    )";

    const char* uiFragmentSrc = R"(
    #version 330 core
    out vec4 FragColor;
    
    in vec2 TexCoord;
    
    uniform sampler2D uiTexture;
    uniform vec4 color;
    
    void main() {
        FragColor = texture(uiTexture, TexCoord) * color;
    }
    )";
    // Este shader solo es para lineas
    const char* vertexSrc = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;
            
            void main() {
                gl_Position = projection * view * model * vec4(aPos, 1.0);
            }
        )";

    const char* fragmentSrc = R"(
            #version 330 core
            out vec4 FragColor;
            
            uniform vec3 lineColor;
            
            void main() {
                FragColor = vec4(lineColor, 1.0);
            }
        )";

    unsigned int vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertexSrc, NULL);
    glCompileShader(vs);

    unsigned int fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragmentSrc, NULL);
    glCompileShader(fs);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);

    glDeleteShader(vs);
    glDeleteShader(fs);

    // Obtener ubicaciones de uniforms
    modelLoc = glGetUniformLocation(shaderProgram, "model");
    viewLoc = glGetUniformLocation(shaderProgram, "view");
    projLoc = glGetUniformLocation(shaderProgram, "projection");
    colorLoc = glGetUniformLocation(shaderProgram, "lineColor");
    // Lines
    glGenVertexArrays(1, &linesVAO);
    glGenBuffers(1, &linesVBO);
    glBindVertexArray(linesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, linesVBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    // Compilar shader para UI items
    unsigned int uiVS = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(uiVS, 1, &uiVertexSrc, NULL);
    glCompileShader(uiVS);

    unsigned int uiFS = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(uiFS, 1, &uiFragmentSrc, NULL);
    glCompileShader(uiFS);
    uiShaderProgram = glCreateProgram();
    glAttachShader(uiShaderProgram, uiVS);
    glAttachShader(uiShaderProgram, uiFS);
    glLinkProgram(uiShaderProgram);

    glDeleteShader(uiVS);
    glDeleteShader(uiFS);

    // Obtener uniforms del shader UI
    uiModelLoc = glGetUniformLocation(uiShaderProgram, "model");
    uiViewLoc = glGetUniformLocation(uiShaderProgram, "view");
    uiProjLoc = glGetUniformLocation(uiShaderProgram, "projection");
    uiTextureLoc = glGetUniformLocation(uiShaderProgram, "uiTexture");
    uiColorLoc = glGetUniformLocation(uiShaderProgram, "color");
    // Crear VAO/VBO para UI
    float uiVertices[] = {
        // posiciones    // texCoords
        0.0f, 0.0f, 0.0f, 0.0f, 1.0f, // bottom-left
        1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // bottom-right
        1.0f, 1.0f, 0.0f, 1.0f, 0.0f, // top-right
        0.0f, 1.0f, 0.0f, 0.0f, 0.0f  // top-left
    };
    unsigned int uiIndices[] = {0, 1, 2, 2, 3, 0};

    glGenVertexArrays(1, &uiVAO);
    glGenBuffers(1, &uiVBO);
    glGenBuffers(1, &uiEBO);

    glBindVertexArray(uiVAO);
    glBindBuffer(GL_ARRAY_BUFFER, uiVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(uiVertices), uiVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, uiEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uiIndices), uiIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    // Cargar texturas
    loadTexture("../textures/Hotbar.png", hotbarTextureID);
    loadTexture("../textures/Hotbar_selector.png", selectorTextureID);
    // Todos los bloques
    for (const auto& [name, id] : BlockRegistry::getAllBlockTypes()) {
        if (id == 69 || id == 15)
            continue;
        loadTexture("../textures/icons/" + name + ".png", iconTexturesID[id]);
    }
    loadTexture("../textures/creativeInventory/tab_items.png", tabItemsTextureID);
    loadTexture("../textures/creativeInventory/tab_inventory.png", tabCreativeInventoryTextureID);
    loadTexture("../textures/creativeInventory/tab_item_search.png", tabItemSearchTextureID);
    loadTexture("../textures/creativeInventory/tab_top_unselected.png", tabTopUnselectedTextureID);
    loadTexture("../textures/creativeInventory/tab_top_selected_left.png", tabTopSelectedLeftTextureID);
    loadTexture("../textures/creativeInventory/tab_top_selected_right.png", tabTopSelectedRightTextureID);
    loadTexture("../textures/creativeInventory/tab_bottom_selected_right.png", tabBotSelectedRightTextureID);
    loadTexture("../textures/creativeInventory/tab_bottom_unselected.png", tabBotUnselectedTextureID);
    loadTexture("../textures/creativeInventory/tab_bottom_selected_middle.png", tabBotSelectedMidTextureID);
    loadTexture("../textures/creativeInventory/tab_bottom_selected_left.png", tabBotSelectedLeftTextureID);
    loadTexture("../textures/creativeInventory/tab_top_selected_middle.png", tabTopSelectedMidTextureID);
    loadTexture("../textures/creativeInventory/scroller.png", scrollerTextureID);
    // Fuentes
    loadFont("../assets/fonts/CommitMono-400-Regular.otf", 24);
}
void UIShader::drawDebugMenu(int windowWidth, int windowHeight) {
}
void UIShader::loadFont(std::string path, int size) {
    if (fontBase) {
        TTF_CloseFont(fontBase);
    }
    fontBase = TTF_OpenFont(path.c_str(), size);
    if (!fontBase) {
        std::cerr << "TTF_OpenFont falló para " << path << ": " << TTF_GetError() << std::endl;
    }
}
void UIShader::drawText(std::string text, glm::ivec2 position, int windowWidth, int windowHeight, SDL_Color textColor, int fontSize) {
    if (!fontBase)
        return;
    int w, h;
    if (text == textCache.text) {
        w = textCache.width;
        h = textCache.height;
    } else {
        SDL_Surface* surface = TTF_RenderText_Blended_Wrapped(fontBase, text.c_str(), textColor, 0);
        if (!surface)
            return;
        SDL_Surface* rgba = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGBA32, 0); // Creo que esto no es necesario
        SDL_FreeSurface(surface);
        if (!rgba)
            return;
        if (textCache.textureID == 0) {
            glGenTextures(1, &textCache.textureID);
            glBindTexture(GL_TEXTURE_2D, textCache.textureID);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        } else {
            glBindTexture(GL_TEXTURE_2D, textCache.textureID);
        }
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, rgba->w, rgba->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba->pixels);

        w = rgba->w;
        h = rgba->h;
        SDL_FreeSurface(rgba);
        textCache.width = w;
        textCache.height = h;
        textCache.text = text;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    glUseProgram(uiShaderProgram);

    glm::mat4 projection = glm::ortho(0.0f, (float)windowWidth, 0.0f, (float)windowHeight);
    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 model =
        glm::translate(glm::mat4(1.0f), glm::vec3((float)position.x, (float)position.y, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3((float)w, (float)h, 1.0f));

    glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(uiViewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(uiProjLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glUniform4f(uiColorLoc, 1.0f, 1.0f, 1.0f, 1.0f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textCache.textureID);
    glUniform1i(uiTextureLoc, 0);

    glBindVertexArray(uiVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glUseProgram(0);
}
void UIShader::drawChunk(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition) {

    glUseProgram(shaderProgram);
    glEnable(GL_DEPTH_TEST);
    setViewMatrix(glm::value_ptr(view));
    setProjectionMatrix(glm::value_ptr(projection));

    int chunkX = (int)floor(cameraPosition.x / 16.0f);
    int chunkZ = (int)floor(cameraPosition.z / 16.0f);
    int altura = cameraPosition.y;

    glm::mat4 model(1.0f);
    setModelMatrix(glm::value_ptr(model));

    glBindVertexArray(linesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, linesVBO);
    if (altura > alturaVieja + 8.0f) {
        alturaVieja = altura;
    } else if (altura < alturaVieja - 8.0f) {
        alturaVieja = altura;
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 8; j++) {
            float x;
            float z;
            float inicioChunkX;
            float inicioChunkZ;
            float xi, xf, zi, zf;
            if (i == 0) {
                inicioChunkX = chunkX * 16 - 0.5f;
                inicioChunkZ = chunkZ * 16 - 0.5f;
                x = inicioChunkX + j * 2;
                z = inicioChunkZ;
                xi = inicioChunkX;
                zi = inicioChunkZ;
                xf = inicioChunkX + 16.0f;
                zf = zi;
            } else if (i == 1) {
                inicioChunkX = chunkX * 16 - 0.5f;
                inicioChunkZ = chunkZ * 16 - 0.5;
                x = inicioChunkX + 2.0f + j * 2;
                z = inicioChunkZ + 16.0f;
                xi = inicioChunkX;
                zi = z;
                xf = inicioChunkX + 16.0f;
                zf = zi;

            } else if (i == 2) {
                inicioChunkX = chunkX * 16 - 0.5f;
                inicioChunkZ = chunkZ * 16 - 0.5f;
                x = inicioChunkX;
                z = inicioChunkZ + 2.0f + j * 2;
                xi = x;
                zi = inicioChunkZ;
                xf = xi;
                zf = inicioChunkZ + 16.0f;

            } else {
                inicioChunkX = chunkX * 16 - 0.5f;
                inicioChunkZ = chunkZ * 16 - 0.5f;
                x = inicioChunkX + 16;
                z = inicioChunkZ + j * 2;
                xi = x;
                zi = inicioChunkZ;
                xf = xi;
                zf = inicioChunkZ + 16.0f;
            }
            float vertices[] = {x,  altura - 10.0f * 16,           z,   // Vertice inicial de la linea verde
                                x,  altura + 10.0f * 16,           z,   // Vertice final de la linea verde (vertical)
                                xi, alturaVieja + 2.0f * j - 8.0f, zi,  // Vertice inical de la linea roja
                                xf, alturaVieja + 2.0f * j - 8.0f, zf}; // Vertice final de la linea roja( Horizontal)
            glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
            setColor(0.0f, 1.0f, 0.0f);
            glDrawArrays(GL_LINES, 0, 2);
            setColor(1.0f, 0.0f, 0.0f);
            glDrawArrays(GL_LINES, 2, 2);
        }
    }
    glDisable(GL_DEPTH_TEST);
    glBindVertexArray(0);
}
void UIShader::drawDebugAxes(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPosition) {
    glUseProgram(shaderProgram);

    setViewMatrix(glm::value_ptr(view));
    setProjectionMatrix(glm::value_ptr(projection));

    glm::mat4 model(1.0f);
    setModelMatrix(glm::value_ptr(model));

    glBindVertexArray(linesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, linesVBO);

    float distance = 4.0f;
    // Magia, calcula a donde esta mirando. (1,0,0) seria para +x etc.
    glm::vec3 forward = glm::normalize(glm::vec3(-view[0][2], -view[1][2], -view[2][2]));
    glm::vec3 origin = cameraPosition + forward * distance;

    float len = 0.2f;

    float vertices[] = {// Eje X
                        origin.x, origin.y, origin.z, origin.x + len, origin.y, origin.z,

                        // Eje Y
                        origin.x, origin.y, origin.z, origin.x, origin.y + len, origin.z,

                        // Eje Z
                        origin.x, origin.y, origin.z, origin.x, origin.y, origin.z + len};

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glLineWidth(2.0f);

    setColor(1.0f, 0.0f, 0.0f);
    glDrawArrays(GL_LINES, 0, 2);

    setColor(0.0f, 1.0f, 0.0f);
    glDrawArrays(GL_LINES, 2, 2);

    setColor(0.0f, 0.0f, 1.0f);
    glDrawArrays(GL_LINES, 4, 2);

    glBindVertexArray(0);
}
void UIShader::drawOutline(int x, int y, int z, const glm::mat4& view, const glm::mat4& projection) {
    glUseProgram(shaderProgram);
    setViewMatrix(glm::value_ptr(view));
    setProjectionMatrix(glm::value_ptr(projection));

    glm::mat4 model(1.0f);
    setModelMatrix(glm::value_ptr(model));
    // 12 aristas del cubo (24 vértices)
    float vertices[] = {// Cara inferior
                        x - 0.5f, y - 1.0f, z - 0.5f, x + 0.5f, y - 1.0f, z - 0.5f, x + 0.5f, y - 1.0f, z - 0.5f, x + 0.5f, y - 1.0f, z + 0.5f, x + 0.5f, y - 1.0f,
                        z + 0.5f, x - 0.5f, y - 1.0f, z + 0.5f, x - 0.5f, y - 1.0f, z + 0.5f, x - 0.5f, y - 1.0f, z - 0.5f,

                        // Cara superior
                        x - 0.5f, y + 0.0f, z - 0.5f, x + 0.5f, y + 0.0f, z - 0.5f, x + 0.5f, y + 0.0f, z - 0.5f, x + 0.5f, y + 0.0f, z + 0.5f, x + 0.5f, y + 0.0f,
                        z + 0.5f, x - 0.5f, y + 0.0f, z + 0.5f, x - 0.5f, y + 0.0f, z + 0.5f, x - 0.5f, y + 0.0f, z - 0.5f,

                        // Aristas verticales
                        x - 0.5f, y - 1.0f, z - 0.5f, x - 0.5f, y + 0.0f, z - 0.5f, x + 0.5f, y - 1.0f, z - 0.5f, x + 0.5f, y + 0.0f, z - 0.5f, x - 0.5f, y - 1.0f,
                        z + 0.5f, x - 0.5f, y + 0.0f, z + 0.5f, x + 0.5f, y - 1.0f, z + 0.5f, x + 0.5f, y + 0.0f, z + 0.5f};

    glBindVertexArray(linesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, linesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glLineWidth(2.0f);
    setColor(0.0f, 0.0f, 0.0f);
    glDrawArrays(GL_LINES, 0, 24);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}
void UIShader::loadTexture(const string& path, unsigned int& textureID) {
    // Cargar textura de la hotbar completa
    int width, height, channels;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
    if (data) {
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        stbi_image_free(data);
    }
}
void UIShader::drawBlockClicked(int type, float posX, float posY, int screenWidth, int screenHeight) {
    // TODO: Esto funciona bien, pero deberia hacer algun helper porque lo repito en varias.
    glUseProgram(uiShaderProgram);
    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight);
    glUniformMatrix4fv(uiProjLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glm::mat4 view(1.0f);
    glUniformMatrix4fv(uiViewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, iconTexturesID[type]);
    glUniform1i(uiTextureLoc, 0);
    glUniform4f(uiColorLoc, 1.0f, 1.0f, 1.0f, 1.0f);
    glBindVertexArray(uiVAO);
    float iconSize = 32;
    glm::mat4 model;
    model = glm::translate(glm::mat4(1.0f), glm::vec3(posX - iconSize / 2, posY - iconSize / 2, 0.0f));
    model = glm::scale(model, glm::vec3(iconSize, iconSize, 1.0f));
    glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    //    Restaurar estado
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
}
void UIShader::drawCreativeInventory(int screenWidth, int screenHeight, vector<int> itemsInInventory, int tabSelected, vector<int> blockInHotbar, int scrollInv,
                                     int cantMaxScroll) {
    // TODO: Esta funcion me esta quedando muy compleja, tengo que separar un poco el codigo.
    glUseProgram(uiShaderProgram);
    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight);
    glUniformMatrix4fv(uiProjLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glm::mat4 view(1.0f);
    glUniformMatrix4fv(uiViewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glActiveTexture(GL_TEXTURE0);
    float iconSize = 32;
    float itemTabWidth = 195.0f * 2.0f;
    float itemTabHeight = 136.0f * 2.0f;
    float posX = (screenWidth - itemTabWidth) / 2.0f;
    float posY = (screenHeight - itemTabHeight) / 2.0f;
    // Dibujar tabUnselected
    float tabTopHeight = 60;
    float tabTopWidth = 52.0f;
    float posYTop = posY + itemTabHeight - 10;
    glBindTexture(GL_TEXTURE_2D, tabTopUnselectedTextureID);
    glUniform1i(uiTextureLoc, 0);
    glUniform4f(uiColorLoc, 1.0f, 1.0f, 1.0f, 1.0f);
    glBindVertexArray(uiVAO);
    vector<float> pos = {0.0f,
                         2.0f + tabTopWidth,
                         2 * (2.0f + tabTopWidth),
                         3 * (2.0f + tabTopWidth),
                         4 * (2.0f + tabTopWidth),
                         5 * (2.0f + tabTopWidth) + 12.0f,
                         itemTabWidth - tabTopWidth};
    glm::mat4 model;
    for (int i = 0; i < 7; i++) {
        if (i == tabSelected - 1)
            continue;
        int px = pos[i];
        model = glm::translate(glm::mat4(1.0f), glm::vec3(posX + px, posYTop, 0.0f));
        model = glm::scale(model, glm::vec3(tabTopWidth, tabTopHeight, 1.0f));
        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    glBindTexture(GL_TEXTURE_2D, tabBotUnselectedTextureID);
    float posYBot = posY - tabTopWidth + 2;
    for (int i = 7; i < 14; i++) {
        if (i == tabSelected - 1 || i == 12)
            continue;
        int px = pos[i - 7];
        model = glm::translate(glm::mat4(1.0f), glm::vec3(posX + px, posYBot, 0.0f));
        model = glm::scale(model, glm::vec3(tabTopWidth, tabTopHeight, 1.0f));
        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    // Dibujo tabItem
    if (tabSelected == 7) {
        glBindTexture(GL_TEXTURE_2D, tabItemSearchTextureID);
    } else if (tabSelected == 14) {
        glBindTexture(GL_TEXTURE_2D, tabCreativeInventoryTextureID);
    } else { // falta cuando se selecciona el inventario
        glBindTexture(GL_TEXTURE_2D, tabItemsTextureID);
    }
    model = glm::translate(glm::mat4(1.0f), glm::vec3(posX, posY, 0.0f));
    model = glm::scale(model, glm::vec3(itemTabWidth, itemTabHeight, 1.0f));
    glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    // Dibujar scroll bar
    if (cantMaxScroll == 0)
        cantMaxScroll = 1;
    float percentScroll = float(scrollInv) / cantMaxScroll;

    if (tabSelected != 14) {
        int scrollWidth = 24;
        int scrollHeight = 30;
        glBindTexture(GL_TEXTURE_2D, scrollerTextureID);
        int px = posX + 350;
        int py = posY + 236 - scrollHeight - percentScroll * (220 - scrollHeight);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(px, py, 0.0f));
        model = glm::scale(model, glm::vec3(scrollWidth, scrollHeight, 1.0f));
        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    //  Dibujo tab selected
    tabTopHeight = 64.0f;
    tabTopWidth = 52.0f;
    float posYTab;
    posYTop = posY + itemTabHeight - 8;
    posYBot = posY - tabTopHeight + 8;
    if (tabSelected == 1) {
        glBindTexture(GL_TEXTURE_2D, tabTopSelectedLeftTextureID);
        posYTab = posYTop;
    } else if (tabSelected == 7) {
        glBindTexture(GL_TEXTURE_2D, tabTopSelectedRightTextureID);
        posYTab = posYTop;
    } else if (tabSelected == 8) {
        glBindTexture(GL_TEXTURE_2D, tabBotSelectedLeftTextureID);
        posYTab = posYBot;
    } else if (tabSelected == 14) {
        glBindTexture(GL_TEXTURE_2D, tabBotSelectedRightTextureID);
        posYTab = posYBot;
    } else if (tabSelected > 8) {
        glBindTexture(GL_TEXTURE_2D, tabBotSelectedMidTextureID);
        posYTab = posYBot;
    } else {
        glBindTexture(GL_TEXTURE_2D, tabTopSelectedMidTextureID);
        posYTab = posYTop;
    }
    int px;
    if (tabSelected > 7) {
        px = pos[tabSelected - 8];
    } else {
        px = pos[tabSelected - 1];
    }
    model = glm::translate(glm::mat4(1.0f), glm::vec3(posX + px, posYTab, 0.0f));
    model = glm::scale(model, glm::vec3(tabTopWidth, tabTopHeight, 1.0f));
    glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    // Dibujar iconos en las tabTop
    vector<int> posTextures = {8, 210, 4, 257, 258, 36, 259, 260, 261, 262, 263, 264, 265};
    posYTop += 13;
    for (int i = 0; i < 7; i++) {
        glBindTexture(GL_TEXTURE_2D, iconTexturesID[posTextures[i]]);
        int px = pos[i] + 10.0f;
        model = glm::translate(glm::mat4(1.0f), glm::vec3(posX + px, posYTop, 0.0f));
        model = glm::scale(model, glm::vec3(iconSize, iconSize, 1.0f));
        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    posYBot += 16;
    for (int i = 7; i < 13; i++) {
        glBindTexture(GL_TEXTURE_2D, iconTexturesID[posTextures[i]]);
        int px;
        if (i == 12) {
            px = pos[i - 6] + 10.0f;
        } else if (i == 7) {
            px = pos[i - 7] + 9.0f;
        } else {
            px = pos[i - 7] + 10.0f;
        }
        model = glm::translate(glm::mat4(1.0f), glm::vec3(posX + px, posYBot, 0.0f));
        model = glm::scale(model, glm::vec3(iconSize, iconSize, 1.0f));
        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    // Draw items de la hotbar en el inv
    float slotSize = 36.0f;
    posY += 15;
    posX += 18;
    for (int i = 0; i < blockInHotbar.size(); i++) {
        int blockType = blockInHotbar[i];
        if (iconTexturesID[blockType] == 0)
            continue;
        glBindTexture(GL_TEXTURE_2D, iconTexturesID[blockType]);
        float slotX = posX + i * slotSize;
        glm::mat4 iconModel = glm::translate(glm::mat4(1.0f), glm::vec3(slotX, posY, 0.0f));
        iconModel = glm::scale(iconModel, glm::vec3(iconSize, iconSize, 1.0f));
        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(iconModel));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    // Draw items existentes
    if (tabSelected != 6 && tabSelected != 14) {
        int py = posY + 188;
        auto& blocks = BlockRegistry::get(BlockRegistry::getCategory(tabSelected));
        int cantblocks = blocks.size();
        int cantElemnt = cantblocks;
        // int cantElemnt = cantblocks > 45 ? 45 : cantblocks;
        int j = 0;
        glEnable(GL_SCISSOR_TEST);
        glScissor(posX, posY + 45, itemTabWidth, 36 * 5 - 3.0f);
        py += scrollInv * 36;
        for (int i = 0; i < cantElemnt; i++) {
            int blockType = blocks[i];
            if (iconTexturesID[blockType] == 0)
                continue;
            glBindTexture(GL_TEXTURE_2D, iconTexturesID[blockType]);
            float slotX = posX + j * slotSize;
            glm::mat4 iconModel = glm::translate(glm::mat4(1.0f), glm::vec3(slotX, py, 0.0f));
            if (j == 8) {
                j = 0;
                py -= slotSize;
            } else {
                j++;
            }
            iconModel = glm::scale(iconModel, glm::vec3(iconSize, iconSize, 1.0f));
            glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(iconModel));
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        glDisable(GL_SCISSOR_TEST);
    }
    // Draw items in inv
    if (tabSelected == 14) {
        int py = posY + 116;
        int j = 0;
        for (int i = 0; i < 27; i++) {
            int blockType = itemsInInventory[i];
            float slotX = posX + j * slotSize;
            glm::mat4 iconModel = glm::translate(glm::mat4(1.0f), glm::vec3(slotX, py, 0.0f));
            if (j == 8) {
                j = 0;
                py -= slotSize;
            } else {
                j++;
            }
            iconModel = glm::scale(iconModel, glm::vec3(iconSize, iconSize, 1.0f));
            if (iconTexturesID[blockType] == 0)
                continue;
            glBindTexture(GL_TEXTURE_2D, iconTexturesID[blockType]);
            glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(iconModel));
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
    }
    //    Restaurar estado
    glBindVertexArray(0);
    glDisable(GL_BLEND);
}
void UIShader::drawHotbar(int screenWidth, int screenHeight, int selected, vector<int> blockTypes) {
    glUseProgram(uiShaderProgram);

    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight);
    glUniformMatrix4fv(uiProjLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glm::mat4 view(1.0f);
    glUniformMatrix4fv(uiViewLoc, 1, GL_FALSE, glm::value_ptr(view));

    // Configurar blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Dimensiones
    float hotbarWidth = 364.0f;
    float hotbarHeight = 44.0f;
    float selectorSize = 48.0f;
    int slotWidth = 40;
    float slotHeight = hotbarHeight;
    float posX = (screenWidth - hotbarWidth) / 2.0f;
    float posY = 10.0f;

    // Dibujar hotbar (Fondo)
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hotbarTextureID);
    glUniform1i(uiTextureLoc, 0);
    glUniform4f(uiColorLoc, 1.0f, 1.0f, 1.0f, 1.0f);

    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(posX, posY, 0.0f));
    model = glm::scale(model, glm::vec3(hotbarWidth, hotbarHeight, 1.0f));
    glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glBindVertexArray(uiVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    // Dibujar selector
    glBindTexture(GL_TEXTURE_2D, selectorTextureID);

    float selectorX = posX + (selected - 1) * slotWidth + 2 - (selectorSize - slotWidth) / 2.0f;
    float selectorY = posY - (selectorSize - hotbarHeight) / 2.0f;

    model = glm::translate(glm::mat4(1.0f), glm::vec3(selectorX, selectorY, 0.0f));
    model = glm::scale(model, glm::vec3(selectorSize, selectorSize, 1.0f));
    glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    // Dibujar icono
    float slotY = posY - 1.0f;
    float iconSize = 30.0f;
    for (int i = 0; i < blockTypes.size(); i++) {

        int blockType = blockTypes[i];
        if (iconTexturesID[blockType] == 0)
            continue;

        glBindTexture(GL_TEXTURE_2D, iconTexturesID[blockType]);
        float slotX = posX + 2 + i * slotWidth;

        float centerX = slotX + slotWidth / 2.0f;
        float centerY = slotY + hotbarHeight / 2.0f;

        float iconX = centerX - iconSize / 2.0f;
        float iconY = centerY - iconSize / 2.0f;

        glm::mat4 iconModel = glm::translate(glm::mat4(1.0f), glm::vec3(iconX, iconY, 0.0f));
        iconModel = glm::scale(iconModel, glm::vec3(iconSize, iconSize, 1.0f));

        glUniformMatrix4fv(uiModelLoc, 1, GL_FALSE, glm::value_ptr(iconModel));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    // Restaurar estado
    glBindVertexArray(0);
    glDisable(GL_BLEND);
}
void UIShader::drawCrosshair(int screenWidth, int screenHeight, int size, float r, float g, float b) {
    // Configurar proyección ortográfica para 2D
    glm::mat4 ortho = glm::ortho(0.0f, (float)screenWidth, (float)screenHeight, 0.0f);
    // Usar lineshader
    glUseProgram(shaderProgram);
    setProjectionMatrix(glm::value_ptr(ortho));
    setViewMatrix(glm::value_ptr(glm::mat4(1.0f)));
    setModelMatrix(glm::value_ptr(glm::mat4(1.0f)));
    int centerX = screenWidth / 2;
    int centerY = screenHeight / 2;
    float vertices[] = {// Línea horizontal
                        (float)centerX - size, (float)centerY, 0.0f, (float)centerX + size, (float)centerY, 0.0f,
                        // Línea vertical
                        (float)centerX, (float)centerY - size, 0.0f, (float)centerX, (float)centerY + size, 0.0f,
                        // Punto central
                        (float)centerX, (float)centerY, 0.0f};
    glBindVertexArray(linesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, linesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    // Dibujar líneas
    setColor(r, g, b);
    glLineWidth(2.0f);
    glDrawArrays(GL_LINES, 0, 4);
}
UIShader::~UIShader() {
    glDeleteProgram(shaderProgram);
    glDeleteProgram(uiShaderProgram);

    glDeleteVertexArrays(1, &linesVAO);
    glDeleteBuffers(1, &linesVBO);
    glDeleteVertexArrays(1, &uiVAO);
    glDeleteBuffers(1, &uiVBO);
    glDeleteBuffers(1, &uiEBO);

    // Eliminar texturas individuales del mapa
    glDeleteTextures(1, &hotbarTextureID);
    glDeleteTextures(1, &selectorTextureID);
    glDeleteTextures(1, &tabItemsTextureID);
    glDeleteTextures(1, &tabTopUnselectedTextureID);
    glDeleteTextures(1, &tabTopSelectedLeftTextureID);
    glDeleteTextures(1, &tabBotSelectedLeftTextureID);
    glDeleteTextures(1, &tabTopSelectedRightTextureID);
    glDeleteTextures(1, &tabBotSelectedRightTextureID);
    glDeleteTextures(1, &tabTopSelectedMidTextureID);
    glDeleteTextures(1, &tabBotSelectedMidTextureID);
    glDeleteTextures(1, &scrollerTextureID);
    glDeleteTextures(1, &tabCreativeInventoryTextureID);
    glDeleteTextures(1, &tabItemSearchTextureID);
    // ELIMINAR TODAS LAS TEXTURAS DEL MAPA
    for (auto& pair : iconTexturesID) {
        if (pair.second != 0) {
            glDeleteTextures(1, &pair.second);
        }
    }
    glDeleteTextures(1, &textCache.textureID);

    // Limpiar el mapa (esto libera la memoria interna del unordered_map)
    iconTexturesID.clear();
}
