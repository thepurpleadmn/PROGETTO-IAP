#include <stdlib.h>
#include <time.h>

#include "mappa.h"

int main(void) {

	srand(time(NULL));
	
	struct Mappa map[9][9];

	generaMappa(9, map);

  stampaMappa(9, map);

	return 0;
}
