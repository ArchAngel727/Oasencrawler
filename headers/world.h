#pragma once

#include "enemy.h"
#include "vector_2.h"
#include <vector>
enum CELL_TYPE { LEER, GEFAHR, BRUNNEN, RELIKT };

struct Cell {
  CELL_TYPE type;
  bool visited;
};

class World {
private:
  Cell cells[5][5];
  std::vector<int> check_cells();

public:
  World();

  const Cell *const get_cell(int, int);
  const Cell *const get_cell(const Vector2 &);

  void generate(const Vector2 &);
  void print_world(const Vector2 &, const std::vector<Enemy> *);
  void print_stats();
  void visit(const Vector2 &);
  bool is_complete();
};
