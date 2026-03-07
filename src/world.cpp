#include "../headers/world.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

World::World() {};

const Cell *const World::get_cell(int x, int y) { return &cells[x][y]; };
const Cell *const World::get_cell(const Vector2 &vec) {
  return &cells[vec.get_x()][vec.get_y()];
};

void World::generate() {
  bool has_relik = false;
  std::srand(std::time(nullptr));

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (i == 0 && j == 0) {
        continue;
      }

      CELL_TYPE cell_type;
      short rnd = rand() % 100;

      if (rnd < 40) {
        cell_type = CELL_TYPE::LEER;
      } else if (rnd < 80) {
        cell_type = CELL_TYPE::GEFAHR;
      } else if (rnd < 90) {
        cell_type = CELL_TYPE::BRUNNEN;
      } else {
        cell_type = CELL_TYPE::RELIKT;
        has_relik = true;
      }

      this->cells[i][j] = Cell{cell_type, false};
    }
  }

  if (!has_relik) {
    int x = 0, y = 0;

    while (x != 0 && y != 0) {
      x = rand() % 5;
      y = rand() % 5;
    }

    this->cells[x][y].type = CELL_TYPE::RELIKT;
  }
}

void World::print_world(const Vector2 &player_pos) {
  std::cout << "+-----+" << std::endl;

  for (int i = 0; i < 5; i++) {
    std::cout << "|";

    for (int j = 0; j < 5; j++) {
      char out = '0';
      Cell *cell = &this->cells[i][j];

      if (i == player_pos.get_x() && j == player_pos.get_y()) {
        out = 'P';
      } else {
        if (cell->visited) {
          out = ' ';
        } else {
          switch (cell->type) {
          case CELL_TYPE::LEER:
            out = ' ';
            break;
          case CELL_TYPE::GEFAHR:
            out = 'W';
            break;
          case CELL_TYPE::BRUNNEN:
            out = 'H';
            break;
          case CELL_TYPE::RELIKT:
            out = '@';
            break;
          }
        }
      }

      std::cout << out;
    }

    std::cout << "|" << std::endl;
  }

  std::cout << "+-----+" << std::endl;
}

void World::print_stats() {
  int count[] = {0, 0, 0, 0};
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      switch (this->get_cell(i, j)->type) {
      case CELL_TYPE::LEER:
        count[0] += 1;
        break;
      case CELL_TYPE::BRUNNEN:
        count[1] += 1;
        break;
      case CELL_TYPE::GEFAHR:
        count[2] += 1;
        break;
      case CELL_TYPE::RELIKT:
        count[3] += 1;
        break;
      }
    }
  }

  std::cout << "Leer: " << count[0] << "\n";
  std::cout << "Brunnen: " << count[1] << "\n";
  std::cout << "Gefahr: " << count[2] << "\n";
  std::cout << "Relikt: " << count[3] << std::endl;
}

void World::visit(const Vector2 &vec) {
  this->cells[vec.get_x()][vec.get_y()].visited = true;
}
