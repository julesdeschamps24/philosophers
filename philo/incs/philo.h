/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 10:40:31 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:44:44 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <bits/types/struct_timeval.h>
# include <errno.h>
# include <pthread.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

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
	int					full;
	int					nb_philo;
	int					t_die;
	int					t_eat;
	int					t_sleep;
	int					max_eat;
	bool				end;
}						t_table_data;

typedef struct s_philo
{
	size_t				*last_meal;
	int					nb_meal;
	int					id;
	t_fork				*right_fork;
	t_fork				*left_fork;
	t_table_data		*data;
	t_mtx				*data_lock;
	t_mtx				*print_lock;
	t_mtx				*dead_lock;
	t_thr				philo;
}						t_philo;

typedef struct s_monitor
{
	t_thr				thread;
	t_table_data		*data;
	t_philo				*philo;
	t_mtx				*data_lock;
	t_mtx				*print_lock;
	t_mtx				*dead_lock;
}						t_monitor;

typedef struct s_table
{
	t_table_data		*data;
	t_philo				*philo;
	t_fork				*fork;
	t_mtx				data_lock;
	t_mtx				print_lock;
	t_mtx				dead_lock;
}						t_table;

int						destroy_mutex(t_fork *head_mutex, int nb_destroy,
							int code);
int						check_arg(int ac, char **av);
int						init_table(t_table *table, int ac, char **av);
int						error_handler(char *err_msg, t_table *ptr, int size);
int						diner_sim(t_table *tab);
void					free_table(t_table *table, int size);
int						thread_join(t_table *table, int nb_join);
int						thread_create(t_table *table);
void					*diner(void *thread);
void					meal_time(t_philo *th, t_fork *big, t_fork *small);
void					sleep_time(t_philo *th);
void					thinking_about_good_old_time(t_philo *th);
void					*monitor(void *m_ptr);
void					init_monitor(t_table *table, t_monitor *monitor);
// void					print_msg(char *action, t_philo *th);
void					print_msg(char *action, t_philo *th, bool last_death);
int						check_end(t_philo *th);

#endif
