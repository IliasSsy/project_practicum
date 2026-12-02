
#include "SpiritKiller.h"
#include <iostream>

void SpiritKiller::Init(sf::Vector2f startPos) {
    LoadSounds();

    if (!texture.loadFromFile("../assets/spiritKiller.png")) {
        std::cout << "ERROR: Failed to load spiritKiller.png\n";
        return;
    }

    sprite.setTexture(texture);
    sprite.setPosition(startPos);
    sprite.setScale(0.5f, 0.5f);

    spawnRects = {
        {104, 257, 190, 123},
        {475, 187, 223, 200},
        {884, 93, 233, 289},
        {1280, 49, 225, 339},
        {1676, 16, 225, 374},
        {2072, 10, 227, 382}
    };

    idleRects = {
        {84, 425, 201, 385},
        {483, 426, 198, 385},
        {880, 426, 202, 390},
        {1278, 426, 199, 384},
        {1677, 425, 202, 384},
        {2068, 425, 222, 389}
    };

    flyRects = {
        {43, 826, 321, 262},
        {426, 827, 341, 269},
        {839, 822, 325, 267},
        {1233, 826, 331, 268},
        {1632, 824, 329, 269},
        {2031, 824, 325, 268}
    };

    despawnRects = {
        {83, 1467, 250, 324},
        {501, 1467, 230, 323},
        {888, 1481, 246, 307},
        {1288, 1502, 244, 290},
        {1736, 1934, 185, 256}
    };

    isActive = false;
    isFinished = false;
    currentFrame = 0;
    animTimer = 0.0f;
    lastActiveRects = nullptr;
}

void SpiritKiller::SetAnimation(
    const std::vector<sf::IntRect>& rects
) {
    if (rects.empty())
        return;

    lastActiveRects = &rects;
    currentFrame = 0;
    animTimer = 0.0f;
    isFinished = false;

    sprite.setTextureRect(rects[0]);
    sprite.setOrigin(
        rects[0].width / 2.0f,
        static_cast<float>(rects[0].height)
    );
}

void SpiritKiller::UpdateAnimation(
    float dt,
    const std::vector<sf::IntRect>& rects,
    float frameDuration,
    bool loop
) {
    if (rects.empty() || frameDuration <= 0.0f)
        return;

    if (lastActiveRects != &rects)
        SetAnimation(rects);

    if (isFinished)
        return;

    animTimer += std::max(0.0f, dt);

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
            isFinished = true;
            break;
        }
    }

    const sf::IntRect& rect = rects[currentFrame];

    sprite.setTextureRect(rect);
    sprite.setOrigin(
        rect.width / 2.0f,
        static_cast<float>(rect.height)
    );
}

void SpiritKiller::Update(float dt) {
    if (!isActive)
        return;

    if (lastActiveRects == &spawnRects) {
        UpdateAnimation(dt, spawnRects, 0.1f, false);

        if (isFinished)
            SetAnimation(idleRects);
    }
    else if (lastActiveRects == &idleRects) {
        UpdateAnimation(dt, idleRects, 0.12f, true);
    }
    else if (lastActiveRects == &flyRects) {
        UpdateAnimation(dt, flyRects, 0.08f, true);
    }
    else if (lastActiveRects == &despawnRects) {
        UpdateAnimation(dt, despawnRects, 0.1f, false);

        if (isFinished) {
            isActive = false;
            flySound.stop();
            ambienceSound.stop();
        }
    }
}

void SpiritKiller::LoadSounds() {
    if (spawnBuffer.loadFromFile("../assets/SpiritSounds/spawn.wav")) {
        spawnSound.setBuffer(spawnBuffer);
        std::cout << "Loaded spirit spawn sound\n";
    }
    else {
        std::cout << "ERROR: Cannot load spirit spawn sound\n";
    }

    if (flyBuffer.loadFromFile("../assets/SpiritSounds/fly.wav")) {
        flySound.setBuffer(flyBuffer);
        flySound.setLoop(true);
        std::cout << "Loaded spirit fly sound\n";
    }
    else {
        std::cout << "ERROR: Cannot load spirit fly sound\n";
    }

    if (despawnBuffer.loadFromFile("../assets/SpiritSounds/despawn.wav")) {
        despawnSound.setBuffer(despawnBuffer);
        std::cout << "Loaded spirit despawn sound\n";
    }
    else {
        std::cout << "ERROR: Cannot load spirit despawn sound\n";
    }

    if (killBuffer.loadFromFile("../assets/SpiritSounds/kill.wav")) {
        killSound.setBuffer(killBuffer);
        std::cout << "Loaded spirit kill sound\n";
    }
    else {
        std::cout << "ERROR: Cannot load spirit kill sound\n";
    }

    if (ambienceBuffer.loadFromFile("../assets/SpiritSounds/atmosphere.wav")) {
        ambienceSound.setBuffer(ambienceBuffer);
        ambienceSound.setLoop(true);
        ambienceSound.setVolume(25.0f);
        std::cout << "Loaded spirit atmosphere sound\n";
    }
    else {
        std::cout << "ERROR: Cannot load spirit atmosphere sound\n";
    }
}

void SpiritKiller::Draw(sf::RenderWindow& window) const {
    if (isActive)
        window.draw(sprite);
}
