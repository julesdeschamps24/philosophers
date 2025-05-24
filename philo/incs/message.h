/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   message.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:44:26 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:44:30 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESSAGE_H
# define MESSAGE_H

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

#endif
