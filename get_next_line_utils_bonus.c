/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-khya <sel-khya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 20:07:25 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/15 17:03:21 by sel-khya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	free_list(t_list **stash)
{
	t_list	*temp;

	if (!*stash)
		return ;
	while (*stash)
	{
		temp = (*stash)->next;
		free((*stash)->content);
		free(*stash);
		*stash = temp;
	}
}

int	found_newline(t_list *stash)
{
	int			i;
	t_list		*last;

	if (!stash)
		return (0);
	last = stash;
	while (last->next)
		last = last->next;
	i = 0;
	while (last->content[i])
	{
		if (last->content[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

int	line_len(t_list *stash)
{
	int		len;
	int		i;

	len = 0;
	while (stash)
	{
		i = 0;
		while (stash->content[i] != '\n' && stash->content[i])
		{
			len++;
			i++;
		}
		if (stash->content[i] == '\n')
			return (len + 1);
		stash = stash->next;
	}
	return (len);
}

t_list	*create_clean_node(t_list *last, int i, int len)
{
	int			k;
	t_list		*clean_node;

	clean_node = malloc(sizeof(t_list));
	if (!clean_node)
	{
		return (NULL);
	}
	clean_node->content = malloc(len + 1);
	if (!clean_node->content)
	{
		free(clean_node);
		return (NULL);
	}
	clean_node->next = NULL;
	k = 0;
	while (last->content[i])
	{
		clean_node->content[k++] = last->content[i++];
	}
	clean_node->content[k] = '\0';
	return (clean_node);
}
