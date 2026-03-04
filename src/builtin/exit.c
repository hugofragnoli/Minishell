/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfragnol <hfragnol@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 21:44:33 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 16:25:44 by hfragnol         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static bool	is_numeric_arg(char *str);

void	builtin_exit(t_shell *sh, t_cmd *cmd)
{
	long long	code;

	ft_printf(STDERR_FILENO, "exit\n");
	if (cmd->exec_args[1] == NULL)
	{
		clean_shell(sh);
		exit(0);
	}
	else if (is_numeric_arg(cmd->exec_args[1]) == false)
	{
		ft_printf(STDERR_FILENO, EXIT_ERR, cmd->exec_args[1]);
		clean_shell(sh);
		exit(2);
	}
	else if (cmd->exec_args[2] == NULL)
	{
		code = ft_atoll(cmd->exec_args[1]);
		clean_shell(sh);
		exit(code % 256);
	}
	else
		ft_printf(STDERR_FILENO, EXIT_ERR2);
	sh->exit_code = 1;
}

static bool	is_numeric_arg(char *str)
{
	size_t	i;

	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (str[i] == 0)
		return (false);
	while (str[i])
	{
		if (ft_isdigit(str[i]) == true)
			i++;
		else
			return (false);
	}
	return (true);
}
