/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 17:20:10 by lle-cout          #+#    #+#             */
/*   Updated: 2025/06/10 16:16:39 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	quotes_in_quotes(char *str)
{
	t_qtstate	st;

	ft_bzero(&st, sizeof(t_qtstate));
	while (str[st.i])
	{
		if (st.first_quote == '\0' && (str[st.i] == '\'' || str[st.i] == '\"'))
			st.first_quote = str[st.i];
		if (st.first_quote == '\"')
		{
			if (str[st.i] == '\"')
				st.double_open = !st.double_open;
			if (str[st.i] == '\'' && st.double_open)
				return (true);
		}
		else if (st.first_quote == '\'')
		{
			if (str[st.i] == '\'')
				st.single_open = !st.single_open;
			if (str[st.i] == '\"' && st.single_open)
				return (true);
		}
		st.i++;
	}
	return (false);
}

int	which_quotes_in_first(char *str)
{
	t_qtstate	state;
	int			pos_double;
	int			pos_single;
	int			i;

	i = 0;
	pos_single = -1;
	pos_double = -1;
	ft_bzero(&state, sizeof(t_qtstate));
	while (str[i])
	{
		if (str[i] == '\'' && pos_single == -1)
			pos_single = i;
		else if (str[i] == '\"' && pos_double == -1)
			pos_double = i;
		i++;
	}
	if (pos_single == -1)
		return (1);
	if (pos_double == -1)
		return (-1);
	return (pos_double < pos_single);
}

void	update_quotes_state(t_qtstate *state, char c)
{
	if (c == '\'' && state->double_open == false)
		state->single_open = !state->single_open;
	else if (c == '\"' && state->single_open == false)
		state->double_open = !state->double_open;
}
