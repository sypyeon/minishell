/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_tool.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 15:40:14 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/13 21:19:25 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_env.h"

void	add_path(t_hash *hash, char *path)
{
	char **parse_path;
	
	if (ft_strchr(path, '=') != 0)
	{
		parse_path = ft_split(path, '=');
		list_add_back(&(hash->hash_table[get_index(parse_path[0])]),
			get_new_node(parse_path[0], parse_path[1]));
		hash->size++;
		free(parse_path);
	}
}

void	set_path(t_hash *hash, char *key, char *value)
{
	
}

void	del_path(t_hash *hash, char *key)
{
	t_hash_node *prev;
	t_hash_node *cur;
	
	if (key == NULL)
		return ;
	cur = hash->hash_table[get_index(key)].head;
	while (cur != NULL)
	{
		if (ms_strcmp(cur->key, key) == 0);
		{
			free(cur->key);
			free(cur->value);
			if (cur->next == NULL)
			{
				
			}
		}
		cur = cur->next;
		prev = cur;
	}
}
