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

// faire un write int pour acceler le programme

void	print_msg(char *action, t_philo *th)
{
	int	time;

	pthread_mutex_lock(th->data_lock);
	time = ms_time_of_day() - th->data->start;
	pthread_mutex_unlock(th->data_lock);
	pthread_mutex_lock(th->print_lock);
	printf("%d %d %s", time, th->id, action);
	pthread_mutex_unlock(th->print_lock);
}

void	check_last_meal(t_monitor *monitor)
{
	int		i;
	size_t	last_meal;

	i = 0;
	while (i < monitor->data->nb_philo)
	{
		last_meal = (ms_time_of_day() - *(monitor->philo[i].last_meal));
		if (last_meal > (size_t)monitor->data->t_die
			&& *(monitor->philo[i].last_meal) > 0)
		{
			pthread_mutex_unlock(monitor->data_lock);
			print_msg(RIP, &monitor->philo[i]);
			pthread_mutex_lock(monitor->data_lock);
			monitor->data->end = true;
		}
		i++;
	}
}

void	*monitor(void *m_ptr)
{
	t_monitor	m;

	m = *(t_monitor *)m_ptr;
	while (1)
	{
		pthread_mutex_lock(m.data_lock);
		check_last_meal(&m);
		if (m.data->full == m.data->nb_philo || m.data->end == true)
		{
			pthread_mutex_unlock(m.data_lock);
			break ;
		}
		pthread_mutex_unlock(m.data_lock);
		usleep(100);
	}
	return (0);
}

void	*routine(void *thread)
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
		if (th.left_fork->id > th.right_fork->id)
			meal_time(&th, &th.left_fork->fork, &th.right_fork->fork);
		else
			meal_time(&th, &th.right_fork->fork, &th.left_fork->fork);
		if (i >= (th.data->max_eat - 1) && i > -1)
			break ;
		pthread_mutex_lock(th.data_lock);
		if(th.data->end == true)
		{
			pthread_mutex_unlock(th.data_lock);
			break;
		}
		pthread_mutex_unlock(th.data_lock);
		sleep_time(&th);
		pthread_mutex_lock(th.data_lock);
		if(th.data->end == true)
		{
			pthread_mutex_unlock(th.data_lock);
			break;
		}
		pthread_mutex_unlock(th.data_lock);
		thinking_about_good_old_time(&th);
		pthread_mutex_lock(th.data_lock);
		if(th.data->end == true)
		{
			pthread_mutex_unlock(th.data_lock);
			break;
		}
		pthread_mutex_unlock(th.data_lock);
		i++;
	}
	pthread_mutex_lock(th.data_lock);
	th.data->full++;
	pthread_mutex_unlock(th.data_lock);
	return (0);
}

void	init_monitor(t_table *table, t_monitor *monitor)
{
	monitor->data = table->data;
	monitor->philo = table->philo;
	monitor->print_lock = &table->print_lock;
	monitor->data_lock = &table->data_lock;
}

int	diner_sim(t_table *table)
{
	t_monitor	m;

	init_monitor(table, &m);
	if (pthread_create(&m.thread, NULL, &monitor, &m) != 0)
		return (error_handler(THR_CREATE, NULL, 0));
	if (thread_create(table) != 0)
	{
		if (pthread_join(m.thread, NULL) != 0)
			error_handler(THR_JOIN, NULL, 0);
		return (1);
	}
	if (thread_join(table, table->data->nb_philo) != 0)
		return (1);
	if (pthread_join(m.thread, NULL) != 0)
		error_handler(THR_JOIN, NULL, 0);
	return (0);
}
