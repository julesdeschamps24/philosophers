/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:41:54 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 14:38:02 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include "utils.h"

int	error_handler(char *err_msg, t_table *ptr, int size)
{
	if (err_msg != NULL)
		write(2, err_msg, ft_strlen(err_msg));
	if (ptr != NULL)
		free_table(ptr, size);
	return (1);
}
