#pragma once

#include "world.h"
#include <string>
class GameManager {
private:
  bool running;
  World *world;
  // TODO: player

public:
  GameManager();
  ~GameManager();

  void gameloop();
  void process_command(const std::string &);
  void print_help();
};
