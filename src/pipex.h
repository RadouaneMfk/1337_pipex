/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rmouafik <rmouafik@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/18 18:23:53 by rmouafik          #+#    #+#             */
/*   Updated: 2025/02/10 12:56:02 by rmouafik         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <string.h>
# include "../lib/libft.h"

char	**get_path(char **envp, char *cmd);
char	*check_path(char **path);
void	execute_command(char *cmd, char **envp, int in_fd, int out_fd);
void	error_message(void);
char	**split_command(char *cmd);
#endif