/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_identify_char.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/18 18:23:23 by sipyeon           #+#    #+#             */
/*   Updated: 2025/04/18 18:35:41 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"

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
