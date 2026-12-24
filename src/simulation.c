/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 08:11:45 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/23 06:41:45 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	debug(int coder_id, t_simulation *sim)
{
	if (!log_message("is watching debugs bunny", coder_id, sim))
		return (0);
	if (!sim_sleep(sim, sim->config->debug_time))
		return (0);
	return (1);
}

int	refactor(int coder_id, t_simulation *sim)
{
	if (!log_message("is refactoring", coder_id, sim))
		return (0);
	if (!sim_sleep(sim, sim->config->refactor_time))
		return (0);
	return (1);
}

int	compile(t_coder *coder, t_simulation *simulation)
{
	if (!aquire_dongles(coder, simulation))
		return (0);
	pthread_mutex_lock(&coder->compile_mutex);
	coder->compile_time = get_time_ms();
	coder->compiles++;
	pthread_mutex_unlock(&coder->compile_mutex);
	if (!log_message("is compiling", coder->id, simulation))
		return (0);
	if (!sim_sleep(simulation, simulation->config->compile_time))
		return (0);
	release_dongles(coder, simulation);
	return (1);
}

void	*coder_routine(void *arg)
{
	t_coder			*coder;
	t_simulation	*simulation;

	coder = (t_coder *)arg;
	simulation = coder->simulation;
	while (coder->compiles < simulation->config->compiles_required)
	{
		if (!compile(coder, simulation))
			return (NULL);
		if (coder->compiles < simulation->config->compiles_required)
		{
			if (!debug(coder->id, simulation))
				return (NULL);
			if (!refactor(coder->id, simulation))
				return (NULL);
		}
	}
	return (NULL);
}

int	start_simulation(t_simulation *sim)
{
	int	c;
	int	status;

	status = 0;
	c = 0;
	pthread_create(&sim->monitor, NULL, &monitor_burnout, (void *)sim);
	while (c < sim->config->coders)
	{
		if (pthread_create(
				&sim->coders[c].thread,
				NULL,
				&coder_routine,
				(void *)&sim->coders[c]))
		{
			status = 1;
			break ;
		}
		c++;
	}
	while (c > 0)
		pthread_join(sim->coders[c-- - 1].thread, NULL);
	if (!status)
		pthread_join(sim->monitor, NULL);
	return (status);
}
