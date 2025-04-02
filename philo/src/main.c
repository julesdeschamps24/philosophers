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
	t_table	tab;

	if (check_arg(ac, av) == 1)
		return (1);
	tab = init_table(ac, av);
	if (tab.end == true)
		return (1);
	diner_sim(&tab);
	free_tab(&tab);
	return (0);
}
