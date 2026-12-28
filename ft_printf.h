/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:55:43 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/07 16:05:23 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_print_char(int c);
int	ft_print_str(char *s);
int	ft_print_percent(void);
int	ft_print_x(unsigned int nbr);
int	ft_print_x_uppercase(unsigned int nbr);
int	ft_print_p(void *ptr);
int	ft_print_unsigned_decimal(unsigned int nbr);
int	ft_print_signed_decimal(int nbr);
int	ft_print_i(int nbr);
int	ft_printf(const char *format, ...);

#endif
