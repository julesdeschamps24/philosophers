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

// soit une fonction qui fait la soustraction du temps
// soit voir avec les last meals
// potentiellement suprimer le ms_sleep si y'a deja un mort
// boucle infini si 1 seul

void	meal_time(t_philo *th, t_mtx *big, t_mtx *small)
{
	pthread_mutex_lock(big);
	pthread_mutex_lock(th->data_lock);
	if (th->data->end == false)
		print_msg(FORK, th, true);
	pthread_mutex_unlock(th->data_lock);
	pthread_mutex_lock(small);
	pthread_mutex_lock(th->data_lock);
	if (th->data->end == false)
		print_msg(FORK, th, true);
	pthread_mutex_unlock(th->data_lock);
	pthread_mutex_lock(th->data_lock);
	if (th->data->end == false)
		print_msg(MEAL, th, true);
	pthread_mutex_unlock(th->data_lock);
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
