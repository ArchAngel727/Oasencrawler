#include "../headers/enemy.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <vector>

Enemy::Enemy(Vector2 vec) { this->position = vec; }

void Enemy::move(const Vector2 &player_pos, const std::vector<Enemy> &enemies) {
  std::vector<Vector2> vec = {
      Vector2(this->get_position()) + Vector2(1, 0),
      Vector2(this->get_position()) + Vector2(0, 1),
      Vector2(this->get_position()) + Vector2(-1, 0),
      Vector2(this->get_position()) + Vector2(0, -1),
  };
  const Vector2 *next_move = nullptr;

  std::vector<double> distances = {
      0.0,
      0.0,
      0.0,
      0.0,
  };

  for (int i = 0; i < 4; i++) {
    Vector2 *current_pos = &vec[i];
    double x = std::pow(current_pos->get_x() - player_pos.get_x(), 2);
    double y = std::pow(current_pos->get_y() - player_pos.get_y(), 2);

    distances[i] = std::sqrt(x + y);
  }

  for (auto const &vector : vec) {
    if (player_pos == vector) {
      next_move = &player_pos;
    }
  }

  if (next_move == nullptr) {
    next_move = &vec[std::distance(
        std::begin(distances),
        std::min_element(std::begin(distances), std::end(distances)))];
  }

  for (auto const &enemy : enemies) {
    if (this == &enemy) {
      continue;
    }

    if (enemy.get_position() == *next_move) {
      return;
    }
  }

  this->position = *next_move;

  if (this->position.get_x() < 0) {
    this->position.set_x(0);
  }

  if (this->position.get_y() < 0) {
    this->position.set_y(0);
  }

  if (this->position.get_x() > 4) {
    this->position.set_x(4);
  }

  if (this->position.get_y() > 4) {
    this->position.set_y(4);
  }

  std::cout << *next_move << " ";
  std::cout << this->get_position() << "\n";
}

void Enemy::print_info() {
  std::cout << "Enemy:\n";
  std::cout << "x: " << this->position.get_x();
  std::cout << "y: " << this->position.get_y();
  std::cout << std::endl;
}

const Vector2 &Enemy::get_position() const { return this->position; }
