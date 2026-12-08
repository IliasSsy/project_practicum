
#include "Map.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

TileType MapGetTile(
    const Map& map,
    float worldX,
    float worldY
) {
    if (!std::isfinite(worldX) ||
        !std::isfinite(worldY) ||
        worldX < 0.f ||
        worldY < 0.f ||
        worldX >= map.width * float(TILE_SIZE) ||
        worldY >= map.height * float(TILE_SIZE))
    {
        return TileType::Empty;
    }

    uint32_t col =
        static_cast<uint32_t>(worldX) / TILE_SIZE;

    uint32_t row =
        static_cast<uint32_t>(worldY) / TILE_SIZE;

    size_t index =
        static_cast<size_t>(row) * map.width + col;

    if (index >= map.grid.size()) {
        return TileType::Empty;
    }

    return map.grid[index];
}

bool MapIsSolid(
    const Map& map,
    float worldX,
    float worldY
) {
    TileType tile = MapGetTile(map, worldX, worldY);

    return tile == TileType::WallMetal ||
           tile == TileType::Floor ||
           tile == TileType::Ceiling ||
           tile == TileType::BreakableFloor ||
           tile == TileType::Door;
}

bool MapInit(
    Map& map,
    const std::string& levelPath
) {
    const bool generatedLevel = !levelPath.empty();

    std::string folder = levelPath;

    if (!folder.empty() && folder.back() != '/') {
        folder += '/';
    }

    const std::string mapPath = generatedLevel
        ? folder + "map.txt"
        : "../assets/map.txt";

    const std::string backgroundPath = generatedLevel
        ? folder + "background.png"
        : "../assets/lab1/background.png";

    // Чтение карты

    std::ifstream file(mapPath);

    if (!file.is_open()) {
        std::cerr << "Failed to load: "
                  << mapPath << '\n';
        return false;
    }

    std::vector<std::string> rows;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        rows.push_back(line);
    }

    if (rows.empty() || rows.front().empty()) {
        std::cerr << "Map is empty!\n";
        return false;
    }

    const uint32_t width =
        static_cast<uint32_t>(rows.front().size());

    const uint32_t height =
        static_cast<uint32_t>(rows.size());

    // Проверка размеров

    for (const auto& row : rows) {
        if (row.size() != width) {
            std::cerr << "Invalid map row width!\n";
            return false;
        }
    }

    // Подготовка данных новой карты

    std::vector<TileType> newGrid;
    std::vector<SpawnPoint> newSpawnPoints;
    std::vector<sf::Vector2f> newClockPositions;

    sf::Vector2f newPlayerSpawn{0.f, 0.f};
    bool hasPlayerSpawn = false;

    newGrid.reserve(
        static_cast<size_t>(width) * height
    );

    for (uint32_t row = 0; row < height; ++row) {
        for (uint32_t col = 0; col < width; ++col) {

            char symbol = rows[row][col];

            TileType tile = TileType::Empty;

            // Центр нижней границы тайла.
            // Используется как точка опоры объекта.
            sf::Vector2f position(
                (col + 0.5f) * TILE_SIZE,
                (row + 1.f) * TILE_SIZE
            );

            switch (symbol) {

                case '0':
                case '.':
                    tile = TileType::Empty;
                    break;

                case 'F':
                    tile = TileType::Floor;
                    break;

                case 'W':
                    tile = TileType::WallMetal;
                    break;

                case 'C':
                    tile = TileType::Ceiling;
                    break;

                case 'P':
                    tile = TileType::Pipe;
                    break;

                case 'S':
                    tile = TileType::Spike;
                    break;

                case 'D':
                    tile = TileType::Door;
                    break;

                case 'B':
                    tile = TileType::BreakableFloor;
                    break;

                case 'V':
                    tile = TileType::Voice;
                    break;

                case 'T':
                    tile = TileType::Clock;

                    newClockPositions.push_back({
                        static_cast<float>(col),
                        static_cast<float>(row)
                    });
                    break;

                // Спавн игрока
                case 'A':
                    if (hasPlayerSpawn) {
                        std::cerr
                            << "Multiple player spawns!\n";
                        return false;
                    }

                    newPlayerSpawn = position;
                    hasPlayerSpawn = true;
                    break;

                // Военный
                case 'E':

                // Грузовой робот
                case 'R':

                // Терминал
                case 'M':

                // Выход
                case 'X':
                    newSpawnPoints.push_back({
                        symbol,
                        position
                    });
                    break;

                default:
                    std::cerr
                        << "Unknown map symbol: "
                        << symbol
                        << " at " << col
                        << ", " << row << '\n';

                    return false;
            }

            newGrid.push_back(tile);
        }
    }

    // Загрузка текстур

    sf::Texture newBackground;
    sf::Texture newTileset;

    if (!newBackground.loadFromFile(backgroundPath)) {
        std::cerr << "Failed to load: "
                  << backgroundPath << '\n';
        return false;
    }

    if (!newTileset.loadFromFile(
        "../assets/spritesheet.png"
    )) {
        std::cerr << "Failed to load spritesheet.png\n";
        return false;
    }

    // Применение данных новой карты

    map.width = width;
    map.height = height;

    map.grid = std::move(newGrid);

    map.spawnPoints = std::move(newSpawnPoints);
    map.clockPositions = std::move(newClockPositions);

    map.voiceLogs.clear();

    map.playerSpawn = newPlayerSpawn;
    map.hasPlayerSpawn = hasPlayerSpawn;

    map.bakedBackground = generatedLevel;

    map.tilesetTexture.swap(newTileset);
    map.bgTexture.swap(newBackground);

    map.bgSprite.setTexture(map.bgTexture, true);
    map.bgSprite.setPosition(0.f, 0.f);
    map.bgSprite.setOrigin(0.f, 0.f);

    const auto bgSize = map.bgTexture.getSize();

    float bgScaleX =
        map.width * float(TILE_SIZE) / bgSize.x;

    float bgScaleY =
        map.height * float(TILE_SIZE) / bgSize.y;

    map.bgSprite.setScale(bgScaleX, bgScaleY);

    std::cout << "Map loaded: " << mapPath << '\n';

    std::cout << "Size: "
              << map.width << " x "
              << map.height << '\n';

    std::cout << "Spawn points: "
              << map.spawnPoints.size() << '\n';

    return true;
}

void mapDraw(
    sf::RenderWindow& window,
    const Map& map
) {
    window.draw(map.bgSprite);

    sf::Sprite tileSprite(map.tilesetTexture);
    tileSprite.setOrigin(0.f, 0.f);

    for (uint32_t row = 0; row < map.height; ++row) {
        for (uint32_t col = 0; col < map.width; ++col) {

            size_t index =
                static_cast<size_t>(row) * map.width + col;

            if (index >= map.grid.size()) {
                continue;
            }

            TileType currentTile = map.grid[index];

            if (currentTile == TileType::Empty) {
                continue;
            }

            // Статическая геометрия уже нарисована
            // на фоне сгенерированного уровня.

            if (map.bakedBackground) {
                if (currentTile == TileType::WallMetal ||
                    currentTile == TileType::Floor ||
                    currentTile == TileType::Ceiling ||
                    currentTile == TileType::Pipe)
                {
                    continue;
                }
            }

            sf::IntRect textureRect;

            switch (currentTile) {

                case TileType::WallMetal:
                    textureRect =
                        sf::IntRect(1050, 390, 90, 207);
                    break;

                case TileType::Floor:
                    textureRect =
                        sf::IntRect(690, 450, 150, 150);
                    break;

                case TileType::Ceiling:
                    textureRect =
                        sf::IntRect(300, 0, 150, 150);
                    break;

                case TileType::BreakableFloor:
                    textureRect =
                        sf::IntRect(300, 150, 150, 150);
                    break;

                case TileType::Pipe:
                    textureRect =
                        sf::IntRect(450, 0, 150, 150);
                    break;

                case TileType::Spike:
                    textureRect =
                        sf::IntRect(0, 150, 148, 126);
                    break;

                case TileType::Door:
                    textureRect =
                        sf::IntRect(150, 150, 150, 150);
                    break;

                case TileType::Voice:
                    textureRect =
                        sf::IntRect(1810, 1940, 50, 97);
                    break;

                case TileType::Clock:
                    textureRect =
                        sf::IntRect(1742, 185, 144, 112);
                    break;

                default:
                    continue;
            }

            tileSprite.setTextureRect(textureRect);

            float scaleX =
                float(TILE_SIZE) / textureRect.width;

            float scaleY =
                float(TILE_SIZE) / textureRect.height;

            tileSprite.setScale(scaleX, scaleY);

            tileSprite.setPosition(
                static_cast<float>(col * TILE_SIZE),
                static_cast<float>(row * TILE_SIZE)
            );

            window.draw(tileSprite);
        }
    }
}
