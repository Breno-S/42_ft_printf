/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   placeholder_bonus.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 15:42:30 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:18:33 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PLACEHOLDER_BONUS_H
# define PLACEHOLDER_BONUS_H

typedef enum e_flags
{
	SPACE = 1,
	HASHTAG = 2,
	PLUS = 4,
	MINUS = 8,
	ZERO = 16
}	t_flags;

typedef struct s_placeholder
{
	t_flags		flags;
	int			width;
	int			precision;
	char		specifier;
}	t_placeholder;

t_placeholder	*get_ph(const char *format);
int				get_ph_len(const char *format);

#endif
