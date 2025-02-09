/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paboute <paboute@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/16 12:18:24 by paboute           #+#    #+#             */
/*   Updated: 2025/02/08 12:52:02 by paboute          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	**arr_free(char **ptr, unsigned int k)
{
	unsigned int	i;

	i = 0;
	while (i < k)
	{
		if (ptr[i])
			free(ptr[i]);
		i++;
	}
	free(ptr);
	return (NULL);
}

static unsigned int	count_words(const char *s, char c)
{
	unsigned int	count;
	unsigned int	i;

	count = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		if (s[i])
			count++;
		while (s[i] && s[i] != c)
			i++;
	}
	return (count);
}

static char	*get_word(const char *s, unsigned int start, unsigned int len)
{
	char			*word;
	unsigned int	i;

	word = malloc((len + 1) * sizeof(char));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = s[start + i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static void	split_2(const char *s, char c, unsigned int *i, unsigned int *j)
{
	while (s[*i] && s[*i] == c)
		(*i)++;
	*j = *i;
	while (s[*i] && s[*i] != c)
		(*i)++;
}

char	**ft_split(const char *s, char c)
{
	char			**ptr;
	unsigned int	i;
	unsigned int	k;
	unsigned int	j;

	i = 0;
	k = 0;
	ptr = malloc((count_words(s, c) + 1) * sizeof(*ptr));
	if (!s || !ptr)
		return (arr_free(ptr, k));
	while (s[i])
	{
		split_2(s, c, &i, &j);
		if (j < i)
		{
			ptr[k] = get_word(s, j, i - j);
			if (!ptr[k])
				return (arr_free(ptr, k));
			k++;
		}
	}
	ptr[k] = 0;
	return (ptr);
}
