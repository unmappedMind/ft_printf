/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helper.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhorra <hhorra@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 16:08:05 by hhorra            #+#    #+#             */
/*   Updated: 2026/11/21 16:57:59 by hhorra           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

int	ft_putchar(char c)
{
	if (write (1, &c, 1) != 1)
		return (-1);
	return (1);
}

int	ft_putstr(const char *s)
{
	int	len;

	if (s == NULL)
		return (ft_putstr("(null)"));
	len = ft_strlen(s);
	if (write(1, s, len) != len)
		return (-1);
	return (len);
}
