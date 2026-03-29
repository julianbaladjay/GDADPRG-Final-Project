#pragma once

#include "GD_Component.h"
#include "GD_GameObject.h"
#include <vector>

class ACO_GameData{
	public:
	    static ACO_GameData* createInstance();
	    
        int getScore();
        void setScore(int val);
        float getSpeed();
        void setSpeed(float val);
        
        void addObjSnapshot(GD_GameObject* obj);
        void clearObjSnapshot();
        std::vector<GD_GameObject*> getObjSnapshot();
    private:
        static ACO_GameData* myInstance;
        int score;
        float speed;
        std::vector<GD_GameObject*> snapshot;
        ACO_GameData();
        
};
