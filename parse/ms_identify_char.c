/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_identify_char.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 18:23:23 by sipyeon           #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 17:46:25 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/23 17:48:47 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "ms_parse.h"

int	ms_is_lower(int c)
{
	return ('a' <= c && c <= 'z');
}

int	ms_is_upper(int c)
{
	return ('A' <= c && c <= 'Z');
}

int	ms_is_num(int c)
{
	return ('0' <= c && c <= '9');
}

int	ms_is_quote(char c)
{
	return (c == '\'' || c == '\"');
}
