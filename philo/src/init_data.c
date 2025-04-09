#include "philo.h"
#include "pthread.h"
#include <stdio.h>
#include <stdlib.h>

static int	init_fork(t_table *table)
{
	int	i;

	i = 0;
	table->fork = malloc(sizeof(t_fork) * table->data.nb_philo);
	if (!table->fork)
		return (error_msg(NULL, MEM_ALLOC_MSG, 0, 0));
	while (i < table->data.nb_philo)
	{
		pthread_mutex_init(&table->fork[i].fork, NULL);
		table->fork[i].id = i;
		i++;
	}
	return (0);
}

static t_table_data	init_data(int ac, char **av)
{
	t_table_data	data;

	data.end = false;
	data.nb_philo = ft_atoi(av[1]);
	data.t_die = ft_atoi(av[2]);
	data.t_eat = ft_atoi(av[3]);
	data.t_sleep = ft_atoi(av[4]);
	if (ac == 6)
		data.max_eat = ft_atoi(av[5]);
	else
		data.max_eat = -1;
	return (data);
}

static int	init_philos(t_table *table)
{
	int	i;

	i = 0;
	table->philo = malloc(sizeof(t_philo) * table->data.nb_philo);
	if (!table->philo)
		return (error_msg(table, MEM_ALLOC_MSG, 1, 1));
	table->philo[i].left_fork = &table->fork[table->data.nb_philo - 1];
	while (i < table->data.nb_philo)
	{
		if (i > 0)
			table->philo[i].left_fork = &table->fork[i - 1];
		table->philo[i].right_fork = &table->fork[i];
		table->philo[i].data = &table->data;
		table->philo[i].nb_meal = 0;
		table->philo[i].id = (i + 1);
		table->philo[i].full = false;
		table->philo[i].data_lock = &table->data_lock;
		if (table->data.max_eat == table->philo[i].nb_meal)
			table->philo[i].full = true;
		table->philo[i].last_meal = -1;
		i++;
	}
	return (0);
}

void	init_table(t_table *table, int ac, char **av)
{
	table->data = init_data(ac, av);
	init_fork(table);
	pthread_mutex_init(&table->data_lock, NULL);
	if (table->fork != NULL)
		init_philos(table);
	else
		table->data.end = true;
}
