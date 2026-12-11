#include "../include/screen.h"
#include "../include/blocksRegistry.h"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_scancode.h>
#include <SDL2/SDL_ttf.h>
#include <glm/fwd.hpp>
#include <iomanip>
#include <sstream>
Screen::Screen() {
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    window = SDL_CreateWindow("MyMineClone", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, windowWidth, windowHeight, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);
    context = SDL_GL_CreateContext(window);
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        std::cout << "GLAD failed\n";
    }
    uiShader = new UIShader();
    makeClickeableAreas(windowWidth, windowHeight);
    glEnable(GL_DEPTH_TEST);
    teclado = SDL_GetKeyboardState(NULL);
    SDL_SetRelativeMouseMode(SDL_TRUE);
    running = true;
    open_menu = false;
    resize();
}
void Screen::resize() {
    glViewport(0, 0, windowWidth, windowHeight);
    camera.setAspectRatio(windowWidth, windowHeight);
    makeClickeableAreas(windowWidth, windowHeight);
}

Camera& Screen::getCamera() {
    return camera;
}

bool Screen::isRunning() {
    return running;
}
void Screen::makeClickeableAreas(int width, int height) {
    // TabItems;
    tabTopItemsClickeables.clear();
    hotbarItemsClickeables.clear();
    categoryInvItemsClickeables.clear();
    invItemsClickeables.clear();
    float itemTabWidth = 194.0f * 2.0f;
    float itemTabHeight = 136.0f * 2.0f;
    float posX = (width - itemTabWidth) / 2.0f;
    float posY = (height - itemTabHeight) / 2.0f;
    float posYTop = posY + itemTabHeight - 8;
    float tabTopHeight = 60;
    float tabTopWidth = 52.0f;
    vector<float> pos = {0.0f,
                         2.0f + tabTopWidth,
                         2 * (2.0f + tabTopWidth),
                         3 * (2.0f + tabTopWidth),
                         4 * (2.0f + tabTopWidth),
                         5 * (2.0f + tabTopWidth) + 12.0f,
                         itemTabWidth - tabTopWidth};
    for (int i = 0; i < 7; i++) {
        elemClickeable n;
        n.x1 = posX + pos[i];
        n.x2 = posX + pos[i] + tabTopWidth;
        n.y1 = posYTop;
        n.y2 = posYTop + tabTopHeight;
        tabTopItemsClickeables.push_back(n);
    }
    float posYBot = posY - tabTopHeight + 2;
    for (int i = 7; i < 14; i++) {
        if (i == 12)
            continue;
        elemClickeable n;
        n.x1 = posX + pos[i - 7];
        n.x2 = posX + pos[i - 7] + tabTopWidth;
        n.y1 = posYBot;
        n.y2 = posYBot + tabTopHeight;
        tabTopItemsClickeables.push_back(n);
    }
    // HotbarItems
    int posXhotbar = posX + 18;
    int posYhotbar = posY + 16;
    for (int i = 0; i < 9; i++) {
        elemClickeable n;
        n.x1 = posXhotbar + 36 * i;
        n.x2 = posXhotbar + 32 + 36 * i;
        n.y1 = posYhotbar;
        n.y2 = posYhotbar + 32;
        hotbarItemsClickeables.push_back(n);
    }
    // tabItem (la cuadricula completa)
    int posYtabItem = posY + 60;
    tabItemClickeable.x1 = posX;
    tabItemClickeable.x2 = posX + 324;
    tabItemClickeable.y1 = posYtabItem;
    tabItemClickeable.y2 = posYtabItem + 178;
    //  tab items (cada item)
    int posYItemInv = posY + 204;
    int posXItemInv = posXhotbar;
    int slotSize = 32;
    int j = 0;
    for (int i = 0; i < 45; i++) {
        elemClickeable n;
        n.x1 = posXItemInv + j * 36;
        n.x2 = n.x1 + slotSize;
        n.y1 = posYItemInv;
        n.y2 = n.y1 + slotSize;
        if (j == 8) {
            j = 0;
            posYItemInv -= 36;
        } else {
            j++;
        }
        categoryInvItemsClickeables.push_back(n);
    }
    // inventario
    int posYInv = posY + 132;
    int posXInv = posXhotbar;
    j = 0;
    for (int i = 0; i < 27; i++) {
        elemClickeable n;
        n.x1 = posXInv + j * 36;
        n.x2 = n.x1 + slotSize;
        n.y1 = posYInv;
        n.y2 = n.y1 + slotSize;
        if (j == 8) {
            j = 0;
            posYInv -= 36;
        } else {
            j++;
        }
        invItemsClickeables.push_back(n);
    }
}
int Screen::isInvItemClicked(int x, int y) {
    for (int i = 0; i < invItemsClickeables.size(); i++) {
        if (invItemsClickeables[i].isClickIn(x, y)) {
            return i;
        }
    }
    return -1;
}
int Screen::isCategoryInvItemClicked(int x, int y) {
    for (int i = 0; i < categoryInvItemsClickeables.size(); i++) {
        if (categoryInvItemsClickeables[i].isClickIn(x, y)) {
            return i;
        }
    }
    return -1;
}
int Screen::isTabTopClicked(int x, int y) {
    for (int i = 0; i < tabTopItemsClickeables.size(); i++) {
        if (tabTopItemsClickeables[i].isClickIn(x, y)) {
            scrollInventory = 0;
            if (i != 12)
                return i + 1;
            else
                return i + 2;
        }
    }
    return -1;
}
int Screen::isHotbarItemClicked(int x, int y) {
    for (int i = 0; i < hotbarItemsClickeables.size(); i++) {
        if (hotbarItemsClickeables[i].isClickIn(x, y)) {
            return i;
        }
    }
    return -1;
}
void Screen::poll(float deltaTime) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            running = false;
        }
        // Cambio en el tamaño de ventana
        if (e.type == SDL_WINDOWEVENT) {
            if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e.window.event == SDL_WINDOWEVENT_RESIZED) {
                windowWidth = e.window.data1;
                windowHeight = e.window.data2;
                resize();
            }
        }
        // Teclas
        if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_ESCAPE) {
                if (inventoryOpen)
                    inventoryOpen = false;
                else
                    open_menu = !open_menu;
                SDL_SetRelativeMouseMode(open_menu ? SDL_FALSE : SDL_TRUE);
            }
            if (e.key.keysym.sym == SDLK_e) {
                if (!open_menu) {
                    inventoryOpen = !inventoryOpen;
                    SDL_SetRelativeMouseMode(inventoryOpen ? SDL_FALSE : SDL_TRUE);
                }
            }
            if (e.key.keysym.sym == SDLK_h) {
                debug_menu = !debug_menu;
                crosshairVisible = !crosshairVisible;
            }
            if (e.key.keysym.sym == SDLK_g) {
                debug_chunk = !debug_chunk;
            }
            if (e.key.keysym.sym == SDLK_y)
                debug_axes = !debug_axes;
            if (e.key.keysym.sym == SDLK_c) {
                debug_camera = !debug_camera;
                if (debug_camera) { // Mejorar esto, ahora simplemente hacen un pasamanos con la camara
                    debugCamera = camera;
                }
            }
            if (e.key.keysym.sym == SDLK_v) { // Esto no funciona bien porque el SDL_SetWindowSize no actualiza el tamaño de la ventana correctamente, en linux al menos.
                if (windowHeight == 720) {
                    windowHeight = 1080;
                } else {
                    windowHeight = 720;
                }
                if (windowWidth == 1280) {
                    windowWidth = 1920;
                } else {
                    windowWidth = 1280;
                }
                SDL_SetWindowSize(window, windowWidth, windowHeight);
            }
        }
        // Mouse
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            if (!open_menu && !debug_menu && !inventoryOpen) {
                SDL_SetRelativeMouseMode(SDL_TRUE);

                if (e.button.button == SDL_BUTTON_RIGHT) {
                    rightClicked = true;
                }
                if (e.button.button == SDL_BUTTON_LEFT) {
                    leftClicked = true;
                }
            }
            if (inventoryOpen) {
                if (e.button.button == SDL_BUTTON_LEFT) {
                    int posx = e.button.x;
                    int posy = windowHeight - e.button.y;
                    // handleInvItemClick(posx,posy);
                    // handleHotbarClick(posx,posy);
                    // handleCategoryClick(posx,posy);
                    int tabClicked = isTabTopClicked(posx, posy);
                    slotClicked = isHotbarItemClicked(posx, posy);
                    // Select the item in Hotbar
                    if (slotClicked != -1) {
                        if (itemClicked == 0) {
                            itemClicked = blocksInHotbar[slotClicked];
                            blocksInHotbar[slotClicked] = 0;
                        } else {
                            int swap = itemClicked;
                            itemClicked = blocksInHotbar[slotClicked];
                            blocksInHotbar[slotClicked] = swap;
                        }
                    } else {
                        if (tabSelected != 14 && itemClicked != 0) {
                            if (tabItemClickeable.isClickIn(e.button.x, windowHeight - e.button.y)) {
                                itemClicked = 0;
                            }
                        }
                    }
                    if (tabSelected == 14) {
                        // Select the item in inventory
                        int invItemClicked = isInvItemClicked(posx, posy);
                        if (invItemClicked != -1) {
                            if (itemClicked == 0) {
                                itemClicked = itemsInInventory[invItemClicked];
                                itemsInInventory[invItemClicked] = 0;
                            } else {
                                int swap = itemClicked;
                                itemClicked = itemsInInventory[invItemClicked];
                                itemsInInventory[invItemClicked] = swap;
                            }
                        }
                    } else {
                        // Select the item in the category inv
                        int categoryInvItemClicked = isCategoryInvItemClicked(posx, posy);
                        if (categoryInvItemClicked != -1) {
                            Category categoria = BlockRegistry::getCategory(tabSelected);
                            vector<int> elems = BlockRegistry::get(categoria);
                            if (categoryInvItemClicked + scrollInventory * 9 < elems.size())
                                itemClicked = elems[categoryInvItemClicked + scrollInventory * 9];
                        }
                    }

                    // Change the category
                    if (tabClicked != -1)
                        tabSelected = tabClicked;
                }
            }
        }
        if (e.type == SDL_MOUSEWHEEL) {
            if (e.wheel.y > 0) {
                if (inventoryOpen) {
                    if (scrollInventory > 0)
                        scrollInventory--;
                } else {
                    hotbarNumSelected--;
                    if (hotbarNumSelected < 1)
                        hotbarNumSelected = 9;
                }
            } else if (e.wheel.y < 0) {
                if (inventoryOpen) {
                    Category categoria = BlockRegistry::getCategory(tabSelected);
                    vector<int> elems = BlockRegistry::get(categoria);
                    cantMaxScroll = ceil((elems.size() / 9.0f) - 5);
                    if (cantMaxScroll < 0)
                        cantMaxScroll = 0;
                    if (cantMaxScroll > scrollInventory) {
                        scrollInventory++;
                    }
                } else {
                    hotbarNumSelected++;
                    if (hotbarNumSelected > 9)
                        hotbarNumSelected = 1;
                }
            }
        }
    }

    int rel_x, rel_y;
    SDL_GetRelativeMouseState(&rel_x, &rel_y);
    if (!open_menu && !inventoryOpen) {
        if (debug_camera) {
            if (rel_x != 0 || rel_y != 0) {
                debugCamera.processMouse((float)rel_x, (float)-rel_y);
            }
            float velocidad = 20.0f * deltaTime;
            if (teclado[SDL_SCANCODE_RCTRL])
                velocidad = 130.0f * deltaTime;

            if (teclado[SDL_SCANCODE_UP])
                debugCamera.moveForward(velocidad);
            if (teclado[SDL_SCANCODE_DOWN])
                debugCamera.moveBackward(velocidad);
            if (teclado[SDL_SCANCODE_LEFT])
                debugCamera.moveLeft(velocidad);
            if (teclado[SDL_SCANCODE_RIGHT])
                debugCamera.moveRight(velocidad);
            if (teclado[SDL_SCANCODE_U])
                debugCamera.moveUp(velocidad);
            if (teclado[SDL_SCANCODE_RSHIFT])
                debugCamera.moveDown(velocidad);
        } else {
            if (rel_x != 0 || rel_y != 0) {
                camera.processMouse((float)rel_x, (float)-rel_y);
            }
        }
        float velocidad = 4.317f * deltaTime;
        if (teclado[SDL_SCANCODE_LCTRL])
            velocidad = 30.0f * deltaTime;
        if (teclado[SDL_SCANCODE_W])
            camera.moveForward(velocidad);
        if (teclado[SDL_SCANCODE_S])
            camera.moveBackward(velocidad);
        if (teclado[SDL_SCANCODE_A])
            camera.moveLeft(velocidad);
        if (teclado[SDL_SCANCODE_D])
            camera.moveRight(velocidad);
        if (teclado[SDL_SCANCODE_SPACE])
            camera.moveUp(velocidad);
        if (teclado[SDL_SCANCODE_LSHIFT])
            camera.moveDown(velocidad);
        for (int i = SDL_SCANCODE_1; i <= SDL_SCANCODE_9; i++) {
            if (teclado[i]) {
                hotbarNumSelected = i - SDL_SCANCODE_1 + 1;
                break;
            }
        }
    }
    if (inventoryOpen) {
        // Crear atajos para mover items a la hotbar
    }
}

void Screen::clear() {
    glClearColor(0.1f, 0.15f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
int Screen::getBlockSelected() {
    return blocksInHotbar[hotbarNumSelected - 1];
}
void Screen::swap() {
    SDL_GL_SwapWindow(window);
}
void Screen::renderUI() {
    GLint previousProgram;
    glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
    // Guardar estado del depth test
    GLboolean depthTest;
    glGetBooleanv(GL_DEPTH_TEST, &depthTest);
    glDisable(GL_DEPTH_TEST);
    if (debug_axes) {
        uiShader->drawDebugAxes(camera.getViewMatrix(), camera.getProjectionMatrix(), camera.getPosition());
    }
    if (debug_chunk) {
        uiShader->drawChunk(camera.getViewMatrix(), camera.getProjectionMatrix(), camera.getPosition());
    }
    if (debug_menu) {
        if (detailFPS != "") {
            uiShader->drawText(detailFPS, {50, windowHeight - 500}, windowWidth, windowHeight, {50, 205, 50, 255}, 100);
        }
    } else {
        if (simpleFPS != "") {
            uiShader->drawText(simpleFPS, {50, windowHeight - 50}, windowWidth, windowHeight, {255, 255, 255, 100}, 100);
        }
    }
    if (crosshairVisible) {
        // Render Crosshair
        uiShader->drawCrosshair(windowWidth, windowHeight, crosshairSize, crosshairColor[0], crosshairColor[1], crosshairColor[2]);
    }
    if (hotbarVisible) {
        // Render hotbar
        uiShader->drawHotbar(windowWidth, windowHeight, hotbarNumSelected, blocksInHotbar);
    }
    if (inventoryOpen) {
        uiShader->drawCreativeInventory(windowWidth, windowHeight, itemsInInventory, tabSelected, blocksInHotbar, scrollInventory, cantMaxScroll);
        if (itemClicked != 0) {
            SDL_GetMouseState(&mouseX, &mouseY);
            uiShader->drawBlockClicked(itemClicked, mouseX, windowHeight - mouseY, windowWidth, windowHeight);
        }
    } // Aca me falta renderizar menu
    // Restaurar depth test
    if (depthTest)
        glEnable(GL_DEPTH_TEST);
    if (previousProgram != 0 && previousProgram != (GLint)uiShader->getProgram()) {
        glUseProgram(previousProgram);
    }
}
void Screen::renderBlockOutline(int x, int y, int z) {
    // Guardar shader activo
    GLint previousProgram;
    glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
    // Dibujar outline usando UIShader
    uiShader->drawOutline(x, y, z, camera.getViewMatrix(), camera.getProjectionMatrix());
    // Restaurar shader anterior
    if (previousProgram != 0 && previousProgram != (GLint)uiShader->getProgram()) {
        glUseProgram(previousProgram);
    }
}
void Screen::setFPS(float fps, double timeRenderUs, double timeInputUs, double timeDetectUs, double timeUpdateUs, double timeRenderUIUs, double timeSwapUs,
                    double timeClearUs) {
    std::stringstream ssFps;
    ssFps << std::fixed << std::setprecision(1);
    ssFps << "FPS: " << fps;
    simpleFPS = ssFps.str();

    std::stringstream ssDetail;
    ssDetail << std::fixed << std::setprecision(2);

    ssDetail << "FPS: " << fps << "\n"
             << "Render: " << (timeRenderUs / 1000.0) << " ms\n"
             << "Input: " << (timeInputUs / 1000.0) << " ms\n"
             << "Detect: " << (timeDetectUs / 1000.0) << " ms\n"
             << "Update: " << (timeUpdateUs / 1000.0) << " ms\n"
             << "UI: " << (timeRenderUIUs / 1000.0) << " ms\n"
             << "Swap: " << (timeSwapUs / 1000.0) << " ms\n"
             << "Clear: " << (timeClearUs / 1000.0) << " ms";

    detailFPS = ssDetail.str();
}

Screen::~Screen() {
    delete uiShader;
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
