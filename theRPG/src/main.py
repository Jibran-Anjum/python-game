"""
Main Menu of the Game
"""

import os
from action import Action

os.system('cls' if os.name == 'nt' else 'clear')

print("\t\t   ------------------------------")
print("\t\t /                                \\")
print("\t\t|  Welcome to RPG Adventure Game!  |")
print("\t\t \\                                /")
print("\t\t   ------------------------------")



while True:
    print("\n\t\t   ------------------------------\n\t\t   |\t   Options:             |\n\t\t   ------------------------------")
    print("\t\t   |\t     Start              |")
    print("\t\t   |\t     Quit               |")
    print("\t\t   ------------------------------\n")

    choice = input(">> ")

    if choice.lower() == "quit":
        print("Bye bye...")
        quit()
    elif choice.lower() == "start":
        player = Action("")
        player.collectItems()
    else:
        print("Invalid Input")
        continue
