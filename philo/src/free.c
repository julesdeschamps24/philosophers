#include "philo.h"
#include <stdlib.h>

void free_tab(t_table *tab)
{
	free(tab->fork);
	free(tab->philo);
}
