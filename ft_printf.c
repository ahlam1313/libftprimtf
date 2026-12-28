/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 23:33:24 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/07 16:17:11 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_handle_specifier(char spec, va_list args)
{
	if (spec == 'c')
		return (ft_print_char(va_arg(args, int)));
	if (spec == 's')
		return (ft_print_str(va_arg(args, char *)));
	if (spec == 'p')
		return (ft_print_p(va_arg(args, void *)));
	if (spec == 'd')
		return (ft_print_signed_decimal(va_arg(args, int)));
	if (spec == 'i')
		return (ft_print_i(va_arg(args, int)));
	if (spec == 'u')
		return (ft_print_unsigned_decimal(va_arg(args, unsigned int)));
	if (spec == 'x')
		return (ft_print_x(va_arg(args, unsigned int)));
	if (spec == 'X')
		return (ft_print_x_uppercase(va_arg(args, unsigned int)));
	if (spec == '%')
		return (ft_print_percent());
	return (-1);
}

int	ft_printf(const char *format, ...)
{
	va_list		args;
	int			total;
	int			counter;
	int			ret;

	va_start(args, format);
	total = 0;
	counter = 0;
	while (format[counter])
	{
		if (format[counter] == '%')
		{
			counter ++;
			if (format[counter] == '\0')
				return (va_end(args), -1);
			ret = ft_handle_specifier(format[counter], args);
		}
		else
			ret = ft_print_char(format[counter]);
		if (ret == -1)
			return (va_end(args), -1);
		total = total + ret;
		counter++;
	}
	return (va_end(args), total);
}
