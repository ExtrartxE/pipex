#ifndef PIPEX_H
# define PIPEX_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <errno.h>

typedef struct s_pipex
{
	int		fd_file1;
	int		fd_file2;
	int		pipe_fd[2];
	int		pid1;
	int		pid2;
	char	**cmd1;
	char	**cmd2;
	char	*path1;
	char	*path2;
}		t_pipex;

// utils
char	**ft_split(const char *s, char c);
void	init_pipex(t_pipex *pipex);
void	ft_putstr_fd(char *str, int fd);
int		check_space(char *str);
int		ft_strlen(char const *str);
char	*set_curr_path(char **global_path, char *tmp, char *c_p, char *str);
char	*ft_strnstr(const char *big, const char *little, size_t len);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
//free.c
void	free_strs(char **big, char *small);
void	free_curr_path(char *tmp, char *curr_path);

//erros.c
void	close_fd(t_pipex *pipex);
void	ft_error_malloc(char **global_path, char *tmp);
void	ft_error_pid2(t_pipex *pipex, char *str, char *cmd);
void	ft_error_pid1(t_pipex *pipex, char *str, char *cmd);
void	ft_error(char *str, int exit_nbr);

#endif
