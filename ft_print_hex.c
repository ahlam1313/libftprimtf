/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 23:33:34 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/07 15:41:59 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_print_hex_unit(unsigned long nbr, char *base)
{
	int	counter;
	int	ret;

	counter = 0;
	if (nbr >= 16)
	{
		ret = ft_print_hex_unit(nbr / 16, base);
		if (ret == -1)
		{
			return (-1);
		}
		counter = counter + ret;
	}
	ret = (int) write(1, &base[nbr % 16], 1);
	if (ret == -1)
	{
		return (-1);
	}
	return (counter + ret);
}

int	ft_print_x(unsigned int nbr)
{
	return (ft_print_hex_unit(nbr, "0123456789abcdef"));
}

int	ft_print_x_uppercase(unsigned int nbr)
{
	return (ft_print_hex_unit(nbr, "0123456789ABCDEF"));
}

int	ft_print_p(void *ptr)
{
	int	counter;
	int	ret;

	if (ptr == NULL)
	{
		ret = (int) write(1, "(nil)", 5);
		if (ret == -1)
		{
			return (-1);
		}
		return (ret);
	}
	counter = 0;
	ret = (int) write(1, "0x", 2);
	if (ret == -1)
	{
		return (-1);
	}
	counter = counter + ret;
	ret = ft_print_hex_unit((unsigned long)ptr, "0123456789abcdef");
	if (ret == -1)
	{
		return (-1);
	}
	return (counter + ret);
}
