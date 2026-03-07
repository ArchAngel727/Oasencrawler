#pragma once

#include "player.h"
#include "vector_2.h"
#include "world.h"
#include <string>
class GameManager {
private:
  bool running;
  World *world;
  Player *player;

public:
  GameManager();
  ~GameManager();

  void gameloop();
  void process_command(const std::string &);
  void move_player(Vector2);
  void print_help();
};
