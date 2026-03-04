/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 15:07:26 by lle-cout          #+#    #+#             */
/*   Updated: 2025/06/18 16:54:26 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	count_matches(const char *pattern);
static bool	same_extension(const char *str, const char *pattern);
static bool	include_hidden(const char *pattern, const char *entry);

char	**get_matching_files(const char *pattern)
{
	DIR				*dir;
	struct dirent	*entry;
	int				i;
	int				j;
	char			**results;

	dir = opendir(".");
	i = 0;
	j = count_matches(pattern);
	results = malloc(sizeof(char *) * (j + 1));
	if (!dir || !results)
		return (NULL);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (same_extension(entry->d_name, pattern)
			&& include_hidden(pattern, entry->d_name))
			results[i++] = ft_strdup(entry->d_name);
		entry = readdir(dir);
	}
	results[i] = NULL;
	closedir(dir);
	return (results);
}

static int	count_matches(const char *pattern)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	dir = opendir(".");
	count = 0;
	if (!dir)
		return (0);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (same_extension(entry->d_name, pattern)
			&& include_hidden(pattern, entry->d_name))
			count++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (count);
}

static bool	same_extension(const char *str, const char *pattern)
{
	if (!*pattern && !*str)
		return (true);
	if (*pattern == '*')
		return (same_extension(str, pattern + 1)
			|| (*str && same_extension(str + 1, pattern)));
	if (*pattern == *str && *str)
		return (same_extension(str + 1, pattern + 1));
	return (false);
}

static bool	include_hidden(const char *pattern, const char *entry)
{
	if (!ft_strcmp(entry, ".") || !ft_strcmp(entry, ".."))
		return (false);
	if (pattern[0] != '.' && entry[0] == '.')
		return (false);
	return (true);
}
