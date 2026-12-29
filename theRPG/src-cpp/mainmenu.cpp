#include <iostream>
#include <string>
#include <algorithm>

#include "mainmenu.h"
#include "theGame.h"

void menu() {
  while (true) {
    std::cout << "\n\n\t\t   ------------------------------\n";
    std::cout << "\t\t   |\t   Options:             |\n";
    std::cout << "\t\t   ------------------------------\n";

    std::cout << "\t\t   |\t     Start              |\n";
    std::cout << "\t\t   |\t     Quit               |\n";
    std::cout << "\t\t   ------------------------------\n\n";

    std::string choice = "";

    std::cout << ">> ";
    std::cin >> choice;

    std::transform(choice.begin(), choice.end(), choice.begin(), tolower);

    if (!std::cin) {
      return;
    }

    if (choice == "quit" || choice == "Quit") {
      std::cout << "Bye bye...\n";
      break;
    }
    else if (choice == "start" || choice == "Start") {
      theGame();
    }
    else {
      std::cout << "Invalid Input\n";
      continue;
    }
  }
}
