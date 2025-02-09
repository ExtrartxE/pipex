/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/10/08 12:07:47 by user42            #+#    #+#             */
/*   Updated: 2025/02/09 14:41:45 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*set_tmp(char **global_path, char *tmp, int i)
{
	tmp = ft_strjoin(global_path[i], "/");
	if (tmp == NULL)
		ft_error_malloc(global_path, tmp);
	return (tmp);
}

char	*find_path(char *str, char **env, int i)
{
	char	**global_path;
	char	*tmp;
	char	*curr_path;

	while (*env)
	{
		if (ft_strnstr(*env, "PATH=", 5))
			global_path = ft_split(&env[0][5], ':');
		env++;
	}
	while (global_path && global_path[i])
	{
		tmp = set_tmp(global_path, tmp, i);
		curr_path = set_curr_path(global_path, tmp, curr_path, str);
		if (access(curr_path, X_OK) != -1)
		{
			free_strs(global_path, tmp);
			return (curr_path);
		}
		i++;
		free_curr_path(tmp, curr_path);
	}
	free_strs(global_path, NULL);
	return (NULL);
}

void	execute_cmd1(t_pipex *pipex, char **av, char **env)
{
	if (check_space(av[2]))
		pipex->cmd1 = ft_split(av[2], ' ');
	else
		pipex->cmd1 = ft_split(av[2], '\0');
	pipex->path1 = find_path(pipex->cmd1[0], env, 0);
	if (pipex->path1 == NULL)
		ft_error_pid1(pipex, "command not found: ", av[2]);
	dup2(pipex->fd_file1, STDIN_FILENO);
	dup2(pipex->pipe_fd[1], STDOUT_FILENO);
	close_fd(pipex);
	if (execve(pipex->path1, pipex->cmd1, env) < 0)
	{
		if (pipex->path1)
			free(pipex->path1);
	}
	exit(0);
}

void	execute_cmd2(t_pipex *pipex, char **av, char **env)
{
	if (check_space(av[3]))
		pipex->cmd2 = ft_split(av[3], ' ');
	else
		pipex->cmd2 = ft_split(av[3], '\0');
	pipex->path2 = find_path(pipex->cmd2[0], env, 0);
	if (pipex->path2 == NULL)
		ft_error_pid2(pipex, "command not found: ", av[3]);
	dup2(pipex->pipe_fd[0], STDIN_FILENO);
	dup2(pipex->fd_file2, STDOUT_FILENO);
	close_fd(pipex);
	if (execve(pipex->path2, pipex->cmd2, env) < 0)
	{
		if (pipex->path2)
			free(pipex->path2);
	}
	exit(0);
}

int	main(int ac, char **av, char **env)
{
	t_pipex pipex;

	if (ac != 5)
		ft_error("Error\nUsage: ./pipex infile cmd1 cmd2 outfile\n", 0);
	init_pipex(&pipex);
	pipex.fd_file1 = open(av[1], O_RDONLY);
	if (pipex.fd_file1 == -1)
		ft_error(av[1], 1);
	pipex.fd_file2 = open(av[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (pipex.fd_file2 == -1)
		ft_error(av[4], 0);
	if (pipe(pipex.pipe_fd) == -1)
		ft_error("Error\nInitialization of pipe's failed\n", 0);
	if (pipex.fd_file1 != -1)
		pipex.pid1 = fork();
	if (pipex.pid1 == 0 && pipex.fd_file1 != -1)
		execute_cmd1(&pipex, av, env);
	pipex.pid2 = fork();
	if (pipex.pid2 == 0)
		execute_cmd2(&pipex, av, env);
	close_fd(&pipex);
	if (pipex.fd_file1 != -1)
		waitpid(pipex.pid1, NULL, 0);
	waitpid(pipex.pid2, NULL, 0);
	return (0);
}
