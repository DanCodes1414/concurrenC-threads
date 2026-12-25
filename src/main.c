/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:15:57 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/25 16:49:10 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	parse_positive_int(char *str_num)
{
	int	i;
	int	str_len;

	i = 0;
	str_len = strlen(str_num);
	while (i < str_len)
	{
		if (str_num[i] < '0' || str_num[i] > '9')
			return (-1);
		i++;
	}
	return (atoi(str_num));
}

#ifdef __linux__

int	get_max_coders(void)
{
	int		fd;
	ssize_t	bytes;
	char	buf[32];

	fd = open("/proc/sys/kernel/threads-max", O_RDONLY);
	if (fd < 0)
		return (INT_MAX);
	bytes = read(fd, buf, sizeof(buf) - 1);
	close(fd);
	if (bytes <= 0)
		return (INT_MAX);
	buf[bytes] = '\0';
	return (atoi(buf) / 2);
}

#else

int	get_max_coders(void)
{
	return (INT_MAX);
}

#endif

int	parse_args(int argc, char **argv, t_config *config)
{
	if (argc != 9)
		return (fprintf(stderr, "Error: Invalid number of arguments\n"));
	(config)->coders = parse_positive_int(argv[1]);
	if (config->coders <= 0)
		return (fprintf(stderr, "Error: %s\n", "Invalid number of coders"));
	if (config->coders > get_max_coders())
		return (fprintf(stderr, "Error: %s\n", "Too many coders"));
	(config)->burnout_time = parse_positive_int(argv[2]);
	(config)->compile_time = parse_positive_int(argv[3]);
	(config)->debug_time = parse_positive_int(argv[4]);
	(config)->refactor_time = parse_positive_int(argv[5]);
	(config)->compiles_required = parse_positive_int(argv[6]);
	(config)->dongle_cooldown = parse_positive_int(argv[7]);
	if (config->burnout_time < 0 || config->compile_time < 0
		|| config->debug_time < 0 || config->refactor_time < 0
		|| config->compiles_required < 0 || config->dongle_cooldown < 0)
		return (fprintf(stderr, "Error: %s\n", "Invalid argument(s)"));
	if (strlen(argv[8]) == 3 && !(strcmp(argv[8], "edf")))
		(config)->scheduler = EDF;
	else if (strlen(argv[8]) == 4 && !(strcmp(argv[8], "fifo")))
		(config)->scheduler = FIFO;
	else
		return (fprintf(stderr, "Error: %s\n", "Invalid scheduler type"));
	return (0);
}

int	main(int argc, char **argv)
{
	t_config		config;
	t_simulation	simulation;

	if (parse_args(argc, argv, &config))
		return (1);
	if (init_simulation(&simulation, &config))
	{
		fprintf(stderr, "Error: %s\n", "Failed to initialise simulation");
		return (1);
	}
	if (start_simulation(&simulation))
		fprintf(stderr, "Error: %s\n", "Failed to create thread or mutex");
	free_simulation(&simulation);
	return (0);
}
