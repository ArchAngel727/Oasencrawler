#include "../headers/world.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

void clear() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

// void to_lower(const std::string &str) {
//   std::transform(str.begin(), str.end(), str.begin(),
//                  [](unsigned char c) { return std::tolower(c); });
// }

int check_command(const std::vector<std::string> &vec, const std::string &cmd) {
  auto f = std::find(vec.begin(), vec.end(), cmd);

  if (f != vec.end()) {
    return std::distance(vec.begin(), f);
  } else {
    return -1;
  }
}

void print_help() {
  std::string msg = "Oasencrawler help menu\n"
                    "move: 'w' 'a' 's' 'd'\n"
                    "quit: 'q'";

  std::cout << msg << std::endl;
}

void process_command(const std::vector<std::string> &vec,
                     const std::string &cmd) {
  short check = check_command(vec, cmd);

  if (check == -1) {
    print_help();
  } else {
    clear();
  }
}

int main() {
  std::string command;
  std::vector<std::string> commands = {"q", "w", "a", "s", "d"};
  bool running = true;

  while (running) {
    std::cout << "> ";
    std::cin >> command;

    process_command(commands, command);
  }

  World world;

  world.generate();

  world.print_world();

  clear();

  return 0;
}
