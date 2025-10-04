#include <scene.hpp>

Scene::Scene(): player1(Player()),
                ghost({Ghost(red), Ghost(pink), Ghost(blue), Ghost(orange)}),
                point(std::list<Point>()),
                map(CollisionMap()), level(1),
                state(game),
                window(sf::RenderWindow(sf::VideoMode(windowWidth, windowHeight),
                                        "Pac-Man")) {
  window.clear(sf::Color(8, 0, 30, 255));
  font.loadFromFile("../src/assets/slkscr.ttf");
  int temp;
  std::ifstream pointsInput("../src/assets/PointsData.txt");
  for (int i = 0; i < mapYDim; ++i) {
    for (int j = 0; j < mapXDim; ++j) {
      pointsInput >> temp;
      if (temp == 2) {
        point.emplace_back(false, frameThickness + j * tileSize + tileSize / 2,
                              frameThickness + i * tileSize + tileSize / 2);
      }
      if (temp == 3) {
        point.emplace_back(true, frameThickness + j * tileSize + tileSize / 2,
                              frameThickness + i * tileSize + tileSize / 2);
      }
    }
  }
  window.draw(player1.sprite);
  window.display();
}

void DisplayPoints(const std::list<Point>& points, sf::RenderWindow& window) {
  sf::CircleShape point(4, 8);
  sf::CircleShape bonusPoint(8, 8);
  point.setOrigin(4, 4);
  bonusPoint.setOrigin(8, 8);
  for (const auto& i : points) {
    if (!i.isBonus) {
      point.setPosition(i.xCoord, i.yCoord);
      window.draw(point);
    }
    if (i.isBonus) {
      bonusPoint.setPosition(i.xCoord, i.yCoord);
      window.draw(bonusPoint);
    }
  }
}

void Scene::ProcessInput() {
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::E)) {
    window.close();
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::P)) {
    state = pause;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::C) && state == wait) {
    state = game;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::M) && state == victory) {

  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::M) && state == death) {
    StartLevel(1);
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::O)) {
    state = game;
    player1.readyToGoUp = false;
    player1.readyToGoDown = false;
    player1.readyToGoRight = false;
    player1.readyToGoLeft = false;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    player1.readyToGoUp = true;
    player1.readyToGoDown = false;
    player1.readyToGoRight = false;
    player1.readyToGoLeft = false;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
    player1.readyToGoUp = false;
    player1.readyToGoDown = true;
    player1.readyToGoRight = false;
    player1.readyToGoLeft = false;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
    player1.readyToGoUp = false;
    player1.readyToGoDown = false;
    player1.readyToGoRight = true;
    player1.readyToGoLeft = false;
  }
  if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
    player1.readyToGoUp = false;
    player1.readyToGoDown = false;
    player1.readyToGoRight = false;
    player1.readyToGoLeft = true;
  }
}

void Scene::Update(int64_t deltaTime, int& timer) {
  if (state == game) {
    player1.Update(map, deltaTime);
    for (int i = 0; i < 4; ++i) {
      ghost[i].Update(player1, map, deltaTime, timer, i);
    }
    state = player1.CheckGhostCollision(ghost, timer);
    if (state == wait) {
      Reset(timer);
    }
    player1.CheckScore(point, ghost);
    if (player1.won && level == maxLevel) {
      state = victory;
    }
    if (player1.won) {
      StartLevel(level + 1);
    }
  }
}

void Scene::DisplayWaitMessage() {
  sf::Text waitMessage;
  waitMessage.setFont(font);
  waitMessage.setString("Press \"C\" to continue");
  waitMessage.setCharacterSize(smallCharacterSize);
  waitMessage.setFillColor(sf::Color::Yellow);
  waitMessage.setPosition(530, 0);
  window.draw(waitMessage);
}

void Scene::DisplayVictoryMessage() {
  sf::Text victoryMessage;
  victoryMessage.setFont(font);
  victoryMessage.setString("You von!");
  victoryMessage.setCharacterSize(bigCharacterSize);
  victoryMessage.setFillColor(sf::Color::Red);
  victoryMessage.setPosition(395, 100);
  window.draw(victoryMessage);
  sf::Text additionalMessage;
  additionalMessage.setFont(font);
  additionalMessage.setString("press M to go back to menu");
  additionalMessage.setCharacterSize(middleCharacterSize);
  additionalMessage.setFillColor(sf::Color::White);
  additionalMessage.setPosition(418, 400);
  window.draw(additionalMessage);
  sf::Text scoreMessage;
  scoreMessage.setFont(font);
  scoreMessage.setString("Your score = " + std::to_string(player1.score));
  scoreMessage.setCharacterSize(middleCharacterSize);
  scoreMessage.setFillColor(sf::Color::White);
  scoreMessage.setPosition(490, 440);
  window.draw(scoreMessage);
}

void Scene::DisplayDeathMessage() {
  sf::Text deathMessage;
  deathMessage.setFont(font);
  deathMessage.setString("You lost");
  deathMessage.setCharacterSize(bigCharacterSize);
  deathMessage.setFillColor(sf::Color::Red);
  deathMessage.setPosition(395, 100);
  window.draw(deathMessage);
  sf::Text additionalMessage;
  additionalMessage.setFont(font);
  additionalMessage.setString("press M to go back to menu");
  additionalMessage.setCharacterSize(middleCharacterSize);
  additionalMessage.setFillColor(sf::Color::White);
  additionalMessage.setPosition(418, 400);
  window.draw(additionalMessage);
}

void Scene::DisplayScore() {
  sf::Text scoreMessage;
  scoreMessage.setFont(font);
  scoreMessage.setString("Current score: " + std::to_string(player1.score));
  scoreMessage.setCharacterSize(middleCharacterSize);
  scoreMessage.setFillColor(sf::Color::White);
  scoreMessage.setPosition(30, 650);
  window.draw(scoreMessage);
}

void Scene::Displaylives() {
  sf::Text livesMessage;
  livesMessage.setFont(font);
  livesMessage.setString("Lives left: " + std::to_string(player1.lives));
  livesMessage.setCharacterSize(middleCharacterSize);
  livesMessage.setFillColor(sf::Color::White);
  livesMessage.setPosition(1100, 650);
  window.draw(livesMessage);
}

void Scene::Render() {
  window.clear(sf::Color(8, 0, 30, 255));
  if (state == menu) {}
  if (state == game || state == wait || state == pause) {
    map.Display(window);
    DisplayPoints(point, window);
    window.draw(player1.sprite);
    for (const auto& aGhost : ghost) {
      window.draw(aGhost.sprite);
    }
    if (state == wait) {
      DisplayWaitMessage();
    }
    DisplayScore();
    Displaylives();
  }
  if (state == victory) {
    DisplayVictoryMessage();
  }
  if (state == death) {
    DisplayDeathMessage();
  }
  window.display();
}

void Scene::Reset(int timer) {
  state = wait;

  player1.readyToGoUp = false;
  player1.readyToGoDown = false;
  player1.readyToGoLeft = false;
  player1.readyToGoRight = false;

  player1.won = false;

  player1.xCoord = frameThickness + playerStartX * tileSize;
  player1.yCoord = frameThickness + playerStartY * tileSize;
  player1.xVelocity = playerSpeed;
  player1.yVelocity = 0;
  player1.sprite.setRotation(0);

  for (int i = 0; i < 4; ++i) {
    ghost[i].xCoord = frameThickness + (redStartX + i) * tileSize;
    ghost[i].yCoord = frameThickness + ghostStartY * tileSize;
    ghost[i].xVelocity = 0;
    ghost[i].yVelocity = 0;
    ghost[i].isActive = false;
    ghost[i].isScared = false;
  }
}

void Scene::StartLevel(int level) {}
