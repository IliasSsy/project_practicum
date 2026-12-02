#pragma once
#include <SFML/Graphics.hpp>

struct Bullet {
    sf::RectangleShape glow;
    sf::RectangleShape trail;
    sf::RectangleShape shape;

    sf::Vector2f velocity;

    float damage = 10.0f;
    bool isActive = true;

    void Init(sf::Vector2f position, sf::Vector2f direction);
    void Update(float dt);
    void Draw(sf::RenderWindow& window) const;
};
