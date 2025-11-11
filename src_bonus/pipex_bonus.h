/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmouafik <rmouafik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 11:16:10 by rmouafik          #+#    #+#             */
/*   Updated: 2025/02/10 12:56:32 by rmouafik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_BONUS_H
# define PIPEX_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include "../lib/libft.h"
# include <string.h>
# include "GNL/get_next_line_bonus.h"

char	**get_path(char **envp, char *cmd);
void	exec_command(char *cmd, char **envp);
void	fork_process(char *cmd, char **envp);
void	fork_herdoc(char *limiter);
char	*check_path(char **path);
void	free_paths(char **path);
void	ft_heredoc(char *limiter, int read_fd, int write_fd);
char	**split_command(char *cmd);
#endif