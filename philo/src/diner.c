#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

void *routine(void *thread)
{

}

//leak beacuse of pthread_create

int diner_sim(t_table *table)
{
	int i;

	i = 0;
	while(i < table->data->nb_philo)
	{
		if(pthread_create(&table->philo[i].philo, NULL, &routine, &table->philo[i]) != 0)
			return (error_handler(THR_CREATE, table, 1));
		i++;
	}
	return (0);
}
