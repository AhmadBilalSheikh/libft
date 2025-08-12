/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahbilal <ahbilal@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/04 19:21:40 by ahbilal           #+#    #+#             */
/*   Updated: 2025/06/05 19:28:36 by ahbilal          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(const char *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	if (!s)
		return (0);
	while (*s)
	{
		if (*s != c && !in_word)
		{
			count++;
			in_word = 1;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static size_t	word_len(const char *s, char c)
{
	size_t	len;

	len = 0;
	while (*s && *s != c)
	{
		len++;
		s++;
	}
	return (len);
}

static void	free_split(char **split, size_t word_count)
{
	size_t	i;

	i = 0;
	while (i < word_count)
	{
		free(split[i]);
		i++;
	}
}

static int	extract_words(char const *s, char c, char **split,
				size_t word_count)
{
	size_t	i;
	size_t	word_index;
	size_t	len;

	i = 0;
	word_index = 0;
	while (s[i] && word_index < word_count)
	{
		if (s[i] != c)
		{
			len = word_len(s + i, c);
			split[word_index] = (char *)malloc((len + 1) * sizeof(char));
			if (!split[word_index])
			{
				free_split(split, word_index);
				return (0);
			}
			ft_strlcpy(split[word_index], s + i, len + 1);
			word_index++;
			i += len;
		}
		else
			i++;
	}
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	size_t	word_count;

	word_count = count_words(s, c);
	split = (char **)malloc((word_count + 1) * sizeof(char *));
	if (!split)
		return (NULL);
	if (!extract_words(s, c, split, word_count))
	{
		free(split);
		return (NULL);
	}
	split[word_count] = NULL;
	return (split);
}
