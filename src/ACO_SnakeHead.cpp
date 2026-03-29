#include "ACO_SnakeHead.h"

ACO_SnakeHead::ACO_SnakeHead(std::string id, int tileSize):
        GD_ModularObject(id,"Snake_Head1",tileSize){
    snakeDirection = DIRECTION_UP;
    prevDirection = snakeDirection;
    bodyDirection = snakeDirection;
    GD_Trn::turnLeft(this);
    GD_Trn::turnLeft(this);
}

int ACO_SnakeHead::getBodyDirection(){
    return bodyDirection;
}

int ACO_SnakeHead::getCurrDirection(){
    return snakeDirection;
}

void ACO_SnakeHead::moveUp(){
    if(prevDirection != DIRECTION_DOWN)
        snakeDirection = DIRECTION_UP;
}

void ACO_SnakeHead::moveDown(){
    if(prevDirection != DIRECTION_UP)
        snakeDirection = DIRECTION_DOWN;
}

void ACO_SnakeHead::moveLeft(){
    if(prevDirection != DIRECTION_RIGHT)
        snakeDirection = DIRECTION_LEFT;
}

void ACO_SnakeHead::moveRight(){
    if(prevDirection != DIRECTION_LEFT)
        snakeDirection = DIRECTION_RIGHT;
}

void ACO_SnakeHead::update(sf::Time deltaTime){
    switch(snakeDirection){
        case DIRECTION_UP: GD_Trn::moveUp(this); break;
        case DIRECTION_DOWN: GD_Trn::moveDown(this); break;
        case DIRECTION_LEFT: GD_Trn::moveLeft(this); break;
        case DIRECTION_RIGHT: GD_Trn::moveRight(this); break;
    }//end switch
    
    if(prevDirection != snakeDirection){
        if( prevDirection == DIRECTION_UP && snakeDirection == DIRECTION_LEFT ||
            prevDirection == DIRECTION_LEFT && snakeDirection == DIRECTION_DOWN ||
            prevDirection == DIRECTION_DOWN && snakeDirection == DIRECTION_RIGHT ||
            prevDirection == DIRECTION_RIGHT && snakeDirection == DIRECTION_UP)
            GD_Trn::turnLeft(this);
         else
            GD_Trn::turnRight(this);
    }//end if
    bodyDirection = prevDirection;
    prevDirection = snakeDirection;
}

