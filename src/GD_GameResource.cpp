#include "GD_GameResource.h"

GD_GameResource* GD_GameResource::myInstance = nullptr;

GD_GameResource::GD_GameResource(){
    if(texture.loadFromFile("slither_assets.png")
            && font.openFromFile("PixelOperator.ttf") ){
        atlas = createDictionary("slither_assets.atlas");
	}
}

GD_GameResource::~GD_GameResource(){
    delete atlas;
}

GD_GameResource* GD_GameResource::createInstance(){
    if(myInstance == nullptr)
        myInstance = new GD_GameResource();
    return myInstance;
}

std::unordered_map<std::string,sf::IntRect>* GD_GameResource::getAtlas(){
    return atlas;
}
sf::Texture* GD_GameResource::getTexture(){
    return &texture;
}
sf::Font* GD_GameResource::getFont(){
    return &font;
}
