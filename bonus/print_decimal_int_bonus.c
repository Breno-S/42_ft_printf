/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_decimal_int_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:02:53 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:49:14 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"
#include "utils_bonus.h"

static int	get_nbr_length_to_print(long nbr, const t_placeholder *ph)
{
	int	additional_char;

	if ((ph->precision == 0) && (nbr == 0))
		return (0);
	additional_char = ((nbr < 0) || (ph->flags & (SPACE | PLUS)));
	if (ph->precision > get_num_width(nbr, 10))
		return (ph->precision + additional_char);
	else
		return (get_num_width(nbr, 10) + additional_char);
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
	int	num_width;

	num_width = get_num_width(nbr, 10);
	while (ph->precision > num_width++)
		*count += write(1, "0", 1);
	if (get_nbr_length_to_print(nbr, ph))
		*count += print_nbr_base(nbr, "0123456789");
}

static void	print_sign(long nbr, int *count, const t_placeholder *ph)
{
	char	sign;

	sign = '+' + 2 * (nbr < 0);
	if ((ph->flags & SPACE) && (nbr >= 0))
		sign = ' ';
	if ((ph->flags & (SPACE | PLUS)) || (nbr < 0))
		*count += write(1, &sign, 1);
}

int	print_decimal_int(long nbr, const t_placeholder *ph)
{
	int		count;

	count = 0;
	if (((ph->flags & (ZERO | MINUS)) == (ZERO)) && (ph->precision == -1))
	{
		print_sign(nbr, &count, ph);
		print_margin(nbr, &count, ph);
		count += print_nbr_base(nbr, "0123456789");
	}
	else
	{
		if (ph->flags & MINUS)
		{
			print_sign(nbr, &count, ph);
			print_padding_and_nbr(nbr, &count, ph);
			print_margin(nbr, &count, ph);
		}
		else
		{
			print_margin(nbr, &count, ph);
			print_sign(nbr, &count, ph);
			print_padding_and_nbr(nbr, &count, ph);
		}
	}
	return (count);
}
