/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   macros.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lle-cout <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 12:35:36 by lle-cout          #+#    #+#             */
/*   Updated: 2025/07/18 14:36:34 by lle-cout         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MACROS_H
# define MACROS_H

# define SPACES " \f\n\r\t\v"

# define READ 0
# define WRITE 1

# define BLACK "\001\033[30m\002"
# define RED "\001\033[31m\002"
# define GREEN "\001\033[32m\002"
# define YELLOW "\001\033[33m\002"
# define BLUE "\001\033[34m\002"
# define MAGENTA "\001\033[35m\002"
# define CYAN "\001\033[36m\002"
# define WHITE "\001\033[37m\002"
# define RESET "\001\033[0m\002"
# define RL_PS1 "\x1b[34m min\x1b[37mish\x1b[31mell\x1b[37m>\x1b[0m "

# define EXPORT_ERR "minishell: export : '%s': not a valid identifier\n"
# define EXIT_ERR "minishell: exit: %s: numeric argument required\n"
# define EXIT_ERR2 "minishell: exit: too many arguments\n"
# define REDIR_ERR "minishell: %s: %s\n"
# define PDENIED_ERR "minishell: %s: Permission denied\n"
# define NOTFOUND_ERR "minishell: %s: command not found\n"
# define AMBREDIR "minishell: %s: ambiguous redirect\n"
# define DIR_ERR "minishell: %s: Is a directory\n"
# define EXECVE_ERR "minishell: %s: execve: error\n"

#endif
