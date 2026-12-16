/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-khya <sel-khya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 20:35:24 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/15 21:07:13 by sel-khya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif /* BUFFER_SIZE */

# define SOFT_LIMIT_FD 1024

# include <unistd.h>
# include <stdlib.h>

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}	t_list;

void	read_and_stash(int fd, t_list **stash);
void	add_to_stash(t_list **stash, char *buf, int nb_read);
int		found_newline(t_list *stash);
char	*extract_line(t_list *stash);
void	clean_stash(t_list **stash);
t_list	*create_clean_node(t_list *last, int i, int len);
void	free_list(t_list **stash);
char	*get_next_line(int fd);
int		line_len(t_list *stash);

#endif /* GET_NEXT_LINE_BONUS */