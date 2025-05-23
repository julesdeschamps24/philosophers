#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

void print_msg(char *action, t_philo *th)
{
	int time;

	pthread_mutex_lock(th->data_lock);
	time = ms_time_of_day() - th->data->start;
	pthread_mutex_unlock(th->data_lock);
	pthread_mutex_lock(th->print_lock);
	printf("%d %d %s", time, th->id, action);
	pthread_mutex_unlock(th->print_lock);
}

void	meal_time(t_philo *th)
{
	print_msg(MEAL, th);
	ms_sleep(th->data->t_eat);
}

void	sleep_time(t_philo *th)
{
	print_msg(SLEEP, th);
	ms_sleep(th->data->t_sleep);
}

void 	thinking_about_good_old_time(t_philo *th)
{
	print_msg(THINK, th);
}

void	*routine(void *thread)
{
	int		i;
	t_philo	th;

	i = 0;
	th = *(t_philo *)thread;
	pthread_mutex_lock(th.data_lock);
	if(th.data->start == 0)
		th.data->start = ms_time_of_day();
	pthread_mutex_unlock(th.data_lock);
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
