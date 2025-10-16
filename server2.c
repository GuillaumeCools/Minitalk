/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 00:00:00 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 15:52:41 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	configure_signals(void)
{
	signal(SIGUSR1, process_signal);
	signal(SIGUSR2, process_signal);
}

void	print_server_info(void)
{
	int		process_id;
	char	*pid_str;

	process_id = getpid();
	pid_str = ft_itoa(process_id);
	ft_putstr("PID: ");
	ft_putstr(pid_str);
	ft_putstr("\n");
	ft_putstr("Waiting for messages...\n");
	free(pid_str);
}

int	main(int argc, char **argv)
{
	(void)argv;
	if (argc != 1)
	{
		ft_putstr("Error\n");
		return (1);
	}
	print_server_info();
	configure_signals();
	while (1)
		pause();
	return (0);
}
