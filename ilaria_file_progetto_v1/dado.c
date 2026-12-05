#include <stdlib.h>
#include "dado.h"

int tira_dado(void) {
	return (rand() % 6 + 1);
}
