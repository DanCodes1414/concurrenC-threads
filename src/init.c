/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 08:09:48 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/23 06:51:47 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	free_simulation(t_simulation *simulation)
{
	int	i;

	i = 0;
	while (i < simulation->config->coders)
		pthread_mutex_destroy(&(simulation->coders[i++].compile_mutex));
	free(simulation->coders);
	free(simulation->dongles);
	simulation->coders = NULL;
	simulation->dongles = NULL;
	pthread_cond_destroy(&simulation->stop_condition);
	pthread_mutex_destroy(&simulation->stop_mutex);
	pthread_cond_destroy(&simulation->acquisition_condition);
	pthread_mutex_destroy(&simulation->acquisition_mutex);
	pthread_mutex_destroy(&simulation->loggerer);
	return (1);
}

static int	init_dongles(t_simulation *simulation)
{
	int	i;

	i = 0;
	while (i < simulation->config->coders)
	{
		simulation->dongles[i].id = i + 1;
		simulation->dongles[i].aquired = FALSE;
		simulation->dongles[i].release_time = (t_ms_time)0;
		i++;
	}
	return (0);
}

static int	init_coders(t_simulation *sim)
{
	int		i;
	t_coder	*coder;

	i = 0;
	while (i < sim->config->coders)
	{
		coder = &sim->coders[i];
		coder->id = i + 1;
		coder->compiles = 0;
		coder->compile_time = sim->start_ms;
		if (pthread_mutex_init(&(coder->compile_mutex), NULL))
			return (1);
		coder->queued = 0;
		coder->left = &sim->dongles[i];
		coder->right = &sim->dongles[(i + 1) % sim->config->coders];
		coder->simulation = sim;
		i++;
	}
	return (0);
}

int	init_simulation(t_simulation *simulation, t_config *config)
{
	simulation->config = config;
	simulation->coders = malloc(sizeof(t_coder) * config->coders);
	simulation->dongles = malloc(sizeof(t_dongle) * config->coders);
	simulation->start_ms = get_time_ms();
	simulation->stopped = FALSE;
	if (!simulation->coders || !simulation->dongles)
		return (free_simulation(simulation));
	if (init_dongles(simulation) || init_coders(simulation))
		return (free_simulation(simulation));
	if (pthread_mutex_init(&simulation->loggerer, NULL))
		return (free_simulation(simulation));
	if (pthread_mutex_init(&simulation->stop_mutex, NULL))
		return (free_simulation(simulation));
	if (pthread_cond_init(&simulation->stop_condition, NULL))
		return (free_simulation(simulation));
	if (pthread_mutex_init(&simulation->acquisition_mutex, NULL))
		return (free_simulation(simulation));
	if (pthread_cond_init(&simulation->acquisition_condition, NULL))
		return (free_simulation(simulation));
	return (0);
}
