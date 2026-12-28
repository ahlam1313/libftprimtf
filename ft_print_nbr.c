/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/21 12:11:04 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/07 16:06:39 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_printf_digits(int nbr, int counter)
{
	char	c;
	int		ret;

	if (nbr >= 10)
	{
		ret = ft_printf_digits(nbr / 10, 0);
		if (ret == -1)
			return (-1);
		counter = counter + ret;
	}
	c = nbr % 10 + '0';
	ret = (int) write(1, &c, 1);
	if (ret == -1)
		return (-1);
	return (counter + ret);
}

int	ft_print_unsigned_decimal(unsigned int nbr)
{
	char	c;
	int		ret;
	int		counter;

	counter = 0;
	if (nbr >= 10)
	{
		ret = ft_print_unsigned_decimal(nbr / 10);
		if (ret == -1)
			return (-1);
		counter = counter + ret;
	}
	c = nbr % 10 + '0';
	ret = (int) write(1, &c, 1);
	if (ret == -1)
		return (-1);
	return (counter + ret);
}

int	ft_print_signed_decimal(int nbr)
{
	int		counter;

	counter = 0;
	if (nbr == -2147483648)
		return ((int)write (1, "-2147483648", 11));
	if (nbr < 0)
	{
		if (write(1, "-", 1) < 0)
			return (-1);
		nbr = -nbr;
		counter = 1;
	}
	return (ft_printf_digits(nbr, counter));
}

int	ft_print_i(int nbr)
{
	return (ft_print_signed_decimal(nbr));
}
