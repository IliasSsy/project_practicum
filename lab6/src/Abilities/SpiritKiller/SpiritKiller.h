#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <SFML/Audio.hpp>

struct SpiritKiller {
    sf::Texture texture;
    sf::Sprite sprite;
    bool isActive = false;
    bool isFinished = false;
    int currentFrame = 0;
    float animTimer = 0.0f;
    const std::vector<sf::IntRect>* lastActiveRects = nullptr;
    std::vector<sf::IntRect> spawnRects;
    std::vector<sf::IntRect> idleRects;
    std::vector<sf::IntRect> flyRects;
    std::vector<sf::IntRect> despawnRects;
    void Init(sf::Vector2f startPos);
    void SetAnimation(const std::vector<sf::IntRect>& rects);
    void UpdateAnimation(
        float dt,
        const std::vector<sf::IntRect>& rects,
        float frameDuration,
        bool loop = true
    );
    void Update(float dt);
    void Draw(sf::RenderWindow& window) const;
    sf::SoundBuffer spawnBuffer;
    sf::SoundBuffer flyBuffer;
    sf::SoundBuffer despawnBuffer;
    sf::SoundBuffer killBuffer;
    sf::SoundBuffer ambienceBuffer;
    sf::Sound spawnSound;
    sf::Sound flySound;
    sf::Sound despawnSound;
    sf::Sound killSound;
    sf::Sound ambienceSound;
    void LoadSounds();
};