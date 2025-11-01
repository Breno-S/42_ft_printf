/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_str_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:16:26 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:49:34 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"

static int	get_str_length_to_print(const char *str, const t_placeholder *ph)
{
	if (!str)
	{
		if ((ph->precision > -1) && (ph->precision < 6))
			return (0);
		return (6);
	}
	if (ph->precision == -1)
		return (ft_strlen(str));
	if (ph->precision == 0)
		return (0);
	if (ft_strlen(str) < (size_t)ph->precision)
		return (ft_strlen(str));
	else
		return (ph->precision);
}

int	print_str(const char *str, const t_placeholder *ph)
{
	int		count;
	int		str_final_len;
	int		i;
	char	*final_str;

	final_str = (char *)str;
	if (!str)
		final_str = "(null)";
	i = 0;
	count = 0;
	str_final_len = get_str_length_to_print(str, ph);
	if (ph->flags & MINUS)
	{
		count += write(1, final_str, str_final_len);
		while (i++ < ph->width - str_final_len)
			count += write(1, " ", 1);
	}
	else
	{
		while (i++ < ph->width - str_final_len)
			count += write(1, " ", 1);
		count += write(1, final_str, str_final_len);
	}
	return (count);
}
