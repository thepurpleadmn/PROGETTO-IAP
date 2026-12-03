#include <stdlib.h>
#include "dado.h"

int tiraDado(void) {
	return (rand() % 6 + 1);
}
