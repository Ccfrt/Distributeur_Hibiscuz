CFLAGS = -Wall -Wextra -g
HEADERS = interface.h caisse.h boissons.h statistiques.h

all: Vente

Vente: main.o interface.o caisse.o boissons.o statistiques.o
	gcc main.o interface.o caisse.o boissons.o statistiques.o -o Vente

main.o: main.c $(HEADERS)
	gcc $(CFLAGS) -c main.c -o main.o

interface.o: interface.c $(HEADERS)
	gcc $(CFLAGS) -c interface.c -o interface.o

caisse.o: caisse.c $(HEADERS)
	gcc $(CFLAGS) -c caisse.c -o caisse.o

boissons.o: boissons.c $(HEADERS)
	gcc $(CFLAGS) -c boissons.c -o boissons.o

statistiques.o: statistiques.c $(HEADERS)
	gcc $(CFLAGS) -c statistiques.c -o statistiques.o

run: Vente
	./Vente

clean:
	rm -f *.o Vente

.PHONY: all clean run