
#include "precope.h"

int	get_relevance(t_list *lst) {
	return (((t_entry *)lst->content)->relevance);
}

t_operator	*get_operator(t_list *lst) {
	return (((t_entry *)lst->content)->operator);
}

char	*get_symbol(t_list *lst) {
	return (get_operator(lst)->symbol);
}

const char	*get_associativity(t_operator *operator) {
	const char	*outs[] = {
		"Unknown",
		"Left-to-right",
		"Right-to-left"
	};

	return (outs[operator->associativity]);
}

