#pragma once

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
  void generate();
  void print_world();
  const Cell *const get_cell(int x, int y);
};
