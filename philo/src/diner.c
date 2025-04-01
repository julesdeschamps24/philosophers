#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <stdio.h>
#include "pthread.h"

void *diner(void *ptr)
{
	t_table *tab;

	tab = (t_table *)ptr;
	printf("%d is eating\n", tab->philos[0].id);
	return (NULL);
}


int diner_sim(t_table *tab)
{
	pthread_create(&tab->philos[0].philo, NULL, diner, tab);
	pthread_join(tab->philos[0].philo, NULL);
	return (0);
}
