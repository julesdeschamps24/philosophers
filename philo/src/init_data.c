#include "philo.h"
#include <stdio.h>
#include <stdlib.h>
#include "pthread.h"

static void	init_philo(t_table *tab)
{
	int i;

	i = 0;
	tab->philos = malloc(sizeof(t_philo) * tab->nb_philo);
	if (!tab->philos)
		exit_msg(tab, MEM_ALLOC_MSG, 1, 1);
	tab->philos[0].left_fork = &tab->forks[tab->nb_philo - 1];
	tab->philos[0].left_fork->id = (tab->nb_philo - 1);
	while (i < tab->nb_philo)
	{
		tab->philos[i].id = i + 1;
		if(i > 0)
		{
			tab->philos[i].left_fork = &tab->forks[i - 1];
			tab->philos[i].left_fork->id = (i - 1);
		}
		tab->philos[i].right_fork = &tab->forks[i];
		tab->philos[i].right_fork->id = i;
		tab->philos[i].max_meal = tab->max_eat;
		tab->philos[i].full = NULL;
		tab->philos[i].nb_meal = 0;
		if(tab->max_eat > 0)
			tab->philos[i].full = false;
		if(tab->max_eat == 0)
			tab->philos[i].full = true;
		i++;
	}
	// for (int j = 0; j != tab->nb_philo; j++)
	// {
			// printf("l.f %d\n", tab->philos[j].left_fork->id);
			// printf("r.f %d\n", tab->philos[j].right_fork->id);
	// }
}

static void init_fork(t_table *tab)
{
	tab->forks = malloc(sizeof(t_fork) * tab->nb_philo);
	if(!tab->forks)
		exit_msg(tab, MEM_ALLOC_MSG, 1, 0);
}

t_table	init_table(int ac, char **av)
{
	t_table	tab;

	tab.err = false;
	tab.nb_philo = ft_atoi(av[1]);
	tab.t_die = ft_atoi(av[2]);
	tab.t_eat = ft_atoi(av[3]);
	tab.t_sleep = ft_atoi(av[4]);
	if (ac == 6)
		tab.max_eat = ft_atoi(av[5]);
	else
		tab.max_eat = -1;
	tab.forks = NULL;
	tab.philos = NULL;
	init_fork(&tab);
	init_philo(&tab);
	// printf("max %d\n", tab.nb_philo);
	// printf("%d\n", tab.t_die);
	// printf("%d\n", tab.t_eat);
	// printf("%d\n", tab.t_sleep);
	// printf("%d\n", tab.max_eat);
	return (tab);
}
