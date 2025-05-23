#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

void	meal_time(t_philo *th)
{
	pthread_mutex_lock(th->print_lock);
	printf("%d is eating\n", th->id);
	pthread_mutex_unlock(th->print_lock);
	ms_sleep(th->data->t_eat);
}

void	sleep_time(t_philo *th)
{
	pthread_mutex_lock(th->print_lock);
	printf("%d is sleeping\n", th->id);
	pthread_mutex_unlock(th->print_lock);
	ms_sleep(th->data->t_sleep);
}

void 	thinking_about_good_old_time(t_philo *th)
{
	pthread_mutex_lock(th->print_lock);
	printf("%d is sleeping\n", th->id);
	pthread_mutex_unlock(th->print_lock);
}

void	*routine(void *thread)
{
	int		i;
	t_philo	th;

	i = 0;
	th = *(t_philo *)thread;
	while (i < th.data->max_eat || th.data->max_eat == -1)
	{
		meal_time(&th);
		sleep_time(&th);
		thinking_about_good_old_time(&th);
		i++;
	}
	return (0);
}

int	diner_sim(t_table *table)
{
	if (thread_create(table) != 0)
		return (1);
	if (thread_join(table, table->data->nb_philo) != 0)
		return (1);
	return (0);
}
