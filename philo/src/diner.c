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

void	print_msg(char *action, t_philo *th, bool already_lock)
{
	int	time;

	if (already_lock == false)
		pthread_mutex_lock(th->data_lock);
	time = ms_time_of_day() - th->data->start;
	if (already_lock == false)
		pthread_mutex_unlock(th->data_lock);
	pthread_mutex_lock(th->print_lock);
	printf("%d %d %s", time, th->id, action);
	pthread_mutex_unlock(th->print_lock);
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
