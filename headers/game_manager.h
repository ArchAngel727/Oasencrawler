#pragma once

#include "enemy.h"
#include "player.h"
#include "vector_2.h"
#include "world.h"
#include <string>
#include <vector>
class GameManager {
private:
  bool running;
  int iteration;

  Player *player;
  std::vector<Enemy> *enemies;
  World *world;

public:
  GameManager();
  ~GameManager();

  void gameloop();
  void process_command(const std::string &);
  void move_player(Vector2);
  void print_help();
  void spawn_enemies();
  void move_enemies();
  void print_enemies();
  void check_game_state();
};
