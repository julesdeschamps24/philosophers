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

static void	check_last_meal(t_monitor *monitor)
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
