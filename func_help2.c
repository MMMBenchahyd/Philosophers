/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   func_help2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 23:10:37 by mbenchah          #+#    #+#             */
/*   Updated: 2025/04/16 15:07:58 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_destroy(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->num_philos)
		if (pthread_mutex_destroy(&data->forks[i]))
			print_error("Failed to destroy mutex fork");
	if (pthread_mutex_destroy(&data->print_mutex))
		print_error("Failed to destroy mutex print_mutex");
	if (pthread_mutex_destroy(&data->meal_mutex))
		print_error("Failed to destroy mutex meal_mutex");
	if (pthread_mutex_destroy(&data->finish_mutex))
		print_error("Failed to destroy mutex finish_mutex");
	return (0);
}

int	print_error(char *str)
{
	printf("%s\n", str);
	return (1);
}

void	ft_print(char *msg, t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	if (!check_finish(philo))
		return ;
	pthread_mutex_lock(&data->print_mutex);
	if (!check_finish(philo))
	{
		pthread_mutex_unlock(&data->print_mutex);
		return ;
	}
	printf("%lld %d %s\n", time_now() - data->start_time, \
			philo->id + 1, msg);
	pthread_mutex_unlock(&data->print_mutex);
}

void	ft_sleep(time_t ms, t_philo *philo)
{
	time_t	start;

	start = time_now();
	while (time_now() < start + ms)
	{
		if (!check_finish(philo))
			return ;
		usleep(500);
	}
}

int	check_finish(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&data->finish_mutex);
	if (!philo->data->finish)
	{
		pthread_mutex_unlock(&data->finish_mutex);
		return (0);
	}
	pthread_mutex_unlock(&data->finish_mutex);
	return (1);
}
