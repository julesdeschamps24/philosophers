#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

int	main(int ac, char **av)
{
	t_table	table;

	if (check_arg(ac, av) == 1)
		return (1);
	init_table(&table, ac, av);
	if (table.data.end == true)
		return (1);
	diner_sim(&table);
	free_tab(&table);
	return (0);
}
