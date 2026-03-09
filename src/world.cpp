#include "../headers/world.h"
#include "../headers/enemy.h"
#include <cstdlib>
#include <iostream>
#include <vector>

World::World() {};

const Cell *const World::get_cell(int x, int y) { return &cells[x][y]; };
const Cell *const World::get_cell(const Vector2 &vec) {
  return &cells[vec.get_x()][vec.get_y()];
};

void World::generate(const Vector2 &player_pos) {
  bool has_relik = false;

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (i == player_pos.get_x() && j == player_pos.get_y()) {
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

    do {
      x = rand() % 5;
      y = rand() % 5;
    } while (x != 0 && y != 0);

    this->cells[x][y].type = CELL_TYPE::RELIKT;
  }
}

void World::print_world(const Vector2 &player_pos,
                        const std::vector<Enemy> *enemies) {
  std::cout << "+-----+" << std::endl;

  for (int i = 0; i < 5; i++) {
    std::cout << "|";

    for (int j = 0; j < 5; j++) {
      if (i == player_pos.get_x() && j == player_pos.get_y()) {
        std::cout << 'P';
        continue;
      }

      bool skip = false;
      for (auto const &enemy : *enemies) {
        const Vector2 enemy_pos = enemy.get_position();

        if ((i == enemy_pos.get_x()) && (j == enemy_pos.get_y())) {
          std::cout << 'E';
          skip = true;
        }
      }

      if (skip) {
        continue;
      }

      char out = '0';
      Cell &cell = this->cells[i][j];

      if (cell.visited) {
        std::cout << ' ';
        continue;
      }

      if (cell.visited) {
        out = ' ';
      } else {
        switch (cell.type) {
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

      std::cout << out;
    }

    std::cout << "|" << std::endl;
  }

  std::cout << "+-----+" << std::endl;
}

std::vector<int> World::check_cells() {
  std::vector<int> count = {0, 0, 0, 0};

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      const Cell *cell = this->get_cell(i, j);

      if (cell->visited) {
        continue;
      }

      switch (cell->type) {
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

  return count;
}

void World::print_stats() {
  std::vector<int> count = check_cells();
  std::cout << "Leer: " << count[0] << "\n";
  std::cout << "Brunnen: " << count[1] << "\n";
  std::cout << "Gefahr: " << count[2] << "\n";
  std::cout << "Relikt: " << count[3] << std::endl;
}

void World::visit(const Vector2 &vec) {
  Cell &cell = this->cells[vec.get_x()][vec.get_y()];

  switch (cell.type) {
  case CELL_TYPE::LEER:
    break;
  case CELL_TYPE::GEFAHR:
    break;
  default:
    cell.visited = true;
  }
}

bool World::is_complete() { return this->check_cells()[3] == 0; }
