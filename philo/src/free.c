#include "philo.h"
#include <stdlib.h>

void free_tab(t_table *tab)
{
	free(tab->philos);
	free(tab->forks);
}
