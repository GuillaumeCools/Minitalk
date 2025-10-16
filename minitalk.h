/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/08 15:33:04 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 15:52:03 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>

extern volatile sig_atomic_t	g_signal_received;

int								ft_atoi(const char *str);
void							ft_putstr(char *str);
char							*ft_itoa(int n);
void							handle_ack(int sig);
void							send_pid_to_server(int target_pid);
void							transmit_character(int target_pid,
									unsigned char byte);
void							transmit_string(int receiver, char *text);
void							send_all_args(int dest_pid, char **args,
									int argc);
void							process_signal(int sig_type);
void							configure_signals(void);

#endif
