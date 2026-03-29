#include <SFML/Graphics.hpp>

#include "src/GD_BaseEngine.h"
#include "src/GD_GameResource.h"
#include "src/GD_GameObject.h"
#include "src/ACO_Background.h"
#include "src/GD_TextObject.h"

#include "src/GD_2DBlockObject.h"
#include "src/GD_Trn.h"
#include "src/ACO_SnakeHead.h"
#include "src/ACO_SnakeBody.h"
#include "src/ACO_GameCharFactory.h"

#include "src/GD_SceneManager.h"
#include "src/GD_Scene.h"
#include "src/GD_ScenedGameEngine.h"
#include "src/ACO_GameData.h"
#include "src/ACO_Button.h"

#include "src/ACO_ColliderComp.h"
#include "src/ACO_SnakeColliderComp.h"

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <functional>

int main()
{
    sf::RenderWindow window(sf::VideoMode({200, 200}), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(shape);
        window.display();
    }
}