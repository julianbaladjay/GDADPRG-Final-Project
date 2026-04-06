#include "ACO_GameData.h"

ACO_GameData* ACO_GameData::myInstance = nullptr;

ACO_GameData* ACO_GameData::createInstance(){
    if(myInstance == nullptr)
        myInstance = new ACO_GameData();
    return myInstance;
}
ACO_GameData::ACO_GameData(){this->score=0; this->speed=1.0f; this->fuel = 100.0f;}

int ACO_GameData::getScore(){ return score; }
void ACO_GameData::setScore(int val){this->score = val;}
float ACO_GameData::getSpeed(){ return speed; }
 void ACO_GameData::setSpeed(float val){this->speed = val;}
 float ACO_GameData::getFuel() { return fuel; }
void ACO_GameData::setFuel(float val) { this->fuel = val; }
        
void ACO_GameData::addObjSnapshot(GD_GameObject* obj){snapshot.push_back(obj);}
void ACO_GameData::clearObjSnapshot(){snapshot.clear();}
std::vector<GD_GameObject*> ACO_GameData::getObjSnapshot(){return snapshot;}
