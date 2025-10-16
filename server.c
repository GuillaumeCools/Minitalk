/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/08 14:47:13 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 16:03:28 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_signal_received = 0;

void	handle_pid_reception(int bit_value, int *temp_pid, int *position)
{
	*temp_pid = *temp_pid | (bit_value << *position);
	(*position)++;
	if (*position >= 32)
	{
		g_signal_received = *temp_pid;
		*position = 0;
		*temp_pid = 0;
	}
}

void	handle_char_reception(int bit_value, int *position,
		unsigned char *current_char)
{
	*current_char = *current_char | (bit_value << *position);
	(*position)++;
	if (*position >= 8)
	{
		write(1, current_char, 1);
		*current_char = 0;
		*position = 0;
	}
}

void	check_end_of_message(unsigned char last_char, int *receiving_pid)
{
	if (last_char == '\n')
	{
		g_signal_received = 0;
		*receiving_pid = 1;
	}
}

void	process_signal(int sig_type)
{
	static unsigned char	current_char;
	static int				position;
	static int				receiving_pid = 1;
	static int				temp_pid;
	int						bit_value;

	bit_value = 0;
	if (sig_type == SIGUSR1)
		bit_value = 1;
	if (receiving_pid)
	{
		handle_pid_reception(bit_value, &temp_pid, &position);
		if (position == 0)
			receiving_pid = 0;
		return ;
	}
	handle_char_reception(bit_value, &position, &current_char);
	if (g_signal_received != 0)
		kill(g_signal_received, SIGUSR1);
	if (position == 0)
		check_end_of_message(current_char, &receiving_pid);
}
