#include "ACO_SnakeColliderComp.h"

ACO_SnakeColliderComp::ACO_SnakeColliderComp(float tileSize):
        GD_Component("ACO_SnakeColliderComp"){
    this->tileSize = tileSize;
}

void ACO_SnakeColliderComp::perform(sf::Time deltaTime){}

std::vector<ACO_ColliderComp*> ACO_SnakeColliderComp::getAllColliders(){
    ACO_SnakeBody* owner = (ACO_SnakeBody*)getOwner();
    std::vector<ACO_ColliderComp*> ret;
    for(GD_ModularObject* obj: owner->getAllParts()){
        ACO_ColliderComp* item = (ACO_ColliderComp*)obj->getComponent("ACO_ColliderComp");
        ret.push_back(item);
    }
    return ret;
}
