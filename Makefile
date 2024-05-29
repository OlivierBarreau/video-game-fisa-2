CFLAGS = -std=c99 -Wall -Wextra -pedantic
CC = gcc

test: test_game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o
	$(CC) test_game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o -lSDL2 -lSDL2_mixer -lSDL2_image -lSDL2_ttf -lcunit -lm -o test

game: game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o
	$(CC) game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o -lSDL2 -lSDL2_mixer -lSDL2_image -lSDL2_ttf -lcunit -lm -o game
#   compilateur source (lien vers une librairie) (Sortie)  

game.o: game.c
	$(CC) $(CFLAGS) -c game.c `sdl2-config --cflags --libs`

mouvement.o : mouvement.c mouvement.h
	$(CC) $(CFLAGS) -c mouvement.c `sdl2-config --cflags --libs`

background.o : background.c background.h
	$(CC) $(CFLAGS) -c background.c `sdl2-config --cflags --libs`

environnement.o : environnement.c environnement.h
	$(CC) $(CFLAGS) -c environnement.c `sdl2-config --cflags --libs`

asteroid.o : asteroid.c asteroid.h
	$(CC) $(CFLAGS) -c asteroid.c `sdl2-config --cflags --libs`

arsenal.o : arsenal.c arsenal.h
	$(CC) $(CFLAGS) -c arsenal.c `sdl2-config --cflags --libs`

vaisseau.o : vaisseau.c vaisseau.h
	$(CC) $(CFLAGS) -c vaisseau.c `sdl2-config --cflags --libs`

liste.o : liste.c liste.h
	$(CC) $(CFLAGS) -c liste.c `sdl2-config --cflags --libs`

graphic.o : graphic.c graphic.h
	$(CC) $(CFLAGS) -c graphic.c `sdl2-config --cflags --libs`

tool_box.o : tool_box.c tool_box.h
	$(CC) $(CFLAGS) -c tool_box.c `sdl2-config --cflags --libs`

controlleur.o : controlleur.c controlleur.h
	$(CC) $(CFLAGS) -c controlleur.c `sdl2-config --cflags --libs`

camera.o : camera.c camera.h
	$(CC) $(CFLAGS) -c camera.c `sdl2-config --cflags --libs`

test_game.o  : test_game.c
	$(CC) $(CFLAGS) -c test_game.c `sdl2-config --cflags --libs`
	
menu.o: menu.c menu.h
	$(CC) $(CFLAGS) -c  menu.c `sdl2-config --cflags --libs`

run:
	./game

run_test:
	./test

install_mac:
	brew update
	brew install sdl2_mixer
	brew install sdl2_image
	brew install sdl2_ttf

uninstall_mac:
	brew update
	brew uninstall sdl2_mixer
	brew uninstall sdl2_image
	brew uninstall sdl2_ttf

install:
	sudo apt update
#	SDL
	sudo apt install libsdl2-dev
#	SDL_Image
	sudo apt install libsdl2-image-dev
#	SDL_mixer
	sudo apt install libsdl2-mixer-dev
#	CUnit
	sudo apt install libcunit1-dev
#	font
	sudo apt install libsdl2-ttf-dev

# SDL_ttf 
	sudo apt install libsdl2-ttf-dev

uninstall:
	sudo apt remove libsdl2-dev
	sudo apt remove libsdl2-image-dev
	sudo apt remove libsdl2-mixer-dev
	sudo apt remove libcunit1-dev
	sudo apt remove libsdl2-ttf-dev
	sudo apt autoremove

clean: 
	rm -f *.o

clean_all: 
	rm -f *.o game test

