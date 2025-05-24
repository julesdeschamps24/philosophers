/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:43:21 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:43:30 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include "utils.h"

static int	check_last_meal(t_monitor *monitor)
{
	int		i;
	size_t	last_meal;

	i = 0;
	pthread_mutex_lock(monitor->data_lock);
	while (i < monitor->data->nb_philo)
	{
		last_meal = (ms_time_of_day() - *(monitor->philo[i].last_meal));
		if (last_meal > (size_t)monitor->data->t_die
			&& *(monitor->philo[i].last_meal) > 0)
		{
			pthread_mutex_unlock(monitor->data_lock);
			pthread_mutex_lock(monitor->dead_lock);
			monitor->data->end = true;
			pthread_mutex_unlock(monitor->dead_lock);
			print_msg(RIP, &monitor->philo[i], true);
			return (1);
		}
		i++;
	}
	pthread_mutex_unlock(monitor->data_lock);
	return (0);
}

int	is_everyone_full(t_monitor *monitor)
{
	pthread_mutex_lock(monitor->data_lock);
	if (monitor->data->full == monitor->data->nb_philo)
	{
		pthread_mutex_unlock(monitor->data_lock);
		pthread_mutex_lock(monitor->dead_lock);
		monitor->data->end = true;
		pthread_mutex_unlock(monitor->dead_lock);
		return (1);
	}
	pthread_mutex_unlock(monitor->data_lock);
	return (0);
}

void	*monitor(void *m_ptr)
{
	t_monitor	m;

	m = *(t_monitor *)m_ptr;
	while (1)
	{
		if (check_last_meal(&m) == 1)
			break ;
		if (is_everyone_full(&m) == 1)
			break ;
		pthread_mutex_lock(m.dead_lock);
		if (m.data->end == true)
		{
			m.data->end = true;
			pthread_mutex_unlock(m.dead_lock);
			break ;
		}
		pthread_mutex_unlock(m.dead_lock);
		usleep(100);
	}
	return (0);
}
