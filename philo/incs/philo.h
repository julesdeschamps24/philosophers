/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 10:40:31 by judescha          #+#    #+#             */
/*   Updated: 2025/05/23 05:27:26 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <errno.h>
# include <pthread.h>
# include <stdbool.h>
# include <stddef.h>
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
# define MEM_ALLOC_MSG "Error: Memory allocation failed.\n"
# define NB_PHILO "Error: Number of philosophers must be greater than 0.\n"
# define GTOD_ERR "gettimeofday error\n"
# define THR_CREATE "Error while creating threads\n"
# define THR_JOIN "Error while joining threads\n"
# define MTX_CREATE "Error during mutex initialization\n"
# define MTX_DESTROY "Error while destroying mutex\n"
# define FORK "has taken a fork\n"
# define MEAL "is eating\n"
# define SLEEP "is sleeping\n"
# define THINK "is thinking\n"
# define RIP "died\n"

typedef pthread_t		t_thr;

typedef pthread_mutex_t	t_mtx;

typedef struct s_fork
{
	t_mtx				fork;
	int					id;
}						t_fork;

typedef struct s_table_data
{
	size_t				start;
	int					nb_philo;
	int					t_die;
	int					t_eat;
	int					t_sleep;
	int					max_eat;
	bool				end;
}						t_table_data;

typedef struct s_philo
{
	size_t				last_meal;
	int					nb_meal;
	int					id;
	bool				full;
	t_fork				*right_fork;
	t_fork				*left_fork;
	t_table_data		*data;
	t_mtx				*data_lock;
	t_mtx				*print_lock;
	t_thr				philo;
}						t_philo;

typedef struct s_table
{
	t_table_data		*data;
	t_philo				*philo;
	t_fork				*fork;
	t_mtx				data_lock;
	t_mtx				print_lock;
}						t_table;

// int	destroy_mutex(t_mtx *mutex, int nb_destroy, int code);
int						destroy_mutex(t_fork *head_mutex, int nb_destroy,
							int code);
int						check_arg(int ac, char **av);
int						ft_atoi(const char *nptr);
size_t					ft_strlen(const char *str);
int						init_table(t_table *table, int ac, char **av);
int						error_handler(char *err_msg, void *ptr, int floor);
int						diner_sim(t_table *tab);
void					free_tab(t_table *tab);
int						thread_join(t_table *table, int nb_join);
int						thread_create(t_table *table);
size_t					ms_time_of_day(void);
void					ms_sleep(size_t ms);
void	*routine(void *thread);

#endif
