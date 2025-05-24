/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:42:11 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:42:14 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"

void	free_table(t_table *table, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		free(table->philo[i].last_meal);
		i++;
	}
	free(table->fork);
	free(table->philo);
}

int	destroy_mutex(t_fork *head_mutex, int nb_destroy, int code)
{
	int	i;

	i = 0;
	while (i < nb_destroy)
	{
		if (pthread_mutex_destroy(&head_mutex[i].fork) != 0)
			return (error_handler(MTX_DESTROY, NULL, 0));
		i++;
	}
	return (code);
}
