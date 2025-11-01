/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hexadecimal_int_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:02:53 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:49:23 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"
#include "utils_bonus.h"

static char	*get_base_str(const t_placeholder *ph)
{
	if (ph->specifier == 'x')
		return ("0123456789abcdef");
	return ("0123456789ABCDEF");
}

static int	get_nbr_length_to_print(long nbr, const t_placeholder *ph)
{
	if ((ph->precision == 0) && (nbr == 0))
		return (0);
	if (ph->precision > get_num_width(nbr, 16))
		return (ph->precision + (2 * ((ph->flags & HASHTAG) == HASHTAG)));
	else
		return (get_num_width(nbr, 16)
			+ (2 * ((ph->flags & HASHTAG) == HASHTAG)));
}

static void	print_margin(long nbr, int *count, const t_placeholder *ph)
{
	char	ch;
	int		i;
	int		nbr_final_len;

	nbr_final_len = get_nbr_length_to_print(nbr, ph);
	i = 0;
	if (ph->flags & MINUS)
		while (i++ < ph->width - nbr_final_len)
			*count += write(1, " ", 1);
	else
	{
		if ((ph->flags & ZERO) && (ph->precision == -1))
			ch = '0';
		else
			ch = ' ';
		while (i++ < ph->width - nbr_final_len)
			*count += write(1, &ch, 1);
	}
}

static void	print_padding_and_nbr(long nbr, int *count, const t_placeholder *ph)
{
	int		num_width;
	char	*base;

	base = get_base_str(ph);
	num_width = get_num_width(nbr, 16);
	if ((ph->flags & HASHTAG) && nbr)
	{
		*count += write(1, "0", 1);
		if (ph->specifier == 'x')
			*count += write(1, "x", 1);
		else
			*count += write(1, "X", 1);
	}
	while ((ph->precision) > num_width++)
		*count += write(1, "0", 1);
	if (get_nbr_length_to_print(nbr, ph))
		*count += print_nbr_base(nbr, base);
}

int	print_hexadecimal_int(long nbr, const t_placeholder *ph)
{
	int		count;

	count = 0;
	if (((ph->flags & (HASHTAG | ZERO | MINUS)) == (HASHTAG | ZERO))
		&& (ph->precision == -1))
	{
		count += write(1, "0x", 2);
		print_margin(nbr, &count, ph);
		count += print_nbr_base(nbr, get_base_str(ph));
	}
	else
	{
		if (ph->flags & MINUS)
		{
			print_padding_and_nbr(nbr, &count, ph);
			print_margin(nbr, &count, ph);
		}
		else
		{
			print_margin(nbr, &count, ph);
			print_padding_and_nbr(nbr, &count, ph);
		}
	}
	return (count);
}
