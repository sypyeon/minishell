/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_hash_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 18:30:33 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/12 19:03:06 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_hash.h"

static char *makeEnvString(char *s1, char *s2)
{
	char *envStr;
	int s1_len;
	int s2_len;

	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	envStr = (char *)ft_calloc(s1_len + s2_len + 2, sizeof(char));
	ft_memcpy(envStr, s1, s1_len);
	ft_memcpy((envStr + s1_len), "=", 1);
	ft_memcpy((envStr + s1_len + 1), s2, s2_len);
	return (envStr);
}

char	**change_hash(t_hash hash)
{
	char	**env;
	t_hash_node	*cur;
	int		i;
	int		j;
	
	i = 0;
	j = 0;
	env = (char **)ft_calloc(hash.size + 1, sizeof(char *));
	if (env == NULL)
		return (NULL);
	while (i < HASH_SIZE)
	{
		cur = hash.hash_table[i].head;
		while (cur != NULL)
		{
			env[j] = makeEnvString(cur->key, cur->value);
			j++;
			cur = cur->next;
		}
		i++;
	}
	return (env);
}