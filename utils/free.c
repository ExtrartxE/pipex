#include "pipex.h"

void	free_curr_path(char *tmp, char *curr_path)
{
	if (tmp)
		free(tmp);
	if (curr_path)
		free(curr_path);
}

void	free_strs(char **g_p, char *tmp)
{
	int	i;

	i = 0;
	if (g_p)
	{
		while (g_p[i])
		{
			free(g_p[i]);
			i++;
		}
		free(g_p);
	}
	if (tmp)
		free(tmp);
}