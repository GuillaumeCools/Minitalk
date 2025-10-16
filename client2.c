/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 00:00:00 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 15:52:26 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	transmit_string(int receiver, char *text)
{
	while (*text)
	{
		transmit_character(receiver, *text);
		text++;
	}
}

void	send_all_args(int dest_pid, char **args, int argc)
{
	int	arg_index;

	arg_index = 2;
	while (arg_index < argc)
	{
		transmit_string(dest_pid, args[arg_index]);
		if (arg_index < argc - 1)
			transmit_character(dest_pid, ' ');
		arg_index++;
	}
	transmit_character(dest_pid, '\n');
}

int	validate_pid(char *pid_str)
{
	int	pid;

	pid = ft_atoi(pid_str);
	if (pid <= 0)
	{
		ft_putstr("Error, the PID has to be over 0\n");
		return (0);
	}
	return (pid);
}

int	main(int argc, char **argv)
{
	int	dest_pid;

	if (argc < 3)
	{
		ft_putstr("Error: Usage: ./client [PID] [message...]\n");
		return (0);
	}
	dest_pid = validate_pid(argv[1]);
	if (dest_pid == 0)
		return (1);
	signal(SIGUSR1, handle_ack);
	signal(SIGUSR2, handle_ack);
	send_pid_to_server(dest_pid);
	usleep(1000);
	send_all_args(dest_pid, argv, argc);
	ft_putstr("Message sent successfully!\n");
	return (0);
}
