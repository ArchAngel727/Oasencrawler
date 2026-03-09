#include "../headers/game_manager.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

void clear() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void print_game_over() {
  std::vector<std::string> game_over = {
      R"(  __ _  __ _ _ __ ___   ___  _____   _____ _ __)",
      R"( / _` |/ _` | '_ ` _ \ / _  / _ \ \ / / _ | '__|)",
      R"(| (_| | (_| | | | | | |  __| (_) \ V |  __| |)",
      R"( \__, |\__,_|_| |_| |_|\___ \___/ \_/ \___|_|)", R"( |___/)"};

  for (auto const &str : game_over) {
    std::cout << str << "\n";
  }
}

GameManager::GameManager() {
  this->running = true;
  this->iteration = 1;

  this->player = new Player();

  this->enemies = nullptr;
  this->spawn_enemies();

  this->world = new World();
  this->world->generate(this->player->get_position());

  this->gameloop();
}

GameManager::~GameManager() {
  delete this->player;
  delete this->enemies;
  delete this->world;
}

void GameManager::gameloop() {
  std::string command = "";
  while (this->running) {
    clear();

    this->print_help();

    std::cout << "\nPlayer:\n" << this->player->get_position() << " ";
    std::cout << "hp: " << this->player->get_hp() << " ";
    std::cout << "rl: " << this->player->get_rl() << "\n";

    std::cout << "\nWorld:\n";
    this->world->print_stats();
    std::cout << "\n";

    std::cout << "\nEnemy stats:\n";
    this->print_enemies();
    std::cout << "\n";

    std::cout << "World map:\n";
    this->world->print_world(this->player->get_position(), this->enemies);

    std::cout << "> ";
    std::cin >> command;

    this->process_command(command);

    this->check_game_state();
  }
}

void GameManager::print_enemies() {
  for (auto const &enemy : *this->enemies) {
    std::cout << enemy.get_position() << "\n";
  }
}

void GameManager::move_enemies() {
  for (auto &enemy : *this->enemies) {
    enemy.move(this->player->get_position(), *this->enemies);
  }
}

void GameManager::check_game_state() {
  for (auto const &enemy : *this->enemies) {
    if (this->player->get_position() == enemy.get_position()) {
      this->running = false;
      clear();
      print_game_over();
      break;
    }
  }
}

void GameManager::process_command(const std::string &cmd) {
  switch (std::tolower(cmd[0])) {
  case 'w':
    this->move_enemies();
    this->move_player(Vector2(0, 1));
    break;
  case 'a':
    this->move_enemies();
    this->move_player(Vector2(-1, 0));
    break;
  case 's':
    this->move_enemies();
    this->move_player(Vector2(0, -1));
    break;
  case 'd':
    this->move_enemies();
    this->move_player(Vector2(1, 0));
    break;
  case 'q':
    this->running = false;
    break;
  case 'p':
    std::cout << "\nEnemy 1: " << this->enemies->at(0).get_position();
    std::cout << "\n";
    break;
  default:
    break;
  }
}

void GameManager::move_player(Vector2 vec) {
  this->player->move(vec);

  const Cell *cell = this->world->get_cell(this->player->get_position());

  if (cell->visited) {
    return;
  }

  this->world->visit(this->player->get_position());

  switch (cell->type) {
  case CELL_TYPE::BRUNNEN:
    this->player->update_health(1);
    break;
  case CELL_TYPE::GEFAHR:
    if (17 > rand() % 100) {
      this->player->update_health(-1);
    }
    break;
  case CELL_TYPE::RELIKT:
    this->player->pickup();
    if (this->world->is_complete()) {
      this->iteration += 1;

      delete this->enemies;
      this->enemies = nullptr;
      this->spawn_enemies();

      this->world->generate(this->player->get_position());
    }
    break;
  default:
    break;
  }

  if (this->player->get_hp() <= 0) {
    this->running = false;
    print_game_over();
  }
}

void GameManager::print_help() {
  std::string msg = "Oasencrawler help menu\n"
                    "move: 'w' 'a' 's' 'd'\n"
                    "quit: 'q'";

  std::cout << msg << std::endl;
}

void GameManager::spawn_enemies() {
  const Vector2 &player_pos = this->player->get_position();

  if (this->enemies == nullptr) {
    this->enemies = new std::vector<Enemy>;
  }

  for (int i = 0; i < this->iteration; i++) {
    int x = 0, y = 0;

    do {
      x = rand() % 5;
      y = rand() % 5;
    } while ((x != 0 && y != 0) &&
             (x != player_pos.get_x() && y != player_pos.get_y()));

    while (1) {
      x = rand() % 5;
      y = rand() % 5;

      if (x != 0 && y != 0) {
        break;
      } else if (x != player_pos.get_x() && y != player_pos.get_y()) {
        break;
      }

      for (auto const &enemy : *this->enemies) {
        Vector2 enemy_pos = enemy.get_position();
        if (x == enemy_pos.get_x() && y == enemy_pos.get_y()) {
          continue;
        }
      }

      break;
    }

    this->enemies->push_back(Enemy(Vector2(x, y)));
  }
}
