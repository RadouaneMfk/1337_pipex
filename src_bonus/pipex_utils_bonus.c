/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmouafik <rmouafik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 11:16:07 by rmouafik          #+#    #+#             */
/*   Updated: 2025/02/11 12:50:14 by rmouafik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	join_cmd(char **arr, int j, char *cmd)
{
	char	*tmp;

	tmp = arr[j];
	arr[j] = ft_strjoin(arr[j], "/");
	free(tmp);
	tmp = arr[j];
	arr[j] = ft_strjoin(arr[j], cmd);
	free(tmp);
}

char	**get_path(char **envp, char *cmd)
{
	char	*str;
	char	**arr;

	int (i), (j);
	i = 0;
	j = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
		{
			str = envp[i] + 5;
			arr = ft_split(str, ':');
			while (arr[j])
			{
				join_cmd(arr, j, cmd);
				j++;
			}
			return (arr);
		}
		i++;
	}
	return (NULL);
}

char	*check_path(char **path)
{
	int	i;

	i = 0;
	while (path[i])
	{
		if (access(path[i], F_OK | X_OK) == 0)
			return (path[i]);
		i++;
	}
	return (NULL);
}

void	exec_command(char *cmd, char **envp)
{
	char	**path;
	char	*exact_path;
	char	**cmds;

	cmds = split_command(cmd);
	path = get_path(envp, cmds[0]);
	exact_path = check_path(path);
	if (!exact_path)
	{
		ft_putstr_fd("Error: command not found :", 2);
		ft_putstr_fd(cmds[0], 2);
		ft_putstr_fd("\n", 2);
		exit(1);
	}
	if (execve(exact_path, cmds, envp) == -1)
		exit(1);
}

void	fork_process(char *cmd, char **envp)
{
	int	fd[2];
	int	pid;

	if (pipe(fd) == -1)
		perror("creation pipe failed");
	pid = fork();
	if (pid == -1)
		perror("forking process failed");
	if (pid == 0)
	{
		close(fd[0]);
		dup2(fd[1], STDOUT_FILENO);
		close(fd[1]);
		exec_command(cmd, envp);
	}
	else
	{
		close(fd[1]);
		dup2(fd[0], STDIN_FILENO);
		close(fd[0]);
	}
}
