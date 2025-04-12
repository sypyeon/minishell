/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_hash_init.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seungsch <seungsch@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 14:34:40 by seungsch          #+#    #+#             */
/*   Updated: 2025/04/12 17:17:19 by seungsch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ms_hash.h"

int	get_index(char *key)
{
	int code;

	code = 0;
	while (*key)
	{
		code += (*key * HASH_POW);
		code %= HASH_SIZE;
		key++;
	}
	return (code);
}

t_hash_node	*get_new_node(char *key, char *value)
{
	t_hash_node *new_node;

	new_node = (t_hash_node *)ft_calloc(sizeof(t_hash_node), 1);
	new_node->key = key;
	new_node->value = value;
	return (new_node);
}

void	list_add_back(t_hash_list *hash_list, t_hash_node *new_node)
{
	if (hash_list->head == NULL)
	{
		hash_list->head = new_node;
		hash_list->tail = new_node;
	}
	else
	{
		hash_list->tail->next = new_node;
		hash_list->tail = new_node;
	}
}
#include <stdio.h>

void	init_hash(char **env, t_hash *hash)
{
	char	**parse_env;
	int		i;

	i = 0;
	ft_bzero(hash, sizeof(t_hash));
	while (env[i])
	{
		parse_env = ft_split(env[i], '=');
		list_add_back(&(hash->hash_table[get_index(parse_env[0])]), get_new_node(parse_env[0], parse_env[1]));
		free(parse_env); 
		i++;
	}
}


int	main(int ac, char **av, char **env)
{
	(void)ac;
	(void)av;
	
	t_hash hash;
	t_hash_node *cur;
	char		**env;
	
	init_hash(env, &hash);
	env = change_hash(hash);
	// for (int i = 0; i < HASH_SIZE; i++)
	// {
	// 	if (hash.hash_table[i].head != NULL)
	// 	{
	// 		cur = hash.hash_table[i].head;
	// 		while (cur != NULL)
	// 		{
	// 			j++;
	// 			cur = cur->next;
	// 		}
	// 		printf("hash in %d\n", j);
	// 		j = 0;
	// 	}
	// }
}