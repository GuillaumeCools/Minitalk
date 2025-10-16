/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/08 14:52:47 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 15:52:19 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_signal_received = 0;

void	handle_ack(int sig)
{
	(void)sig;
	g_signal_received = 1;
}

void	wait_for_ack(void)
{
	int	timeout;

	timeout = 0;
	while (!g_signal_received && timeout < 10000)
	{
		usleep(10);
		timeout++;
	}
	if (!g_signal_received)
	{
		ft_putstr("Error: Server not responding\n");
		exit(1);
	}
}

void	send_bit(int target_pid, int bit)
{
	g_signal_received = 0;
	if (bit == 1)
		kill(target_pid, SIGUSR1);
	else
		kill(target_pid, SIGUSR2);
	wait_for_ack();
}

void	send_pid_to_server(int target_pid)
{
	int	client_pid;
	int	shift;

	client_pid = getpid();
	shift = 0;
	while (shift < 32)
	{
		if ((client_pid >> shift) & 1)
			kill(target_pid, SIGUSR1);
		else
			kill(target_pid, SIGUSR2);
		usleep(1000);
		shift++;
	}
}

void	transmit_character(int target_pid, unsigned char byte)
{
	int				shift;
	unsigned char	current_bit;

	shift = 0;
	while (shift < 8)
	{
		current_bit = (byte >> shift) & 1;
		send_bit(target_pid, current_bit);
		shift++;
	}
}
