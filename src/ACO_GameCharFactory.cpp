#include "ACO_GameCharFactory.h"

GD_ModularObject* ACO_GameCharFactory::makePlayerCar(std::string objName, float tileSize) {
    GD_ModularObject* car = new GD_ModularObject(objName, "54", tileSize);
    car->attachComponent(new ACO_ColliderComp(tileSize));
    return car;
}

GD_ModularObject* ACO_GameCharFactory::makeTrafficCar(std::string objName, float tileSize) {
    GD_ModularObject* car = new GD_ModularObject(objName, "32", tileSize);
    car->attachComponent(new ACO_ColliderComp(tileSize));
    return car;
}

GD_ModularObject* ACO_GameCharFactory::makeFuelPowerup(std::string objName, float tileSize) {
    GD_ModularObject* fuel = new GD_ModularObject(objName, "70", tileSize);
    fuel->attachComponent(new ACO_ColliderComp(tileSize)); // same as cars
    return fuel;
}