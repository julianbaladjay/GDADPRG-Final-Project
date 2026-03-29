#pragma once

#include "GD_ModularObject.h"
#include "ACO_SnakeHead.h"
#include "ACO_SnakePool.h"
#include "GD_Trn.h"

#define DIRECTION_UP 1
#define DIRECTION_DOWN 2
#define DIRECTION_LEFT 3
#define DIRECTION_RIGHT 4

// Sizes do not consider the head
#define SNAKE_INIT_SIZE 4
#define SNAKE_MAX_SIZE 99

class ACO_SnakeBody: public GD_ModularObject{
	private:
		std::vector<GD_ModularObject*> snakeObjects;
        std::vector<int> snakeDirections;
        ACO_SnakePool* pool;
        void adjustTexture(int idx);
        ACO_SnakeHead* headRef;
	public:
	    ACO_SnakeBody(std::string id, ACO_SnakeHead* head, int tileSize); 
		~ACO_SnakeBody();
		void growSnakeSize();
		void resetSnakeSize();
		std::vector<GD_ModularObject*> getAllParts();
		
		bool isPointInBody(int x, int y);
		void moveUp();
		void moveDown();
		void moveLeft();
		void moveRight();
		
        void init();
        void update(sf::Time deltaTime);
        void draw(sf::RenderWindow *window);
};
