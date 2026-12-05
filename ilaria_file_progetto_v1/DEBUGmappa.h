#ifndef DEBUGMAPPA_H
#define DEBUGMAPPA_H

#include "mappa.h"

// funzione che restituisce dov'è il faro
void posizione_terreni(int n, struct Mappa map[n][n], int h);


// funzione che stampa il numero di terreni generati (v2)
void controlla_terreni(int n, struct Mappa map[n][n]);

#endif
