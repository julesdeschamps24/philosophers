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

int	error_handler(char *err_msg, void *ptr, int floor)
{
	if (err_msg != NULL)
		write(2, err_msg, ft_strlen(err_msg));
	if (floor == 1)
		free_tab((t_table *)ptr);
	return (1);
}
