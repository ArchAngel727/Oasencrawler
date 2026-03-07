#include "../headers/game_manager.h"
#include <cctype>
#include <iostream>
#include <string>

void clear() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

GameManager::GameManager() {
  this->running = true;

  this->world = new World();
  this->world->generate();

  this->player = new Player();

  this->gameloop();
}

GameManager::~GameManager() {
  delete this->world;
  delete this->player;
}

void GameManager::gameloop() {
  std::string command;
  while (1) {
    clear();
    this->process_command(command);
    this->world->print_world(this->player->get_position());

    if (!this->running) {
      break;
    }

    std::cout << "> ";
    std::cin >> command;
  }
}

void GameManager::process_command(const std::string &cmd) {
  switch (std::tolower(cmd[0])) {
  case 'w':
    this->move_player(Vector2(0, 1));
    break;
  case 'a':
    this->move_player(Vector2(-1, 0));
    break;
  case 's':
    this->move_player(Vector2(0, -1));
    break;
  case 'd':
    this->move_player(Vector2(1, 0));
    break;
  case 'q':
    this->running = false;
    break;
  case 'p':
    std::cout << "Player:\n" << this->player->get_position();
    std::cout << "hp: " << this->player->get_hp() << " ";
    std::cout << "rl: " << this->player->get_rl() << "\n";
    std::cout << "\nWorld:\n";
    this->world->print_stats();
    break;
  case 'r': // TODO: Reset
    this->world->generate();
    break;
  default:
    this->print_help();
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
    this->player->update_health(-1);
    break;
  case CELL_TYPE::RELIKT:
    this->player->pickup();
    break;
  default:
    break;
  }

  if (this->player->get_hp() <= 0) {
    this->running = false;
  }
}

void GameManager::print_help() {
  std::string msg = "Oasencrawler help menu\n"
                    "move: 'w' 'a' 's' 'd'\n"
                    "quit: 'q'";

  std::cout << msg << std::endl;
}
