#include "philo.h"
#include <pthread.h>
#include <stdlib.h>

void	free_tab(t_table *tab)
{
	free(tab->fork);
	free(tab->philo);
}

int	destroy_mutex(t_fork *mutex, int nb_destroy, int code)
{
	int	i;

	i = 0;
	while (i < nb_destroy)
	{
		if (pthread_mutex_destroy(&mutex[i].fork) != 0)
			return (error_handler(MTX_DESTROY, NULL, 0));
		i++;
	}
	return (code);
}
