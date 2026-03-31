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
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <sstream>
#include <iomanip>
#include <optional>

// collision detection system
class CollisionSystem {
public:
    bool objectCollisionCheck(ACO_ColliderComp* obj1, ACO_ColliderComp* obj2) {
        sf::Rect<float> r1({ obj1->getX(), obj1->getY() }, { obj1->getWidth(), obj1->getHeight() });
        sf::Rect<float> r2({ obj2->getX(), obj2->getY() }, { obj2->getWidth(), obj2->getHeight() });
        std::optional<sf::FloatRect> result = r1.findIntersection(r2);
        return result.has_value();
    }

    void listen(GD_Scene* scene, std::function<void(GD_ModularObject*, GD_ModularObject*)> onCollision) {
        std::vector<GD_ModularObject*> regColObj;
        for (GD_GameObject* obj : scene->getAllObjects()) {
            GD_ModularObject* modObj = dynamic_cast<GD_ModularObject*>(obj);
            if (modObj && modObj->getComponent("ACO_ColliderComp"))
                regColObj.push_back(modObj);
        }
        for (int i = 0; i < (int)regColObj.size(); i++) {
            if (i == (int)regColObj.size() - 1) continue;
            for (int j = i + 1; j < (int)regColObj.size(); j++) {
                ACO_ColliderComp* c1 = (ACO_ColliderComp*)regColObj[i]->getComponent("ACO_ColliderComp");
                ACO_ColliderComp* c2 = (ACO_ColliderComp*)regColObj[j]->getComponent("ACO_ColliderComp");
                if (objectCollisionCheck(c1, c2)) onCollision(regColObj[i], regColObj[j]);
            }
        }
    }
};

// game scene
class GameScene : public GD_Scene {
private:
    GD_ModularObject* playerCar;
    std::vector<GD_ModularObject*> trafficCars;
    std::vector<GD_ModularObject*> roadTiles;
    float fuel;
    int score;
    CollisionSystem collisionSystem;

public:
    GameScene() : GD_Scene("GameScene"), playerCar(nullptr), fuel(100.0f), score(0) {}

    void onLoad() override {
        addObject(new ACO_Background("bg", "0", 50, 12, 5, 0, 0));
        addObject(new ACO_Background("bg2", "0", 50, 12, 5, 550, 0));
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 12; j++) {
                std::string tex = (i == 0) ? "5" : (i == 5) ? "7" : "6";
                GD_ModularObject* tile = new GD_ModularObject("road" + std::to_string(i * 12 + j), tex, 50);
                tile->setTileXY(i, j); tile->getSprite()->move({ 250.0f, 0.0f });
                addObject(tile); roadTiles.push_back(tile);
            }
        }
        playerCar = new GD_ModularObject("player", "54", 50);
        playerCar->attachComponent(new ACO_ColliderComp(50.0f));
        playerCar->setTileXY(2, 10); playerCar->getSprite()->move({ 250.0f, 0.0f });
        addObject(playerCar);

        for (int i = 0; i < 3; i++) {
            GD_ModularObject* enemy = new GD_ModularObject("enemy" + std::to_string(i), "32", 50);
            enemy->attachComponent(new ACO_ColliderComp(50.0f));
            enemy->setTileXY(1 + (rand() % 4), -1 * (i * 4)); enemy->getSprite()->move({ 250.0f, 0.0f });
            addObject(enemy); trafficCars.push_back(enemy);
        }
        addObject(new GD_TextObject("score", "SCORE: 0", 20, 10));
        addObject(new GD_TextObject("fuel", "FUEL: 100", 20, 40));
    }

    void update(sf::Time dt) override {
        for (auto& tile : roadTiles) {
            tile->setTileXY(tile->getTileX(), tile->getTileY() + 1);
            if (tile->getTileY() > 11) tile->setTileXY(tile->getTileX(), 0);
            tile->getSprite()->move({ 250.0f, 0.0f });
        }
        for (auto& car : trafficCars) {
            car->setTileXY(car->getTileX(), car->getTileY() + 1);
            if (car->getTileY() > 12) car->setTileXY(1 + (rand() % 4), -2);
            car->getSprite()->move({ 250.0f, 0.0f });
        }
        collisionSystem.listen(this, [&](GD_ModularObject* a, GD_ModularObject* b) {
            if (a == playerCar || b == playerCar) {
                fuel -= 20.0f;
                GD_ModularObject* enemy = (a == playerCar) ? b : a;
                enemy->setTileXY(1 + (rand() % 4), -2); enemy->getSprite()->move({ 250.0f, 0.0f });
            }
            });
        fuel -= 0.05f; score++;
        if (fuel <= 0) GD_SceneManager::createInstance()->loadScene("MenuScene");
        ((GD_TextObject*)findObject("score"))->setText("SCORE: " + std::to_string(score));
        std::stringstream ss; ss << std::fixed << std::setprecision(1) << fuel;
        ((GD_TextObject*)findObject("fuel"))->setText("FUEL: " + ss.str());
    }

    void sceneKeyPress(sf::Keyboard::Scan code) {
        int x = playerCar->getTileX();
        bool moved = false;

        if (code == sf::Keyboard::Scan::Left && x > 1) {
            playerCar->setTileXY(x - 1, playerCar->getTileY());
            moved = true;
        }
        else if (code == sf::Keyboard::Scan::Right && x < 4) {
            playerCar->setTileXY(x + 1, playerCar->getTileY());
            moved = true;
        }
        else if (code == sf::Keyboard::Scan::Escape) {
            GD_SceneManager::createInstance()->loadScene("PauseMenu");
        }

        if (moved) {
            playerCar->getSprite()->move({ 250.0f, 0.0f });
        }
    }

    void onUnload() override { roadTiles.clear(); trafficCars.clear(); removeAllObjects(); }
};

// main menu scene
class MenuScene : public GD_Scene {
private:
    int selectedIndex;
    std::vector<ACO_Button*> buttons;
public:
    MenuScene() : GD_Scene("MenuScene"), selectedIndex(0) {}
    void onLoad() override {
        buttons.clear();
        selectedIndex = 0;
        addObject(new ACO_Background("bg", "0", 50, 12, 5, 0, 0));
        addObject(new ACO_Background("bg2", "5", 50, 12, 1, 250, 0));
        addObject(new ACO_Background("bg3", "6", 50, 12, 4, 300, 0));
        addObject(new ACO_Background("bg4", "7", 50, 12, 1, 500, 0));
        addObject(new ACO_Background("bg5", "0", 50, 12, 5, 550, 0));
        addObject(new GD_TextObject("menu-title", "ROAD FIGHTER", 50, 100));

        ACO_Button* playBtn = new ACO_Button("btn-play", "PLAY");
        playBtn->setPosition(300, 200); playBtn->setSize(200, 80);
        playBtn->toggleSelected(); buttons.push_back(playBtn); addObject(playBtn);

        ACO_Button* controlsBtn = new ACO_Button("btn-controls", "CONTROLS");
        controlsBtn->setPosition(300, 300); controlsBtn->setSize(200, 80);
        buttons.push_back(controlsBtn); addObject(controlsBtn);

        ACO_Button* quitBtn = new ACO_Button("btn-quit", "QUIT");
        quitBtn->setPosition(300, 400); quitBtn->setSize(200, 80);
        buttons.push_back(quitBtn); addObject(quitBtn);
    }
    void update(sf::Time dt) override {}
    void sceneKeyPress(sf::Keyboard::Scan code) {
        if (code == sf::Keyboard::Scan::Up || code == sf::Keyboard::Scan::Down) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex + 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }
        else if (code == sf::Keyboard::Scan::Enter) {
            if (buttons[selectedIndex]->getName() == "btn-play")
                GD_SceneManager::createInstance()->loadScene("GameScene");
            else if (buttons[selectedIndex]->getName() == "btn-quit")
                exit(0);
        }
    }
    void onUnload() override { buttons.clear(); removeAllObjects(); }
};

// pause menu scene
class PauseMenuScene : public GD_Scene {
private:
    int selectedIndex;
    std::vector<ACO_Button*> buttons;

public:
    PauseMenuScene() : GD_Scene("PauseMenu"), selectedIndex(0) {}

    void onLoad() override {
        buttons.clear();
        selectedIndex = 0;

        // backgroundd for pause menu
        addObject(new ACO_Background("bg", "0", 50, 12, 5, 0, 0));     
        addObject(new ACO_Background("bg2", "5", 50, 12, 1, 250, 0));  
        addObject(new ACO_Background("bg3", "6", 50, 12, 4, 300, 0));  
        addObject(new ACO_Background("bg4", "7", 50, 12, 1, 500, 0));  
        addObject(new ACO_Background("bg5", "0", 50, 12, 5, 550, 0));  

        addObject(new GD_TextObject("pause-title", "PAUSED", 50, 100));

        // positioning of the buttons
        ACO_Button* resumeBtn = new ACO_Button("btn-resume", "RESUME");
        resumeBtn->setPosition(300, 200); resumeBtn->setSize(200, 80);
        resumeBtn->toggleSelected();
        buttons.push_back(resumeBtn); addObject(resumeBtn);

        ACO_Button* controlsBtn = new ACO_Button("btn-controls", "CONTROLS");
        controlsBtn->setPosition(300, 300); controlsBtn->setSize(200, 80);
        buttons.push_back(controlsBtn); addObject(controlsBtn);

        ACO_Button* quitBtn = new ACO_Button("btn-quit", "QUIT");
        quitBtn->setPosition(300, 400); quitBtn->setSize(200, 80);
        buttons.push_back(quitBtn); addObject(quitBtn);
    }

    void update(sf::Time dt) override {}

    // navigation logic
    void sceneKeyPress(sf::Keyboard::Scan code) {
        if (code == sf::Keyboard::Scan::Up) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex - 1 + buttons.size()) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }
        else if (code == sf::Keyboard::Scan::Down) {
            buttons[selectedIndex]->toggleSelected();
            selectedIndex = (selectedIndex + 1) % buttons.size();
            buttons[selectedIndex]->toggleSelected();
        }
        else if (code == sf::Keyboard::Scan::Enter) {
            std::string name = buttons[selectedIndex]->getName();
            if (name == "btn-resume")
                GD_SceneManager::createInstance()->loadScene("GameScene");
            else if (name == "btn-controls")
                GD_SceneManager::createInstance()->loadScene("ControlsScene");
            else if (name == "btn-quit")
                exit(0);
        }
    }

    void onUnload() override { buttons.clear(); removeAllObjects(); }
};
// engine
class Game : public GD_ScenedGameEngine {
public:
    void init() override {
        GD_ScenedGameEngine::init();
        getSceneManager()->registerScene(new MenuScene());
        getSceneManager()->registerScene(new GameScene());
        getSceneManager()->registerScene(new PauseMenuScene());
        getSceneManager()->loadScene("MenuScene");
    }

    void keyPressTrigger(sf::Keyboard::Scan code) override {
        GD_Scene* current = getSceneManager()->getCurrentScene();
        if (!current) return;
        if (auto s = dynamic_cast<MenuScene*>(current)) s->sceneKeyPress(code);
        else if (auto s = dynamic_cast<GameScene*>(current)) s->sceneKeyPress(code);
        else if (auto s = dynamic_cast<PauseMenuScene*>(current)) s->sceneKeyPress(code);
    }

    void keyReleaseTrigger(sf::Keyboard::Scan code) override {}

    ~Game() {
        delete GD_GameResource::createInstance();
        delete ACO_GameData::createInstance();
    }
};

int main() {
    Game game;
    game.run("Road Fighter Clone", 800, 600);
    return 0;
}