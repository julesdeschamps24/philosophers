/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:43:46 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 14:39:02 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include "utils.h"
#include "message.h"

static int	check_int(char *av)
{
	int		i;
	char	*max;

	max = "2147483647";
	i = 0;
	if (ft_strlen(av) > 10)
		return (error_handler(INT_LIMIT, NULL, 0));
	if (ft_strlen(av) == 10)
	{
		while (i < 100)
		{
			if (av[i] > max[i] && (av[i] >= '0' && av[i] <= '9'))
				return (error_handler(INT_LIMIT, NULL, 0));
			if (av[i] < max[i])
				break ;
			i++;
		}
	}
	return (0);
}

static char	*cut_whitespace(char *av)
{
	int	i;

	i = 0;
	while ((av[i] == ' ' || av[i] == '\t' || av[i] == '\n' || av[i] == '\v'
			|| av[i] == '\f' || av[i] == '\r') && av[i] != '\0')
		i++;
	return (&av[i]);
}

static char	*cut_zero(char *av)
{
	int	i;

	i = 0;
	if (av[i] == '+')
		i++;
	while (av[i] == '0')
	{
		i++;
		if (av[i] == '\0')
		{
			i--;
			break ;
		}
	}
	return (&av[i]);
}

static int	check_digit(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	while (i < ac)
	{
		j = 0;
		av[i] = cut_whitespace(av[i]);
		av[i] = cut_zero(av[i]);
		if (check_int(&av[i][j]) == 1)
			return (1);
		while (av[i][j] >= '0' && av[i][j] <= '9')
			j++;
		if (((av[i][j] < '0' || av[i][j] > '9') && av[i][j] != '\0')
			|| av[i][0] == '\0')
			return (error_handler(DIGIT_ARG, NULL, 0));
		i++;
	}
	return (0);
}

int	check_arg(int ac, char **av)
{
	int	i;

	i = 0;
	if (ac != 5 && ac != 6)
	{
		write(2, USAGE_MSG, sizeof(USAGE_MSG));
		write(2, FIRST_ARG, sizeof(FIRST_ARG));
		write(2, LAST_ARG, sizeof(LAST_ARG));
		write(2, OPT_ARG, sizeof(OPT_ARG));
		return (1);
	}
	if (av[1][i] == '+')
		i++;
	while (av[1][i] == '0')
		i++;
	if (av[1][i] == '\0')
		return (error_handler(NB_PHILO, NULL, 0));
	return (check_digit(ac, av));
}
