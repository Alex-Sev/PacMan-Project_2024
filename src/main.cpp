#include <chrono>

#include <entities.hpp>
#include <scene.hpp>

const int64_t MS_PER_FRAME = 10;

uint64_t GetCurrentTime() {
  using namespace std::chrono;
  return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

int main() {

  uint64_t previous = GetCurrentTime();
  uint64_t lag = 0;

  Scene scene;
  int timer = 0; // IT ISN'T A GLOBAL TIMER

  while (scene.window.isOpen()) {
    uint64_t start = GetCurrentTime();
    scene.ProcessInput();

    scene.Update(MS_PER_FRAME, timer);

    scene.Render();

    ++timer;
    sf::sleep(sf::milliseconds(start + MS_PER_FRAME - GetCurrentTime()));
  }
}
