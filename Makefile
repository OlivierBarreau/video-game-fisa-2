CFLAGS = -std=c99 -Wall -Wextra -pedantic
CC = gcc

game: game.o vaisseau.o environnement.o asteroid.o background.o liste.o mouvement.o graphic.o
	$(CC) game.o vaisseau.o environnement.o asteroid.o background.o liste.o mouvement.o graphic.o -lSDL2 -lSDL2_image -lm -o game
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

vaisseau.o : vaisseau.c vaisseau.h
	$(CC) $(CFLAGS) -c vaisseau.c `sdl2-config --cflags --libs`

liste.o : liste.c liste.h
	$(CC) $(CFLAGS) -c liste.c `sdl2-config --cflags --libs`

graphic.o : graphic.c graphic.h
	$(CC) $(CFLAGS) -c graphic.c `sdl2-config --cflags --libs`

run:
	./game

clean: 
	rm -f *.o

