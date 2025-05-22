#include "philo.h"
#include "pthread.h"
#include <stdio.h>
#include <stdlib.h>

static t_table_data	data_from_input(int ac, char **av)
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

static int	init_fork(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->data.nb_philo)
	{
		table->fork[i].id = i;
		if (pthread_mutex_init(&table->fork[i].fork, NULL) != 0)
			return (destroy_mutex(&table->fork[0], (i - 1), 1));
		i++;
	}
	// i = 0;
	// while (i < table->data.nb_philo)
	// {
		// printf("fork: %d\n", table->fork[i].id);
		// i++;
	// }
	return (0);
}

int	init_table(t_table *table, int ac, char **av)
{
	table->data = data_from_input(ac, av);
	table->philo = calloc(sizeof(t_philo), table->data.nb_philo);
	table->fork = calloc(sizeof(t_fork), table->data.nb_philo);
	if (table->fork == NULL || table->philo == NULL)
		return (error_handler(MEM_ALLOC_MSG, table, 1));
	if (init_fork(table) != 0)
		return (error_handler(MTX_CREATE, table, 1));
	return (0);
}
