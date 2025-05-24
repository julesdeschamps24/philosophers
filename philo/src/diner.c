/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diner.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:40:30 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:41:21 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include "utils.h"

void	print_msg(char *action, t_philo *th, bool last_death)
{
	int	time;

	pthread_mutex_lock(th->data_lock);
	time = ms_time_of_day() - th->data->start;
	pthread_mutex_unlock(th->data_lock);
	pthread_mutex_lock(th->print_lock);
	if (check_end(th) == 0)
		printf("%d %d %s", time, th->id, action);
	else if (last_death == true)
		printf("%d %d %s", time, th->id, action);
	pthread_mutex_unlock(th->print_lock);
}

int	diner_sim(t_table *table)
{
	t_monitor	m;

	init_monitor(table, &m);
	if (pthread_create(&m.thread, NULL, &monitor, &m) != 0)
		return (error_handler(THR_CREATE, NULL, 0));
	if (thread_create(table) != 0)
	{
		if (pthread_join(m.thread, NULL) != 0)
			error_handler(THR_JOIN, NULL, 0);
		return (1);
	}
	if (thread_join(table, table->data->nb_philo) != 0)
		return (1);
	if (pthread_join(m.thread, NULL) != 0)
		error_handler(THR_JOIN, NULL, 0);
	return (0);
}
