/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pre_parsing2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/07 16:35:33 by hfragnol          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

bool	error_operators_double(char *line)
{
	int			i;
	int			j;
	t_qtstate	state;

	init_qt_state(&state);
	init_i_and_j(&i, &j);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (is_logic_operator(line[i]) == true && line[i + 1] == line[i])
			{
				j = i + 2;
				while (line[j] == ' ' || line[j] == '\t')
					j++;
				if (is_logic_operator(line[j]) == true && line[j + 1] == line[j]
					&& line[j] != '<')
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token "
							"'%c%c'\n", line[j], line[j + 1]), true);
			}
		}
	}
	return (false);
}

bool	logic_operator_at_end(char *line)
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
			if (is_logic_operator(line[i]) == true && (line[i + 1] == line[i]))
			{
				j = i + 2;
				while (line[j] == ' ' || line[j] == '\t')
					j++;
				if (line[j] == '\0' || line[j] == '\n' || line[j] == ')')
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token "
							"'%c%c'\n", line[i], line[i + 1]),
						true);
			}
		}
	}
	return (false);
}

// comment tu veux qu on le ferme ton heredoc pourri si on a pas de delim zebi.

bool	redir_then_nothing(char *line)
{
	int			i;
	t_qtstate	state;

	init_qt_state(&state);
	i = 0;
	while (line[i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (line[i] == '<' || line[i] == '>')
			{
				i++;
				while (line[i] == ' ' || line[i] == '\t')
					i++;
				if (line[i] == '\0' || line[i] == '\n')
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token"
							" 'newline'\n "), true);
			}
		}
		i++;
	}
	return (false);
}

// viens pas avec tes chars spéciaux éclatés ( a completer )
bool	invalids_operators(char *line)
{
	t_qtstate	state;
	int			i;

	i = -1;
	init_qt_state(&state);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if (line[i] == ';' || line[i] == '\\' || line[i] == ':'
				|| line[i] == '[' || line[i] == ']' || line[i] == '{'
				|| line[i] == '}' || line[i] == '#')
				return (ft_printf(STDERR_FILENO,
						"syntax error near unexpected token '%c'\n", line[i]),
					true);
			else if (line[i] == '&' && line[i + 1] == '&' && line[i + 1]
				&& line[i + 2])
				i += 2;
			else if (line[i] == '&')
				return (ft_printf(STDERR_FILENO, "syntax error near unexpected"
						" token '%c'\n", line[i]), true);
		}
	}
	return (false);
}

bool	too_much_redir(char *line)
{
	int			i;
	int			count;
	t_qtstate	state;

	init_qt_state(&state);
	init_i_and_j(&i, &count);
	while (line[++i])
	{
		update_quotes_state(&state, line[i]);
		if (!state.single_open && !state.double_open)
		{
			if ((line[i] == '>' || line[i] == '<') && (line[i + 1] != line[i]))
			{
				count = i + 1;
				while (line[count] == ' ' || line[count] == '\t')
					count++;
				if ((line[count] == '>' || line[count] == '<') && (count != i
						+ 1))
					return (ft_printf(STDERR_FILENO,
							"syntax error near unexpected token '%c'\n",
							line[count]), true);
			}
		}
	}
	return (false);
}
