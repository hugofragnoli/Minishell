/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 18:37:29 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 11:29:37 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	expand_part(t_lexer *lexer, t_expand *exp, char *chunk);
static void	init_expand(t_lexer *lexer, t_expand *exp, char *chunk);
static void	handle_exit_code(t_expand *exp, int nbr);
static void	stash_char(t_expand *exp, char *chunk);

char	*expand_env(t_lexer *lexer, char *chunk)
{
	t_expand	exp;

	if (!chunk || !ft_strchr(chunk, '$'))
		return (chunk);
	ft_bzero(&exp, sizeof (t_expand));
	exp.expanded = ft_strdup("");
	while (chunk[exp.i])
	{
		if (chunk[exp.i] && chunk[exp.i] == '$')
			init_expand(lexer, &exp, chunk);
		else
			stash_char(&exp, chunk);
		exp.i++;
	}
	free(chunk);
	return (exp.expanded);
}

static void	init_expand(t_lexer *lexer, t_expand *exp, char *chunk)
{
	char	next;

	next = chunk[exp->i + 1];
	if (next == '?')
		handle_exit_code(exp, lexer->sh->exit_code);
	else if (chunk[ft_strlen(chunk) - 1] == '$'
		&& ft_isquote(lexer->input[lexer->i]))
		return ;
	else if (!next || (!ft_isalnum(next) && next != '_'))
		stash_char(exp, chunk);
	else
		expand_part(lexer, exp, chunk);
}

static void	handle_exit_code(t_expand *exp, int nbr)
{
	char	*code;

	code = ft_itoa(nbr);
	exp->tmp = ft_strjoin(exp->expanded, code);
	ft_free((void **)&exp->expanded);
	exp->expanded = exp->tmp;
	free(code);
	exp->i++;
}

static void	expand_part(t_lexer *lexer, t_expand *exp, char *chunk)
{
	exp->start = ++exp->i;
	while (chunk[exp->i] && chunk[exp->i + 1] && !ft_isspace(chunk[exp->i + 1])
		&& !ft_isquote(chunk[exp->i + 1]) && chunk[exp->i + 1] != '$'
		&& (chunk[exp->i] == '_' || ft_isalnum(chunk[exp->i])))
		exp->i++;
	exp->var = ft_substr(chunk, exp->start, exp->i - exp->start + 1);
	exp->value = env_get_value(lexer->sh, exp->var);
	if (!exp->value)
		exp->value = ft_strdup("");
	else
		exp->value = ft_strdup(exp->value);
	exp->tmp = ft_strjoin(exp->expanded, exp->value);
	ft_free((void **)&exp->expanded);
	ft_free((void **)&exp->value);
	exp->expanded = exp->tmp;
	ft_free((void **)&exp->var);
}

static void	stash_char(t_expand *exp, char *chunk)
{
	exp->stash[0] = chunk[exp->i];
	exp->stash[1] = 0;
	exp->tmp = ft_strjoin(exp->expanded, exp->stash);
	ft_free((void **)&exp->expanded);
	exp->expanded = exp->tmp;
}
