/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parsing3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 16:40:04 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

// un operateur derriere une redir
bool	operator_follow_redir(char *line)
{
	t_qtstate	state;
	int			i;
	int			j;

	init_i_and_j(&i, &j);
	init_qt_state(&state);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (line[i] == '>' || line[i] == '<')
			{
				j = i + 1;
				while (line[j] == ' ' || line[j] == '\t')
					j++;
				if ((is_logic_operator(line[j]) && j != i + 1 && line[j]))
					return (ft_printf(STDERR_FILENO, "syntax error near unex"
							"pected token '%c'\n", line[j]), true);
			}
			if (line[i] == '&' && line[i + 1] == '&')
				i++;
		}
	}
	return (false);
}

// ajouter le skip whitespace quand on va +
// parcourir la ligne a lenvers pour rechercher le \0.
bool	operator_in_first(char *line)
{
	int			i;
	t_qtstate	state;

	init_qt_state(&state);
	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	update_quotes_state(&state, line[i]);
	if (!state.single_open && !state.double_open)
	{
		if (line[i] == '|' || line[i] == ')')
		{
			ft_printf(STDERR_FILENO, "syntax error near unexpected token '%c'\n",
				line[i]);
			return (true);
		}
	}
	return (false);
}

// ajouter le skip whitespace quand on va
// parcourir la ligne a lenvers pour rechercher le \0.
bool	operators_in_first(char *line)
{
	int			i;
	t_qtstate	state;

	init_qt_state(&state);
	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	update_quotes_state(&state, line[i]);
	if (!state.single_open && !state.double_open)
	{
		if ((line[i] == '|' && line[i + 1] == '|') || (line[i] == '&' && line[i
					+ 1] == '&'))
		{
			ft_printf(STDERR_FILENO,
				"syntax error near unexpected token '%c%c'\n", line[i],
				line[i]);
			return (true);
		}
	}
	return (false);
}

bool	and_or_last(char *line)
{
	int			i;
	int			j;
	t_qtstate	state;

	init_qt_state(&state);
	i = -1;
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if ((line[i] == '&' || line[i] == '|') && line[i + 1] == line[i])
			{
				j = i + 2;
				while (line[j] == ' ' || line[j] == '\t')
					j++;
				if (line[j] == '\0' || line[j] == '\n' || line[j] == ')')
					return (ft_printf(STDERR_FILENO, "syntax error near unexpec"
							"ted token '%c%c'\n", line[i], line[i + 1]), true);
			}
		}
	}
	return (false);
}

bool	triple_operator_last(char *line)
{
	int			i;
	t_qtstate	state;

	i = -1;
	init_qt_state(&state);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if ((line[i] == '&' || line[i] == '|' || line[i] == '>') && (line[i
						+ 1] == line[i] && line[i + 2] == line[i]))
				return (ft_printf(STDERR_FILENO,
						"syntax error near unexpected token `%c'\n", line[i]),
					true);
		}
	}
	return (false);
}
