#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <algorithm>
#include <string>

#include "theGame.h"

bool elementPresent(const std::vector<std::string>&, const std::string&);
void addElement(std::vector<std::string>&, const std::string&, const std::string&);

void theGame() {

  bool sword = false;
  bool dagger = false;
  bool bow_and_arrow = false;

  std::vector<std::string> items_collected;

  std::string name = "";

  std::cout << "Enter name: ";
  
  std::cin >> name;
  
  // cin check
  if (!std::cin) {
    return;
  }
  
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

  while (true) {
    std::string move_to = "";
    std::cout << ">> ";

    if (!(std::cin >> move_to)) {
      
      if (std::cin.eof() || std::cin.bad() || move_to == "quit") {
        break;
      }
      
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Invalid Input\n";
      continue;
    }

    std::transform(move_to.begin(), move_to.end(), move_to.begin(), tolower);

    if ((move_to) == "north") {
      if (elementPresent(items_collected, "sword")) {
        std::cout << "You've already collected the sword.\n";
      } else {
        addElement(items_collected, "sword", move_to);
        sword = true;
      }
    } else if (move_to == "south") {
      if (elementPresent(items_collected, "dagger")) {
        std::cout << "You've already collected the dagger.\n";
      } else {
        addElement(items_collected, "dagger", move_to);
        dagger = true;
      }
    } else if (move_to == "east") {
      if (elementPresent(items_collected, "bow and arrow")) {
        std::cout << "You've already collected bow and arrow.\n";
      } else {
        addElement(items_collected, "bow and arrow", move_to);
        bow_and_arrow = true;
      }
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

bool elementPresent(const std::vector<std::string>& elements, const std::string& elem) {

  if (std::find(elements.begin(), elements.end(), elem) != elements.end()) {
    return true;
  }

  return false;;
}

void addElement(std::vector<std::string>& elements, const std::string& elem, const std::string& location) {

  if (std::find(elements.begin(), elements.end(), elem) == elements.end()) {
    elements.push_back(elem);
    std::cout << elem << " is collected from " << location << "\n";
  }
}
