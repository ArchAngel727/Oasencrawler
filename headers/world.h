#pragma once

#include "vector_2.h"
enum CELL_TYPE { LEER, GEFAHR, BRUNNEN, RELIKT };

struct Cell {
  CELL_TYPE type;
  bool visited;
};

class World {
private:
  Cell cells[5][5];

public:
  World();

  const Cell *const get_cell(int x, int y);
  const Cell *const get_cell(const Vector2 &);

  void generate();
  void print_world(const Vector2 &);
  void print_stats();
  void visit(const Vector2 &);
};
