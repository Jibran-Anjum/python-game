from location import ItemLocation

import time

class Action(ItemLocation):

    items_collected = []

    def __init__(self, name):
        self.__name = name
        
    # Setter module to set the name of the player
    def setName(self) -> None:
        name = input("Enter Name: ")
        self.__name = name    

    # Getter module to get the name of the Player
    def getName(self):
        return self.__name

    # collection process along with the outcome of the fight
    def collectItems(self) -> None:

        self.setName()

        print("-------------------------------")
        print(f"Welcome {self.__name}...\n\n \
                You've Begin to play the game!\n\n \
                Here's your challenge;\n \
                1. move to 'North' \n \
                2. move to 'South' \n \
                3. move to 'East' \n \
                There you'll find weapons to collect.\n \
                \nMove to 'West' if you think you have collected the tools to fight the monster.\n\n \
                If you want to quit (because you're scare) just type 'quit'")
        print("-------------------------------")


        while True:

            move_to = input("Your Move: ")

            # conditions based on the input of the user
            if move_to.lower() == "north":
                item_at_the_location = self.item_location["north"]
                if item_at_the_location not in self.items_collected:
                    self.items_collected.append(item_at_the_location)
                    print(f"--> You've collected '{item_at_the_location}' in {move_to.lower()}")
                    
            elif move_to.lower() == "south":
                item_at_the_location = self.item_location["south"]
                if item_at_the_location not in self.items_collected:
                    self.items_collected.append(item_at_the_location)
                    print(f"--> You've collected '{item_at_the_location}' in {move_to.lower()}.")
                    
            elif move_to.lower() == "east":
                item_at_the_location = self.item_location["east"]
                if item_at_the_location not in self.items_collected:
                    self.items_collected.append(item_at_the_location)
                    print(f"--> You've collected '{item_at_the_location}' in {move_to.lower()}.")
                    
            elif move_to.lower() == "west":
                if "Sword" in self.items_collected and "Bow and Arrow" in self.items_collected and "Dagger" in self.items_collected:
                    print("\n-----------------------------------------------")
                    print("--> You're about to fight with the Monster...")
                    time.sleep(2)
                    print("\n--> You've Won!!!")
                    print("-----------------------------------------------\n")
                    self.items_collected.clear()
                    break
                else:
                    print("\n-----------------------------------------------")
                    print("--> You're about to fight with the Monster...")
                    time.sleep(2)
                    print("\n--> You've Lost, since you didn't collected all of the items.")
                    print("-----------------------------------------------\n")
                    self.items_collected.clear()
                    break
            elif move_to.lower() == "quit":
                print("--> Bye Bye... Take care")
                break
            else:
                print("Invalid Input")
                continue
