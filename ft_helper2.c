/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helper2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhorra <hhorra@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 16:34:27 by hhorra            #+#    #+#             */
/*   Updated: 2026/11/21 18:33:44 by hhorra           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putbase(uintptr_t n, const char *digits, uintptr_t base)
{
	int	count;
	int	ret;

	count = 0;
	if (n >= base)
	{
		ret = ft_putbase(n / base, digits, base);
		if (ret < 0)
			return (-1);
		count = ret;
	}
	ret = ft_putchar(digits[n % base]);
	if (ret < 0)
		return (-1);
	return (count + ret);
}

int	ft_putnbr(int n)
{
	int		count;
	int		ret;
	long	num;

	num = n;
	count = 0;
	if (num < 0)
	{
		count = ft_putchar ('-');
		if (count < 0)
			return (-1);
		num = -num;
	}
	ret = ft_putbase(num, "0123456789", 10);
	if (ret < 0)
		return (-1);
	return (count + ret);
}

int	ft_putunsigned(unsigned int n)
{
	return (ft_putbase(n, "0123456789", 10));
}

int	ft_puthex(uintptr_t n, char c)
{
	if (c == 'x')
		return (ft_putbase(n, "0123456789abcdef", 16));
	return (ft_putbase(n, "0123456789ABCDEF", 16));
}

int	ft_putptr(void *ptr)
{
	int	count;
	int	ret;

	if (ptr == NULL)
		return (ft_putstr("(nil)"));
	count = ft_putstr("0x");
	if (count < 0)
		return (-1);
	ret = ft_puthex((uintptr_t)ptr, 'x');
	if (ret < 0)
		return (-1);
	return (count + ret);
}
