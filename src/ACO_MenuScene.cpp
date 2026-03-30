#include "ACO_MenuScene.h"
#include "ACO_Background.h"
#include <iostream>
 
ACO_MenuScene::ACO_MenuScene(std::string name) : GD_Scene(name) {
    currentMenu = MAIN_MENU;
    selectedButtonIndex = 0;
    titleText = nullptr;
    font = new sf::Font();
    loaded = false;
}
 
ACO_MenuScene::~ACO_MenuScene() {
    delete font;
    delete titleText;
}
 
void ACO_MenuScene::onLoad() {
    // Load font
    if (!font->openFromFile("PixelOperator.ttf")) {
        std::cout << "Failed to load font!" << std::endl;
    }
    
    // Create background - using appropriate tile size and grid dimensions
    // Assuming TILE_SIZE is defined somewhere, using 32 as a reasonable default
    const int TILE_SIZE = 32;
    const int GAME_GRID_SIZE = 25; // 800/32 ≈ 25 tiles wide
    ACO_Background* bg = new ACO_Background("menu_bg", "DarkBrick", TILE_SIZE,GAME_GRID_SIZE, GAME_GRID_SIZE, 0, 0);
    addObject(bg);
    
    // Create title text
    titleText = new sf::Text(*font);
    titleText->setCharacterSize(60);
    titleText->setFillColor(sf::Color::White);
    titleText->setOutlineColor(sf::Color::Black);
    titleText->setOutlineThickness(3);
    
    // Create appropriate menu
    if (currentMenu == MAIN_MENU) {
        createMainMenu();
    } else {
        createPauseMenu();
    }
    loaded = true;
}
 
void ACO_MenuScene::createMainMenu() {
    cleanupButtons();
    
    // Set title
    titleText->setString("Game Title");
    titleText->setPosition(sf::Vector2f(300.0f, 100.0f));
    
    // Create buttons
    ACO_Button* playButton = new ACO_Button("play_btn", "PLAY");
    playButton->setPosition(300, 250);
    playButton->setSize(200, 60);
    playButton->toggleSelected(); // First button is selected by default
    addObject(playButton);
    menuButtons.push_back(playButton);
    
    ACO_Button* settingsButton = new ACO_Button("settings_btn", "SETTINGS");
    settingsButton->setPosition(300, 330);
    settingsButton->setSize(200, 60);
    addObject(settingsButton);
    menuButtons.push_back(settingsButton);
    
    ACO_Button* exitButton = new ACO_Button("exit_btn", "EXIT");
    exitButton->setPosition(300, 410);
    exitButton->setSize(200, 60);
    addObject(exitButton);
    menuButtons.push_back(exitButton);
    
    selectedButtonIndex = 0;
}
 
void ACO_MenuScene::createPauseMenu() {
    cleanupButtons();
    
    // Set title
    titleText->setString("PAUSED");
    titleText->setPosition(sf::Vector2f(320.0f, 100.0f));
    
    // Create buttons
    ACO_Button* resumeButton = new ACO_Button("resume_btn", "RESUME");
    resumeButton->setPosition(300, 250);
    resumeButton->setSize(200, 60);
    resumeButton->toggleSelected(); // First button is selected by default
    addObject(resumeButton);
    menuButtons.push_back(resumeButton);
    
    ACO_Button* mainMenuButton = new ACO_Button("mainmenu_btn", "MAIN MENU");
    mainMenuButton->setPosition(300, 330);
    mainMenuButton->setSize(200, 60);
    addObject(mainMenuButton);
    menuButtons.push_back(mainMenuButton);
    
    ACO_Button* exitButton = new ACO_Button("exit_btn", "EXIT");
    exitButton->setPosition(300, 410);
    exitButton->setSize(200, 60);
    addObject(exitButton);
    menuButtons.push_back(exitButton);
    
    selectedButtonIndex = 0;
}
 
void ACO_MenuScene::cleanupButtons() {
    for (auto button : menuButtons) {
        removeObject(button);
        delete button;
    }
    menuButtons.clear();
}
 
void ACO_MenuScene::update(sf::Time deltaTime) {
    GD_Scene::update(deltaTime);
}
 
void ACO_MenuScene::draw(sf::RenderWindow* window) {
    GD_Scene::draw(window);
    
    // Draw title
    if (titleText) {
        window->draw(*titleText);
    }
}
 
void ACO_MenuScene::onUnload() {
    cleanupButtons();
    loaded = false;
}
 
void ACO_MenuScene::setMenuType(MenuType type) {
    currentMenu = type;
    if (loaded) {
        if (currentMenu == MAIN_MENU) {
            createMainMenu();
        } else {
            createPauseMenu();
        }
    }
}
 
void ACO_MenuScene::handleKeyPress(sf::Keyboard::Scan keyCode) {
    switch (keyCode) {
        case sf::Keyboard::Scan::Up:
            navigateUp();
            break;
        case sf::Keyboard::Scan::Down:
            navigateDown();
            break;
        case sf::Keyboard::Scan::Enter:
            selectButton();
            break;
        default:
            break;
    }
}
 
void ACO_MenuScene::navigateUp() {
    if (menuButtons.empty()) return;
    
    // Deselect current button
    menuButtons[selectedButtonIndex]->toggleSelected();
    
    // Move to previous button
    selectedButtonIndex = (selectedButtonIndex - 1 + menuButtons.size()) % menuButtons.size();
    
    // Select new button
    menuButtons[selectedButtonIndex]->toggleSelected();
}
 
void ACO_MenuScene::navigateDown() {
    if (menuButtons.empty()) return;
    
    // Deselect current button
    menuButtons[selectedButtonIndex]->toggleSelected();
    
    // Move to next button
    selectedButtonIndex = (selectedButtonIndex + 1) % menuButtons.size();
    
    // Select new button
    menuButtons[selectedButtonIndex]->toggleSelected();
}
 
void ACO_MenuScene::selectButton() {
    if (currentMenu == MAIN_MENU) {
        switch (selectedButtonIndex) {
            case 0: onPlayClicked(); break;
            case 1: onSettingsClicked(); break;
            case 2: onExitClicked(); break;
        }
    } else {
        switch (selectedButtonIndex) {
            case 0: onResumeClicked(); break;
            case 1: onMainMenuClicked(); break;
            case 2: onExitClicked(); break;
        }
    }
}
 
// Button action implementations
void ACO_MenuScene::onPlayClicked() {
    std::cout << "Play button clicked - Starting game!" << std::endl;
    // TODO: Switch to game scene
}
 
void ACO_MenuScene::onSettingsClicked() {
    std::cout << "Settings button clicked - Opening settings!" << std::endl;
    // TODO: Switch to settings scene
}
 
void ACO_MenuScene::onExitClicked() {
    std::cout << "Exit button clicked - Exiting game!" << std::endl;
    // TODO: Close application
}
 
void ACO_MenuScene::onResumeClicked() {
    std::cout << "Resume button clicked - Resuming game!" << std::endl;
    // TODO: Switch back to game scene
}
 
void ACO_MenuScene::onMainMenuClicked() {
    std::cout << "Main Menu button clicked - Returning to main menu!" << std::endl;
    setMenuType(MAIN_MENU);
}