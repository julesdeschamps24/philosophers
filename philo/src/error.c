#include "philo.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void	free_table(t_table *table, int floor)
{
	if (floor > 0)
		free(table->fork);
	if (floor > 1)
		free(table->philo);
	table->data.end = true;
}

int error_msg(void *ptr, char *msg, int floor, int under_floor)
{
	t_table	*tab;

	write(2, msg, ft_strlen(msg));
	if (floor == 1)
	{
		tab = (t_table *)ptr;
		free_table(tab, under_floor);
	}
	return (1);
}
