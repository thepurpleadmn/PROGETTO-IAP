#include <stdlib.h>
#include <time.h>

#include "menu.h"

int main(void) {

	srand(time(NULL));
	
	struct Mappa map[9][9];

	int loop = 1;

	while(loop) {
		loop = menu(9, map);
	}

	return 0;
}
