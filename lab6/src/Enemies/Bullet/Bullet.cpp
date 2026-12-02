
#include "Bullet.h"
#include <cmath>

void Bullet::Init(sf::Vector2f position, sf::Vector2f direction) {
    float length = std::sqrt(
        direction.x * direction.x +
        direction.y * direction.y
    );
    if (length == 0.0f) {
        direction = {1.0f, 0.0f};
    }
    else {
        direction /= length;
    }
    velocity = direction * 500.0f;
    isActive = true;

    float angle = std::atan2(direction.y, direction.x) * 180.0f / 3.14159265f;

    glow.setSize({22.0f, 8.0f});
    glow.setOrigin(0.0f, 4.0f);
    glow.setFillColor(sf::Color(255, 170, 50, 90));
    glow.setPosition(position);
    glow.setRotation(angle);

    trail.setSize({24.0f, 2.0f});
    trail.setOrigin(24.0f, 1.0f);
    trail.setFillColor(sf::Color(255, 210, 120, 150));
    trail.setPosition(position);
    trail.setRotation(angle);

    shape.setSize({15.0f, 3.0f});
    shape.setOrigin(0.0f, 1.5f);
    shape.setFillColor(sf::Color(255, 255, 230));
    shape.setPosition(position);
    shape.setRotation(angle);
}

void Bullet::Update(float dt) {
    sf::Vector2f movement = velocity * dt;

    glow.move(movement);
    trail.move(movement);
    shape.move(movement);
}

void Bullet::Draw(sf::RenderWindow& window) const {
    if (!isActive)
        return;

    window.draw(trail);
    window.draw(glow);
    window.draw(shape);
}
