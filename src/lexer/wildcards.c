/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/27 03:08:46 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 11:29:34 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*flush_wildcards(t_lexer *lexer, char **files);

char	*expand_wildcard(t_lexer *lexer, char *chunk)
{
	char	**files;
	char	*ret;

	if (!chunk || !ft_strchr(chunk, '*'))
		return (chunk);
	files = get_matching_files(chunk);
	if (files[0] == NULL)
	{
		ft_free2((void ***)&files);
		return (chunk);
	}
	ret = flush_wildcards(lexer, files);
	ft_free((void **)&chunk);
	return (ret);
}

static char	*flush_wildcards(t_lexer *lexer, char **files)
{
	int		i;
	char	*ret;

	i = 0;
	while (files[i + 1])
	{
		flush_token(lexer, files[i], CMD);
		i++;
	}
	ret = files[i];
	free(files[i + 1]);
	free(files);
	return (ret);
}
