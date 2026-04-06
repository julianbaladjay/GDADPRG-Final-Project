#pragma once

#include "GD_ModularObject.h"
#include "ACO_ColliderComp.h"

class ACO_GameCharFactory{
	public:
		static GD_ModularObject* makePlayerCar(std::string objName, float tileSize);
		static GD_ModularObject* makeTrafficCar(std::string objName, float tileSize);
		static GD_ModularObject* makeFuelPowerup(std::string objName, float tileSize);
};
