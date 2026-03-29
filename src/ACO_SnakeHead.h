#pragma once

#include "GD_ModularObject.h"
#include "GD_Trn.h"

#define DIRECTION_UP 1
#define DIRECTION_DOWN 2
#define DIRECTION_LEFT 3
#define DIRECTION_RIGHT 4

class ACO_SnakeHead: public GD_ModularObject{
	private:
        int snakeDirection, prevDirection, bodyDirection;
	public:
	    ACO_SnakeHead(std::string id, int size);
	    int getBodyDirection();
	    int getCurrDirection();

		void moveUp();
		void moveDown();
		void moveLeft();
		void moveRight();
		
        void update(sf::Time deltaTime);
};
