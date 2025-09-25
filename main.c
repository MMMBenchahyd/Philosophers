/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 23:09:14 by mbenchah          #+#    #+#             */
/*   Updated: 2025/04/16 14:46:04 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_join_threads(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philos)
	{
		if (pthread_join(data->philos[i].philos_thread, NULL))
			return (print_error("Failed to join philo thread"));
		i++;
	}
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (init_data(&data, ac, av))
		return (0);
	initialize_philosophers(&data);
	if (initialize_mutex(&data))
		return (ft_destroy(&data));
	if (create_philos(&data))
		return (ft_destroy(&data));
	monitor(&data);
	ft_join_threads(&data);
	ft_destroy(&data);
	return (0);
}
