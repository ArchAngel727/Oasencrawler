#pragma once

#include <iostream>
class Vector2 {
private:
  int x, y;

public:
  Vector2();
  Vector2(int x, int y);
  Vector2(const Vector2 &vec);

  const int &get_x() const;
  const int &get_y() const;

  void set_x(int);
  void set_y(int);

  Vector2 &operator+=(const Vector2 &);
  Vector2 &operator-=(const Vector2 &);
  Vector2 operator+(const Vector2 &);
  Vector2 operator-(const Vector2 &);
  bool const operator==(const Vector2 &) const;

  Vector2 reverse();
  void normalise();

  friend std::ostream &operator<<(std::ostream &, const Vector2 &);
};
