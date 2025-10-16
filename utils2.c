/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 12:27:12 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 15:52:54 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static int	ft_check(unsigned long long final, unsigned long long final_temp,
					int compt)
{
	if (final < final_temp && compt == -1)
		return (0);
	if (final < final_temp)
		return (-1);
	return (0);
}

static void	ft_skip_spaces(const char *str, int *i)
{
	while ((str[*i] >= '\t' && str[*i] <= '\r') || str[*i] == ' ')
		(*i)++;
}

static int	ft_get_sign(const char *str, int *i)
{
	int	compt;

	compt = 1;
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			compt = compt * -1;
		(*i)++;
	}
	return (compt);
}

int	ft_atoi(const char *str)
{
	int					i;
	int					compt;
	unsigned long long	final;
	unsigned long long	final_temp;

	i = 0;
	final = 0;
	ft_skip_spaces(str, &i);
	compt = ft_get_sign(str, &i);
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		final_temp = final;
		final = (final * 10) + (str[i] - 48);
		if (final < final_temp)
			return (ft_check(final, final_temp, compt));
		i++;
	}
	return (final * compt);
}
