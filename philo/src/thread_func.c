/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_func.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:44:00 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 14:39:09 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include <pthread.h>
#include <stdio.h>

int	thread_join(t_table *table, int nb_join)
{
	int	i;

	i = 0;
	while (i < nb_join)
	{
		if (pthread_join(table->philo[i].philo, NULL) != 0)
			return (error_handler(THR_JOIN, NULL, 0));
		i++;
	}
	return (0);
}

int	thread_create(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->data->nb_philo)
	{
		if (i == 3 || pthread_create(&table->philo[i].philo, NULL, &diner,
				&table->philo[i]) != 0)
		{
			thread_join(table, i);
			return (error_handler(THR_CREATE, NULL, 0));
		}
		pthread_mutex_lock(&table->data_lock);
		table->data->is_init++;
		pthread_mutex_unlock(&table->data_lock);
		i++;
	}
	return (0);
}
