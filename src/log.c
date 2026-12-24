/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 07:49:02 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/22 07:09:00 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	log_message(char *messsage, int coder_id, t_simulation *sim)
{
	pthread_mutex_lock(&(sim->loggerer));
	pthread_mutex_lock(&(sim->stop_mutex));
	if (sim->stopped == TRUE)
	{
		pthread_mutex_unlock(&(sim->stop_mutex));
		pthread_mutex_unlock(&(sim->loggerer));
		return (0);
	}
	printf("%llu %i %s\n", elapsed_time(sim->start_ms), coder_id, messsage);
	pthread_mutex_unlock(&(sim->stop_mutex));
	pthread_mutex_unlock(&(sim->loggerer));
	return (1);
}
