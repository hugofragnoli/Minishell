/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 17:20:06 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 16:46:47 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include "../../includes/minishell.h"

static t_qtstatus	analyze_quotes_state(char *str, t_quote *analysis);
static char			*extract_quoted_content(char *str);
static t_qtstatus	check_quotes_closure(char *str, t_qtstate *state);

t_qtstatus	manage_quotes(char *str, t_quote *analysis)
{
	t_qtstatus	status;

	if (!str || !analysis)
		return (QUOTE_ERROR);
	ft_bzero(analysis, sizeof(t_quote));
	analysis->has_quotes = ft_hasquotes(str);
	if (!analysis->has_quotes)
		return (QUOTE_OK);
	status = analyze_quotes_state(str, analysis);
	if (status != QUOTE_OK)
		return (status);
	analysis->content = extract_quoted_content(str);
	if (!analysis->content && analysis->has_quotes)
		return (QUOTE_UNCLOSED);
	return (check_quotes_closure(str, &analysis->state));
}

static t_qtstatus	analyze_quotes_state(char *str, t_quote *analysis)
{
	int	quote_order;

	if (!str || !analysis)
		return (QUOTE_ERROR);
	analysis->is_nested = quotes_in_quotes(str);
	quote_order = which_quotes_in_first(str);
	analysis->needs_expansion = (quote_order > 0);
	return (QUOTE_OK);
}

static char	*extract_quoted_content(char *str)
{
	t_qtstate	st;
	int			start;
	int			end;

	start = -1;
	ft_bzero(&st, sizeof(t_qtstate));
	while (str[st.i] && st.first_quote == '\0')
	{
		if (str[st.i] == '\'' || str[st.i] == '\"')
		{
			st.first_quote = str[st.i];
			start = st.i + 1;
		}
		st.i++;
	}
	if (start == -1)
		return (NULL);
	end = start;
	while (str[end] && str[end] != st.first_quote)
		end++;
	if (!str[end])
		return (NULL);
	return (ft_substr(str, start, end - start));
}

static t_qtstatus	check_quotes_closure(char *str, t_qtstate *state)
{
	int	i;

	i = 0;
	while (str[i])
	{
		update_quotes_state(state, str[i]);
		i++;
	}
	if (state->single_open || state->double_open)
		return (QUOTE_UNCLOSED);
	return (QUOTE_OK);
}
