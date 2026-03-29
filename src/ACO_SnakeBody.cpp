#include "ACO_SnakeBody.h"

ACO_SnakeBody::ACO_SnakeBody(std::string id, ACO_SnakeHead* head, int tileSize):
        GD_ModularObject(id,"Snake_Head1",1){
    headRef = head;
    
    // TODO: Initialize the pool and request objects of SNAKE_INIT_SIZE
    pool = new ACO_SnakePool(SNAKE_MAX_SIZE, tileSize);
    for(int i=1; i <= SNAKE_INIT_SIZE; i++){
        GD_ModularObject* part = pool->requestObject();
        part->setTileXY(head->getTileX(),head->getTileY()+i);
         if(i==SNAKE_INIT_SIZE)
            part->changeSpriteImage("Snake_Tail");
        else
            part->changeSpriteImage("Snake_Torso");
        snakeObjects.push_back(part);
        snakeDirections.push_back(DIRECTION_UP);
    }//end for
    
    // END to do
}

ACO_SnakeBody::~ACO_SnakeBody(){
    delete getSprite();
    delete pool;
    for(int i = 0; i < snakeObjects.size(); i++)
        delete snakeObjects[i];
}

void ACO_SnakeBody::growSnakeSize(){
    GD_ModularObject* part = nullptr;
    
    // TODO: Request part of snake and assign it to part
    part = pool->requestObject();
    // end to do
    
    if(part==nullptr) return;
    
    GD_ModularObject* tail = snakeObjects.back();
    part->setTileXY(tail->getTileX(),tail->getTileY());
    int partDirection = snakeDirections.back();
    
    switch(partDirection){
        case DIRECTION_UP:
            GD_Trn::moveDown(part);
            break;
        case DIRECTION_DOWN: 
            GD_Trn::moveUp(part); 
            GD_Trn::turnLeft(part);
            GD_Trn::turnLeft(part);
            break;
        case DIRECTION_LEFT:
            GD_Trn::moveRight(part); 
            GD_Trn::turnLeft(part);
            break;
        case DIRECTION_RIGHT: 
            GD_Trn::moveLeft(part);
            GD_Trn::turnRight(part);
            break;
    }//end switch
    snakeObjects.push_back(part);
    snakeDirections.push_back(partDirection);
    
    adjustTexture(snakeObjects.size()-2);
    adjustTexture(snakeObjects.size()-1);
}

std::vector<GD_ModularObject*> ACO_SnakeBody::getAllParts(){
    return snakeObjects;
}

void ACO_SnakeBody::resetSnakeSize(){
    // TODO: Remove objects until it is of SNAKE_INIT_SIZE
    while(snakeObjects.size()>SNAKE_INIT_SIZE){
        pool->releaseObject(snakeObjects.back());
        snakeObjects.pop_back();
        snakeDirections.pop_back();
    }//end while
    // end to do
}

bool ACO_SnakeBody::isPointInBody(int x, int y){
    for(int i=0; i < snakeObjects.size(); i++){
        if( snakeObjects[i]->getTileX()==x &&
            snakeObjects[i]->getTileY()==y)
            return true;
    }//end for
    return false;
}

void ACO_SnakeBody::init(){
    for(GD_ModularObject* obj: snakeObjects)
        obj->init();
}

void ACO_SnakeBody::update(sf::Time deltaTime){
    int p_dir, c_dir;
    
    for(int i = snakeObjects.size()-1; i >= 0 ; i--){
        c_dir = (i==0)?headRef->getBodyDirection():snakeDirections[i-1];
        p_dir = snakeDirections[i];
            
        switch(c_dir){
            case DIRECTION_UP: GD_Trn::moveUp(snakeObjects[i]); break;
            case DIRECTION_DOWN: GD_Trn::moveDown(snakeObjects[i]); break;
            case DIRECTION_LEFT: GD_Trn::moveLeft(snakeObjects[i]); break;
            case DIRECTION_RIGHT: GD_Trn::moveRight(snakeObjects[i]); break;
        }//end switch
        
        if(p_dir != c_dir){
            if( p_dir == DIRECTION_UP && c_dir == DIRECTION_LEFT ||
                p_dir == DIRECTION_LEFT && c_dir == DIRECTION_DOWN ||
                p_dir == DIRECTION_DOWN && c_dir == DIRECTION_RIGHT ||
                p_dir == DIRECTION_RIGHT && c_dir == DIRECTION_UP)
                GD_Trn::turnLeft(snakeObjects[i]);
            else
                GD_Trn::turnRight(snakeObjects[i]);
        }//end if
        
        snakeDirections[i] = c_dir;
    }//end for
            
    for(int i=0; i<snakeObjects.size(); i++)
        adjustTexture(i);
}

void ACO_SnakeBody::adjustTexture(int idx){
    GD_ModularObject* prev = (idx==0)?headRef:snakeObjects[idx-1];
    GD_ModularObject* curr = snakeObjects[idx];
    GD_ModularObject* next = (idx==snakeObjects.size()-1)?nullptr:snakeObjects[idx+1];
    int prev_dir = (idx==0)?headRef->getCurrDirection():snakeDirections[idx-1];
    int curr_dir = snakeDirections[idx];
    
    if( next!=nullptr &&
            ((next->getTileX()==curr->getTileX()&&
            prev->getTileX()==curr->getTileX())||
            (next->getTileY()==curr->getTileY()&&
            prev->getTileY()==curr->getTileY())) ){
        curr->changeSpriteImage("Snake_Torso");
    }else if(next==nullptr && 
            curr_dir==prev_dir){
        curr->changeSpriteImage("Snake_Tail");
    }else if(prev_dir == DIRECTION_UP && 
            curr_dir == DIRECTION_LEFT ||
            prev_dir == DIRECTION_LEFT && 
            curr_dir == DIRECTION_DOWN ||
            prev_dir == DIRECTION_DOWN && 
            curr_dir == DIRECTION_RIGHT ||
            prev_dir == DIRECTION_RIGHT && 
            curr_dir == DIRECTION_UP){
        curr->changeSpriteImage("Snake_Turn1");
    }else{
        curr->changeSpriteImage("Snake_Turn2");
    }
}

void ACO_SnakeBody::draw(sf::RenderWindow *window){
    for(GD_ModularObject* obj: snakeObjects)
        obj->draw(window);
}

