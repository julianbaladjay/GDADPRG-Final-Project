#pragma once

#include "GD_ModularObject.h"
#include "ACO_ColliderComp.h"

class ACO_SnakePool{
	public:
	    ACO_SnakePool(int maxPoolSize,int tileSize);
	    ~ACO_SnakePool();
	    GD_ModularObject* requestObject();
	    void releaseObject(GD_ModularObject* obj);
    private:
        std::vector<GD_ModularObject*> objectPool;
        int maxPoolSize, tileSize;
};
