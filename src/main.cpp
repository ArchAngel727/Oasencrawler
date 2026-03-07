#include "../headers/game_manager.h"

void clear() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

int main() {
  GameManager game_manager;
  return 0;
}
