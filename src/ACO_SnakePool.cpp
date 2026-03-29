#include "ACO_SnakePool.h"

ACO_SnakePool::ACO_SnakePool(int maxPoolSize,int tileSize){
    this->maxPoolSize = maxPoolSize;
    this->tileSize = tileSize;
}

ACO_SnakePool::~ACO_SnakePool(){
    for(GD_ModularObject* obj: objectPool)
        if(obj!=nullptr)
            delete obj;
}

GD_ModularObject* ACO_SnakePool::requestObject(){
    for(int i=0; i<objectPool.size(); i++){
        GD_ModularObject* obj = objectPool[i];
        if(obj!=nullptr){
            std::cout << " Aquire: " << obj->getName() << std::endl;
            objectPool[i] = nullptr;
            return obj;
        }
    }
    if(objectPool.size()<maxPoolSize){
        objectPool.push_back(nullptr);
        GD_ModularObject* obj = new GD_ModularObject(
            "snake"+std::to_string(objectPool.size()),
            "Snake_Head1",tileSize);
        obj->attachComponent(new ACO_ColliderComp(tileSize));
        std::cout << " Create: " << obj->getName() << std::endl;
        return obj;
    }
    std::cout << " Cannot create part"<< std::endl;
    return nullptr;
}
        
void ACO_SnakePool::releaseObject(GD_ModularObject* obj){
    for(int i=0; i<objectPool.size(); i++)
        if(objectPool[i]==nullptr){
            std::cout << "Release: " << obj->getName() << std::endl;
            objectPool[i] = obj;
            obj->getSprite()->setRotation(sf::degrees(0));
            obj->setTileXY(-1,-1);
            return;
        }
}
