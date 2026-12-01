/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatel-gh <fatel-gh@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 14:26:40 by fatel-gh          #+#    #+#             */
/*   Updated: 2026/11/28 19:42:57 by fatel-gh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_print_conversion(char specifier, va_list arguments)
{
	if (specifier == 'c')
		return (ft_putchar(va_arg(arguments, int)));
	if (specifier == 's')
		return (ft_putstr(va_arg(arguments, char *)));
	if (specifier == 'd' || specifier == 'i')
		return (ft_putnbr(va_arg(arguments, int)));
	if (specifier == 'u')
		return (ft_putunbr(va_arg(arguments, unsigned int)));
	if (specifier == 'x')
		return (ft_puthex(va_arg(arguments, unsigned int), "0123456789abcdef"));
	if (specifier == 'X')
		return (ft_puthex(va_arg(arguments, unsigned int), "0123456789ABCDEF"));
	if (specifier == 'p')
		return (ft_putptr(va_arg(arguments, void *)));
	if (specifier == '%')
		return (ft_putchar('%'));
	if (specifier == 'a')
		return (ft_putstr("hello world"));
	return (-1);
}

static int	ft_process(const char **format, va_list arguments)
{
	if (**format == '%' && *(*format + 1))
	{
		(*format)++;
		return (ft_print_conversion(**format, arguments));
	}
	if (**format == '%')
		return (-1);
	return (ft_putchar(**format));
}

int	ft_printf(const char *format, ...)
{
	va_list	arguments;
	int		count;
	int		value;

	if (!format)
		return (-1);
	va_start(arguments, format);
	count = 0;
	while (*format)
	{
		value = ft_process(&format, arguments);
		if (value == -1)
		{
			count = -1;
			break ;
		}
		count += value;
		format++;
	}
	va_end(arguments);
	return (count);
}
