/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 21:44:25 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 12:15:42 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	parse_echo_options(char **args, int *i);
static bool	is_valid_flag(char *arg);

void	builtin_echo(t_shell *sh, t_cmd *cmd, int fd)
{
	int		i;
	bool	nl_flag;

	i = 1;
	nl_flag = parse_echo_options(cmd->exec_args, &i);
	(void)sh;
	while (cmd->exec_args[i])
	{
		ft_printf(fd, "%s", cmd->exec_args[i]);
		if (cmd->exec_args[i + 1] != NULL)
			ft_printf(fd, " ");
		i++;
	}
	if (nl_flag == true)
		ft_printf(fd, "\n");
	sh->exit_code = 0;
}

static bool	parse_echo_options(char **args, int *i)
{
	bool	flag;

	flag = true;
	while (args && args[*i] && is_valid_flag(args[*i]) == true)
	{
		flag = false;
		*i += 1;
	}
	return (flag);
}

static bool	is_valid_flag(char *arg)
{
	int	i;

	i = 1;
	if (!arg || arg[0] != '-')
		return (false);
	while (arg[i])
	{
		if (arg[i] != 'n')
			return (false);
		i++;
	}
	return (true);
}
