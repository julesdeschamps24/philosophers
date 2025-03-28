#include "philo.h"
#include <stdio.h>
#include <unistd.h>

static void	check_int(char *av)
{
	int		i;
	char	*max;

	max = "2147483647";
	i = 0;
	if (ft_strlen(av) > 10)
	{
		write(2, INT_LIMIT, sizeof(INT_LIMIT));
		exit(1);
	}
	if (ft_strlen(av) == 10)
	{
		while (i < 10)
		{
			if (av[i] > max[i])
			{
				write(2, INT_LIMIT, sizeof(INT_LIMIT));
				exit(1);
			}
			if (av[i] < max[i])
				break ;
			i++;
		}
	}
}

static void	check_digit(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	while (i < ac)
	{
		j = 0;
		while (av[i][j] >= '0' && av[i][j] <= '9')
			j++;
		if ((av[i][j] < '0' || av[i][j] > '9') && av[i][j] != '\0')
		{
			write(2, DIGIT_ARG, sizeof(DIGIT_ARG));
			exit(1);
		}
		check_int(av[i]);
		i++;
	}
}

void	check_arg(int ac, char **av)
{
	if (ac != 5 && ac != 6)
	{
		write(2, USAGE_MSG, sizeof(USAGE_MSG));
		write(2, FIRST_ARG, sizeof(FIRST_ARG));
		write(2, LAST_ARG, sizeof(LAST_ARG));
		write(2, OPT_ARG, sizeof(OPT_ARG));
		exit(1);
	}
	check_digit(ac, av);
}
