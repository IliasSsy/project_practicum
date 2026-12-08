
#include "Level.h"
#include "../Map/Map.h"

#include <iostream>
#include <algorithm>
#include <cmath>

Level::Level() = default;

bool Level::Init(const std::string& levelPath) {
    if (!soldierTexture.loadFromFile("../assets/soldier_spritesheet.png")) {
        std::cerr << "ERROR: Failed to load soldier spritesheet\n";
        return false;
    }

    if (!MapInit(map, levelPath)) {
        std::cerr << "ERROR: Failed to initialize level\n";
        return false;
    }

    soldiers.clear();
    bullets.clear();
    souls.clear();

    currentLevelPath = levelPath;

    if (levelPath.empty()) {
        Soldier soldier;
        soldier.Init(soldierTexture, {500.0f, 200.0f});
        soldiers.push_back(soldier);
    }
    else {
        for (const auto& spawn : map.spawnPoints) {
            switch (spawn.type) {
                case 'E': {
                    soldiers.emplace_back();

                    Soldier& soldier = soldiers.back();
                    soldier.Init(soldierTexture, spawn.position);

                    sf::FloatRect bounds =
                        soldier.sprite.getGlobalBounds();

                    sf::Vector2f offset(
                        spawn.position.x -
                        (bounds.left + bounds.width / 2.f),

                        spawn.position.y -
                        (bounds.top + bounds.height)
                    );

                    soldier.sprite.move(offset);
                    break;
                }

                case 'R':
                    break;

                case 'M':
                    break;

                case 'X':
                    break;

                default:
                    break;
            }
        }
    }

    std::cout << "Level initialized: "
              << (levelPath.empty() ? "Legacy" : levelPath)
              << '\n';

    std::cout << "Soldiers spawned: "
              << soldiers.size() << '\n';

    return true;
}

sf::Vector2f Level::GetPlayerSpawn() const {
    if (map.hasPlayerSpawn) {
        return map.playerSpawn;
    }

    return {100.f, 200.f};
}

void SoulOrb::Update(float dt, const sf::Sprite* spiritSprite) {
    if (!isActive)
        return;

    pulseTimer += dt;

    if (spiritSprite) {
        targetPosition = spiritSprite->getPosition();
    }

    if (delay > 0.0f) {
        delay = std::max(0.0f, delay - dt);
        return;
    }

    sf::Vector2f direction(
        targetPosition.x - position.x,
        targetPosition.y - position.y
    );

    float distance = std::sqrt(
        direction.x * direction.x +
        direction.y * direction.y
    );

    if (distance <= speed * dt || distance < 8.0f) {
        position = targetPosition;
        isActive = false;
        return;
    }

    direction /= distance;
    position += direction * speed * dt;
}

void SoulOrb::Draw(sf::RenderWindow& window) const {
    if (!isActive)
        return;

    float pulse = 1.0f + std::sin(pulseTimer * 8.0f) * 0.15f;

    float outerRadius = radius * 2.5f * pulse;
    float middleRadius = radius * 1.7f * pulse;
    float innerRadius = radius * pulse;

    sf::CircleShape outerGlow(outerRadius);
    outerGlow.setOrigin(outerRadius, outerRadius);
    outerGlow.setPosition(position);
    outerGlow.setFillColor(sf::Color(145, 35, 255, 35));

    sf::CircleShape middleGlow(middleRadius);
    middleGlow.setOrigin(middleRadius, middleRadius);
    middleGlow.setPosition(position);
    middleGlow.setFillColor(sf::Color(175, 75, 255, 90));

    sf::CircleShape core(innerRadius);
    core.setOrigin(innerRadius, innerRadius);
    core.setPosition(position);
    core.setFillColor(sf::Color(225, 190, 255, 240));

    window.draw(outerGlow);
    window.draw(middleGlow);
    window.draw(core);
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

            bool wasAlive = !soldier.isDead;

            soldier.TakeDamage(100);

            if (wasAlive && soldier.isDead) {
                sf::FloatRect bounds =
                    soldier.sprite.getGlobalBounds();

                SoulOrb soul;

                soul.position = {
                    bounds.left + bounds.width / 2.0f,
                    bounds.top + bounds.height * 0.3f
                };

                soul.targetPosition = spiritSprite->getPosition();

                souls.push_back(soul);
            }

            soldier.spiritDamageCooldown = 0.6f;
        }
    }

    for (auto& soul : souls) {
        bool wasActive = soul.isActive;
        soul.Update(dt, spiritSprite);
        if (wasActive && !soul.isActive) {
            killSound.stop();
            killSound.play();
        }
    }
    souls.erase(
        std::remove_if(
            souls.begin(),
            souls.end(),
            [](const SoulOrb& soul) {
                return !soul.isActive;
            }
        ),
        souls.end()
    );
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
    for (const auto& soul : souls) {
        soul.Draw(window);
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
