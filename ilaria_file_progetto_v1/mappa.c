#include <stdio.h> // printf()
#include <stdbool.h> // bool
#include <stdlib.h> // rand(), abs()

#include "mappa.h"
#include "dado.h"

////////////////////////////////////////////////////////////////////////////////////

// DICHIARAZIONE INTERNA LUOGHI SPECIALI (funzioni di supporto)
// static per renderle visibili solo all'interno di mappa.c

static void genera_faro(int n, struct Mappa map[n][n]);


static void genera_relitto(int n, struct Mappa map[n][n]);


static void genera_grotta(int n, struct Mappa map[n][n]);


static void genera_tana(int n, struct Mappa map[n][n]);

////////////////////////////////////////////////////////////////////////////////////

// GENERAZIONE LUOGHI SPECIALI

static void genera_faro(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = rand() % n;
 		j = rand() % n;
	} while(map[i][j].terreno != 'b');

	map[i][j].terreno = 'l';
}


static void genera_relitto(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = rand() % n;
 		j = rand() % n;
	} while(map[i][j].terreno != 'b');

	map[i][j].terreno = 'r';
}


static void genera_grotta(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = (rand() % (n-2)) + 1; // numero casuale tra 1 e 7 (no bordi)
 		j = (rand() % (n-2)) + 1;
	} while(((abs(i - (n/2)) + abs(j - (n/2))) < 3) || (map[i][j].terreno == 't'));
	// algoritmo di Manhattan: d(@) = |i - 4| + |j - 4|

	map[i][j].terreno = 'g';
}


static void genera_tana(int n, struct Mappa map[n][n]) {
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
bool controlla_sorgente(int n, struct Mappa map[n][n]) {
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
void forza_sorgente(int n, struct Mappa map[n][n]) {
	int i, j;

    do {
 		i = (rand() % (n-2)) + 1; // numero casuale tra 1 e 7 (no bordi)
 		j = (rand() % (n-2)) + 1;
	} while (map[i][j].terreno == '@' || map[i][j].terreno == 'g' || map[i][j].terreno == 't');

	map[i][j].terreno = 'o';
}

////////////////////////////////////////////////////////////////////////////////////

// GENERAZIONE E STAMPA DELLA MAPPA (default: rivelata)


// funzione che genera la mappa base
void genera_mappa(int n, struct Mappa map[n][n]) {
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {

			map[i][j].stato = '?'; // stato di default: nascosto
			
			if(i == 0 || i == (n-1) || j == 0 || j == (n-1)) {
				map[i][j].terreno = 'b'; // spiaggia
			}

			else if(i == (n/2) && j == (n/2)) {
				map[i][j].terreno = '@'; // accampamento
			}
			else {
				int terreno_casuale_default = tira_dado();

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
	genera_faro(n, map);
	genera_relitto(n, map);
	genera_tana(n, map);
	genera_grotta(n, map);

	if(!controlla_sorgente(n, map)) {
		forza_sorgente(n, map);
	}
}


// funzione che stampa la mappa (debug)
void stampa_mappa(int n, struct Mappa map[n][n]) {
    
    // stampiamo i numeri di riferimento in alto
    printf("  ");

    for(int j = 0; j < n; j++) {
        printf("%d ", j);
    }

    printf("\n");
	
	// stampiamo la mappa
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


void stampa_stato(int n, struct Mappa map[n][n]) {
	
	// stampiamo i numeri di riferimento in alto
	printf("  ");

    for(int j = 0; j < n; j++) {
        printf("%d ", j);
    }

    printf("\n");
	

	// stampiamo lo stato della mappa
	for(int i = 0; i < n; i++) {
	
		for(int j = 0; j < n; j++) {
			
			if(j == 0) // numeri a sinistra
			    printf("%d ", i);
			    
			printf("%c ", map[i][j].stato);
		}
		printf("\n");
	}
	printf("\n");
}

////////////////////////////////////////////////////////////////////////////////////

// funzione per generare lo stato naufrago (posizione attuale)

void posizione_attuale(int n, struct Mappa map[n][n]) {
	int i = n/2;
	int j = n/2;

	map[i][j].stato = '#';
}
