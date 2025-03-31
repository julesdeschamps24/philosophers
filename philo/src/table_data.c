#include "philo.h"
#include <stdio.h>
#include <stdlib.h>

t_table	*init_table(int ac, char **av)
{
	t_table	*tab;

	tab = malloc(sizeof(t_table) * 1);
	if (!tab)
		exit_msg(tab, MEM_ALLOC_MSG, 0);
	tab->nb_philo = ft_atoi(av[1]);
	tab->t_die = ft_atoi(av[2]);
	tab->t_eat = ft_atoi(av[3]);
	tab->t_sleep = ft_atoi(av[4]);
	if (ac == 6)
		tab->max_eat = ft_atoi(av[5]);
	else
		tab->max_eat = -1;
	printf("%d\n", tab->nb_philo);
	printf("%d\n", tab->t_die);
	printf("%d\n", tab->t_eat);
	printf("%d\n", tab->t_sleep);
	printf("%d\n", tab->max_eat);
	return (tab);
}
