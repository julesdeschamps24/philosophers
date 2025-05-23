#include "message.h"
#include "philo.h"
#include "utils.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

int	check_end(t_philo *th)
{
	pthread_mutex_lock(th->data_lock);
	if (th->data->end == true)
	{
		pthread_mutex_unlock(th->data_lock);
		return (1);
	}
	pthread_mutex_unlock(th->data_lock);
	return (0);
}

int	routine(t_philo *th, int i)
{
	if (th->left_fork->id > th->right_fork->id)
		meal_time(th, &th->left_fork->fork, &th->right_fork->fork);
	else
		meal_time(th, &th->right_fork->fork, &th->left_fork->fork);
	if (i >= (th->data->max_eat - 1) && i > -1)
		return (1);
	if (check_end(th) == 1)
		return (1);
	sleep_time(th);
	if (check_end(th) == 1)
		return (1);
	thinking_about_good_old_time(th);
	if (check_end(th) == 1)
		return (1);
	pthread_mutex_unlock(th->data_lock);
	return (0);
}

void	*diner(void *thread)
{
	int		i;
	t_philo	th;

	i = 0;
	th = *(t_philo *)thread;
	pthread_mutex_lock(th.data_lock);
	if (th.data->start == 0)
		th.data->start = ms_time_of_day();
	pthread_mutex_unlock(th.data_lock);
	while (i < th.data->max_eat || th.data->max_eat == -1)
	{
		if (routine(&th, i) == 1)
			break ;
		i++;
	}
	pthread_mutex_lock(th.data_lock);
	th.data->full++;
	pthread_mutex_unlock(th.data_lock);
	return (0);
}
