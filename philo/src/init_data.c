/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:42:36 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 13:56:17 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include "utils.h"

static void	data_from_input(t_table *table, int ac, char **av)
{
	table->data->start = 0;
	table->data->full = 0;
	table->data->is_init = 0;
	table->data->end = false;
	table->data->nb_philo = ft_atoi(av[1]);
	table->data->t_die = ft_atoi(av[2]);
	table->data->t_eat = ft_atoi(av[3]);
	table->data->t_sleep = ft_atoi(av[4]);
	if (ac == 6)
		table->data->max_eat = ft_atoi(av[5]);
	else
		table->data->max_eat = -1;
}

static int	init_fork(t_table *table, int i)
{
	while (i < table->data->nb_philo)
	{
		table->fork[i].id = (i + 1);
		if (pthread_mutex_init(&table->fork[i].fork, NULL) != 0)
			return (destroy_mutex(&table->fork[0], (i - 1), 1));
		i++;
	}
	if (pthread_mutex_init(&table->data_lock, NULL) != 0)
		return (destroy_mutex(&table->fork[0], (i - 1), 1));
	if (pthread_mutex_init(&table->print_lock, NULL) != 0)
	{
		if (pthread_mutex_destroy(&table->data_lock) != 0)
			error_handler(MTX_DESTROY, NULL, 0);
		return (destroy_mutex(&table->fork[0], (i - 1), 1));
	}
	if (pthread_mutex_init(&table->dead_lock, NULL) != 0)
	{
		if (pthread_mutex_destroy(&table->data_lock) != 0)
			error_handler(MTX_DESTROY, NULL, 0);
		if (pthread_mutex_destroy(&table->print_lock) != 0)
			error_handler(MTX_DESTROY, NULL, 0);
		return (destroy_mutex(&table->fork[0], (i - 1), 1));
	}
	return (0);
}

static int	init_philo(t_table *table)
{
	int	i;

	i = 0;
	table->philo[0].left_fork = &table->fork[(table->data->nb_philo - 1)];
	while (i < table->data->nb_philo)
	{
		table->philo[i].data = table->data;
		table->philo[i].data_lock = &table->data_lock;
		table->philo[i].print_lock = &table->print_lock;
		table->philo[i].dead_lock = &table->dead_lock;
		table->philo[i].id = (i + 1);
		if (i > 0)
			table->philo[i].left_fork = &table->fork[i - 1];
		table->philo[i].right_fork = &table->fork[i];
		i++;
	}
	return (0);
}

void	init_monitor(t_table *table, t_monitor *monitor)
{
	monitor->data = table->data;
	monitor->philo = table->philo;
	monitor->print_lock = &table->print_lock;
	monitor->dead_lock = &table->dead_lock;
	monitor->data_lock = &table->data_lock;
}

int	init_table(t_table *table, int ac, char **av)
{
	int	i;

	i = 0;
	data_from_input(table, ac, av);
	table->philo = ft_calloc(sizeof(t_philo), table->data->nb_philo);
	table->fork = ft_calloc(sizeof(t_fork), table->data->nb_philo);
	while (table->philo != NULL)
	{
		table->philo[i].last_meal = ft_calloc(sizeof(size_t), 1);
		if (i == (table->data->nb_philo - 1)
			|| table->philo[i].last_meal == NULL)
			break ;
		i++;
	}
	if (table->fork == NULL || table->philo == NULL
		|| table->philo[i].last_meal == NULL)
		return (error_handler(MEM_ALLOC_MSG, table, i));
	if (init_fork(table, 0) != 0)
		return (error_handler(MTX_CREATE, table, 1));
	init_philo(table);
	return (0);
}
