#pragma once

#include "vector_2.h"
class Player {
private:
  int hp;
  int rl;
  Vector2 position;

public:
  Player();
  ~Player();
  const int &get_hp() const;
  const int &get_rl() const;

  const Vector2 &get_position() const;
  void move(Vector2 vec);
  void update_health(int);
  void pickup();
};
