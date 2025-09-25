/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 13:24:00 by mbenchah          #+#    #+#             */
/*   Updated: 2025/04/09 13:24:00 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	finsh_philo(t_data *data)
{
	pthread_mutex_lock(&data->finish_mutex);
	data->finish = 0;
	pthread_mutex_unlock(&data->finish_mutex);
}

static int	check_eat_enough(t_data *data)
{
	int	i;
	int	num_philos;

	num_philos = 0;
	i = 0;
	while (i < data->num_philos)
	{
		pthread_mutex_lock(&data->meal_mutex);
		if (data->philos[i].num_of_meals >= data->num_must_eat)
			num_philos++;
		pthread_mutex_unlock(&data->meal_mutex);
		i++;
	}
	if (num_philos == data->num_philos)
	{
		finsh_philo(data);
		return (1);
	}
	return (0);
}

void	monitor(t_data *data)
{
	int		i;
	time_t	last_meal_time;

	while (1)
	{
		if (data->num_must_eat && check_eat_enough(data))
			return ;
		i = -1;
		while (++i < data->num_philos)
		{
			pthread_mutex_lock(&data->meal_mutex);
			last_meal_time = data->philos[i].last_meal_time;
			pthread_mutex_unlock(&data->meal_mutex);
			if (time_now() >= last_meal_time + data->time_to_die)
			{
				pthread_mutex_lock(&data->print_mutex);
				finsh_philo(data);
				printf("%lld %d died\n", time_now() - \
						data->start_time, i + 1);
				pthread_mutex_unlock(&data->print_mutex);
				return ;
			}
		}
	}
}
