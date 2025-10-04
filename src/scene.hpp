#pragma once

#include <array>
#include <list>

#include <SFML/Graphics.hpp>

#include <collision_map.hpp>
#include <entities.hpp>

const int maxLevel = 1;
const int bigCharacterSize = 100;
const int middleCharacterSize = 30;
const int smallCharacterSize = 20;

void DisplayPoints(const std::list<Point>& points, sf::RenderWindow& window);

class Scene {
 public:
  Player player1;
  std::array<Ghost, 4> ghost;
  std::list<Point> point;
  CollisionMap map;
  int level;
  State state;
  sf::RenderWindow window;
  sf::Font font;

  void ProcessInput();
  void Update(int64_t deltaTime, int& timer);
  void Render();
  Scene();
  void Reset(int timer);
  void StartLevel(int level);

 private:
  void DisplayWaitMessage();
  void DisplayVictoryMessage();
  void DisplayDeathMessage();
  void DisplayScore();
  void Displaylives();
};
