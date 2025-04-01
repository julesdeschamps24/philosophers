#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

int	main(int ac, char **av)
{
	t_table tab;
	check_arg(ac, av);

	tab = init_table(ac, av);
	if(tab.err == true)
		return (1);
	diner_sim(&tab);
	free_tab(&tab);
	return (0);
}
