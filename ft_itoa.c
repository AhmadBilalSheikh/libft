/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahbilal <ahbilal@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 19:00:36 by ahbilal           #+#    #+#             */
/*   Updated: 2025/06/04 16:13:34 by ahbilal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <limits.h>

static void	ft_write(char *str, long num, int len)
{
	while (len > 0)
	{
		str[len - 1] = (num % 10) + '0';
		num /= 10;
		len--;
	}
}

static int	ft_numlen(long n)
{
	int		len;

	len = 0;
	while (n != 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

char	*ft_itoa(int n)
{
	long	num;
	int		len;
	char	*str;
	int		sign;

	num = n;
	if (num == 0)
		return (ft_strdup("0"));
	sign = 1;
	if (num < 0)
		sign = -1;
	len = ft_numlen((long)num);
	if (sign == -1)
		len++;
	str = (char *)malloc((len + 1) * sizeof(char));
	if (!str)
		return (NULL);
	str[len] = '\0';
	if (sign == -1)
		num *= -1;
	ft_write(str, num, len);
	if (sign == -1)
		str[0] = '-';
	return (str);
}
