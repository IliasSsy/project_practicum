
#pragma once

#include <vector>
#include <SFML/Graphics.hpp>

#include "../Enemy.h"
#include "../Map/Map.h"
#include "../Bullet/Bullet.h"

enum SoldierAction : int {
    None,
    Surrendering,
    Shooting,
    Running,
    Reloading
};

struct Soldier : Enemy {
    float fear = 0.0f;
    float maxFear = 100.0f;

    SoldierAction action = SoldierAction::None;

    int ammo = 12;
    int maxAmmo = 12;
    int totalAmmo = 0;
    int burstShotsLeft = 0;

    float shootCooldown = 0.0f;
    float alertTimer = 0.0f;

    float chaseRange = 650.0f;
    float longRange = 450.0f;
    float midRange = 280.0f;
    float closeRange = 140.0f;

    float patrolSpeed = 80.0f;
    float cautiousSpeed = 55.0f;
    float spiritDamageCooldown = 0.0f;
    float runSpeed = 165.0f;

    std::vector<sf::IntRect> idleRects;
    std::vector<sf::IntRect> walkRects;
    std::vector<sf::IntRect> runRects;
    std::vector<sf::IntRect> alertRects;
    std::vector<sf::IntRect> shootRects;
    std::vector<sf::IntRect> reloadRects;
    std::vector<sf::IntRect> deadRects;

    void Init(const sf::Texture& texture, sf::Vector2f startPos);

    void Update(
        float dt,
        const Map& map,
        sf::Vector2f playerPos,
        std::vector<Bullet>& bullets
    );

    void UpdateShooting(
        float dt,
        float distanceToPlayer,
        std::vector<Bullet>& bullets
    );

    void TakeDamage(int damage) override;

    void AddFear(float amount);

    bool CanBeHit() const override {
        return !isDead && action != SoldierAction::Surrendering;
    }
};
