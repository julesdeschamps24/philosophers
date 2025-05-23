#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

// checker si tous les mutex sont bien initialiser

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
		return (destroy_mutex(table.fork, table.data->nb_philo, 1));
	else
	{
		if (destroy_mutex(table.fork, (table.data->nb_philo), 0) != 0)
			return (1);
	}
	free_table(&table, table.data->nb_philo);
	return (0);
}
