#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <algorithm>

#include "theGame.h"

void theGame() {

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

    if (move_to == "north") {
      if (std::find(items_collected.begin(), items_collected.end(), "sword") != items_collected.end()) {
        std::cout << "You've already collected the sword.\n";
        } else {
          items_collected.push_back("sword");
          std::cout << "sword is collected from north\n";
        }
    } else if (move_to == "south") {
      if (std::find(items_collected.begin(), items_collected.end(), "dagger") != items_collected.end()) {
        std::cout << "You've already collected the dagger.\n";
      } else {
        items_collected.push_back("dagger");
        std::cout << "dagger is collected from south\n";
      }
    } else if (move_to == "east") {
      if (std::find(items_collected.begin(), items_collected.end(), "bow and arrow") != items_collected.end()) {
        std::cout << "You've already collected bow and arrow.\n";
      } else {
        items_collected.push_back("bow and arrow");
        std::cout << "bow and arrow is collected from east\n";
      }
    } else if (move_to == "west") {
      std::cout << "\nPrepare for battle... I hope you've collected all of the required weapons to kill the monster...\n\nGood Luck!";
      if (std::find(items_collected.begin(), items_collected.end(), "sword") != items_collected.end() && std::find(items_collected.begin(), items_collected.end(), "dagger") != items_collected.end() && std::find(items_collected.begin(), items_collected.end(), "bow and arrow") != items_collected.end()) {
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
    }
  }
}
