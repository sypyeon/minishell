/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sipyeon <sipyeon@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 21:52:39 by sipyeon           #+#    #+#             */
/*   Updated: 2025/03/22 23:42:14 by sipyeon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ms_strcmp(char *str, char *cmp)
{
	int	i;

	i = 0;
	while (str[i] && cmp[i])
	{
		if (str[i] != cmp[i])
			return (str[i] - cmp[i]);
		i++;
	}
	return (str[i] - cmp[i]);
}

char	*ms_strdup(char const *src, size_t size)
{
	size_t		i;
	char		*dup;

	dup = (char *)malloc(sizeof(char) * (size + 1));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < size)
	{
		dup[i] = src[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

int	ms_arg_count(char const *s)
{
	int	i;
	int	ac;

	i = 0;
	ac = 0;
	if (s[0] != ' ' || s[0] != '\t')
		ac++;
	while (s[i])
	{
		if (s[i] == '\'' || s[i] == '\"')
		{
			i++;
			while ((s[i] != '\'' || s[i] != '\"') && s[i])
				i++;
			ac++;
		}
		if (s[i - 1] == ' ' && (s[i] != ' ' || s[i] != '\t'))
			ac++;
		else if (s[i - 1] == '\t' && (s[i] != ' ' || s[i] != '\t'))
			ac++;
		i++;
	}
	return (ac);
}

char	*ms_get_quote_arg(char *str, char c, int *i)
{
	int	idx;

	idx = 0;
	while (str[idx] && str[idx] != c)
		idx++;
	*i += idx;
	return (ms_strdup(str, idx));
}

char	*ms_get_arg(char *str, int *i)
{
	int	idx;

	idx = 0;
	while (str[idx] && (str[idx] != ' ' || str[idx] == '\t'))
		idx++;
	*i += idx;
	return (ms_strdup(str, idx));
}

char	**ms_split_arg(char *str)
{
	int		i;
	int		ac;
	int		arg_i;
	char	**av;

	if (!str)
		return (NULL);
	ac = ms_arg_count(str);
	av = (char **)malloc(sizeof(char *) * (ac + 1));
	i = 0;
	arg_i = 0;
	while (arg_i < ac)
	{
		while (str[i])
		{
			if (str[i] == '\'')
				av[arg_i] = ms_get_quote_arg(str + i, '\'', &i);
			else if (str[i] == '\"')
				av[arg_i] = ms_get_quote_arg(str + i, '\"', &i);
			else if (str[i] == ' ' || str[i] == '\t')
				av[arg_i] = ms_get_arg(str + i, &i);
			i++;
		}
		arg_i++;
	}
	return (av);
}


void	ms_run_input(char *input)
{
	char	**args;

	args = ms_split_arg(input);
	
}

int	ft_isblank(char c)
{
	return (c == ' ' || c == '\t');
}

int	ft_is_empty(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (!ft_isblank(input[i]))
			return (0);
		i++;
	}
	return (1);
}

void	ms_prompt_loop()
{
    char	*input;

    while (1)
	{
		input = readline("minishell$ ");
		if (!input)
		{
			printf("\n");
			break ;
		}
		else if (!ft_is_empty(input))
		{
			ms_run_input(input);
			add_history(input);
		}
		free(input);
    }
	printf("exit\n");
}

int main(int ac, char **av, char **envp)
{
	(void) ac;
	(void) av;
	(void) envp;
	ms_prompt_loop();
    return 0;
}

