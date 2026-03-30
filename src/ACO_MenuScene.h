#pragma once
 
#include "GD_Scene.h"
#include "ACO_Button.h"
#include <SFML/Graphics.hpp>
#include <vector>
 
class ACO_MenuScene : public GD_Scene {
public:
    enum MenuType {
        MAIN_MENU,
        PAUSE_MENU
    };
    
    ACO_MenuScene(std::string name);
    ~ACO_MenuScene();
    
    void onLoad();
    void update(sf::Time deltaTime);
    void draw(sf::RenderWindow* window);
    void onUnload();
    
    void setMenuType(MenuType type);
    MenuType getMenuType() const { return currentMenu; }
    void handleKeyPress(sf::Keyboard::Scan keyCode);
    
    // Callback functions for button actions
    void onPlayClicked();
    void onSettingsClicked();
    void onExitClicked();
    void onResumeClicked();
    void onMainMenuClicked();
    
private:
    MenuType currentMenu;
    std::vector<ACO_Button*> menuButtons;
    sf::Text* titleText;
    sf::Font* font;
    int selectedButtonIndex;
    bool loaded;
    
    void createMainMenu();
    void createPauseMenu();
    void cleanupButtons();
    void navigateUp();
    void navigateDown();
    void selectButton();
};