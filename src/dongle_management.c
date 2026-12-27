/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 07:59:58 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/27 10:23:58 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_bool	coder_priority(t_coder *current, t_coder *neighbour)
{
	if (neighbour->queued == FALSE)
		return (TRUE);
	if (neighbour ->left->aquired || neighbour->right->aquired)
		return (TRUE);
	if (current->simulation->config->scheduler == FIFO)
	{
		if (current->queued_time != neighbour->queued_time)
			return (current->queued_time < neighbour->queued_time);
	}
	else if (current->simulation->config->scheduler == EDF)
	{
		if (current->compile_time != neighbour->compile_time)
			return (current->compile_time < neighbour->compile_time);
	}
	return (current->id < neighbour->id);
}

t_bool	dongle_available(t_coder *c, t_simulation *sim)
{
	int			n;
	t_ms_time	now;
	t_ms_time	cd;

	n = sim->config->coders;
	now = get_time_ms();
	cd = (t_ms_time)sim->config->dongle_cooldown;
	if (c->left->id == c->right->id || c->left->aquired || c->right->aquired)
		return (FALSE);
	if (now < c->left->release_time + cd || now < c->right->release_time + cd)
		return (FALSE);
	return (coder_priority(c, &sim->coders[(c->id - 2 + n) % n])
		&& coder_priority(c, &sim->coders[c->id % n]));
}

void	wait_turn(t_coder *coder, t_simulation *sim)
{
	struct timespec	ts;
	t_ms_time		now;
	t_ms_time		end;

	now = get_time_ms();
	end = coder->left->release_time;
	if (coder->right->release_time > end)
		end = coder->right->release_time;
	end = end + (t_ms_time)sim->config->dongle_cooldown;
	if (!coder->left->aquired && !coder->right->aquired && now < end)
	{
		deadline_ms(&ts, (int)(end - now));
		pthread_cond_timedwait(
			&sim->acquisition_condition,
			&sim->acquisition_mutex,
			&ts);
	}
	else
		pthread_cond_wait(&sim->acquisition_condition, &sim->acquisition_mutex);
}

int	aquire_dongles(t_coder *coder, t_simulation *sim)
{
	pthread_mutex_lock(&sim->acquisition_mutex);
	coder->queued = TRUE;
	coder->queued_time = get_time_ms();
	while (!dongle_available(coder, sim))
	{
		if (is_stopped(sim))
		{
			coder->queued = FALSE;
			pthread_mutex_unlock(&sim->acquisition_mutex);
			return (0);
		}
		wait_turn(coder, sim);
	}
	coder->left->aquired = TRUE;
	coder->right->aquired = TRUE;
	coder->queued = FALSE;
	pthread_cond_broadcast(&sim->acquisition_condition);
	pthread_mutex_unlock(&sim->acquisition_mutex);
	return (log_message("has taken a dongle", coder->id, sim)
		&& log_message("has taken a dongle", coder->id, sim));
}

void	release_dongles(t_coder *coder, t_simulation *sim)
{
	pthread_mutex_lock(&sim->acquisition_mutex);
	coder->left->aquired = FALSE;
	coder->right->aquired = FALSE;
	coder->left->release_time = get_time_ms();
	coder->right->release_time = coder->left->release_time;
	pthread_cond_broadcast(&sim->acquisition_condition);
	pthread_mutex_unlock(&sim->acquisition_mutex);
}
