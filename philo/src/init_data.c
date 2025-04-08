#include "philo.h"
#include "pthread.h"
#include <stdio.h>
#include <stdlib.h>

static void	init_philo(t_table *tab)
{
	int	i;

	i = 0;
	tab->philos = malloc(sizeof(t_philo) * tab->nb_philo);
	if (!tab->philos)
	{
		error_msg(tab, MEM_ALLOC_MSG, 1, 1);
		return ;
	}
	tab->philos[0].left_fork = &tab->forks[tab->nb_philo - 1];
	// printf("l.f: %d\n", tab->philos[0].left_fork->id);
	while (i < tab->nb_philo)
	{
		tab->philos[i].id = i + 1;
		if (i > 0)
		{
			tab->philos[i].left_fork = &tab->forks[i - 1];
			// printf("l.f: %d\n", tab->philos[i].left_fork->id);
		}
		tab->philos[i].right_fork = &tab->forks[i];
		// printf("r.f: %d\n", tab->philos[i].right_fork->id);
		tab->philos[i].full = NULL;
		tab->philos[i].nb_meal = 0;
		if (tab->max_eat > 0)
			tab->philos[i].full = false;
		if (tab->max_eat == 0)
			tab->philos[i].full = true;
		i++;
	}
	// for (int j = 0; j != tab->nb_philo; j++)
	// {
	// printf("l.f %d\n", tab->philos[j].left_fork->id);
	// printf("r.f %d\n", tab->philos[j].right_fork->id);
	// }
}

static void	init_fork(t_table *tab)
{
	int	i;

	i = 0;
	tab->forks = malloc(sizeof(t_fork) * tab->nb_philo);
	if (!tab->forks)
	{
		error_msg(tab, MEM_ALLOC_MSG, 1, 0);
		return ;
	}
	while (i < tab->nb_philo)
	{
		pthread_mutex_init(&tab->forks[i].fork, NULL);
		tab->forks[i].id = i;
		i++;
	}
}

t_table_data *_init_data(int ac, char **av)
{
	t_table_data data;

	data.end = false;
	data.nb_philo = ft_atoi(av[1]);
	data.t_die = ft_atoi(av[2]);
	data.t_eat = ft_atoi(av[3]);
	data.t_sleep = ft_atoi(av[4]);
	if (ac == 6)
		tab.max_eat = ft_atoi(av[5]);
	else
		tab.max_eat = -1;
	return (&data);
}

t_table init_table(int ac, char **av)
{
	t_table table;
	table.data = init_data(ac, av);
}

// t_table	init_table(int ac, char **av)
// {
	// t_table	tab;
// 
	// tab.end = false;
	// tab.nb_philo = ft_atoi(av[1]);
	// tab.t_die = ft_atoi(av[2]);
	// tab.t_eat = ft_atoi(av[3]);
	// tab.t_sleep = ft_atoi(av[4]);
	// if (ac == 6)
		// tab.max_eat = ft_atoi(av[5]);
	// else
		// tab.max_eat = -1;
	// tab.forks = NULL;
	// tab.philos = NULL;
	// init_fork(&tab);
	// if (tab.end == true)
		// return (tab);
	// init_philo(&tab);
	// printf("max %d\n", tab.nb_philo);
	// printf("%d\n", tab.t_die);
	// printf("%d\n", tab.t_eat);
	// printf("%d\n", tab.t_sleep);
	// printf("%d\n", tab.max_eat);
	// return (tab);
// }
