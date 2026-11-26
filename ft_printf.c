/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhorra <hhorra@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 16:24:32 by hhorra            #+#    #+#             */
/*   Updated: 2026/11/25 17:41:29 by hhorra           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_is_conversion(const char *a)
{
	if (*a == 'c' || *a == 's' || *a == 'p' || *a == 'd' || *a == 'i'
		|| *a == 'u' || *a == 'x' || *a == 'X' || *a == '%')
		return (1);
	return (0);
}

static int	ft_dispatch(char c, va_list *ap)
{
	if (c == '%')
		return (ft_putchar('%'));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*ap, int)));
	if (c == 'c')
		return (ft_putchar(va_arg(*ap, int)));
	if (c == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	if (c == 'x' || c == 'X')
		return (ft_puthex(va_arg(*ap, unsigned int), c));
	if (c == 'u')
		return (ft_putunsigned(va_arg(*ap, unsigned int)));
	if (c == 'p')
		return (ft_putptr(va_arg(*ap, void *)));
	return (0);
}

static int	ft_parse(const char *format, va_list *ap)
{
	int	i;
	int	count;
	int	ret;

	i = 0;
	count = 0;
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1] == '\0')
			return (-1);
		if (format[i] == '%' && ft_is_conversion(&format[i + 1]) == 1)
		{
			ret = ft_dispatch(format[i + 1], ap);
			i = i + 2;
		}
		else
		{
			ret = ft_putchar(format[i]);
			i++;
		}
		if (ret < 0)
			return (-1);
		count += ret;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		ret;

	if (format == NULL)
		return (-1);
	va_start (ap, format);
	ret = ft_parse(format, &ap);
	va_end (ap);
	return (ret);
}
