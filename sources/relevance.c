
#include <stdlib.h>

#include "str.h"
#include "ftmath.h"
#include "mem.h"
#include "precope.h"

static int	str_relevance(char *symbol, char *query) {
	int	query_len;
	int	out;
	int	k;

	k = 0;
	while (symbol[k] && query[k] && symbol[k] == query[k])
		++k;
	out = k * 16;
	k = 0;
	while (query[k]) {
		out += 2 * ft_strcount(symbol, query[k]);
		++k;
	}
	query_len = ft_strlen(query);
	if (ft_strncmp(symbol, query, ft_max(ft_strlen(symbol), query_len)) == 0)
		out += 1024;
	if (k == query_len)
		out += 64;
	return (out);
}

t_list	*get_relevant_operators(char *name) {
	t_list	*out;
	t_entry	*entry;
	int		relevance;
	int		most_relevant;

	out = 0;
	for (unsigned int k = 0; k < operator_count; ++k) {
		relevance = str_relevance(operators[k].symbol, name);
		if (!out || relevance >= most_relevant) {
			most_relevant = relevance;
			entry = ft_calloc(1, sizeof(t_entry));
			entry->relevance = relevance;
			entry->operator = operators + k;
			ft_lstadd_front(&out, ft_lstnew(entry));
		}
	}
	for (t_list *k = out; k && k->next; k = k->next) {
		if (get_relevance(k->next) < most_relevant) {
			ft_lstclear(&k->next, free);
			break ;
		}
	}
	return (out);
}

