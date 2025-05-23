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

//soit une fonction qui fait la soustraction du temps 
// soit voir avec les last meals

void	meal_time(t_philo *th, t_mtx *big, t_mtx *small)
{
	pthread_mutex_lock(big);
	// pthread_mutex_lock(th->data_lock);
	print_msg(FORK, th, false);
	pthread_mutex_lock(small);
	print_msg(FORK, th, false);
	print_msg(MEAL, th, false);
	ms_sleep(th->data->t_eat);
	pthread_mutex_unlock(small);
	pthread_mutex_unlock(big);
	pthread_mutex_lock(th->data_lock);
	*(th->last_meal) = ms_time_of_day();
	pthread_mutex_unlock(th->data_lock);
}

void	sleep_time(t_philo *th)
{
	print_msg(SLEEP, th, false);
	ms_sleep(th->data->t_sleep);
}

void	thinking_about_good_old_time(t_philo *th)
{
	print_msg(THINK, th, false);
}
