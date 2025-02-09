#include "pipex.h"

void	close_fd(t_pipex *pipex)
{
	close(pipex->pipe_fd[0]);
	close(pipex->pipe_fd[1]);
	if (pipex->fd_file1 != -1)
		close(pipex->fd_file1);
	if (pipex->fd_file2 != -1)
		close(pipex->fd_file2);
}

void	ft_error_malloc(char **global_path, char *tmp)
{
	if (tmp)
		free(tmp);
	if (global_path)
		free_strs(global_path, NULL);
	ft_error("Error\nMalloc failed\n", 0);
}

void	ft_error_pid2(t_pipex *pipex, char *str, char *cmd)
{
	int	i;

	i = 0;
	if (pipex->cmd2)
	{
		while (pipex->cmd2[i])
		{
			free(pipex->cmd2[i]);
			i++;
		}
		free(pipex->cmd2);
		pipex->cmd2 = NULL;
	}
	ft_putstr_fd(str, 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd("\n", 2);
	exit(EXIT_FAILURE);
}

void	ft_error_pid1(t_pipex *pipex, char *str, char *cmd)
{
	int	i;

	i = 0;
	if (pipex->cmd1)
	{
		while (pipex->cmd1[i])
		{
			free(pipex->cmd1[i]);
			i++;
		}
		free(pipex->cmd1);
		pipex->cmd1 = NULL;
	}
	ft_putstr_fd(str, 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd("\n", 2);
	exit(EXIT_FAILURE);
}

void	ft_error(char *str, int exit_nbr)
{
	if (errno)
		perror(str);
	else
		ft_putstr_fd(str, 2);
	if (exit_nbr == 0)
		exit(EXIT_FAILURE);
}
