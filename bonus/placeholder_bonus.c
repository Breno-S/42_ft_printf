/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   placeholder_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 19:39:41 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:48:13 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"
#include "utils_bonus.h"

static void	parse_flags(const char *format, t_placeholder *ph)
{
	while (*format && ft_strchr("-+ #0", *format))
	{
		if (*format == ' ')
			ph->flags |= SPACE;
		else if (*format == '#')
			ph->flags |= HASHTAG;
		else if (*format == '+')
			ph->flags |= PLUS;
		else if (*format == '-')
			ph->flags |= MINUS;
		else if (*format == '0')
			ph->flags |= ZERO;
		format++;
	}
}

t_placeholder	*get_ph(const char *format)
{
	t_placeholder	*ph;

	ph = ft_calloc(1, sizeof(*ph));
	if (!ph)
		return (NULL);
	parse_flags(format, ph);
	while (*format && ft_strchr("-+ #0", *format))
		format++;
	ph->width = ft_atoi(format);
	while (*format >= '0' && *format <= '9')
		format++;
	if (*format == '.')
		ph->precision = ft_atoi(++format);
	else
		ph->precision = -1;
	while (*format >= '0' && *format <= '9')
		format++;
	if (*format && ft_strchr("cspdiuxX%", *format))
		ph->specifier = *format;
	return (ph);
}

int	get_ph_len(const char *format)
{
	int	len;

	len = 0;
	while (format[len] && ft_strchr("-+ #0", format[len]))
		len++;
	while (format[len] && ft_strchr("0123456789", format[len]))
		len++;
	if (format[len] == '.' && format[len])
		len++;
	while (format[len] && ft_strchr("0123456789", format[len]))
		len++;
	if (format[len] && ft_strchr("cspdiuxX%", format[len]))
		len++;
	return (len);
}
