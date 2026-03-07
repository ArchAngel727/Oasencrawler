#include "../headers/player.h"

Player::Player() {
  this->hp = 5;
  this->rl = 0;
  this->position = Vector2();
};

Player::~Player() {};

const int &Player::get_hp() const { return this->hp; }
const int &Player::get_rl() const { return this->rl; }

const Vector2 &Player::get_position() const { return this->position; }

void Player::move(Vector2 vec) {
  this->position += vec.reverse();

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
}

void Player::update_health(int h) { this->hp += h; }

void Player::pickup() { this->rl += 1; }
