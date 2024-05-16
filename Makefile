CFLAGS = -std=c99 -Wall -Wextra -pedantic
CC = gcc

game: game.o vaisseau.o arsenal.o mouvement.o tool_box.o controlleur.o vue.o
	$(CC) game.o vaisseau.o arsenal.o mouvement.o tool_box.o controlleur.o vue.o -lSDL2 -lSDL2_image -lm -o game
#   compilateur source (lien vers une librairie) (Sortie)  

game.o: game.c
	$(CC) $(CFLAGS) -c game.c `sdl2-config --cflags --libs`

mouvement.o : mouvement.c mouvement.h
	$(CC) $(CFLAGS) -c mouvement.c `sdl2-config --cflags --libs`

arsenal.o : arsenal.c arsenal.h
	$(CC) $(CFLAGS) -c arsenal.c `sdl2-config --cflags --libs`

vaisseau.o : vaisseau.c vaisseau.h
	$(CC) $(CFLAGS) -c vaisseau.c `sdl2-config --cflags --libs`

tool_box.o : tool_box.c tool_box.h
	$(CC) $(CFLAGS) -c tool_box.c `sdl2-config --cflags --libs`

controlleur.o : controlleur.c controlleur.h
	$(CC) $(CFLAGS) -c controlleur.c `sdl2-config --cflags --libs`

vue.o : vue.c vue.h
	$(CC) $(CFLAGS) -c vue.c `sdl2-config --cflags --libs`

run:
	./game

clean: 
	rm -f *.o

