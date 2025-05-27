/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diner_threads.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:41:32 by judescha          #+#    #+#             */
/*   Updated: 2025/05/27 09:42:51 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include "utils.h"
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int	check_end(t_philo *th)
{
	pthread_mutex_lock(th->dead_lock);
	if (th->data->end == true)
	{
		pthread_mutex_unlock(th->dead_lock);
		return (1);
	}
	pthread_mutex_unlock(th->dead_lock);
	return (0);
}

static int	routine(t_philo *th, int i)
{
	if (i == 0)
	{
		pthread_mutex_lock(th->data_lock);
		*(th->last_meal) = ms_time_of_day();
		pthread_mutex_unlock(th->data_lock);
	}
	if (th->left_fork->id > th->right_fork->id)
		meal_time(th, th->left_fork, th->right_fork);
	else
		meal_time(th, th->right_fork, th->left_fork);
	if (check_end(th) == 1)
		return (1);
	sleep_time(th);
	if (check_end(th) == 1)
		return (1);
	thinking_about_good_old_time(th);
	if (check_end(th) == 1)
		return (1);
	return (0);
}

static int	are_init(t_philo *th)
{
	int	i;

	i = 0;
	while (i < 300)
	{
		usleep(1);
		pthread_mutex_lock(th->data_lock);
		if (th->data->is_init == th->data->nb_philo)
		{
			pthread_mutex_unlock(th->data_lock);
			return (0);
		}
		pthread_mutex_unlock(th->data_lock);
		i++;
	}
	pthread_mutex_lock(th->data_lock);
	th->data->is_init = -1;
	pthread_mutex_unlock(th->data_lock);
	return (1);
}

void	*diner(void *thread)
{
	int		i;
	t_philo	th;

	i = 0;
	th = *(t_philo *)thread;
	if (are_init(&th) == 1)
		return (0);
	while (i < 100)
	{
		if (th.id % 2 == 1)
			usleep(100);
		i++;
	}
	i = 0;
	pthread_mutex_lock(th.data_lock);
	if (th.data->start == 0)
		th.data->start = ms_time_of_day();
	pthread_mutex_unlock(th.data_lock);
	while (1)
	{
		if (routine(&th, i) == 1)
			break ;
		i++;
	}
	return (0);
}
