/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmouafik <rmouafik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/29 12:50:26 by rmouafik          #+#    #+#             */
/*   Updated: 2025/02/11 13:33:05 by rmouafik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

void	fork_herdoc(char *limiter)
{
	int	fd[2];
	int	pid;

	if (pipe(fd) == -1)
		perror("creation pipe failed");
	pid = fork();
	if (pid == -1)
		perror("forking process failed");
	if (pid == 0)
		ft_heredoc(limiter, fd[0], fd[1]);
	else
	{
		waitpid(pid, NULL, 0);
		close(fd[1]);
		dup2(fd[0], STDIN_FILENO);
		close(fd[0]);
	}
}

void	error_message(void)
{
	ft_putstr_fd
	("->Correct input: ./pipex file1 cmd1 cmd2 cmd3 ... cmdn file2\n", 2);
	exit(1);
}

void	ft_heredoc(char *limiter, int read_fd, int write_fd)
{
	char	*line;

	close(read_fd);
	while (1)
	{
		ft_putstr_fd("heredoc> ", 1);
		line = get_next_line_gnl(0);
		if ((ft_strncmp(line, limiter, ft_strlen(limiter)) == 0) 
			&& (ft_strlen(line) == ft_strlen(limiter) + 1))
		{
			exit(0);
		}
		ft_putstr_fd(line, write_fd);
		free(line);
	}
}

int	open_files(char *file, int std)
{
	int	fd;

	if (std == 0)
	{
		fd = open(file, O_RDONLY);
		if (fd < 0)
			return (perror("opening file failed!"), exit(1), -1);
	}
	if (std == 1)
	{
		fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, 0777);
		if (fd < 0)
			return (perror("opening file failed!"), exit(1), -1);
	}
	if (std == 2)
	{
		fd = open(file, O_CREAT | O_WRONLY | O_APPEND, 0777);
		if (fd < 0)
			return (perror("opening file failed!"), exit(1), -1);
	}
	return (fd);
}

int	main(int ac, char *av[], char **envp)
{
	int (infile), (outfile), (i);
	if (!envp || !*envp)
		return (1);
	i = 2;
	if (ac < 5)
		error_message();
	if (ft_strncmp(av[1], "here_doc", 8) == 0)
	{
		i += 1;
		outfile = open_files(av[ac - 1], 2);
		fork_herdoc(av[2]);
	}
	else
	{
		infile = open_files(av[1], 0);
		dup2(infile, STDIN_FILENO);
		close(infile);
		outfile = open_files(av[ac - 1], 1);
	}
	while (i < ac - 2)
		fork_process(av[i++], envp);
	dup2(outfile, STDOUT_FILENO);
	close(outfile);
	exec_command(av[ac - 2], envp);
}
