/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 21:33:22 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:46:55 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PRINT_BONUS_H
# define PRINT_BONUS_H

# include "placeholder_bonus.h"

int	print_char(char c, const t_placeholder *ph);
int	print_str(const char *str, const t_placeholder *ph);
int	print_decimal_int(long nbr, const t_placeholder *ph);
int	print_decimal_uint(long nbr, const t_placeholder *ph);
int	print_hexadecimal_int(long nbr, const t_placeholder *ph);
int	print_pointer(const void *ptr, const t_placeholder *ph);

#endif
