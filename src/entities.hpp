#pragma once

#include <array>
#include <list>

#include <SFML/Graphics.hpp>

#include <collision_map.hpp>

enum Color {red, pink, blue, orange};
enum Orientation {up, down, right, left};
enum State {game, victory, pause, menu, wait, death};

const int playerSpeed = 20;
const int redSpeed = 17;
const int pinkSpeed = 18;
const int blueSpeed = 19;
const int orangeSpeed = 20;

const float ghostStartY = 7.5;
const float redStartX = 13.5;
const float pinkStartX = 14.5;
const float blueStartX = 15.5;
const float orangeStartX = 16.5;

const float playerStartX = 14.5;
const float playerStartY = 13.5;

const int upDirection = 270;
const int downDirection = 90;
const int rightDirection = 0;
const int leftDirection = 180;

class Entity {
 public:
  double xCoord;
  double yCoord;
  sf::Sprite sprite;

  Entity();
  Entity(int x, int y);

  CollisionMap::Tile& GetTile(CollisionMap& map);
  CollisionMap::Tile& GetTile(CollisionMap& map, double x, double y);
  sf::Vector2i GetTileCoords(CollisionMap& map) const;
};

class Point : public Entity {
 public:
    bool isBonus;

    Point(bool bonus, int x, int y);
};

class MovingEntity : public Entity {
 public:
  double xVelocity;
  double yVelocity;

  double deltaX(int64_t deltaTime);
  double deltaY(int64_t deltaTime);

  MovingEntity();
};

class Player;

class Ghost : public MovingEntity {
 public:
  bool isScared;
  bool isActive;
  int64_t scaredTime;

  Color color;
  sf::Texture texture;
  inline static sf::Texture scaredTexture;

  std::list<Orientation> path;

  inline static std::array<std::array<sf::Vector2i, mapYDim>, mapXDim> prev;

  Ghost(Color color);

  double Speed();

  void UpdatePath(const Player& player, CollisionMap& map);
  void UpdateVelocity(const Player& player, CollisionMap& map,
                      int64_t deltaTime);
  void Update(const Player& player, CollisionMap& map,
              int64_t deltaTime, int& timer, int i);

  bool IsInFirstHalf(CollisionMap& map);

  void CollideWithPlayer(int& timer, Player& player, State& state, int i);

 private:
  sf::Vector2i GetNormalFinish(const Player& player, CollisionMap& map);
  sf::Vector2i GetScaredFinish(const Player& player, CollisionMap& map,
                               sf::Vector2i start);
};

class Player : public MovingEntity {
 public:
  bool readyToGoUp;
  bool readyToGoDown;
  bool readyToGoLeft;
  bool readyToGoRight;

  int lives;
  bool isDead;
  bool won;

  int score;

  sf::Texture texture1;
  sf::Texture texture2;
  sf::Texture texture3;

  Player();

  void UpdateVelocity(CollisionMap& map, int64_t deltaTime);

 private:
  void TurnUp(bool isReverse, CollisionMap& map);
  void TurnDown(bool isReverse, CollisionMap& map);
  void TurnRight(bool isReverse, CollisionMap& map);
  void TurnLeft(bool isReverse, CollisionMap& map);

  void CheckTileBorder(int64_t deltaTime);
  void CheckMapBorder();
  void CheckIsBlocked(CollisionMap& map, int64_t deltaTime);

 public:
  void Update(CollisionMap& map, int64_t deltaTime);

  void EatBonus(std::array<Ghost, 4>& ghost);
  void CheckScore(std::list<Point>& points, std::array<Ghost, 4>& ghost);
  State CheckGhostCollision(std::array<Ghost, 4>& ghost, int& timer);
};

void BFS(sf::Vector2i finish, sf::Vector2i start, CollisionMap& map,
         std::list<sf::Vector2i>& queue);
