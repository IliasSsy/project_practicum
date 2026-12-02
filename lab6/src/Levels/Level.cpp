
#include "Level.h"
#include "../Map/Map.h"
#include "../Abilities/SpiritKiller/SpiritKiller.h"
#include <iostream>
#include <algorithm>

Level::Level() {
    MapInit(map);
}

void Level::Init() {
    sf::Image img;

    if (img.loadFromFile("../assets/soldier_spritesheet.png")) {
        soldierTexture.loadFromImage(img);
    }
    else {
        std::cout << "ERROR: Failed to load soldier spritesheet" << std::endl;
    }

    Soldier s1;
    s1.Init(soldierTexture, {500.0f, 200.0f});
    soldiers.push_back(s1);
}



void Level::Update(
    float dt,
    sf::Vector2f playerPos,
    const sf::Sprite* spiritSprite,
    sf::Sound& killSound
) {
    for (auto& soldier : soldiers) {
        soldier.Update(dt, map, playerPos, bullets);

        if (soldier.spiritDamageCooldown > 0.0f) {
            soldier.spiritDamageCooldown = std::max(
                0.0f,
                soldier.spiritDamageCooldown - dt
            );
        }

        if (spiritSprite &&
            soldier.CanBeHit() &&
            soldier.spiritDamageCooldown <= 0.0f &&
            spiritSprite->getGlobalBounds().intersects(
                soldier.sprite.getGlobalBounds()
            )) {

            bool wasAlive = soldier.hp > 0;

            soldier.TakeDamage(100);

            if (wasAlive && soldier.hp <= 0) {
                killSound.stop();
                killSound.play();
            }

            soldier.spiritDamageCooldown = 0.6f;
            }
    }

    for (auto& bullet : bullets) {
        bullet.Update(dt);
    }

    bullets.erase(
        std::remove_if(
            bullets.begin(),
            bullets.end(),
            [](const Bullet& bullet) {
                return !bullet.isActive;
            }
        ),
        bullets.end()
    );
}


void Level::Draw(sf::RenderWindow& window) {
    mapDraw(window, map);

    for (auto& soldier : soldiers) {
        soldier.Draw(window);
    }

    for (const auto& bullet : bullets) {
        bullet.Draw(window);
    }
}


void Level::DrawSpiritVision(sf::RenderWindow& window) {
    for (const auto& soldier : soldiers) {
        sf::FloatRect bounds = soldier.sprite.getGlobalBounds();

        sf::Vector2f center(
            bounds.left + bounds.width / 2.0f,
            bounds.top + bounds.height / 2.0f
        );

        float radius = std::max(bounds.width, bounds.height) * 0.45f;

        sf::CircleShape outerGlow(radius);
        outerGlow.setOrigin(radius, radius);
        outerGlow.setPosition(center);
        outerGlow.setFillColor(sf::Color(120, 0, 0, 20));
        window.draw(outerGlow);

        float middleRadius = radius * 0.7f;

        sf::CircleShape middleGlow(middleRadius);
        middleGlow.setOrigin(middleRadius, middleRadius);
        middleGlow.setPosition(center);
        middleGlow.setFillColor(sf::Color(170, 0, 0, 40));
        window.draw(middleGlow);

        float innerRadius = radius * 0.45f;

        sf::CircleShape innerGlow(innerRadius);
        innerGlow.setOrigin(innerRadius, innerRadius);
        innerGlow.setPosition(center);
        innerGlow.setFillColor(sf::Color(220, 15, 15, 65));
        window.draw(innerGlow);

        sf::Sprite silhouette = soldier.sprite;
        silhouette.setColor(sf::Color(190, 65, 65, 220));
        window.draw(silhouette);
    }
}
