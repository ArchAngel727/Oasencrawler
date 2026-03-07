#include "../headers/game_manager.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

GameManager::GameManager() {
  // init world, player, gameloop
  this->running = true;

  this->world = new World();
  this->world->generate();

  this->gameloop();
}

GameManager::~GameManager() { delete this->world; }

void GameManager::gameloop() {
  std::string command;
  while (this->running) {

    while (running) {
      std::cout << "> ";
      std::cin >> command;

      this->process_command(command);
    }
  }
}

void GameManager::process_command(const std::string &cmd) {
  switch (std::tolower(cmd[0])) {
  case 'w':
  case 'a':
  case 's':
  case 'd':
    std::cout << "Moving" << std::endl;
    break;
  case 'q':
    this->running = false;
    break;
  default:
    this->print_help();
    break;
  }
}

void GameManager::print_help() {
  std::string msg = "Oasencrawler help menu\n"
                    "move: 'w' 'a' 's' 'd'\n"
                    "quit: 'q'";

  std::cout << msg << std::endl;
}
