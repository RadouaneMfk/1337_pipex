/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cmds.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmouafik <rmouafik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/08 10:15:58 by rmouafik          #+#    #+#             */
/*   Updated: 2025/02/11 12:53:57 by rmouafik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	out_quotes(char *cmd, int *i)
{
	while (cmd[*i] && cmd[*i] != ' ')
		(*i)++;
}

void	skip_spaces(char *s, int *i)
{
	while (s[*i] == ' ')
		(*i)++;
}

void	skip_quotes(int *i, char *cmd)
{
	while (cmd[*i] && cmd[*i] != '\'')
		(*i)++;
	if (cmd[*i] == '\'')
		(*i)++;
}

void	init_variables(int	*i, int	*j, int	*k)
{
	*i = 0;
	*j = 0;
	*k = 0;
}

char	**split_command(char *cmd)
{
	char	**cmds;

	int (i), (k), (start);
	init_variables(&i, &start, &k);
	cmds = malloc(sizeof(char *) * 50);
	while (cmd[i])
	{
		skip_spaces(cmd, &i);
		if (!cmd[i])
			break ;
		start = i;
		if (cmd[i] == '\'')
		{
			start++;
			i++;
			skip_quotes(&i, cmd);
			cmds[k++] = ft_substr(cmd, start, i - start - 1);
		}
		else
		{
			out_quotes(cmd, &i);
			cmds[k++] = ft_substr(cmd, start, i - start);
		}
	}
	return (cmds[k] = NULL, cmds);
}
