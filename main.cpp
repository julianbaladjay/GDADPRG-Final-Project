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

#include "src/ACO_ColliderComp.h"
#include "src/ACO_SnakeColliderComp.h"
#include "src/ACO_GameCharFactory.h"

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <sstream>
#include <iomanip>

// Forward declaration for GameOverScene
class GameOverScene;
// Static variable to store final score for GameOverScene
static int g_finalScore = 0;

class CollisionSystem {
public:
    // Check collision between two collider components using bounding boxes
    bool objectCollisionCheck(ACO_ColliderComp* obj1, ACO_ColliderComp* obj2) {
        // sf::Rect<float> r1(obj1->getX(), obj1->getY(), obj1->getWidth(), obj1->getHeight());
        // sf::Rect<float> r2(obj2->getX(), obj2->getY(), obj2->getWidth(), obj2->getHeight());

        sf::Rect<float> r1(
            {obj1->getX(), obj1->getY()}, 
            {obj1->getWidth(), obj1->getHeight()}
        );

        sf::Rect<float> r2({obj2->getX(), obj2->getY()}, 
        {obj2->getWidth(), obj2->getHeight()});

        std::optional<sf::FloatRect> result = r1.findIntersection(r2);

        return result.has_value();
    }

    // Listen for collisions in a scene and trigger callback
    void listen(GD_Scene* scene,
                std::function<void(GD_ModularObject*, GD_ModularObject*)> onCollision) {
        std::vector<GD_ModularObject*> regColObj;

        // Collect all objects with collider components
        for (GD_GameObject* obj : scene->getAllObjects()) {
            GD_ModularObject* modObj = dynamic_cast<GD_ModularObject*>(obj);
            if (!modObj) continue;

            if (modObj->getComponent("ACO_ColliderComp") != nullptr)
                regColObj.push_back(modObj);
        }

        // Compare each pair of colliders
        for (int i = 0; i < regColObj.size(); i++) {
            ACO_ColliderComp* comp1 = (ACO_ColliderComp*)regColObj[i]->getComponent("ACO_ColliderComp");

            if (i == regColObj.size() - 1) continue;
            for (int j = i + 1; j < regColObj.size(); j++) {
                ACO_ColliderComp* comp2 = (ACO_ColliderComp*)regColObj[j]->getComponent("ACO_ColliderComp");
                if (objectCollisionCheck(comp1, comp2)) {
                    onCollision(regColObj[i], regColObj[j]);
                }
            }
        }
    }
};

class GameScene : public GD_Scene {
private:
    GD_ModularObject* playerCar;
    std::vector<GD_ModularObject*> trafficCars;
    std::vector<GD_ModularObject*> roadTiles;
    std::vector<GD_ModularObject*> trafficCarPool;
    std::vector<GD_ModularObject*> activeTrafficCars;
    float fuel;
    int score;
    CollisionSystem collisionSystem;
    const int TRAFFIC_CAR_POOL_SIZE = 10;
    
    // Helper method to position road objects with offset
    void positionRoadObject(GD_ModularObject* obj, int tileX, int tileY) {
        obj->setTileXY(tileX, tileY);
        // Apply road offset: start at (250, 0)
        // Each tile is 50 pixels, so 250 pixels = 5 tiles offset
        obj->getSprite()->move({250.0f, 0.0f});
    }

public:
    GameScene() : GD_Scene("GameScene"), fuel(100.0f), score(0) {}

    int getScore() const {
        return score;
    }

    void onLoad() override {
        // Reset game state for fresh start
        fuel = 100.0f;
        score = 0;
        
        // Clear existing objects and vectors
        removeAllObjects();
        roadTiles.clear();
        trafficCars.clear();
        activeTrafficCars.clear();
        
        // Initialize traffic car pool if not already done
        if (trafficCarPool.empty()) {
            for (int i = 0; i < TRAFFIC_CAR_POOL_SIZE; i++) {
                GD_ModularObject* pooledCar = ACO_GameCharFactory::makeTrafficCar("pooled_traffic_" + std::to_string(i), 50);
                trafficCarPool.push_back(pooledCar);
            }
        }
        
        addObject(new ACO_Background("bg","0",50,12,5,0,0));
        addObject(new ACO_Background("bg2","0",50,12,5,550,0));
        // Road tiles (scrolling background) - 6 lanes: left border (1), middle (4), right border (1)
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 12; j++) {
                std::string textureName;
                if (i == 0) {
                    textureName = "5";  // Left border texture
                } else if (i == 5) {
                    textureName = "7";  // Right border texture
                } else {
                    textureName = "6";  // Middle lane texture
                }
                
                GD_ModularObject* roadTile = new GD_ModularObject("road" + std::to_string(i * 12 + j), textureName, 50);
                positionRoadObject(roadTile, i, j);
                addObject(roadTile);
                roadTiles.push_back(roadTile);
            }
        }

        // Player car (atlas key: "car_red")
        playerCar = ACO_GameCharFactory::makePlayerCar("player", 50);
        positionRoadObject(playerCar, 2, 10);  // Start in middle of the 4 middle lanes
        addObject(playerCar);

        // Traffic cars (atlas key: "car_blue") - spawn only in middle 4 lanes
        for (int i = 0; i < 3; i++) {
            if (!trafficCarPool.empty()) {
                GD_ModularObject* enemy = trafficCarPool.back();
                trafficCarPool.pop_back();
                positionRoadObject(enemy, 1 + (rand() % 4), -1);  // Random lane in middle section (lanes 1-4)
                addObject(enemy);
                activeTrafficCars.push_back(enemy);
            }
        }

        // Score text
        addObject(new GD_TextObject("score", "SCORE: 0", 20, 10));
        // Fuel text
        addObject(new GD_TextObject("fuel", "FUEL: 100", 20, 40));
    }

    void update(sf::Time deltaTime) override {
        // Scroll road tiles downward
        for (auto& tile : roadTiles) {
            tile->setTileXY(tile->getTileX(), tile->getTileY() + 1);
            if (tile->getTileY() > 11) {
                tile->setTileXY(tile->getTileX(), 0);
            }
            // Reapply offset after position update
            tile->getSprite()->move({250.0f, 0.0f});
        }

        // Move traffic cars downward using object pooling
        for (auto it = activeTrafficCars.begin(); it != activeTrafficCars.end(); ) {
            GD_ModularObject* car = *it;
            car->setTileXY(car->getTileX(), car->getTileY() + 1);
            
            if (car->getTileY() > 12) {
                // Return car to pool instead of respawning
                removeObject(car->getName());
                trafficCarPool.push_back(car);
                it = activeTrafficCars.erase(it);
                
                // Spawn new car from pool if available
                if (!trafficCarPool.empty()) {
                    GD_ModularObject* newCar = trafficCarPool.back();
                    trafficCarPool.pop_back();
                    positionRoadObject(newCar, 1 + (rand() % 4), 0);
                    addObject(newCar);
                    activeTrafficCars.push_back(newCar);
                }
            }
            else {
                // Reapply offset after position update
                car->getSprite()->move({250.0f, 0.0f});
                ++it;
            }
        }

        // Collision check - only if game is still active
        if (fuel > 0) {
            collisionSystem.listen(this, [&](GD_ModularObject* objA, GD_ModularObject* objB) {
                if (objA == playerCar || objB == playerCar) {
                    // Check if the other object is a traffic car
                    bool isTrafficCar = false;
                    for (auto* trafficCar : activeTrafficCars) {
                        if (objA == trafficCar || objB == trafficCar) {
                            isTrafficCar = true;
                            break;
                        }
                    }
                    if (isTrafficCar) {
                        fuel = 0; // Set fuel to 0 to trigger game over
                        std::cout << "COLLISION DETECTED! Game Over!" << std::endl;
                        g_finalScore = score;
                    }
                }
            });
        }

        // Check if fuel is depleted (game over) - handle scene transition
        if (fuel <= 0) {
            std::cout << "GAME OVER!" << std::endl;
            g_finalScore = score;
            
            // Use the existing scene manager instead of creating a new one
            GD_SceneManager* sman = GD_SceneManager::createInstance();
            sman->loadScene("GameOver");
            return;
        }

        // Fuel & score
        fuel -= 0.2f;
        score++;

        GD_TextObject* txt = (GD_TextObject*)findObject("score");
        txt->setText("SCORE: " + std::to_string(score));
        GD_TextObject* fuelTxt = (GD_TextObject*)findObject("fuel");
        std::stringstream ss;
        ss << std::fixed << std::setprecision(1) << fuel;
        fuelTxt->setText("FUEL: " + ss.str());
    }

    void onUnload() override {
        // Remove only active traffic cars from scene
        for (auto* car : activeTrafficCars) {
            removeObject(car->getName());
        }
        activeTrafficCars.clear();
        
        // Keep the pool for next game session
        removeAllObjects();
    }

    // Handle keyboard input
    void keyPressTrigger(sf::Keyboard::Scan keyCode) {
        int x = playerCar->getTileX();
        int y = playerCar->getTileY();

        if (keyCode == sf::Keyboard::Scan::Left) {
            if (x > 1) {
                playerCar->setTileXY(x - 1, y);  // Keep within road bounds (avoid left border)
                playerCar->getSprite()->move({250.0f, 0.0f});  // Reapply offset
            }
        }
        else if (keyCode == sf::Keyboard::Scan::Right) {
            if (x < 4) {
                playerCar->setTileXY(x + 1, y);  // Keep within road bounds (avoid right border)
                playerCar->getSprite()->move({250.0f, 0.0f});  // Reapply offset
            }
        }
        else if (keyCode == sf::Keyboard::Scan::Escape) {
        // Pause the game
        GD_SceneManager* sman = GD_SceneManager::createInstance();
        sman->loadScene("PauseMenu");
    }

    }

    void keyReleaseTrigger(sf::Keyboard::Scan keyCode) {
        // Not needed for simple left/right movement
    }
};

// Menu Engine - integrates with existing GD_BaseEngine architecture
class MenuScene : public GD_Scene {
private:
    int selectedIndex;
    std::vector<ACO_Button*> buttons;

public:
    MenuScene() : GD_Scene("MenuScene"), selectedIndex(0) {}

    void onLoad() override {
        // Clear buttons vector and reset selection
        buttons.clear();
        selectedIndex = 0;
        
        addObject(new ACO_Background("bg","0",50,12,5,0,0));
        addObject(new ACO_Background("bg2","5",50,12,1,250,0));
        addObject(new ACO_Background("bg3","6",50,12,4,300,0));
        addObject(new ACO_Background("bg4","7",50,12,1,500,0));
        addObject(new ACO_Background("bg5","0",50,12,5,550,0));
        addObject(new GD_TextObject("menu-title","ROAD FIGHTER",50,100));

        ACO_Button* playBtn = new ACO_Button("btn-play","PLAY");
        playBtn->setPosition(300, 200);
        playBtn->setSize(200, 80);
        playBtn->toggleSelected();
        buttons.push_back(playBtn);
        addObject(playBtn);

        ACO_Button* controlsBtn = new ACO_Button("btn-controls","CONTROLS");
        controlsBtn->setPosition(300, 300);
        controlsBtn->setSize(200, 80);
        buttons.push_back(controlsBtn);
        addObject(controlsBtn);

        ACO_Button* quitBtn = new ACO_Button("btn-quit","QUIT");
        quitBtn->setPosition(300, 400);
        quitBtn->setSize(200, 80);
        buttons.push_back(quitBtn);
        addObject(quitBtn);
    }

    void onUnload() override {
        buttons.clear();
        removeAllObjects();
    }

    void keyPressTrigger(sf::Keyboard::Scan keyCode){
        if (keyCode == sf::Keyboard::Scan::Up || keyCode == sf::Keyboard::Scan::Down) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex + 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }
        else if (keyCode == sf::Keyboard::Scan::Enter) {
            if (buttons[selectedIndex]->getName() == "btn-play") {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                sman->loadScene("GameScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-controls") {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                sman->loadScene("ControlsScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-quit") {
                exit(0);
            }
        }
    }

    void keyReleaseTrigger(sf::Keyboard::Scan){}
};

class ControlsScene : public GD_Scene {
public:
    ControlsScene() : GD_Scene("ControlsScene") {}

    void onLoad() override {
        addObject(new ACO_Background("bg","0",50,12,5,0,0));
        addObject(new ACO_Background("bg2","5",50,12,1,250,0));
        addObject(new ACO_Background("bg3","6",50,12,4,300,0));
        addObject(new ACO_Background("bg4","7",50,12,1,500,0));
        addObject(new ACO_Background("bg5","0",50,12,6,550,0));
        addObject(new GD_TextObject("controls-title","CONTROLS",50,100));
        addObject(new GD_TextObject("controls-info","LEFT/RIGHT: Move\nESC: Pause / Back",50,150));
    }

    void onUnload() override {
        removeAllObjects();
    }

    void keyPressTrigger(sf::Keyboard::Scan keyCode){
        if (keyCode == sf::Keyboard::Scan::Escape) {
            GD_SceneManager* sman = GD_SceneManager::createInstance();
            std::string previousScene = sman->getPreviousSceneName();
            
            // If there's a valid previous scene, return to it; otherwise default to MenuScene
            if (!previousScene.empty()) {
                sman->loadScene(previousScene);
            } else {
                sman->loadScene("MenuScene");
            }
        }
    }

    void keyReleaseTrigger(sf::Keyboard::Scan){}
};

class PauseMenuScene : public GD_Scene {
private:
    int selectedIndex;
    std::vector<ACO_Button*> buttons;

public:
    PauseMenuScene() : GD_Scene("PauseMenu"), selectedIndex(0) {}

    void onLoad() override {
        // Clear buttons vector and reset selection
        buttons.clear();
        selectedIndex = 0;
        
        addObject(new ACO_Background("bg","0",50,12,5,0,0));
        addObject(new ACO_Background("bg2","5",50,12,1,250,0));
        addObject(new ACO_Background("bg3","6",50,12,4,300,0));
        addObject(new ACO_Background("bg4","7",50,12,1,500,0));
        addObject(new ACO_Background("bg5","0",50,12,6,550,0));
        addObject(new GD_TextObject("pause-title","PAUSED",50,100));

        ACO_Button* resumeBtn = new ACO_Button("btn-resume","RESUME");
        resumeBtn->setPosition(300, 200);
        resumeBtn->setSize(200, 80);
        resumeBtn->toggleSelected();
        buttons.push_back(resumeBtn);
        addObject(resumeBtn);

        ACO_Button* controlsBtn = new ACO_Button("btn-controls","CONTROLS");
        controlsBtn->setPosition(300, 300);
        controlsBtn->setSize(200, 80);
        buttons.push_back(controlsBtn);
        addObject(controlsBtn);

        ACO_Button* quitBtn = new ACO_Button("btn-quit","QUIT");
        quitBtn->setPosition(300, 400);
        quitBtn->setSize(200, 80);
        buttons.push_back(quitBtn);
        addObject(quitBtn);
    }

    void onUnload() override {
        for (GD_GameObject* obj : getAllObjects())
            delete obj;
        removeAllObjects();
    }

    void keyPressTrigger(sf::Keyboard::Scan keyCode){
        if (keyCode == sf::Keyboard::Scan::Up || keyCode == sf::Keyboard::Scan::Down) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex + 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }
        else if (keyCode == sf::Keyboard::Scan::Enter) {
            if (buttons[selectedIndex]->getName() == "btn-resume") {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                sman->loadScene("GameScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-controls") {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                sman->loadScene("ControlsScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-quit") {
                exit(0);
            }
        }
    }

    void keyReleaseTrigger(sf::Keyboard::Scan){}
};

class GameOverScene : public GD_Scene {
private:
    int selectedIndex;
    std::vector<ACO_Button*> buttons;
    int finalScore;

public:
    GameOverScene() : GD_Scene("GameOver"), selectedIndex(0), finalScore(0) {}

    void onLoad() override {
        // Clear buttons vector and reset selection
        buttons.clear();
        selectedIndex = 0;
        
        addObject(new ACO_Background("bg","0",50,12,5,0,0));
        addObject(new ACO_Background("bg2","5",50,12,1,250,0));
        addObject(new ACO_Background("bg3","6",50,12,4,300,0));
        addObject(new ACO_Background("bg4","7",50,12,1,500,0));
        addObject(new ACO_Background("bg5","0",50,12,6,550,0));
        addObject(new GD_TextObject("gameover-title","GAME OVER",50,100));
        
        // Display final score from static variable
        GD_TextObject* scoreText = new GD_TextObject("final-score","FINAL SCORE: " + std::to_string(g_finalScore), 50, 150);
        addObject(scoreText);

        ACO_Button* restartBtn = new ACO_Button("btn-restart","RESTART");
        restartBtn->setPosition(300, 250);
        restartBtn->setSize(200, 80);
        restartBtn->toggleSelected();
        buttons.push_back(restartBtn);
        addObject(restartBtn);

        ACO_Button* menuBtn = new ACO_Button("btn-menu","MAIN MENU");
        menuBtn->setPosition(300, 350);
        menuBtn->setSize(200, 80);
        buttons.push_back(menuBtn);
        addObject(menuBtn);

        ACO_Button* quitBtn = new ACO_Button("btn-quit","QUIT");
        quitBtn->setPosition(300, 450);
        quitBtn->setSize(200, 80);
        buttons.push_back(quitBtn);
        addObject(quitBtn);
    }

    void onUnload() override {
        buttons.clear();
        removeAllObjects();
    }

    void keyPressTrigger(sf::Keyboard::Scan keyCode){
        if (keyCode == sf::Keyboard::Scan::Up || keyCode == sf::Keyboard::Scan::Down) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex + 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }
        else if (keyCode == sf::Keyboard::Scan::Enter) {
            if (buttons[selectedIndex]->getName() == "btn-restart") {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                sman->loadScene("GameScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-menu") {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                sman->loadScene("MenuScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-quit") {
                exit(0);
            }
        }
    }

    void keyReleaseTrigger(sf::Keyboard::Scan){}
};

class Game: public GD_ScenedGameEngine {
public:
    void init() override {
        GD_ScenedGameEngine::init();
        GD_SceneManager* sman = getSceneManager();

        // Register scenes
        sman->registerScene(new MenuScene());
        sman->registerScene(new GameScene());
        sman->registerScene(new ControlsScene());
        sman->registerScene(new PauseMenuScene());
        sman->registerScene(new GameOverScene());

        // Start at menu
        sman->loadScene("MenuScene");
    }

    void keyPressTrigger(sf::Keyboard::Scan keyCode) override {
        GD_SceneManager* sman = getSceneManager();
        if (auto menu = dynamic_cast<MenuScene*>(sman->getCurrentScene()))
            menu->keyPressTrigger(keyCode);
        if (auto game = dynamic_cast<GameScene*>(sman->getCurrentScene()))
            game->keyPressTrigger(keyCode);
        if (auto controls = dynamic_cast<ControlsScene*>(sman->getCurrentScene()))
            controls->keyPressTrigger(keyCode);
        if (auto pause = dynamic_cast<PauseMenuScene*>(sman->getCurrentScene()))
            pause->keyPressTrigger(keyCode);
        if (auto gameover = dynamic_cast<GameOverScene*>(sman->getCurrentScene()))
            gameover->keyPressTrigger(keyCode);
    }

    void keyReleaseTrigger(sf::Keyboard::Scan keyCode) override {
        GD_SceneManager* sman = getSceneManager();
        if (auto menu = dynamic_cast<MenuScene*>(sman->getCurrentScene()))
            menu->keyReleaseTrigger(keyCode);
        if (auto game = dynamic_cast<GameScene*>(sman->getCurrentScene()))
            game->keyReleaseTrigger(keyCode);
        if (auto controls = dynamic_cast<ControlsScene*>(sman->getCurrentScene()))
            controls->keyReleaseTrigger(keyCode);
        if (auto pause = dynamic_cast<PauseMenuScene*>(sman->getCurrentScene()))
            pause->keyReleaseTrigger(keyCode);
        if (auto gameover = dynamic_cast<GameOverScene*>(sman->getCurrentScene()))
            gameover->keyReleaseTrigger(keyCode);
    }

    ~Game() {
        GD_GameResource* resources = GD_GameResource::createInstance();
        delete resources;
        ACO_GameData* gameData = ACO_GameData::createInstance();
        delete gameData;
    }
};

int main()
{
    //MenuEngine engine;
    // MenuScene menu;
    //engine.run("Menu Prototype", 800, 600);
    // menu.run("Menu Prototype", 800, 600);
    Game game;
    game.run("Road Fighter Clone", 800, 600);
    return 0;
}