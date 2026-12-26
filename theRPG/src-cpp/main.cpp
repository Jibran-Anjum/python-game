#include <iostream>

#include "mainmenu.h"

void clearScreen() {

#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif

}

int main(void) {


  clearScreen();

  std::cout << "\n\t\t   ------------------------------\n";
  std::cout << "\t\t /                                \\\n";
  std::cout << "\t\t|  Welcome to RPG Adventure Game!  |\n";
  std::cout << "\t\t \\                                /\n";
  std::cout << "\t\t   ------------------------------\n";

  menu();
  return 0;
}
