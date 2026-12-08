#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include "../Enemies/Bullet/Bullet.h"
#include "../Map/Map.h"
#include "../Enemies/Soldier/Soldier.h"

struct SoulOrb {
    sf::Vector2f position;
    sf::Vector2f targetPosition;

    float delay = 0.2f;
    float radius = 7.0f;
    float pulseTimer = 0.0f;
    float speed = 450.0f;
    bool isActive = true;

    void Update(
        float dt,
        const sf::Sprite* spiritSprite
    );

    void Draw(sf::RenderWindow& window) const;
};

struct Level {
    Map map;

    sf::Texture soldierTexture;

    std::vector<Soldier> soldiers;
    std::vector<Bullet> bullets;
    std::vector<SoulOrb> souls;

    std::string currentLevelPath;

    Level();

    bool Init(
        const std::string& levelPath = ""
    );

    sf::Vector2f GetPlayerSpawn() const;

    void Update(
        float dt,
        sf::Vector2f playerPos,
        const sf::Sprite* spiritSprite,
        sf::Sound& killSound
    );

    void Draw(sf::RenderWindow& window);

    void DrawSpiritVision(
        sf::RenderWindow& window
    );
};
