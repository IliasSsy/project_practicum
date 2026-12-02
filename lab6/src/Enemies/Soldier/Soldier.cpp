
#include "Soldier.h"
#include "../Bullet/Bullet.h"

#include <random>
#include <cmath>
#include <algorithm>

constexpr float BASE_SOLDIER_WIDTH = 50.0f;
constexpr float BASE_SOLDIER_HEIGHT = 90.0f;
constexpr float GRAVITY = 980.0f;
constexpr float EPSILON = 0.001f;
constexpr float MAX_DELTA_TIME = 0.05f;

static bool IsSoldierTileSolid(TileType type) {
    return type != TileType::Empty &&
           type != TileType::Voice &&
           type != TileType::Clock &&
           type != TileType::Door;
}

static void SetSoldierDirection(
    sf::Sprite& sprite,
    bool facingRight,
    float scale
) {
    sprite.setScale(
        facingRight ? scale : -scale,
        scale
    );
}

static bool IsValidMap(const Map& map) {
    return map.width > 0 && map.height > 0;
}

static sf::FloatRect GetSoldierBoxX(
    const sf::Vector2f& pos,
    float width,
    float height
) {
    const float shrinkY = 4.0f;

    return sf::FloatRect(
        pos.x - width / 2.0f,
        pos.y - height + shrinkY,
        width,
        height - shrinkY * 2.0f
    );
}

static sf::FloatRect GetSoldierBoxY(
    const sf::Vector2f& pos,
    float width,
    float height
) {
    const float shrinkX = 4.0f;

    return sf::FloatRect(
        pos.x - width / 2.0f + shrinkX,
        pos.y - height,
        width - shrinkX * 2.0f,
        height
    );
}

static void GetTileRange(
    const sf::FloatRect& box,
    const Map& map,
    int& startCol,
    int& endCol,
    int& startRow,
    int& endRow
) {
    startCol = std::max(
        0,
        static_cast<int>(std::floor(box.left / TILE_SIZE))
    );

    endCol = std::min(
        static_cast<int>(map.width) - 1,
        static_cast<int>(
            std::floor(
                (box.left + box.width - EPSILON) / TILE_SIZE
            )
        )
    );

    startRow = std::max(
        0,
        static_cast<int>(std::floor(box.top / TILE_SIZE))
    );

    endRow = std::min(
        static_cast<int>(map.height) - 1,
        static_cast<int>(
            std::floor(
                (box.top + box.height - EPSILON) / TILE_SIZE
            )
        )
    );
}

static bool IsSolidTileAt(
    const Map& map,
    int row,
    int col
) {
    return IsSoldierTileSolid(
        map.grid[row * map.width + col]
    );
}

static void ResolveSoldierHorizontalCollision(
    sf::Sprite& sprite,
    sf::Vector2f& pos,
    sf::Vector2f& velocity,
    bool& facingRight,
    float width,
    float height,
    bool isEngaged,
    const Map& map
) {
    sf::FloatRect box = GetSoldierBoxX(
        pos,
        width,
        height
    );

    int startCol, endCol, startRow, endRow;

    GetTileRange(
        box,
        map,
        startCol,
        endCol,
        startRow,
        endRow
    );

    for (int row = startRow; row <= endRow; ++row) {
        for (int col = startCol; col <= endCol; ++col) {
            if (!IsSolidTileAt(map, row, col))
                continue;

            sf::FloatRect tile(
                static_cast<float>(col * TILE_SIZE),
                static_cast<float>(row * TILE_SIZE),
                static_cast<float>(TILE_SIZE),
                static_cast<float>(TILE_SIZE)
            );

            if (!box.intersects(tile))
                continue;

            if (velocity.x > 0.0f) {
                pos.x = tile.left - width / 2.0f - EPSILON;
                velocity.x = 0.0f;

                if (!isEngaged) {
                    facingRight = false;

                    SetSoldierDirection(
                        sprite,
                        facingRight,
                        width / BASE_SOLDIER_WIDTH
                    );
                }
            }
            else if (velocity.x < 0.0f) {
                pos.x = tile.left + tile.width +
                        width / 2.0f + EPSILON;

                velocity.x = 0.0f;

                if (!isEngaged) {
                    facingRight = true;

                    SetSoldierDirection(
                        sprite,
                        facingRight,
                        width / BASE_SOLDIER_WIDTH
                    );
                }
            }

            box.left = pos.x - width / 2.0f;
        }
    }
}

static void ResolveSoldierVerticalCollision(
    sf::Vector2f& pos,
    sf::Vector2f& velocity,
    float width,
    float height,
    const Map& map
) {
    sf::FloatRect box = GetSoldierBoxY(
        pos,
        width,
        height
    );

    int startCol, endCol, startRow, endRow;

    GetTileRange(
        box,
        map,
        startCol,
        endCol,
        startRow,
        endRow
    );

    for (int row = startRow; row <= endRow; ++row) {
        for (int col = startCol; col <= endCol; ++col) {
            if (!IsSolidTileAt(map, row, col))
                continue;

            sf::FloatRect tile(
                static_cast<float>(col * TILE_SIZE),
                static_cast<float>(row * TILE_SIZE),
                static_cast<float>(TILE_SIZE),
                static_cast<float>(TILE_SIZE)
            );

            if (!box.intersects(tile))
                continue;

            if (velocity.y > 0.0f) {
                pos.y = tile.top - EPSILON;
                velocity.y = 0.0f;
            }
            else if (velocity.y < 0.0f) {
                pos.y = tile.top + tile.height +
                        height + EPSILON;

                velocity.y = 0.0f;
            }

            box.top = pos.y - height;
        }
    }
}

static void ResolveSoldierCollisions(
    sf::Sprite& sprite,
    sf::Vector2f& velocity,
    bool& facingRight,
    float scale,
    bool isEngaged,
    const Map& map,
    float dt
) {
    if (!IsValidMap(map))
        return;

    dt = std::clamp(
        dt,
        0.0f,
        MAX_DELTA_TIME
    );

    const float width = BASE_SOLDIER_WIDTH * scale;
    const float height = BASE_SOLDIER_HEIGHT * scale;

    sf::Vector2f pos = sprite.getPosition();

    pos.x += velocity.x * dt;

    ResolveSoldierHorizontalCollision(
        sprite,
        pos,
        velocity,
        facingRight,
        width,
        height,
        isEngaged,
        map
    );

    velocity.y += GRAVITY * dt;
    pos.y += velocity.y * dt;

    ResolveSoldierVerticalCollision(
        pos,
        velocity,
        width,
        height,
        map
    );

    sprite.setPosition(pos);
}

void Soldier::Init(
    const sf::Texture& texture,
    sf::Vector2f startPos
) {
    scale = 0.9f;

    InitBase(texture, startPos);

    hp = maxHp;

    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> magDist(6, 8);

    int spareMagazines = magDist(gen);

    ammo = maxAmmo;
    totalAmmo = spareMagazines * maxAmmo;

    fear = 0.0f;
    action = SoldierAction::None;
    isDead = false;

    burstShotsLeft = 0;
    shootCooldown = 0.0f;
    alertTimer = 0.0f;

    velocity = {0.0f, 0.0f};
    facingRight = true;

    currentFrame = 0;
    animTimer = 0.0f;
    lastActiveRects = nullptr;

    idleRects = {
        {74, 44, 96, 140},
        {318, 44, 96, 139},
        {559, 43, 96, 140},
        {802, 41, 96, 140},
        {1048, 41, 96, 141},
        {1292, 41, 96, 142}
    };

    walkRects = {
        {67, 242, 90, 143},
        {305, 242, 100, 144},
        {559, 240, 93, 143},
        {799, 242, 102, 141},
        {1040, 243, 105, 142},
        {1289, 242, 107, 144},
        {1534, 240, 95, 142},
        {1779, 240, 90, 142}
    };

    runRects = {
        {65, 440, 105, 142},
        {308, 440, 105, 142},
        {552, 440, 105, 142},
        {795, 438, 115, 142},
        {1038, 438, 115, 142},
        {1282, 440, 105, 142},
        {1525, 440, 105, 142},
        {1768, 440, 105, 142}
    };

    alertRects = {
        {71, 638, 105, 142},
        {315, 638, 105, 142},
        {558, 638, 110, 142},
        {795, 638, 110, 142}
    };

    shootRects = {
        {65, 836, 105, 142},
        {308, 836, 130, 142},
        {552, 836, 130, 142},
        {795, 836, 110, 142},
        {1038, 836, 110, 142},
        {1282, 836, 130, 142}
    };

    reloadRects = {
        {70, 1038, 97, 137},
        {315, 1038, 97, 138},
        {558, 1038, 98, 137},
        {803, 1038, 99, 138},
        {1046, 1038, 99, 138},
        {1291, 1038, 98, 137},
        {1536, 1038, 98, 138},
        {1779, 1037, 98, 138}
    };

    deadRects = {
        {51, 1431, 500, 137},
        {284, 1452, 500, 116},
        {506, 1480, 500, 89},
        {748, 1524, 500, 49},
        {992, 1526, 500, 56},
        {1234, 1533, 500, 55}
    };

    UpdateAnimation(0.0f, idleRects, 0.15f, true);
}

void Soldier::Update(
    float dt,
    const Map& map,
    sf::Vector2f playerPos,
    std::vector<Bullet>& bullets
) {
    dt = std::clamp(
        dt,
        0.0f,
        MAX_DELTA_TIME
    );

    if (isDead) {
        velocity.x = 0.0f;
        action = SoldierAction::None;

        ResolveSoldierCollisions(
            sprite,
            velocity,
            facingRight,
            scale,
            true,
            map,
            dt
        );

        UpdateAnimation(dt, deadRects, 0.12f, false);
        return;
    }

    if (action == SoldierAction::Surrendering) {
        velocity.x = 0.0f;

        ResolveSoldierCollisions(
            sprite,
            velocity,
            facingRight,
            scale,
            true,
            map,
            dt
        );

        UpdateAnimation(dt, idleRects, 0.15f, true);
        return;
    }

    const float dx = playerPos.x - sprite.getPosition().x;
    const float dy = playerPos.y - sprite.getPosition().y;

    const float distance = std::sqrt(dx * dx + dy * dy);

    bool isPlayerInFront =
        (facingRight && dx >= 0.0f) ||
        (!facingRight && dx < 0.0f);

    bool canSeePlayer =
        isPlayerInFront &&
        std::abs(dy) < 100.0f;

    bool isEngaged = false;

    if (action == SoldierAction::Reloading) {
        isEngaged = true;
        velocity.x = 0.0f;

        UpdateShooting(dt, distance, bullets);
    }
    else if (canSeePlayer && distance <= longRange) {
        isEngaged = true;

        alertTimer = 5.0f;

        UpdateFacing(playerPos.x);
        velocity.x = 0.0f;

        if (distance <= closeRange)
            AddFear(25.0f * dt);

        UpdateShooting(dt, distance, bullets);
    }
    else if (canSeePlayer && distance <= chaseRange) {
        isEngaged = true;
        action = SoldierAction::Running;

        alertTimer = 5.0f;

        UpdateFacing(playerPos.x);
        velocity.x = facingRight ? runSpeed : -runSpeed;
    }
    else {
        action = SoldierAction::None;

        if (shootCooldown > 0.0f) {
            shootCooldown = std::max(
                0.0f,
                shootCooldown - dt
            );
        }

        if (alertTimer > 0.0f) {
            alertTimer = std::max(
                0.0f,
                alertTimer - dt
            );
        }

        if (fear > 0.0f) {
            fear = std::max(
                0.0f,
                fear - 5.0f * dt
            );
        }

        const float currentWalkSpeed =
            (alertTimer > 0.0f || fear > 0.0f)
            ? cautiousSpeed
            : patrolSpeed;

        velocity.x = facingRight
            ? currentWalkSpeed
            : -currentWalkSpeed;
    }

    ResolveSoldierCollisions(
        sprite,
        velocity,
        facingRight,
        scale,
        isEngaged,
        map,
        dt
    );

    if (action == SoldierAction::Reloading) {
        UpdateAnimation(dt, reloadRects, 0.25f, false);
    }
    else if (action == SoldierAction::Shooting) {
        UpdateAnimation(dt, shootRects, 0.1f, true);
    }
    else if (action == SoldierAction::Running &&
             std::abs(velocity.x) > 0.1f) {
        UpdateAnimation(dt, runRects, 0.08f, true);
    }
    else if (std::abs(velocity.x) > 0.1f) {
        if (alertTimer > 0.0f || fear > 0.0f) {
            UpdateAnimation(dt, alertRects, 0.14f, true);
        }
        else {
            UpdateAnimation(dt, walkRects, 0.1f, true);
        }
    }
    else {
        UpdateAnimation(dt, idleRects, 0.15f, true);
    }
}

void Soldier::UpdateShooting(
    float dt,
    float distanceToPlayer,
    std::vector<Bullet>& bullets
) {
    if (shootCooldown > 0.0f) {
        shootCooldown = std::max(
            0.0f,
            shootCooldown - dt
        );

        if (shootCooldown > 0.0f)
            return;

        if (action == SoldierAction::Reloading)
            action = SoldierAction::None;
    }

    if (ammo <= 0) {
        if (totalAmmo > 0) {
            const int bulletsToLoad = std::min(
                maxAmmo,
                totalAmmo
            );

            ammo = bulletsToLoad;
            totalAmmo -= bulletsToLoad;

            burstShotsLeft = 0;
            shootCooldown = 2.0f;

            action = SoldierAction::Reloading;
        }
        else {
            action = SoldierAction::None;
            AddFear(maxFear);
        }

        return;
    }

    if (burstShotsLeft <= 0) {
        if (distanceToPlayer <= closeRange) {
            burstShotsLeft = ammo;
        }
        else if (distanceToPlayer <= midRange) {
            burstShotsLeft = std::min(3, ammo);
        }
        else {
            burstShotsLeft = 1;
        }
    }

    sf::Vector2f soldierPos = sprite.getPosition();

    sf::Vector2f direction = facingRight
        ? sf::Vector2f(1.0f, 0.0f)
        : sf::Vector2f(-1.0f, 0.0f);

    sf::Vector2f bulletPosition(
        soldierPos.x + (facingRight ? 20.0f : -20.0f),
        soldierPos.y - 100.0f
    );

    Bullet bullet;
    bullet.Init(bulletPosition, direction);
    bullet.damage = 10.0f;
    bullets.push_back(bullet);

    action = SoldierAction::Shooting;

    ammo--;
    burstShotsLeft--;

    if (ammo <= 0) {
        if (totalAmmo > 0) {
            const int bulletsToLoad = std::min(
                maxAmmo,
                totalAmmo
            );

            ammo = bulletsToLoad;
            totalAmmo -= bulletsToLoad;

            burstShotsLeft = 0;
            shootCooldown = 2.0f;

            action = SoldierAction::Reloading;
        }
        else {
            action = SoldierAction::None;
            AddFear(maxFear);
        }
    }
    else if (burstShotsLeft > 0) {
        shootCooldown = 0.12f;
    }
    else {
        shootCooldown =
            (distanceToPlayer <= midRange)
            ? 1.0f
            : 1.5f;

        action = SoldierAction::None;
    }
}

void Soldier::TakeDamage(int damage) {
    if (!CanBeHit() || damage <= 0)
        return;

    Enemy::TakeDamage(damage);

    if (isDead)
        return;

    alertTimer = 5.0f;
    AddFear(35.0f);
}

void Soldier::AddFear(float amount) {
    if (isDead || amount <= 0.0f)
        return;

    fear = std::min(
        maxFear,
        fear + amount
    );
}
