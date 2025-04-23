/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_env_tool.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 15:40:14 by seungsch          #+#    #+#             */
<<<<<<< Updated upstream
/*   Updated: 2025/04/23 18:21:55 by sipyeon          ###   ########.fr       */
=======
/*   Updated: 2025/04/22 21:23:26 by seungsch         ###   ########.fr       */
>>>>>>> Stashed changes
/*                                                                            */
/* ************************************************************************** */

#include "ms_env.h"

void	case_handling(t_hash_list *list, t_hash_node *prev, t_hash_node *cur)
{
	if (prev == NULL && cur->next == NULL)
	{
		list->head = NULL;
		list->tail = NULL;
	}
	else if (prev == NULL)
		list->head = cur->next;
	else if (cur->next == NULL)
		list->tail = prev;
	else
		prev->next = cur->next;
	free(cur);
}

void	add_path(t_hash *hash, char *path)
{
	char	**parse_path;

	if (ft_strchr(path, '=') != 0)
	{
		parse_path = ft_split(path, '=');
		list_add_back(&(hash->hash_table[get_index(parse_path[0])]),
			get_new_node(parse_path[0], parse_path[1]));
		hash->size++;
		free(parse_path);
	}
}
char	*get_path(t_hash *hash, char *key)
{
	t_hash_list *list;
	t_hash_node *cur;
	
	if (key == NULL)
		return ("");
	list = &hash->hash_table[get_index(key)];
	cur = list->head;
	while (cur != NULL)
	{
		if (ms_strcmp(cur->key, key) == 0)
			return (cur->value);
		cur = cur->next;
	}
	return ("");
}

void	set_path(t_hash *hash, char *key, char *value)
{
	t_hash_list *list;
	t_hash_node *cur;
	char		*tmp_value;
	
	if (key == NULL)
		return ;
	list = &hash->hash_table[get_index(key)];
	cur = list->head;
	while (cur != NULL)
	{
		if (ms_strcmp(cur->key, key) == 0)
		{
			tmp_value = cur->value;
			cur->value = ft_strdup(value);
			free(tmp_value);
			return ;
		}
		cur = cur->next;
	}
	list_add_back(list, get_new_node(key, value));
}

void	del_path(t_hash *hash, char *key)
{
	t_hash_list *list;
	t_hash_node *prev;
	t_hash_node *cur;
	
	if (key == NULL)
		return ;
	list = &hash->hash_table[get_index(key)];
	cur = list->head;
	prev = NULL;
	while (cur != NULL)
	{
		if (ms_strcmp(cur->key, key) == 0)
		{
			free(cur->key);
			free(cur->value);
			case_handling(list, prev, cur);
			return ;
		} 
		prev = cur;
		cur = cur->next;
	}
}
