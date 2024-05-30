CFLAGS = -std=c99 -Wall -Wextra -pedantic -m64 -g $(shell sdl2-config --cflags)
CC = gcc


game: game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o
	$(CC) game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o -lSDL2 -lSDL2_mixer -lSDL2_image -lSDL2_ttf -lcunit -lm -o game
	
test: test_game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o
	$(CC) test_game.o vaisseau.o environnement.o asteroid.o background.o liste.o arsenal.o mouvement.o tool_box.o controlleur.o graphic.o camera.o menu.o -lSDL2 -lSDL2_mixer -lSDL2_image -lSDL2_ttf -lcunit -lm -o test


#   compilateur source (lien vers une librairie) (Sortie)  

game.o: game.c
	$(CC) $(CFLAGS) -c game.c

mouvement.o : mouvement.c mouvement.h
	$(CC) $(CFLAGS) -c mouvement.c 

background.o : background.c background.h
	$(CC) $(CFLAGS) -c background.c 

environnement.o : environnement.c environnement.h
	$(CC) $(CFLAGS) -c environnement.c 

asteroid.o : asteroid.c asteroid.h
	$(CC) $(CFLAGS)  -c asteroid.c 

arsenal.o : arsenal.c arsenal.h
	$(CC) $(CFLAGS) -c arsenal.c 

vaisseau.o : vaisseau.c vaisseau.h
	$(CC) $(CFLAGS) -c vaisseau.c 

liste.o : liste.c liste.h
	$(CC) $(CFLAGS) -c liste.c 

graphic.o : graphic.c graphic.h
	$(CC) $(CFLAGS) -c graphic.c 

tool_box.o : tool_box.c tool_box.h
	$(CC) $(CFLAGS) -c tool_box.c

controlleur.o : controlleur.c controlleur.h
	$(CC) $(CFLAGS) -c controlleur.c 

camera.o : camera.c camera.h
	$(CC) $(CFLAGS) -c camera.c 

test_game.o  : test_game.c
	$(CC) $(CFLAGS) -c test_game.c 
	
menu.o: menu.c menu.h
	$(CC) $(CFLAGS) -c  menu.c 

run:
	./game

run_test:
	./test

install_mac:
	brew update
	brew install sdl2_mixer
	brew install sdl2_image
	brew install sdl2_ttf
	brew install cunit

uninstall_mac:
	brew update
	brew uninstall sdl2_mixer
	brew uninstall sdl2_image
	brew uninstall sdl2_ttf
	brew uninstall cunit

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

