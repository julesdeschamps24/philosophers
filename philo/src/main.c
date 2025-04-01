#include "philo.h"
#include <bits/types/struct_timeval.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

int	main(int ac, char **av)
{
	t_table tab;
	check_arg(ac, av);

	tab = init_table(ac, av);
	return (0);
}
