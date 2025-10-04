#pragma once

#include <array>
#include <fstream>

#include <SFML/Graphics.hpp>

const int mapXDim = 30;
const int mapYDim = 15;
const int frameThickness = 20;
const int tileSize = 44; // should divide by two
const int64_t maxLT = 1'000'000'000;

const size_t windowWidth = 1360;
const size_t windowHeight = 700;

class CollisionMap {
 public:
  class Tile {
   public:
    bool upOpen;
    bool downOpen;
    bool leftOpen;
    bool rightOpen;

    bool isWall;
    int xCenter;
    int yCenter;

    bool visitedByBFS;
    int64_t lifetime;

    Tile();
    Tile(bool isWall, bool up, bool down, bool left, bool right, int x, int y);

    void GetTileInfo(std::array<std::array<Tile, mapXDim>, mapYDim>& tile,
		     std::array<std::array<bool, mapXDim>, mapYDim>& temp,
		     int i, int j);

    void Display(sf::RenderWindow& window, sf::RectangleShape& temp,
                 int i, int j);
  };

  std::array<std::array<Tile, mapXDim>, mapYDim> tile;

  CollisionMap();
  void Display(sf::RenderWindow& window);
};
