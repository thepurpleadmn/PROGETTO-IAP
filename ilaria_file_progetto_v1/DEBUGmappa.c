#include <stdio.h>
#include <stdbool.h>

#include "DEBUGmappa.h"

void posizione_terreni(int n, struct Mappa map[n][n], char h) {
	bool found = false;
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {
			if(map[i][j].terreno == h) {
				printf("Posizione: %d %d\n", i, j);
				found = true;
			}
		}
	}
	if(!found)
		printf("Il carattere %c non è presente nella mappa.\n", h);
}


// funzione che stampa il numero di terreni generati (v2)
// da ottimizzare con una struct
void controlla_terreni(int n, struct Mappa map[n][n]) {

	// gestisco il contatore con un array
	int contatore[11] = {0};

	// gestisco i terreni con un array
	char terreni[11] = {'@', 'b', 'c', 'f', 'g', 'l', 'o', 'p', 'r', '-', 't'};

	// uso due cicli for annidati per scorrere la mappa e conto tutti i terreni
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < n; j++) {
			for(int k = 0; k < 11; k++) {
				if(map[i][j].terreno == terreni[k]) {
					contatore[k]++;
					break; 
					// ogni terreno contiene un solo carattere e
					// una volta trovato posso interrompere la ricerca.
				}
			}
		}
	}
	
	printf("Numero di terreni:\n");

	for(int i = 0; i < 11; i++) {
    	printf("Terreno %c: %d\n", terreni[i], contatore[i]);
	}

	posizione_terreni(n, map, 'l');
	posizione_terreni(n, map, 'r');
	posizione_terreni(n, map, 'g');
	posizione_terreni(n, map, 't');
}
