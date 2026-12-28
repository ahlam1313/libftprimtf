/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_css.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:16:22 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/06 23:39:50 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_char(int c)
{
	unsigned char	x;

	x = (unsigned char)c;
	return ((int) write(1, &x, 1));
}

int	ft_print_str(char *s)
{
	int	counter;
	int	ret;

	if (s == NULL)
	{
		return ((int)write(1, "(null)", 6));
	}
	counter = 0;
	while (s[counter])
	{
		ret = (int)write(1, &s[counter], 1);
		if (ret < 0)
			return (ret);
		counter ++;
	}
	return (counter);
}

int	ft_print_percent(void)
{
	return ((int) write(1, "%", 1));
}
