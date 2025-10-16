/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: guillaumecools <guillaumecools@student.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 13:48:52 by gcools            #+#    #+#             */
/*   Updated: 2025/10/04 15:52:48 by guillaumeco      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static int	ft_intlen(int n)
{
	int	i;

	i = 0;
	if (n == 0)
		return (1);
	if (n < 0)
		i++;
	while (n != 0)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

static void	ft_fill_str(char *final, long long_num, int len)
{
	while (long_num > 0)
	{
		final[len--] = '0' + (long_num % 10);
		long_num = long_num / 10;
	}
}

char	*ft_itoa(int n)
{
	int		len;
	char	*final;
	long	long_num;

	len = ft_intlen(n);
	final = (char *)malloc(sizeof(char) * len + 1);
	if (!final)
		return (NULL);
	if (n == 0)
		final[0] = '0';
	long_num = n;
	final[len--] = '\0';
	if (long_num < 0)
	{
		final[0] = '-';
		long_num = -long_num;
	}
	ft_fill_str(final, long_num, len);
	return (final);
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

void	ft_putstr(char *str)
{
	write(1, str, ft_strlen(str));
}
