#include "philo.h"
#include <bits/pthreadtypes.h>
#include <pthread.h>
#include <stdio.h>

int						diner_sim(t_table *table)
{
	int i;

	i = 0;
	table->data.start = ms_time_of_day();
	while(i < table->data.nb_philo)
	{
		pthread_create(&table->philo[i].philo, NULL, monitoring, &table->philo[i]);
		i++;
	}
	i = 0;
	while(i < table->data.nb_philo)
	{
		pthread_join(table->philo[i].philo, NULL);
		i++;
	}
	return (0);
}
