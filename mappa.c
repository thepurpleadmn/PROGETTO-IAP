#include <stdio.h> // printf()
#include <stdbool.h> // bool
#include <stdlib.h> // rand(), abs()

#include "mappa.h"
#include "dado.h"

////////////////////////////////////////////////////////////////////////////////////

// DICHIARAZIONE INTERNA LUOGHI SPECIALI

static void generaFaro(int n, struct Mappa map[n][n]);


static void generaRelitto(int n, struct Mappa map[n][n]);


static void generaGrotta(int n, struct Mappa map[n][n]);


static void generaTana(int n, struct Mappa map[n][n]);

////////////////////////////////////////////////////////////////////////////////////

// GENERAZIONE LUOGHI SPECIALI

static void generaFaro(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = rand() % n;
 		j = rand() % n;
	} while(map[i][j].terreno != 'b');

	map[i][j].terreno = 'l';
}


static void generaRelitto(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = rand() % n;
 		j = rand() % n;
	} while(map[i][j].terreno != 'b');

	map[i][j].terreno = 'r';
}


static void generaGrotta(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = (rand() % (n-2)) + 1; // numero casuale tra 1 e 7 (no bordi)
 		j = (rand() % (n-2)) + 1;
	} while(((abs(i - (n/2)) + abs(j - (n/2))) < 3) || (map[i][j].terreno == 't'));
	// algoritmo di Manhattan: d(@) = |i - 4| + |j - 4|

	map[i][j].terreno = 'g';
}


static void generaTana(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = (rand() % (n-2)) + 1; // numero casuale tra 1 e 7 (no bordi)
 		j = (rand() % (n-2)) + 1;
	} while(((abs(i - (n/2)) + abs(j - (n/2))) < 3) || (map[i][j].terreno == 'g'));

	map[i][j].terreno = 't';
}

////////////////////////////////////////////////////////////////////////////////////

// CONTROLLO E CREAZIONE FORZATA SORGENTE

// funzione che controlla se c'è una sorgente
bool controllaSorgente(int n, struct Mappa map[n][n]) {
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {
			if(map[i][j].terreno == 'o') {
				return true;
			}
		}
	}
	return false;
}


// funzione che forza la sorgente
// escludere luoghi speciali!!! (meglio farlo in generaMappa())
void forzaSorgente(int n, struct Mappa map[n][n]) {
	// da implementare
}

////////////////////////////////////////////////////////////////////////////////////

// GENERAZIONE E STAMPA DELLA MAPPA (default: rivelata)


// funzione che genera la mappa base
void generaMappa(int n, struct Mappa map[n][n]) {
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {

			map[i][j].stato = '?';
			
			if(i == 0 || i == (n-1) || j == 0 || j == (n-1)) {
				map[i][j].terreno = 'b'; // spiaggia
			}

			else if(i == (n/2) && j == (n/2)) {
				map[i][j].terreno = '@'; // accampamento
			}
			else {
				int terreno_casuale_default = tiraDado();

				switch(terreno_casuale_default) {
					case 1:
					case 2:
						map[i][j].terreno = 'f'; // foresta
						break;
					case 3:
						map[i][j].terreno = 'p'; // palude
						break;
					case 4:
						map[i][j].terreno = 'c'; // collina
						break;
					case 5:
						map[i][j].terreno = 'o'; // sorgente
						break;
					case 6:
						map[i][j].terreno = '-'; // sentiero
						break;
				}
			}
		}
	}
	generaFaro(n, map);
	generaRelitto(n, map);
	generaTana(n, map);
	generaGrotta(n, map);
}


// funzione che stampa la mappa
void stampaMappa(int n, struct Mappa map[n][n]) {
    printf("  ");

    for(int j = 0; j < n; j++) {
        printf("%d ", j);
    }

    printf("\n");
	
	for(int i = 0; i < n; i++) {
	
		for(int j = 0; j < n; j++) {
			
			if(j == 0) // numeri a sinistra
			    printf("%d ", i);
			    
			printf("%c ", map[i][j].terreno);
		}
		printf("\n");
	}
	printf("\n");
}

////////////////////////////////////////////////////////////////////////////////////
