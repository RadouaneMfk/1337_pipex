/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmouafik <rmouafik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 18:23:04 by rmouafik          #+#    #+#             */
/*   Updated: 2025/02/11 12:06:06 by rmouafik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**get_path(char **envp, char *cmd)
{
	char	*str;
	char	**arr;
	int		i;
	int		j;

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
				arr[j] = ft_strjoin(arr[j], "/");
				arr[j] = ft_strjoin(arr[j], cmd);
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

void	execute_command(char *cmd, char **envp, int in_fd, int out_fd)
{
	char	**path;
	char	*exact_path;
	char	**cmds;

	cmds = split_command(cmd);
	path = get_path(envp, cmds[0]);
	exact_path = check_path(path);
	dup2(in_fd, STDIN_FILENO);
	dup2(out_fd, STDOUT_FILENO);
	if (execve(exact_path, cmds, envp) == -1)
	{
		ft_putstr_fd("ERROR: command not found :", 2);
		ft_putstr_fd(cmds[0], 2);
		ft_putstr_fd("\n", 2);
		exit(1);
	}
}

void	error_message(void)
{
	ft_putstr_fd("->Correct input: ./pipex file1 cmd1 cmd2 file2\n", 2);
	exit(1);
}

int	main(int ac, char *av[], char **envp)
{
	int (infile), (outfile), (fd[2]);
	if (!envp || !*envp)
		return (1);
	if (ac != 5)
		error_message();
	infile = open(av[1], O_RDONLY);
	outfile = open(av[4], O_CREAT | O_WRONLY | O_TRUNC, 0777);
	if (infile < 1 || outfile < 1)
		return (perror("opening files failed!"), 1);
	if (pipe(fd) == -1)
		return (perror("creating pipe failed"), 1);
	if (fork() == 0)
	{
		close(fd[0]);
		execute_command(av[2], envp, infile, fd[1]);
	}
	if (fork() == 0)
	{
		close(fd[1]);
		execute_command(av[3], envp, fd[0], outfile);
	}
	close(fd[0]);
	close(fd[1]);
	close(outfile);
	close(infile);
}
