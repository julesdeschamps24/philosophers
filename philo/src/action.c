/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:30:04 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:37:39 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include "utils.h"
#include <sys/time.h>

int	is_philo_alone(t_philo *th, t_fork *big, t_fork *small)
{
	if (small->id == big->id)
	{
		pthread_mutex_lock(th->dead_lock);
		th->data->end = true;
		pthread_mutex_unlock(th->dead_lock);
		protect_ms_sleep(th->data->t_die, NULL);
		print_msg(RIP, th, true);
		pthread_mutex_unlock(&big->fork);
		return (1);
	}
	return (0);
}

void	is_he_really_full(t_philo *th)
{
	pthread_mutex_lock(th->data_lock);
	th->nb_meal++;
	pthread_mutex_unlock(th->data_lock);
	if (th->nb_meal == (th->data->max_eat - 1) && th->data->max_eat > -1)
	{
		pthread_mutex_lock(th->data_lock);
		th->data->full++;
		pthread_mutex_unlock(th->data_lock);
	}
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
	{
		is_he_really_full(th);
		usleep(1);
		print_msg(MEAL, th, true);
	}
	if (check_end(th) == 0)
		protect_ms_sleep(th->data->t_eat, th);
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
	protect_ms_sleep(th->data->t_sleep, th);
}

void	thinking_about_good_old_time(t_philo *th)
{
	if (check_end(th) == 0)
		print_msg(THINK, th, false);
}
