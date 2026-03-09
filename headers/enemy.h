#pragma once

#include "vector_2.h"
#include <vector>
class Enemy {
private:
  Vector2 position;

public:
  Enemy(Vector2);

  void move(const Vector2 &, const std::vector<Enemy> &);
  void print_info();

  const Vector2 &get_position() const;
};
