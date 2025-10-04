#include <collision_map.hpp>

CollisionMap::Tile::Tile(): isWall(true), upOpen(true), downOpen(true),
                            rightOpen(true), leftOpen(true),
                            xCenter(0), yCenter(0),
                            visitedByBFS(false), lifetime(0) {}

CollisionMap::Tile::Tile(bool isWall, bool up, bool down,
                         bool left, bool right, int x, int y):
                           isWall(isWall), upOpen(up), downOpen(down),
                           rightOpen(right), leftOpen(left), xCenter(x),
                           yCenter(y), visitedByBFS(false),
                           lifetime(isWall ? 0 : maxLT) {}

void GetTileInfo(std::array<std::array<CollisionMap::Tile, mapXDim>,
                 mapYDim>& tile,
                 std::array<std::array<bool, mapXDim>, mapYDim>& temp,
                 int i, int j) {
  if (!temp[i][j]) {
    tile[i][j] = CollisionMap::Tile();
    if (i == 6 && j >= 13 && j <= 16) {
      tile[i][j].xCenter = frameThickness + tileSize * j + tileSize / 2;
      tile[i][j].yCenter = frameThickness + tileSize * i + tileSize / 2;
    }
  }
  if (temp[i][j]) {
    if (i == 7 && (j == 0 || j == 29)) {
      tile[i][j] = CollisionMap::Tile(false, false, false,
                                      true, true,
                        frameThickness + tileSize * j + tileSize / 2,
                        frameThickness + tileSize * i + tileSize / 2);
    } else {
      tile[i][j] = CollisionMap::Tile(false, temp[i - 1][j],
                        temp[i + 1][j], temp[i][j - 1],
                        temp[i][j + 1], frameThickness + 44 * j + 22,
                        frameThickness + 44 * i + 22);
    }
  }
}

CollisionMap::CollisionMap(): tile(std::array<std::array<Tile, mapXDim>,
                                   mapYDim>()) {
  std::array<std::array<bool, mapXDim>, mapYDim> temp;
  std::ifstream mapInput("../src/assets/MapData.txt");
  for (int i = 0; i < mapYDim; ++i) {
    for (int j = 0; j < mapXDim; ++j) {
      mapInput >> temp[i][j];
    }
  }
  for (int i = 0; i < mapYDim; ++i) {
    for (int j = 0; j < mapXDim; ++j) {
      GetTileInfo(tile, temp, i, j);
    }
  }
}

void CollisionMap::Tile::Display(sf::RenderWindow& window,
                                 sf::RectangleShape& temp, int i, int j) {
  --lifetime;
  if (lifetime == 0) {
    isWall = true;
  }
  if (isWall) {
    temp.setPosition(frameThickness + 4 + j * 44, frameThickness + 4 + i * 44);
    window.draw(temp);
  }
}

void CollisionMap::Display(sf::RenderWindow& window) {
  sf::RectangleShape temp(sf::Vector2f(36, 36));
  temp.setOutlineThickness(4);
  temp.setOutlineColor(sf::Color(0, 0, 150, 255));
  temp.setFillColor(sf::Color(10, 0, 100, 255));
  for (int i = 0; i < mapYDim; ++i) {
    for (int j = 0; j < mapXDim; ++j) {
      tile[i][j].Display(window, temp, i, j);
    }
  }
}
