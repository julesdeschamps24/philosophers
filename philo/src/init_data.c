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

int	init_table(t_table *table, int ac, char **av)
{
	table->data = data_from_input(ac, av);
	table->philo = calloc(sizeof(t_philo), table->data.nb_philo);
	table->fork = calloc(sizeof(t_fork), table->data.nb_philo);
	if (table->fork == NULL || table->philo == NULL)
		return (error_handler(MEM_ALLOC_MSG, table, 1));
	return (0);
}
