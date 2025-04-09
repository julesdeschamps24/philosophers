#include "philo.h"
#include <bits/pthreadtypes.h>
#include <pthread.h>
#include <stdio.h>

void take_fork(t_philo *philo)
{
	pthread_mutex_lock(&philo->left_fork->fork);
	printf("%zu %d has taken a fork\n", (ms_time_of_day() - philo->data->start), philo->id);
	// pthread_mutex_lock(&philo->right_fork->fork);
	// printf("%d has taken a fork\n", philo->id);
	// pthread_mutex_unlock(&philo->right_fork->fork);
	pthread_mutex_unlock(&philo->left_fork->fork);
}

void *monitoring(void *thread)
{
	
	return (NULL);
}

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
