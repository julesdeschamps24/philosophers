/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 10:40:31 by judescha          #+#    #+#             */
/*   Updated: 2025/03/28 13:01:48 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>

# define USAGE_MSG "Wrong arguments\nusage: ./philo\n"
# define FIRST_ARG "number of philosophers | "
# define LAST_ARG "time to die | time to eat | time to sleep\n"
# define OPT_ARG "optional: number of times each philosopher must eat\n"
# define DIGIT_ARG "Error: Only positive digits are accepted as arguments\n"
# define INT_LIMIT "Error: Only values equal to or less than INT_MAX\n"

typedef pthread_t		t_thr;

typedef pthread_mutex_t	t_mtx;

typedef struct s_table
{
	int					nb_philo;
	int					t_die;
	int					t_eat;
	int					t_sleep;
	int max_eat; // if neg val
}						t_table;

void					check_arg(int ac, char **av);
int						ft_atoi(const char *nptr);
size_t					ft_strlen(const char *str);

#endif
