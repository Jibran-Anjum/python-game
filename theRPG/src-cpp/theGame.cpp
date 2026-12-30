#include <ios>
#include <iostream>
#include <chrono>
#include <limits>
#include <thread>
#include <vector>
#include <algorithm>
#include <string>

#include "theGame.h"

void message(const std::string&);
bool elementPresent(const std::vector<std::string>&, const std::string&);
bool collectItem(std::vector<std::string>&, const std::string&, const std::string&);

void theGame() {

  bool sword = false;
  bool dagger = false;
  bool bow_and_arrow = false;

  std::vector<std::string> items_collected;

  std::string name = "";

  std::cout << "Enter name: ";
  
  // std::cin >> name;

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
  std::getline(std::cin, name);

  // cin check
  if (!std::cin) {
    return;
  }

  // print message
  message(name);

  while (true) {
    std::string move_to = "";
    std::cout << ">> ";

    if (!(std::cin >> move_to)) {
      // std::cin.eof(): when EOF is reached (Ctr-d (linux/mac) / Ctrl-z
      // (windows) is pressed) std::cin.bad(): checks for fatal hardware  or
      // system-level read error
      if (std::cin.eof() || std::cin.bad() || move_to == "quit") { 
        break;
      }

      // when std::cin fails it enters a fail state and locks up. This resets
      // the error flag so std::cin can work again
      std::cin.clear();

      // But even after clearing the error, the bad text that the user typed
      // is still sitting in the input buffer. This line flushes out and
      // discards everything in the buffer up to the newline (\n)
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      std::cout << "Invalid Input\n";
      continue;
    }

    std::transform(move_to.begin(), move_to.end(), move_to.begin(), tolower);

    if ((move_to) == "north") {
      sword = collectItem(items_collected, "sword", move_to) || sword;
    } else if (move_to == "south") {
      dagger = collectItem(items_collected, "dagger", move_to) || dagger;
    } else if (move_to == "east") {
      bow_and_arrow = collectItem(items_collected, "bow and arrow", move_to) || bow_and_arrow;
    } else if (move_to == "west") {
      std::cout << "\nPrepare for battle... I hope you've collected all of the required weapons to kill the monster...\n\nGood Luck!\n";
      if (sword && dagger && bow_and_arrow) {
        std::cout << "\nThe battle has begun...\n";
        std::this_thread::sleep_for(std::chrono::seconds(2));
        std::cout << "Congratulations you've taken down the Monster!\n";
        break;
      } else {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        std::cout << "You've Lost! Maybe you didn't collect all of the weapons...\n Try Again\n";
        break;
      }
    } else if (move_to == "quit") {
      std::cout << "Bye Bye...\n";
      break;
    } else {
      std::cout << "Invalid Input!\n";
    }
  }
}

void message(const std::string& name) {
  std::cout << "-------------------------------\n";
  std::cout << "Welcome " + name + "...\n\n";
  std::cout << "You've Begin to play the game!\n\n";
  std::cout << "Here's your challenge;\n";
  std::cout << "\t1. move to 'North'\n";
  std::cout << "\t2. move to 'South'\n";
  std::cout << "\t3. move to 'East'\n\n";
  std::cout << "There you'll find weapons to collect.\n";
  std::cout << "\nMove to 'West' if you think you have collected the tools to fight the monster.\n\n";
  std::cout << "If you want to quit (because you're scare) just type 'quit'\n";
  std::cout << "-------------------------------\n";
}

bool elementPresent(const std::vector<std::string>& elements, const std::string& elem) {

  if (std::find(elements.begin(), elements.end(), elem) != elements.end()) {
    return true;
  }

  return false;;
}


bool collectItem(std::vector<std::string>& weapons, const std::string& weapon,
                 const std::string& position) {

  if (elementPresent(weapons, weapon)) {
    std::cout << "You've already collected the " << weapon << ".\n";
  } else {
    weapons.push_back(weapon);
    std::cout << weapon << " is collected from " << position << ".\n";
    return true;
  }
  return false;
}
