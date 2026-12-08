
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cstdint>
#include "TileType.h"

constexpr uint32_t TILE_SIZE = 50;

struct VoiceLogData {
    uint32_t col;
    uint32_t row;
    std::string title;
    std::string content;
    bool isCollected = false;
};

struct SpawnPoint {
    char type;
    sf::Vector2f position;
};

struct Map {
    std::vector<TileType> grid;
    uint32_t width = 0;
    uint32_t height = 0;
    sf::Texture tilesetTexture;
    sf::Texture bgTexture;
    sf::Sprite bgSprite;
    std::vector<VoiceLogData> voiceLogs;
    std::vector<sf::Vector2f> clockPositions;
    std::vector<SpawnPoint> spawnPoints;
    sf::Vector2f playerSpawn{0.f, 0.f};
    bool hasPlayerSpawn = false;
    bool bakedBackground = false;
};

bool MapInit(
    Map& map,
    const std::string& levelPath = ""
);

TileType MapGetTile(
    const Map& map,
    float worldX,
    float worldY
);

bool MapIsSolid(
    const Map& map,
    float worldX,
    float worldY
);

void mapDraw(
    sf::RenderWindow& window,
    const Map& map
);
