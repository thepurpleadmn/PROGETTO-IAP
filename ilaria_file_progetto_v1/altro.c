#include <stdio.h>

#include "altro.h"
#include "mappa.h"
#include "menu.h"

////////////////////////////////////////////////////////////////////////////////////

void click_to_continue() {
	
	int c;

	printf("********************************* Premi INVIO per continuare...");

	while ((c = getchar()) != '\n' && c != EOF) {
	}

	printf("\n");
}

////////////////////////////////////////////////////////////////////////////////////

void intro(void) {
	printf("-------------------------------------------------------------------------------\n");
	printf("\nUna nave mercantile è naufragata durante una tempesta.\n\n");
	printf("Solo alcuni dei superstiti sono riusciti ad approdare su un'isola sconosciuta.\n");
	printf("Il tuo compito è guidarli attraverso l'isola.\n\n");
	click_to_continue();
	printf("\nC'è un vecchio faro abbandonato sulla costa.\n");
	printf("Potranno farsi avvistare da una nave di passaggio e salvarsi.\n\n");
	printf("Per riaccenderlo servono tre oggetti speciali:\n");
	printf("--> OLIO PER LA LAMPADA\n");
	printf("--> LENTE DEL FARO\n");
	printf("--> CHIAVE DEL FARO\n");
	printf("Questi oggetti sono nascosti in tre luoghi dell'isola.\n\n");
	click_to_continue();
	printf("Non c'è molto tempo.\n");
	printf("Tra 30 giorni arriverà la stagione degli uragani.\n\n");
	printf("Attualmente, nella tua squadra ci sono 4 naufraghi.\n");
	printf("Ogni componente della tua squadra avrà bisogno di acqua e cibo per sopravvivere.\n");
	printf("Ricorda di controllare il magazzino dell'accampamento.\n\n");
	click_to_continue();
}


////////////////////////////////////////////////////////////////////////////////////

