
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../Enemies/Bullet/Bullet.h"
#include "../Map/Map.h"
#include "../Enemies/Soldier/Soldier.h"
#include <SFML/Audio.hpp>

struct Level {
    Map map;
    sf::Texture soldierTexture;
    std::vector<Soldier> soldiers;
    std::vector<Bullet> bullets;

    Level();

    void Init();


    void Update(
        float dt,
        sf::Vector2f playerPos,
        const sf::Sprite* spiritSprite,
        sf::Sound& killSound
    );


    void Draw(sf::RenderWindow& window);
    void DrawSpiritVision(sf::RenderWindow& window);
};
