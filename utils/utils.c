#include "pipex.h"

void	init_pipex(t_pipex *pipex)
{
	pipex->fd_file1 = -1;
	pipex->fd_file2 = -1;
	pipex->pid1 = -1;
	pipex->pid2 = -1;
	pipex->cmd1 = NULL;
	pipex->cmd2 = NULL;
	pipex->path1 = NULL;
	pipex->path2 = NULL;
}

void	ft_putstr_fd(char *str, int fd)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		write(fd, &str[i], 1);
		i++;
	}
}
int	ft_strlen(char const *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	check_space(char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ')
		i++;
	if (i == ft_strlen(str))
		return (0);
	return (1);
}

char	*set_curr_path(char **global_path, char *tmp, char *c_p, char *str)
{
	c_p = ft_strjoin(tmp, str);
	if (c_p == NULL)
		ft_error_malloc(global_path, tmp);
	return (c_p);
}
