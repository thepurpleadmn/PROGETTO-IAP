#ifndef MAPPA_H
#define MAPPA_H

#include <stdbool.h>

// dichiarazione struct per le caselle
struct Mappa {
	char terreno; // tipo di terreno (@, b, f, p, c, o, -, r, l, g, t)
	char stato; // stato nascosto ('?'), rivelato ('b'), visitato ('B'), naufrago ('#')
};
////////////////////////////////////////////////////////////////////////////////////

// CONTROLLO E CREAZIONE FORZATA SORGENTE

// funzione che controlla se c'è una sorgente
bool controllaSorgente(int n, struct Mappa map[n][n]);


// funzione che forza la sorgente
void forzaSorgente(int n, struct Mappa map[n][n]);

////////////////////////////////////////////////////////////////////////////////////

// GENERAZIONE E STAMPA DELLA MAPPA (default: rivelata)


// funzione che genera la mappa base
void generaMappa(int n, struct Mappa map[n][n]);


// funzione che stampa la mappa
void stampaMappa(int n, struct Mappa map[n][n]);

////////////////////////////////////////////////////////////////////////////////////

#endif
