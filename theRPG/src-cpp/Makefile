game: main.o mainmenu.o theGame.o
	g++ -std=c++23 -Wall -Wextra main.o mainmenu.o theGame.o -o game

main.o: main.cpp
	g++ -c main.cpp

mainmenu.o: mainmenu.cpp mainmenu.h
	g++ -c mainmenu.cpp

theGame.o: theGame.cpp theGame.h
	g++ -c theGame.cpp

clean:
	rm -f *.o game
