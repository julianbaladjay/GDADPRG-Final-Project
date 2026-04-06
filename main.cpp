#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include "src/GD_BaseEngine.h"
#include "src/GD_GameResource.h"
#include "src/GD_GameObject.h"
#include "src/ACO_Background.h"
#include "src/GD_TextObject.h"

#include "src/GD_2DBlockObject.h"

#include "src/GD_SceneManager.h"
#include "src/GD_Scene.h"
#include "src/GD_ScenedGameEngine.h"
#include "src/ACO_GameData.h"
#include "src/ACO_Button.h"

#include "src/ACO_ColliderComp.h"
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
    std::vector<GD_ModularObject*> roadTiles;
    std::vector<GD_ModularObject*> trafficCarPool;
    std::vector<GD_ModularObject*> activeTrafficCars;
    float fuel;
    int score;
    CollisionSystem collisionSystem;
    const int TRAFFIC_CAR_POOL_SIZE = 10;

    sf::Music bgMusic;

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
        ACO_GameData* gameData = ACO_GameData::createInstance();
        auto snapshot = gameData->getObjSnapshot();

        if (!bgMusic.openFromFile("music/cruise_control.mp3")) {
            std::cerr << "Error loading background music!" << std::endl;
        } else {
            bgMusic.setLooping(true);  // loop forever
            bgMusic.setVolume(50);   // volume 0–100
            bgMusic.play();
        }


        if (!snapshot.empty()) {
            // Restore previous objects
            for (GD_GameObject* obj : snapshot) {
                addObject(obj);
            }
            gameData->clearObjSnapshot();

            // Restore values
            score = gameData->getScore();
            fuel  = gameData->getFuel();

            // Update UI text immediately
            if (auto txt = dynamic_cast<GD_TextObject*>(findObject("score"))) {
                txt->setText("SCORE: " + std::to_string(score));
            }
            if (auto fuelTxt = dynamic_cast<GD_TextObject*>(findObject("fuel"))) {
                std::stringstream ss;
                ss << std::fixed << std::setprecision(1) << fuel;
                fuelTxt->setText("FUEL: " + ss.str());
            }
        }
        else {
            // Fresh start logic
            fuel = 100.0f;
            score = 0;

            removeAllObjects();
            roadTiles.clear();
            activeTrafficCars.clear();

            if (trafficCarPool.empty()) {
                for (int i = 0; i < TRAFFIC_CAR_POOL_SIZE; i++) {
                    GD_ModularObject* pooledCar = ACO_GameCharFactory::makeTrafficCar("pooled_traffic_" + std::to_string(i), 50);
                    trafficCarPool.push_back(pooledCar);
                }
            }

            addObject(new ACO_Background("bg","0",50,12,5,0,0));
            addObject(new ACO_Background("bg2","0",50,12,5,550,0));

            for (int i = 0; i < 6; i++) {
                for (int j = 0; j < 12; j++) {
                    std::string textureName = (i == 0) ? "5" : (i == 5) ? "7" : "6";
                    GD_ModularObject* roadTile = new GD_ModularObject("road" + std::to_string(i * 12 + j), textureName, 50);
                    positionRoadObject(roadTile, i, j);
                    addObject(roadTile);
                    roadTiles.push_back(roadTile);
                }
            }

            playerCar = ACO_GameCharFactory::makePlayerCar("player", 50);
            positionRoadObject(playerCar, 2, 10);
            addObject(playerCar);

            for (int i = 0; i < 3; i++) {
                if (!trafficCarPool.empty()) {
                    GD_ModularObject* enemy = trafficCarPool.back();
                    trafficCarPool.pop_back();
                    positionRoadObject(enemy, 1 + (rand() % 4), -1);
                    addObject(enemy);
                    activeTrafficCars.push_back(enemy);
                }
            }

            // Fuel spawn
            GD_ModularObject* fuelPowerup = ACO_GameCharFactory::makeFuelPowerup("fuel_powerup_obj", 50);
            positionRoadObject(fuelPowerup, 1 + (rand() % 4), -3);
            addObject(fuelPowerup);


            addObject(new GD_TextObject("score", "SCORE: 0", 20, 10));
            addObject(new GD_TextObject("fuel", "FUEL: 100", 20, 40));
        }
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

        GD_ModularObject* fuelPowerup = (GD_ModularObject*)findObject("fuel_powerup_obj");
        if (fuelPowerup) {
            fuelPowerup->setTileXY(fuelPowerup->getTileX(), fuelPowerup->getTileY() + 1);
            fuelPowerup->getSprite()->move({250.0f, 0.0f});

            if (fuelPowerup->getTileY() > 12) {
                positionRoadObject(fuelPowerup, 1 + (rand() % 4), -3);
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
                        fuel -= 10.0f; // Decrease fuel on collision
                        g_finalScore = score;
                    }

                    // Fuel collision
                    if ((objA->getName() == "fuel_powerup_obj") || (objB->getName() == "fuel_powerup_obj")) {
                        fuel = std::min(fuel + 10.0f, 100.0f);

                        score += 100;

                        //cheat to demonstrate win condition
                        //score += 10000;

                        GD_TextObject* fuelTxt = (GD_TextObject*)findObject("fuel");
                        std::stringstream ss;
                        ss << std::fixed << std::setprecision(1) << fuel;
                        fuelTxt->setText("FUEL: " + ss.str());

                        GD_ModularObject* powerupObj = (objA->getName() == "fuel_powerup_obj" ? objA : objB);
                        positionRoadObject(powerupObj, 1 + (rand() % 4), -3);
                    }

                    }
            });
        }

        // Check if fuel is depleted (game over) - handle scene transition
        if (fuel <= 0) {
            g_finalScore = score;
            
            // Use the existing scene manager instead of creating a new one
            GD_SceneManager* sman = GD_SceneManager::createInstance();
            sman->loadScene("GameOver");
            return;
        }

        // win condition
        if (score >= 20000) {
            g_finalScore = score;
            GD_SceneManager* sman = GD_SceneManager::createInstance();
            sman->loadScene("WinScene");   // You’ll need to create this scene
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


    void onUnload() override 
    {
        ACO_GameData* gameData = ACO_GameData::createInstance();
        for (GD_GameObject* obj : getAllObjects())
            gameData->addObjSnapshot(obj);
        removeAllObjects();

        gameData->setScore(score);
        gameData->setSpeed(1.0f); // or whatever speed you use
        gameData->setFuel(fuel);  // you may need to add fuel tracking

        bgMusic.stop();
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

        if (keyCode == sf::Keyboard::Scan::Up) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex - 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }

        else if (keyCode == sf::Keyboard::Scan::Down) {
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

        if (keyCode == sf::Keyboard::Scan::Up) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex - 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }

        else if (keyCode == sf::Keyboard::Scan::Down) {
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

        if (keyCode == sf::Keyboard::Scan::Up) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex - 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }

        else if (keyCode == sf::Keyboard::Scan::Down) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex + 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }

        else if (keyCode == sf::Keyboard::Scan::Enter) {
            GD_SceneManager* sman = GD_SceneManager::createInstance();
            ACO_GameData* gameData = ACO_GameData::createInstance();

            if (buttons[selectedIndex]->getName() == "btn-restart") {
                gameData->clearObjSnapshot();
                gameData->setScore(0);
                gameData->setFuel(100.0f);
                sman->loadScene("GameScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-menu") {
                gameData->clearObjSnapshot();
                sman->loadScene("MenuScene");
            }
            else if (buttons[selectedIndex]->getName() == "btn-quit") {
                exit(0);
            }
        }
    }

    void keyReleaseTrigger(sf::Keyboard::Scan){}
};

class WinScene : public GD_Scene {
    private:
    int selectedIndex;
    std::vector<ACO_Button*> buttons;
    int finalScore;

    public:
        WinScene() : GD_Scene("WinScene"), selectedIndex(0) {}

        void onLoad() override {
            buttons.clear();
            selectedIndex = 0;

            addObject(new ACO_Background("bg","0",50,12,5,0,0));
            addObject(new ACO_Background("bg2","5",50,12,1,250,0));
            addObject(new ACO_Background("bg3","6",50,12,4,300,0));
            addObject(new ACO_Background("bg4","7",50,12,1,500,0));
            addObject(new ACO_Background("bg5","0",50,12,6,550,0));
            addObject(new GD_TextObject("winText", "YOU WIN!", 50,100));
            //addObject(new GD_TextObject("finalScore", "FINAL SCORE: " + std::to_string(g_finalScore), 200, 250));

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
            // Nothing special to save for win scene
            buttons.clear();
            removeAllObjects();
        }

        // void keyPressTrigger(sf::Keyboard::Scan keyCode){

        //     if (keyCode == sf::Keyboard::Scan::Up) {
        //         buttons[selectedIndex]->toggleSelected();
        //         selectedIndex = (selectedIndex - 1) % buttons.size();
        //         buttons[selectedIndex]->toggleSelected();
        //     }

        //     else if (keyCode == sf::Keyboard::Scan::Down) {
        //         buttons[selectedIndex]->toggleSelected();
        //         selectedIndex = (selectedIndex + 1) % buttons.size();
        //         buttons[selectedIndex]->toggleSelected();
        //     }

        //     else if (keyCode == sf::Keyboard::Scan::Enter) {
        //         GD_SceneManager* sman = GD_SceneManager::createInstance();
        //         ACO_GameData* gameData = ACO_GameData::createInstance();

        //         if (buttons[selectedIndex]->getName() == "btn-restart") {
        //             gameData->clearObjSnapshot();
        //             gameData->setScore(0);
        //             gameData->setFuel(100.0f);
        //             sman->loadScene("GameScene");
        //         }
        //         else if (buttons[selectedIndex]->getName() == "btn-menu") {
        //             gameData->clearObjSnapshot();
        //             sman->loadScene("MenuScene");
        //         }
        //         else if (buttons[selectedIndex]->getName() == "btn-quit") {
        //             exit(0);
        //         }
        //     }
        // }

        void keyPressTrigger(sf::Keyboard::Scan keyCode){
            if (keyCode == sf::Keyboard::Scan::Up) {
                buttons[selectedIndex]->toggleSelected();
                selectedIndex = (selectedIndex - 1 + buttons.size()) % buttons.size();
                buttons[selectedIndex]->toggleSelected();
            }
            else if (keyCode == sf::Keyboard::Scan::Down) {
                buttons[selectedIndex]->toggleSelected();
                selectedIndex = (selectedIndex + 1) % buttons.size();
                buttons[selectedIndex]->toggleSelected();
            }
            else if (keyCode == sf::Keyboard::Scan::Enter) {
                GD_SceneManager* sman = GD_SceneManager::createInstance();
                ACO_GameData* gameData = ACO_GameData::createInstance();

                if (buttons[selectedIndex]->getName() == "btn-restart") {
                    gameData->clearObjSnapshot();
                    gameData->setScore(0);
                    gameData->setFuel(100.0f);
                    sman->loadScene("GameScene");
                }
                else if (buttons[selectedIndex]->getName() == "btn-menu") {
                    gameData->clearObjSnapshot();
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
        sman->registerScene(new WinScene());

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
        if(auto win = dynamic_cast<WinScene*>(sman->getCurrentScene()))
            win->keyPressTrigger(keyCode);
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
        if(auto win = dynamic_cast<WinScene*>(sman->getCurrentScene()))
            win->keyReleaseTrigger(keyCode);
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
    Game game;
    game.run("Road Fighter Clone", 800, 600);
    return 0;
}