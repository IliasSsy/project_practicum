#include "Enemy.h"
#include <cmath>

void Enemy::InitBase(const sf::Texture& texture, sf::Vector2f startPosition) {
    sprite.setTexture(texture);
    sprite.setPosition(startPosition);
    sprite.setScale(scale, scale);
    currentFrame = 0;
    animTimer = 0.0f;
    lastActiveRects = nullptr;
}

void Enemy::UpdateAnimation(float dt, const std::vector<sf::IntRect>& rects, float frameDuration, bool loop) {
    if (rects.empty() || frameDuration <= 0.0f)
        return;
    if (!std::isfinite(dt) || dt < 0.0f)
        dt = 0.0f;
    if (lastActiveRects != &rects) {
        lastActiveRects = &rects;
        currentFrame = 0;
        animTimer = 0.0f;
    }
    if (currentFrame < 0 ||
        currentFrame >= static_cast<int>(rects.size())) {
        currentFrame = 0;
        animTimer = 0.0f;
        }
    if (currentFrame == static_cast<int>(rects.size()) - 1 && !loop) {
        const sf::IntRect& r = rects[currentFrame];
        sprite.setTextureRect(r);
        sprite.setOrigin(r.width / 2.0f, static_cast<float>(r.height));
        return;
    }
    animTimer += dt;
    while (animTimer >= frameDuration) {
        animTimer -= frameDuration;
        if (currentFrame + 1 < static_cast<int>(rects.size())) {
            currentFrame++;
        }
        else if (loop) {
            currentFrame = 0;
        }
        else {
            currentFrame = static_cast<int>(rects.size()) - 1;
            animTimer = 0.0f;
            break;
        }
    }
    const sf::IntRect& r = rects[currentFrame];
    sprite.setTextureRect(r);
    sprite.setOrigin(
        r.width / 2.0f,
        static_cast<float>(r.height)
    );
}

void Enemy::UpdateFacing(float targetX) {
    facingRight = targetX >= sprite.getPosition().x;
    sprite.setScale(
        facingRight ? scale : -scale,
        scale
    );
}


void Enemy::TakeDamage(int damage) {
    if (isDead || damage <= 0)
        return;
    hp -= damage;
    if (hp <= 0) {
        hp = 0;
        isDead = true;
        velocity.x = 0.0f;
    }
}


void Enemy::Draw(sf::RenderWindow& window) {
    window.draw(sprite);
}
