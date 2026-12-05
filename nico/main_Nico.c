#include <stdio.h> 
#include <stdlib.h> 
#include <time.h>
#include <stdbool.h> 


/*
LEGENDA SIMBOLI PER LA MAPPA:  
# naufrago 
@ Accampamento 0 
b/B Spiaggia 7 
f/F Foresta 1-2
p/P Palude 3 
c/C Collina 4
o/O Sorgente 5
-/= Sentiero 6 
r/R Relitto 8 
g/G Grotta 9 
t/T Tana 10 
l/L Faro 11 
? nascosta
*/

// nascosta, rivelata, visitata 
typedef struct {
    int terreno; // Tipo di terreno (1-6) 
    int stato; // 0 = nascosta, 1 = rivelata, 2 = visitata  
} Casella; 
// "stato" servirà per dopo, quando inizieremo ad implementare i movimenti del naufrago e la scoperta della mappa 
// probabilmente servirà aggiungere altri campi alla struct, ma per il momento non me ne vengono in mente   



void menu_principale(); 
void menu_accampamento(Casella mappa[9][9]); 

void genera_mappa(Casella mappa[9][9]);  
void stampa_mappa(Casella mappa[9][9]); 
void stampa_terreno(Casella c); 
void luoghi_speciali(Casella mappa[9][9]); 
bool controlla_sorgente(Casella mappa[9][9]); 


int main(){ 
    srand((unsigned int) time(NULL)); // inizializzazione del generatore di numeri casuali con il tempo attuale come seme. Basta farlo una volta. 

    menu_principale();

    return 0; 
} 

void menu_principale(){ 

    int scelta; 
    printf("___MENU'___PRINCIPALE___ \n"); 
    printf("1. nuova partita \n2. crediti \n3. esci\n");
    printf("seleziona un'opzione [1/2/3]: ");
    scanf("%d", &scelta);  
    
    switch(scelta){
        case 1: // la creazione della mappa la lascerei qui e non nel menù accampamento, perché la mappa deve essere già pronta 
            system("clear"); // pulisce lo schermo 
            // la mappa è una griglia 9x9 di tipo Casella (così ogni cella può avere delle proprietà) 
            Casella mappa[9][9]; // Dichiarazione della mappa 
            genera_mappa(mappa); 
            luoghi_speciali(mappa); 
            // stampa_mappa(mappa); // Stampa la mappa 
            menu_accampamento(mappa); 
            break; 

        case 2: 
            printf("Crediti: \n");
            printf("non ancora creato, quindi fa nulla \n");
            break; 
        case 3: 
            printf("Uscita dal programma. Arrivederci! \n");
            break; 
        default: 
            printf("Opzione non valida. Riprova. \n"); 
            menu_principale();

    }

}

void menu_accampamento(Casella mappa[9][9]){
    int scelta; 
    printf("___MENU'___ACCAMPAMENTO___ \n"); 
    printf("1. intraprendi una spedizione \n2. raccogli le risorse nelle vicinanze \n3. riposa \n4. magazzino e squadra \n5. laboratorio \n6. esci \n");
    printf("seleziona un'opzione [1/2/3/4/5/6]: ");
    scanf("%d", &scelta);  
    
    switch(scelta){
        case 1: 
            // Inizia la partita 
            stampa_mappa(mappa); // Stampa solo la mappa per il momento 
            break; 
        case 2: 
            // Raccogli le risorse nelle vicinanze
            break; 
        case 3: 
            // Riposa  
            break;
        case 4:
            // Magazzino e squadra
            break;
        case 5:
            // Laboratorio 
            break;
        case 6: 
            system("clear"); 
            menu_principale(); 
        default: 
            printf("Opzione non valida. Riprova. \n"); 
            menu_accampamento(mappa);
    }
} 

void genera_mappa(Casella mappa[9][9]){
    // griglia 9 x 9 
    int r; 
    for(int i = 0; i < 9; i++){    
        for(int j = 0; j < 9; j++){ 
            r = rand() % 6 + 1; // Genera un numero casuale tra 1 e 6
            mappa[i][j].stato = 0; // Inizializza la cella come non visitata
            mappa[i][j].terreno = r; // Inizializza la mappa 
        }
    } 
    mappa[4][4].terreno = 0; // Imposta la cella centrale come accampamento 
    mappa[4][4].stato = 2; // Imposta la cella centrale come visitata 

    // spiaggia sui bordi della mappa 
    for(int i=0; i<9; i++){
        mappa[i][0].terreno = 7; // Imposta la prima colonna come spiaggia
        mappa[i][8].terreno = 7; // Imposta l'ultima colonna come spiaggia
    } 
    for(int j=0; j<9; j++){
        mappa[0][j].terreno = 7; // Imposta la prima riga come spiaggia
        mappa[8][j].terreno = 7; // Imposta l'ultima riga come spiaggia
    }
} 

void luoghi_speciali(Casella mappa[9][9]){
    // relitto della nave, faro --> su due caselle del borso scelte casualmente e diverse tra loro 

    // grotta di corallo, tana del giaguaro --> caselle interne e distanza di almeno 3 passi dall'accampamento 

    //RELITTO E FARO 
    Casella relitto, faro; // 8, 11  
    int xr, yr, xf, yf; 
    do
    {
        xr = rand() % 9; 
        yr = rand() % 9; 
    } while ( xr!=0 && xr!=8 && yr!=0 && yr!=8); // finchè non è sul bordo
    mappa[xr][yr].terreno = 8; // Imposto la cella come relitto
    printf("relitto in posizione: %d, %d \n", xr, yr);

    do{
        xf = rand() % 9;
        yf = rand() % 9; 
    } while (xf!=0 && xf!=8 && yf!=0 && yf!=8 && xf != xr && yf != yr);
    mappa[xf][yf].terreno = 11; // Imposto la cella come faro 
    printf("faro in posizione: %d, %d \n", xf, yf);
    
    bool sorgente_presente = controlla_sorgente(mappa); 
    printf("Sorgente presente: %s\n", sorgente_presente ? "Sì" : "No"); 
    
    // --- da verificare ed eventualmente spostare --- 
    // garantire almeno una sorgente (se non c'è forzarla)
    if (!controlla_sorgente(mappa)) { 
        // Se non c'è una sorgente, ne forzo una in un posto diverso da accampamento e luoghi speciali  
        int x, y;
        do {
            x = rand() % 9;
            y = rand() % 9;
        } while (mappa[x][y].terreno == 0 || mappa[x][y].terreno == 7 || mappa[x][y].terreno == 8 || mappa[x][y].terreno == 11); // Evita accampamento, spiaggia, relitto e faro
        mappa[x][y].terreno = 5; // Imposta la cella come sorgente
    }

}

// funzione che devo chiamare dopo che ho posizionato gli alti due luoghi speciali (potrei averla sovrascritta)
bool controlla_sorgente(Casella mappa[9][9]){ 
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (mappa[i][j].terreno == 5) {  
                return true; // Ho trovato una sorgente, posso fermarmi qui 
            }
        }
    }
    return false; // Ho controllato tutto il tabellone, non c'è nessuna sorgente 
} 

void stampa_mappa(Casella mappa[9][9]){
    // Stampa la mappa
    int righe = 9;
    int colonne = 9;

    // Stampa gli indici di colonna in alto
    printf("    ");
    for (int j = 0; j < colonne; j++) {
        printf("%2d ", j);
    }
    printf("\n");

    // Linea separatrice superiore
    printf("   +");
    for (int j = 0; j < colonne; j++) {
        printf("---");
    }
    printf("+\n");

    // Stampa la matrice con gli indici di riga a sinistra e la cornice
    for (int i = 0; i < righe; i++) {
        printf("%2d |", i); // Indice di riga e bordo sinistro
        for (int j = 0; j < colonne; j++) {
            stampa_terreno(mappa[i][j]); // Stampa il terreno in quella cella
        }
        printf("|\n"); // Bordo destro
    }

    // Linea separatrice inferiore
    printf("   +");
    for (int j = 0; j < colonne; j++) {
        printf("---");
    }
    printf("+\n"); 
}

void stampa_terreno(Casella c){
    // Stampa il simbolo corrispondente al tipo di terreno (solo non visitate per il momento!!)
    switch(c.terreno){
        case 0: 
            printf(" @ "); // Accampamento
            break; 
        case 1: 
            printf(" f "); // Foresta
            break; 
        case 2: 
            printf(" f "); // Foresta
            break; 
        case 3: 
            printf(" p "); // Palude
            break; 
        case 4: 
            printf(" c "); // Collina
            break; 
        case 5: 
            printf(" o "); // Sorgente
            break; 
        case 6: 
            printf(" - "); // Sentiero
            break; 
        case 7: 
            printf(" b "); // Spiaggia
            break; 
        case 8: 
            printf(" r "); // Relitto
            break;
        case 9: 
            printf(" g "); // Grotta
            break;
        case 10:
            printf(" t "); // Tana
            break;
        case 11:
            printf(" l "); // Faro  
            break; 

        default: 
            printf(" ? "); // Terreno sconosciuto
    }
}


/* 
    ---- IDEE GENERALI PER LE PARTI FUTURE DEL GIOCO ----
    - gestione dei naufraghi, vite e risorse (lista singolarmente o doppiamente concatenata) 
    - creazione di una funzione (ricorsiva) per il calcolo dei passi (per posizionare la tana e la grotta) 
    - modificare / aggiornare funzioni per stampare la mappa con criteri di nascosto/rivelato/visitato come previsti dal regolamento 
    - implementazione spedizione 
        ==> - stampare mappa correttamente 
            - effetti speciali dei vari tipi di terreno 
            - implementazione delle missioni nei luoghi speciali 
            
*/