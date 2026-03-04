/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 17:05:04 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 11:56:01 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/*give fomatted value of argument (expand env or wildcard, handle quotes)*/
char	*get_formated_content(t_lexer *lexer, char *input)
{
	char	*word;
	char	*chunk;

	chunk = NULL;
	word = NULL;
	while (input[lexer->i] && ft_isword(input[lexer->i]))
	{
		chunk = get_chunk(lexer, input);
		if (chunk == NULL)
		{
			if (word != NULL)
				free(word);
			return (NULL);
		}
		word = append_chunk(word, chunk);
		if (word == NULL)
		{
			if (chunk != NULL)
				free(chunk);
			return (NULL);
		}
	}
	return (word);
}

char	*get_chunk(t_lexer *lexer, char *input)
{
	char	*chunk;

	if (ft_isquote(input[lexer->i]))
		chunk = handle_quoted_part(lexer, input);
	else
		chunk = handle_word(lexer, input);
	return (chunk);
}

char	*append_chunk(char *word, char *chunk)
{
	char	*tmp;

	tmp = word;
	if (!word)
	{
		word = ft_strdup(chunk);
		if (!word)
			return (NULL);
	}
	else
	{
		word = ft_strjoin(word, chunk);
		if (!word)
			return (NULL);
	}
	ft_free((void **)&tmp);
	ft_free((void **)&chunk);
	return (word);
}

/* hande unquoted chunk */
char	*handle_word(t_lexer *lexer, char *input)
{
	size_t	start;
	char	*token;

	start = lexer->i;
	while (input[lexer->i]
		&& ft_isword(input[lexer->i]) && !ft_isquote(input[lexer->i]))
		lexer->i++;
	token = ft_substr(input, start, lexer->i - start);
	token = expand_env(lexer, token);
	token = expand_wildcard(lexer, token);
	return (token);
}

/* handle quoted chunk */
char	*handle_quoted_part(t_lexer *lexer, char *input)
{
	char		c;
	t_quote		analysis;

	c = input[lexer->i];
	manage_quotes(input + lexer->i, &analysis);
	lexer->i++;
	while (input[lexer->i] != c)
		lexer->i++;
	lexer->i++;
	if (analysis.needs_expansion == true)
		analysis.content = expand_env(lexer, analysis.content);
	return (analysis.content);
}
