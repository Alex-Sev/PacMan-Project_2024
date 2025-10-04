#include <entities.hpp>

Entity::Entity(): xCoord(0), yCoord(0) {}

MovingEntity::MovingEntity(): xVelocity(0), yVelocity(0) {}

Player::Player() {
  readyToGoUp = false;
  readyToGoDown = false;
  readyToGoLeft = false;
  readyToGoRight = false;

  lives = 3;
  isDead = false;
  won = false;

  score = 0;
  xCoord = frameThickness + playerStartX * tileSize;
  yCoord = frameThickness + playerStartY * tileSize;
  xVelocity = playerSpeed;
  yVelocity = 0;

  texture1.loadFromFile("../src/assets/textures.png",
                        sf::IntRect(848, 0, tileSize, tileSize));
  texture2.loadFromFile("../src/assets/textures.png",
                        sf::IntRect(848, 50, tileSize, tileSize));
  texture3.loadFromFile("../src/assets/textures.png",
                        sf::IntRect(848, 100, tileSize, tileSize));
  sprite.setOrigin(sf::Vector2f(tileSize / 2, tileSize / 2));
  sprite.setTexture(texture2, true);
  sprite.setPosition(xCoord, yCoord);
}

CollisionMap::Tile& Entity::GetTile(CollisionMap& map) {
  int x = std::min(std::max(static_cast<int>(xCoord - frameThickness) /
                            tileSize, 0), mapXDim - 1);
  int y = std::min(std::max(static_cast<int>(yCoord - frameThickness) /
                            tileSize, 0), mapYDim - 1);
  return map.tile[y][x];
}

CollisionMap::Tile& Entity::GetTile(CollisionMap& map, double x, double y) {
  int xOnMap = std::min(std::max(static_cast<int>(x - frameThickness) /
                                 tileSize, 0), mapXDim - 1);
  int yOnMap = std::min(std::max(static_cast<int>(y - frameThickness) /
                                 tileSize, 0), mapYDim - 1);
  return map.tile[yOnMap][xOnMap];
}

sf::Vector2i Entity::GetTileCoords(CollisionMap& map) const {
  int x = std::min(std::max(static_cast<int>(xCoord - frameThickness) /
                            tileSize, 0), mapXDim - 1);
  int y = std::min(std::max(static_cast<int>(yCoord - frameThickness) /
                            tileSize, 0), mapYDim - 1);
  return {x, y};
}

double MovingEntity::deltaX(int64_t deltaTime) {
  return xCoord + static_cast<double>(xVelocity * deltaTime) * 0.01;
}

double MovingEntity::deltaY(int64_t deltaTime) {
  return yCoord + static_cast<double>(yVelocity * deltaTime) * 0.01;
}

void Player::CheckIsBlocked(CollisionMap& map, int64_t deltaTime) {
  if (xVelocity > 0 && !GetTile(map).rightOpen &&
      deltaX(deltaTime) > GetTile(map).xCenter) {
    xVelocity = 0;
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
  if (xVelocity < 0 && !GetTile(map).leftOpen &&
      deltaX(deltaTime) < GetTile(map).xCenter) {
    xVelocity = 0;
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
  if (yVelocity > 0 && !GetTile(map).downOpen &&
      deltaY(deltaTime) > GetTile(map).yCenter) {
    yVelocity = 0;
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
   if (yVelocity < 0 && !GetTile(map).upOpen &&
       deltaY(deltaTime) < GetTile(map).yCenter) {
    yVelocity = 0;
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
}

void Player::TurnUp(bool isReverse, CollisionMap& map) {
  xVelocity = 0;
  yVelocity = -playerSpeed;
  readyToGoUp = false;
  if (!isReverse) {
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
  sprite.setRotation(upDirection);
}

void Player::TurnDown(bool isReverse, CollisionMap& map) {
  xVelocity = 0;
  yVelocity = playerSpeed;
  readyToGoDown = false;
  if (!isReverse) {
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
  sprite.setRotation(downDirection);
}

void Player::TurnRight(bool isReverse, CollisionMap& map) {
  yVelocity = 0;
  xVelocity = playerSpeed;
  readyToGoRight = false;
  if (!isReverse) {
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
  sprite.setRotation(rightDirection);
}

void Player::TurnLeft(bool isReverse, CollisionMap& map) {
  yVelocity = 0;
  xVelocity = -playerSpeed;
  readyToGoLeft = false;
  if (!isReverse) {
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;
  }
  sprite.setRotation(leftDirection);
}

void Player::CheckTileBorder(int64_t deltaTime) {
  if (static_cast<int>(yCoord - frameThickness) / tileSize !=
      static_cast<int>(deltaY(deltaTime) - frameThickness) / tileSize) {
    readyToGoRight = false;
    readyToGoLeft = false;
  }
  if (static_cast<int>(xCoord - frameThickness) / tileSize !=
      static_cast<int>(deltaX(deltaTime) - frameThickness) / tileSize) {
    readyToGoUp = false;
    readyToGoDown = false;
  }
}

void Player::CheckMapBorder() {
  if (xCoord <= -(tileSize / 2)) {
    xCoord = windowWidth + tileSize / 2;
  } else {
    if (xCoord >= windowWidth + tileSize / 2) {
      xCoord = -(tileSize / 2);
    }
  }
}

void Player::UpdateVelocity(CollisionMap& map, int64_t deltaTime) {
  if (readyToGoUp && yVelocity >= 0 && GetTile(map).upOpen) {
    if (xVelocity == 0) {
      TurnUp(true, map);
    }
    if (xVelocity != 0 && ((xCoord <= GetTile(map).xCenter &&
                            deltaX(deltaTime) >= GetTile(map).xCenter) ||
                           (xCoord >= GetTile(map).xCenter &&
                            deltaX(deltaTime) <= GetTile(map).xCenter))) {
      TurnUp(false, map);
    }
  }

  if (readyToGoDown && yVelocity <= 0 && GetTile(map).downOpen) {
    if (xVelocity == 0) {
      TurnDown(true, map);
    }
    if (xVelocity != 0 && ((xCoord <= GetTile(map).xCenter &&
                            deltaX(deltaTime) >= GetTile(map).xCenter) ||
                           (xCoord >= GetTile(map).xCenter &&
                            deltaX(deltaTime) <= GetTile(map).xCenter))) {
      TurnDown(false, map);
    }
  }

  if (readyToGoRight && xVelocity <= 0 && GetTile(map).rightOpen) {
    if (yVelocity == 0) {
      TurnRight(true, map);
    }
    if (yVelocity != 0 && ((yCoord <= GetTile(map).yCenter &&
                            deltaY(deltaTime) >= GetTile(map).yCenter) ||
                           (yCoord >= GetTile(map).yCenter &&
                            deltaY(deltaTime) <= GetTile(map).yCenter))) {
      TurnRight(false, map);
    }
  }

  if (readyToGoLeft && xVelocity >= 0 && GetTile(map).leftOpen) {
    if (yVelocity == 0) {
      TurnLeft(true, map);
    }
    if (yVelocity != 0 && ((yCoord <= GetTile(map).yCenter &&
                            deltaY(deltaTime) >= GetTile(map).yCenter) ||
                           (yCoord >= GetTile(map).yCenter &&
                            deltaY(deltaTime) <= GetTile(map).yCenter))) {
      TurnLeft(false, map);
    }
  }
}

void Player::Update(CollisionMap& map, int64_t deltaTime) {
  CheckIsBlocked(map, deltaTime);
  UpdateVelocity(map, deltaTime);
  CheckTileBorder(deltaTime);
  CheckMapBorder();
  xCoord += static_cast<double>(xVelocity * deltaTime) * 0.005;
  yCoord += static_cast<double>(yVelocity * deltaTime) * 0.005;
  sprite.setPosition(xCoord, yCoord);
}

void Player::EatBonus(std::array<Ghost, 4>& ghost) {
  for (int j = 0; j < 4; ++j) {
    ghost[j].isScared = true;
    ghost[j].sprite.setTexture(Ghost::scaredTexture);
    ghost[j].scaredTime = 1500;
  }
  score += 5;
}

void Player::CheckScore(std::list<Point>& points, std::array<Ghost, 4>& ghost) {
  for (auto i = points.begin(); i != points.end(); ++i) {
    if (std::abs((*i).xCoord - xCoord) < 5 &&
      std::abs((*i).yCoord - yCoord) < 5) {
    if (i->isBonus) {
      EatBonus(ghost);
    } else {
      ++score;
    }
    points.erase(i);
    break;
    }
  }
  if (points.empty()) {
    won = true;
  }
}

void Ghost::CollideWithPlayer(int& timer, Player& player, State& state, int i) {
  if (isScared) {
    timer = 0;
    player.score += 20;
    xCoord = frameThickness + (redStartX + i) * tileSize;
    yCoord = frameThickness + ghostStartY * tileSize;
    xVelocity = 0;
    yVelocity = 0;
    isActive = false;
    isScared = false;
    scaredTime = 0;
  } else {
    --player.lives;
    timer = 0;
    if (player.lives > 0) {
      state = wait;
    } else {
      state = death;
    }
  }
}

State Player::CheckGhostCollision(std::array<Ghost, 4>& ghost, int& timer) {
  State state = game;
  for (int i = 0; i < 4; ++i) {
    if (std::abs(ghost[i].xCoord - xCoord) < 30 &&
        std::abs(ghost[i].yCoord - yCoord) < 30) {
      ghost[i].CollideWithPlayer(timer, *this, state, i);
      ghost[i].sprite.setTexture(ghost[i].texture);
    }
  }
  return state;
}

Point::Point(bool bonus, int x, int y) {
  isBonus = bonus;
  xCoord = x;
  yCoord = y;
}

Ghost::Ghost(Color color): color(color), isActive(false),
                           isScared(false), scaredTime(0),
                           path(std::list<Orientation>()) {
  int coeff;
  switch (color) {
    case red:
      coeff = 0;
      break;
    case pink:
      coeff = 1;
      break;
    case blue:
      coeff = 2;
      break;
    case orange:
      coeff = 3;
  }

  xCoord = frameThickness + (redStartX + coeff) * tileSize;
  yCoord = frameThickness + ghostStartY * tileSize;
  texture.loadFromFile("../src/assets/textures.png",
                       sf::IntRect(646 + (coeff * 50), 0, tileSize, tileSize));
  sprite.setOrigin(sf::Vector2f(tileSize / 2, tileSize / 2));
  sprite.setTexture(texture, true);
  sprite.setPosition(xCoord, yCoord);
  scaredTexture.loadFromFile("../src/assets/textures.png",
                             sf::IntRect(104, 700, tileSize, tileSize));
}

double Ghost::Speed() {
  switch (color) {
    case red:
      return redSpeed;
    case pink:
      return pinkSpeed;
    case blue:
      return blueSpeed;
    case orange:
      return orangeSpeed;
  }
}

void BFS(sf::Vector2i finish, sf::Vector2i start,
         CollisionMap& map, std::list<sf::Vector2i>& queue) {
  for (int i = 0; i < mapYDim; ++i) {
    for (int j = 0; j < mapXDim; ++j) {
      map.tile[i][j].visitedByBFS = false;
    }
  }
  map.tile[start.y][start.x].visitedByBFS = true;
  queue.push_back(start);
  while (!queue.empty()) {
    sf::Vector2i current = *(queue.begin());
    queue.pop_front();
    if (map.tile[current.y][current.x].upOpen &&
        !map.tile[current.y - 1][current.x].isWall &&
        !map.tile[current.y - 1][current.x].visitedByBFS) {
      map.tile[current.y - 1][current.x].visitedByBFS = true;
      Ghost::prev[current.x][current.y - 1] = current;
      queue.emplace_back(current.x, current.y - 1);
    }
    if (map.tile[current.y][current.x].downOpen &&
        !map.tile[current.y + 1][current.x].isWall &&
        !map.tile[current.y + 1][current.x].visitedByBFS) {
      map.tile[current.y + 1][current.x].visitedByBFS = true;
      Ghost::prev[current.x][current.y + 1] = current;
      queue.emplace_back(current.x, current.y + 1);
    }
    if (map.tile[current.y][current.x].rightOpen &&
        !map.tile[current.y][current.x + 1].isWall &&
        !map.tile[current.y][current.x + 1].visitedByBFS &&
        current.x < (mapXDim - 1)) {
      map.tile[current.y][current.x + 1].visitedByBFS = true;
      Ghost::prev[current.x + 1][current.y] = current;
      queue.emplace_back(current.x + 1, current.y);
    }
    if (map.tile[current.y][current.x].leftOpen &&
        !map.tile[current.y][current.x - 1].isWall &&
        !map.tile[current.y][current.x - 1].visitedByBFS && current.x > 0) {
      map.tile[current.y][current.x - 1].visitedByBFS = true;
      Ghost::prev[current.x - 1][current.y] = current;
      queue.emplace_back(current.x - 1, current.y);
    }
  }
}

bool Ghost::IsInFirstHalf(CollisionMap &map) {
  if (yVelocity < 0 && GetTile(map).yCenter <= yCoord) {
    return true;
  }
  if (yVelocity > 0 && GetTile(map).yCenter >= yCoord) {
    return true;
  }
  if (xVelocity < 0 && GetTile(map).xCenter <= xCoord) {
    return true;
  }
  if (xVelocity > 0 && GetTile(map).xCenter >= xCoord) {
    return true;
  }
  return false;
}

sf::Vector2i Ghost::GetNormalFinish(const Player& player, CollisionMap& map) {
  int x = std::min(std::max(static_cast<int>(player.xCoord - frameThickness) /
                                             tileSize, 0), mapXDim - 1);
  int y = static_cast<int>(player.yCoord - frameThickness) / tileSize;
  switch (color) {
    case red:
      if (y >= 2 && !(y == 9 && x >= 13 && x <= 16) &&
          !map.tile[y - 2][x].isWall) {
        return {x, y - 2};
      }
    case pink:
      if (y < (mapYDim - 2) && !(y == 5 && x >= 13 && x <= 16) &&
          !map.tile[y + 2][x].isWall) {
        return {x, y + 2};
      }
    case blue:
      if (x >= 2 && !(y == 7 && x >= 15 && x <= 18) &&
          !map.tile[y][x - 2].isWall) {
        return {x - 2, y};
      }
    case orange:
      if (x < (mapXDim - 2) && !(y == 7 && x >= 11 && x <= 14) &&
          !map.tile[y][x + 2].isWall) {
        return {x + 2, y};
      }
  }
  return {x, y};
}

sf::Vector2i Ghost::GetScaredFinish(const Player& player, CollisionMap& map,
                                    sf::Vector2i start) {
  if (player.GetTileCoords(map).x >= mapXDim / 2 &&
      player.GetTileCoords(map).y >= mapYDim / 2) {
    if (start != sf::Vector2i(1, 1)) {
      return sf::Vector2i(1, 1);
    }
    return sf::Vector2i(mapXDim - 2, 1);
  }
  if (player.GetTileCoords(map).x < mapXDim / 2 &&
      player.GetTileCoords(map).y >= mapYDim / 2) {
    if (start != sf::Vector2i(mapXDim - 2, 1)) {
      return sf::Vector2i(mapXDim - 2, 1);
    }
    return sf::Vector2i(mapXDim - 2, mapYDim - 2);
  }
  if (player.GetTileCoords(map).x >= mapXDim / 2 &&
      player.GetTileCoords(map).y < mapYDim / 2) {
    if (start != sf::Vector2i(1, mapYDim - 2)) {
      return sf::Vector2i(1, mapYDim - 2);
    }
    return sf::Vector2i(1, 1);
  }
  if (player.GetTileCoords(map).x < mapXDim / 2 &&
      player.GetTileCoords(map).y < mapYDim / 2) {
    if (start != sf::Vector2i(mapXDim - 2, mapYDim - 2)) {
      return sf::Vector2i(mapXDim - 2, mapYDim - 2);
    }
    return sf::Vector2i(1, mapYDim - 2);
  }
  return sf::Vector2i(1, 1);
}

void Ghost::UpdatePath(const Player& player, CollisionMap& map) {
  sf::Vector2i start = {static_cast<int>(xCoord - frameThickness) / tileSize,
                        static_cast<int>(yCoord - frameThickness) / tileSize};
  sf::Vector2i finish;
  if (!isScared) {
    finish = GetNormalFinish(player, map);
  } else {
    finish = GetScaredFinish(player, map, start);
  }

  std::list<sf::Vector2i> queue;
  BFS(finish, start, map, queue);
  path.clear();

  while (start != finish) {
    if (prev[finish.x][finish.y] == sf::Vector2i(finish.x, finish.y + 1)) {
      path.push_front(up);
    }
    if (prev[finish.x][finish.y] == sf::Vector2i(finish.x, finish.y - 1)) {
      path.push_front(down);
    }
    if (prev[finish.x][finish.y] == sf::Vector2i(finish.x - 1, finish.y)) {
      path.push_front(right);
    }
     if (prev[finish.x][finish.y] == sf::Vector2i(finish.x + 1, finish.y)) {
      path.push_front(left);
    }
    finish = prev[finish.x][finish.y];
  }
}

void Ghost::UpdateVelocity(const Player& player, CollisionMap& map,
                           int64_t deltaTime) {
  if (!isActive) {
    return;
  }

  if (((xCoord <= GetTile(map).xCenter && deltaX(deltaTime) >= GetTile(map).xCenter) ||
      (xCoord >= GetTile(map).xCenter && deltaX(deltaTime) <= GetTile(map).xCenter)) &&
      ((yCoord <= GetTile(map).yCenter && deltaY(deltaTime) >= GetTile(map).yCenter) ||
      (yCoord >= GetTile(map).yCenter && deltaY(deltaTime) <= GetTile(map).yCenter))) {
    switch(*(path.begin())) {
      case up:
        xVelocity = 0;
        yVelocity = -Speed();
        break;
      case down:
        xVelocity = 0;
        yVelocity = Speed();
        break;
      case right:
        yVelocity = 0;
        xVelocity = Speed();
        break;
      case left:
        yVelocity = 0;
        xVelocity = -Speed();
        break;
    }
    xCoord = GetTile(map).xCenter;
    yCoord = GetTile(map).yCenter;

    if (!path.empty()) {
      path.pop_front();
    } else {
      UpdatePath(player, map);
    }
  }
}

void Ghost::Update(const Player& player, CollisionMap& map,
                   int64_t deltaTime, int& timer, int i) {
  if (timer % 1200 == (300 * i + 299) && !isActive) {
    isActive = true;
    GetTile(map).upOpen = true;
    GetTile(map, xCoord, yCoord - tileSize).isWall = false;
    GetTile(map, xCoord, yCoord - tileSize).lifetime = 130;
    UpdatePath(player, map);
  }
  if (timer % 140 == 0 && isActive && IsInFirstHalf(map)) {
    UpdatePath(player, map);
  }
  if (path.size() < 3 && IsInFirstHalf(map)) {
    UpdatePath(player, map);
  }
  UpdateVelocity(player, map, deltaTime);
  xCoord += static_cast<double>(xVelocity * deltaTime) * 0.005;
  yCoord += static_cast<double>(yVelocity * deltaTime) * 0.005;
  sprite.setPosition(xCoord, yCoord);
  if (isScared) {
    --scaredTime;
    if (scaredTime == 0) {
      isScared = false;
      sprite.setTexture(texture);
    }
  }
}
