#include "philo.h"
#include "message.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

int	thread_join(t_table *table, int nb_join)
{
	int	i;

	i = 0;
	while (i < nb_join)
	{
		if (pthread_join(table->philo[i].philo, NULL) != 0)
			return (error_handler(THR_JOIN, table, 1));
		i++;
	}
	return (0);
}

int	thread_create(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->data->nb_philo)
	{
		if (pthread_create(&table->philo[i].philo, NULL, &routine,
				&table->philo[i]) != 0)
		{
			thread_join(table, i);
			return (error_handler(THR_CREATE, table, 1));
		}
		i++;
	}
	return (0);
}
