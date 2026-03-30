#include <SFML/Graphics.hpp>

#include "src/GD_BaseEngine.h"
#include "src/GD_GameResource.h"
#include "src/GD_GameObject.h"
#include "src/ACO_Background.h"
#include "src/GD_TextObject.h"

#include "src/GD_2DBlockObject.h"
#include "src/GD_Trn.h"
#include "src/ACO_SnakeHead.h"
#include "src/ACO_SnakeBody.h"
#include "src/ACO_GameCharFactory.h"

#include "src/GD_SceneManager.h"
#include "src/GD_Scene.h"
#include "src/GD_ScenedGameEngine.h"
#include "src/ACO_GameData.h"
#include "src/ACO_Button.h"
#include "src/ACO_MenuScene.h"

#include "src/ACO_ColliderComp.h"
#include "src/ACO_SnakeColliderComp.h"

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <functional>

// Menu Engine - integrates with existing GD_BaseEngine architecture
class MenuEngine : public GD_ScenedGameEngine {
private:
    bool showingPauseMenu;
    bool shouldClose;
    
public:
    MenuEngine() : showingPauseMenu(false), shouldClose(false) {}
    
    void init() override {
        GD_ScenedGameEngine::init();
        
        // Create main menu scene
        ACO_MenuScene* mainMenuScene = new ACO_MenuScene("MainMenu");
        mainMenuScene->setMenuType(ACO_MenuScene::MAIN_MENU);
        getSceneManager()->registerScene(mainMenuScene);
        
        // Create pause menu scene
        ACO_MenuScene* pauseMenuScene = new ACO_MenuScene("PauseMenu");
        pauseMenuScene->setMenuType(ACO_MenuScene::PAUSE_MENU);
        getSceneManager()->registerScene(pauseMenuScene);
        
        // Load the main menu
        getSceneManager()->loadScene("MainMenu");
    }
    
    void keyPressTrigger(sf::Keyboard::Scan keyCode) override {
        // Handle keyboard input for menu navigation
        GD_Scene* currentScene = getSceneManager()->getCurrentScene();
        if (currentScene) {
            ACO_MenuScene* menuScene = dynamic_cast<ACO_MenuScene*>(currentScene);
            if (menuScene) {
                menuScene->handleKeyPress(keyCode);
            }
        }
        
        // Toggle between main menu and pause menu with P key (for demo)
        if (keyCode == sf::Keyboard::Scan::P) {
            showingPauseMenu = !showingPauseMenu;
            if (showingPauseMenu)
                getSceneManager()->loadScene("PauseMenu");
            else
                getSceneManager()->loadScene("MainMenu");
        }
        
        // Exit with Escape key
        if (keyCode == sf::Keyboard::Scan::Escape) {
            shouldClose = true;
        }
    }
    
    bool getShouldClose() const { return shouldClose; }
};
int main()
{
    MenuEngine engine;
    engine.run("Menu Prototype", 800, 600);
    return 0;
}

/*int main()
{
    sf::RenderWindow window(sf::VideoMode({200, 200}), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(shape);
        window.display();
    }
}*/