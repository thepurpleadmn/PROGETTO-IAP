#ifndef MENU_H
#define MENU_H

#include "mappa.h"

struct Crediti {
	char nome[10];
	char cognome[11];
	int matricola;
};


void crediti(void);

int menu(int n, struct Mappa map[n][n]);

int menu_accampamento(int n, struct Mappa map[n][n]);

#endif
