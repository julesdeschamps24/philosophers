/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:43:00 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 14:35:19 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_table			table;
	t_table_data	data;

	table.data = &data;
	if (check_arg(ac, av) != 0)
		return (1);
	if (init_table(&table, ac, av) != 0)
		return (1);
	if (diner_sim(&table) != 0)
	{
		destroy_mutex(table.fork, table.data->nb_philo, 1);
		return (error_handler(NULL, &table, table.data->nb_philo));
	}
	else
	{
		if (destroy_mutex(table.fork, (table.data->nb_philo), 0) != 0)
			return (1);
	}
	free_table(&table, table.data->nb_philo);
	return (0);
}
