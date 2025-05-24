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

int	is_philo_alone(t_philo *th, t_fork *big, t_fork *small)
{
	if (small->id == big->id)
	{
		pthread_mutex_lock(th->dead_lock);
		th->data->end = true;
		pthread_mutex_unlock(th->dead_lock);
		ms_sleep(th->data->t_die);
		print_msg(RIP, th, true);
		pthread_mutex_unlock(&big->fork);
		return (1);
	}
	return (0);
}

void	meal_time(t_philo *th, t_fork *big, t_fork *small)
{
	pthread_mutex_lock(&big->fork);
	if (check_end(th) == 0)
		print_msg(FORK, th, false);
	if (is_philo_alone(th, big, small) == 1)
		return ;
	pthread_mutex_lock(&small->fork);
	if (check_end(th) == 0)
		print_msg(FORK, th, false);
	if (check_end(th) == 0)
		print_msg(MEAL, th, false);
	pthread_mutex_lock(th->data_lock);
	*(th->last_meal) = ms_time_of_day();
	pthread_mutex_unlock(th->data_lock);
	if (check_end(th) == 0)
		ms_sleep(th->data->t_eat);
	pthread_mutex_lock(th->data_lock);
	*(th->last_meal) = ms_time_of_day();
	pthread_mutex_unlock(th->data_lock);
	pthread_mutex_unlock(&small->fork);
	pthread_mutex_unlock(&big->fork);
}

void	sleep_time(t_philo *th)
{
	if (check_end(th) == 0)
		print_msg(SLEEP, th, false);
	ms_sleep(th->data->t_sleep);
}

void	thinking_about_good_old_time(t_philo *th)
{
	if (check_end(th) == 0)
		print_msg(THINK, th, false);
}
