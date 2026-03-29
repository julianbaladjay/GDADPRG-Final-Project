#pragma once

#include "GD_Component.h"
#include "ACO_ColliderComp.h"
#include "ACO_SnakeBody.h"

#include "GD_ModularObject.h"
#include <SFML/Graphics.hpp>

class ACO_SnakeColliderComp: public GD_Component{
	public:
	    ACO_SnakeColliderComp(float tileSize);
	    void perform(sf::Time deltaTime);
	    std::vector<ACO_ColliderComp*> getAllColliders();
    private:
        float tileSize;
};
