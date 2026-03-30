#include "ACO_GameCharFactory.h"

GD_ModularObject* ACO_GameCharFactory::makeFood(std::string objName,float tileSize){
    int rand = std::rand()%5 + 1;
    GD_ModularObject* food = new GD_ModularObject(objName,  
        "Fruit"+std::to_string(rand), tileSize);
    food->attachComponent(new ACO_ColliderComp(tileSize));
    return food;
}

GD_ModularObject* ACO_GameCharFactory::makeFrog(std::string objName,
        ACO_SnakeHead* target, float tileSize){
    GD_ModularObject* food = new GD_ModularObject(objName, "Frog", tileSize);
    food->attachComponent(new ACO_ColliderComp(tileSize));
    food->attachComponent(new ACO_EnemyAIComp(target));
    return food;
}

GD_ModularObject* ACO_GameCharFactory::makeAimer(std::string objName,float tileSize){
    GD_ModularObject* aimer = new GD_ModularObject(objName,"Crosshair",tileSize);
    return aimer;
}

ACO_SnakeHead* ACO_GameCharFactory::makeSnakeHead(GD_ModularObject* aim1, 
        GD_ModularObject* aim2, int startX, int startY, float tileSize){
    ACO_SnakeHead* head = new ACO_SnakeHead("snake_head", tileSize);
    head->attachComponent(new ACO_ColliderComp(tileSize));
    head->setTileXY(startX,startY);
    aim1->setTileXY(startX,startY-1);
    aim2->setTileXY(startX,startY-2);
    head->attachChild(aim1);
    head->attachChild(aim2);
    return head;
}

ACO_SnakeBody* ACO_GameCharFactory::makeSnakeBody(ACO_SnakeHead* snakeHead,
        float tileSize){
    ACO_SnakeBody* snake = new ACO_SnakeBody("snake_body",snakeHead, tileSize);
    snake->attachComponent(new ACO_SnakeColliderComp(tileSize));
    return snake;
}

GD_ModularObject* ACO_GameCharFactory::makePlayerCar(std::string objName, float tileSize) {
    GD_ModularObject* car = new GD_ModularObject(objName, "PlayerCar", tileSize);
    car->attachComponent(new ACO_ColliderComp(tileSize));
    return car;
}

GD_ModularObject* ACO_GameCharFactory::makeTrafficCar(std::string objName, float tileSize) {
    GD_ModularObject* car = new GD_ModularObject(objName, "TrafficCar", tileSize);
    car->attachComponent(new ACO_ColliderComp(tileSize));
    return car;
}

