#include "philo.h"
#include "message.h"
#include "message.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void	free_table(t_table *table, int size)
{
	int i;

	i = 0;
	while(i < size)
	{
		free(table->philo[i].last_meal);
		i++;
	}
	free(table->fork);
	free(table->philo);
}

int	destroy_mutex(t_fork *head_mutex, int nb_destroy, int code)
{
	int	i;

	i = 0;
	while (i < nb_destroy)
	{
		if (pthread_mutex_destroy(&head_mutex[i].fork) != 0)
			return (error_handler(MTX_DESTROY, NULL, 0));
		i++;
	}
	return (code);
}
