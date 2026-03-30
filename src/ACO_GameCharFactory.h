#pragma once

#include "GD_ModularObject.h"
#include "ACO_SnakeHead.h"
#include "ACO_SnakeBody.h"
#include "ACO_ColliderComp.h"
#include "ACO_SnakeColliderComp.h"
#include "ACO_EnemyAIComp.h"

class ACO_GameCharFactory{
	public:
	    static GD_ModularObject* makeFood(std::string objName,float tileSize);
	    static GD_ModularObject* makeFrog(std::string objName,
	        ACO_SnakeHead* target, float tileSize);
	    static GD_ModularObject* makeAimer(std::string objName,float tileSize);
	    static ACO_SnakeHead* makeSnakeHead(GD_ModularObject* aim1, 
            GD_ModularObject* aim2, int startX, int startY, float tileSize);
        static ACO_SnakeBody* makeSnakeBody(ACO_SnakeHead* snakeHead, float tileSize);
		static GD_ModularObject* makePlayerCar(std::string objName, float tileSize);
		static GD_ModularObject* makeTrafficCar(std::string objName, float tileSize);
};
