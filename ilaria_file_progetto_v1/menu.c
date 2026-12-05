#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "mappa.h"
#include "menu.h"
#include "altro.h"

////////////////////////////////////////////////////////////////////////////////////

void crediti(void) {

	printf("\n-------------------------------------------------------------------------------\n");

	struct Crediti stud[4] = {
    	{"Ilaria", "Cecconello", 906619},
    	{"Taronno", "Khan", 907759},
    	{"Nicoletta", "Potirniche", 902534},
    	{"Zinaida", "Rusu", 906612}
	};

	printf("\nProgetto di Introduzione alla Programmazione A.A. 2026/27\n");

	for(int i = 0; i < 4; i++) {
			printf("%d. %s %s - %d\n", i+1, stud[i].nome, stud[i].cognome, stud[i].matricola);
	}

	printf("\n-------------------------------------------------------------------------------\n");
}

////////////////////////////////////////////////////////////////////////////////////

int menu(int n, struct Mappa map[n][n]) {
	int select;
	int c;

	printf("\nMenu principale:\n\n");
	printf("1. Nuova partita\n");
	printf("2. Crediti\n");
	printf("3. Esci\n");
	printf("\nSeleziona una delle opzioni del menu [1-3]: ");

	if(scanf("%d", &select) != 1) {
		printf("\nInput non valido.\n");

        while((c = getchar()) != '\n' && c != EOF) { // input errato nel buffer eliminato
        }

		return 1;
	}

    while((c = getchar()) != '\n' && c != EOF) { // '\n' lasciato da INVIO eliminato
    }

	printf("\n");

	switch(select) {
		case 1: { // Nuova partita
			static int storia_letta = 0; // conserviamo il valore anche quando termina la funzione

			if(!storia_letta) {
				intro();
				storia_letta = 1;
			}

			int loop = 1;

			while(loop) {
				loop = menu_accampamento(n, map);
			}

			return 1;
		}
		
		case 2: // Crediti
			crediti();
			return 1;
		
		case 3: // Esci
			printf("Programma terminato.\n");
			return 0;
		
		default:
			printf("Opzione non valida.\n");
			return 1;
	}
}

////////////////////////////////////////////////////////////////////////////////////

int menu_accampamento(int n, struct Mappa map[n][n]) {
	int select;
	int c;

	printf("\nMenu dell'Accampamento:\n\n");
	printf("1. Intraprendi una spedizione.\n");
	printf("2. Raccogli risorse nelle vicinanze.\n");
	printf("3. Riposa.\n");
	printf("4. Magazzino e squadra.\n");
	printf("5. Laboratorio.\n");
	printf("6. Esci.\n");
	printf("\nSeleziona una delle opzioni del menu [1-6]: ");
	
	if(scanf("%d", &select) != 1) { // se non si inserisce un numero
		printf("\nInput non valido.\n");

        while((c = getchar()) != '\n' && c != EOF) { // eliminamo l'input errato nel buffer
        }

		return 1;
	}

    while((c = getchar()) != '\n' && c != EOF) { // eliminiamo '\n' lasciato da INVIO
    }

	printf("\n");

	switch(select) {
		case 1: // Intraprendi una spedizione
			genera_mappa(n, map);
			stampa_mappa(n, map);
			return 1;
		
		case 2: // Raccogli risorse nelle vicinanze
			crediti();
			return 0;
		
		case 3: // Riposa
			printf("Programma terminato.\n");
			return 1;

		case 4: // Magazzino e squadra
			printf("Programma terminato.\n");
			return 1;

		case 5: // Laboratorio
			printf("Programma terminato.\n");
			return 1;

		case 6: { // Esci
			int scelta;
			
			printf("Stai lasciando l’isola: perderai i tuoi progressi. Sei sicuro di voler procedere? [y/n]: ");
			
			scelta = getchar();

			while((c = getchar()) != '\n' && c != EOF) { // '\n' lasciato da INVIO eliminato
    		}

			if(scelta == 'y' || scelta == 'Y') {
				return 0;
			} else if(scelta == 'n' || scelta == 'N') {
				return 1;
			} else {
				printf("Opzione non valida.\n");
				return 1;
			}
		}
		
		default:
			printf("Opzione non valida.\n");
			return 1;
	}
}
