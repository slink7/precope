
#include <stdlib.h>

#include "libft.h"
#include "precope.h"

void	print_operators_rec(t_list *lst, int k) {
	t_operator	*op;

	if (!lst)
		return ;
	op = get_operator(lst);
	ft_printf("\e[48;2;%sm%13s %10d %12s   %-50s\e[0m\n", (k % 2) ? EVEN_COLOR : ODD_COLOR, get_associativity(op), op->precedence, op->symbol, op->description);
	print_operators_rec(lst->next, k + 1);
}

void	print_operators(t_list *lst) {
	ft_printf("\e[1m\e[48;2;%sm%13s %10s %12s   %-50s\e[0m\n", HEADER_COLOR, "Associativity", "Precedence", "Symbol", "Description");
	print_operators_rec(lst, 0);
}

void	print_operator_array() {
	ft_printf("\e[1m\e[48;2;%sm%10s %12s   %-*s\e[0m\n", HEADER_COLOR, "Precedence", "Symbol", longest_description + 1, "Description");
	for (unsigned int k = 0; k < operator_count; ++k) {
		t_operator *o = operators + k;
		ft_printf("\e[48;2;%sm%10d %12s   %-*s\e[0m\n", (k % 2) ? EVEN_COLOR : ODD_COLOR, o->precedence, o->symbol, longest_description + 1 , o->description);
	}
}

void	update_globals() {
	unsigned int	temp;
	for (unsigned int k = 0; k < operator_count; ++k) {
		temp = ft_strlen(operators[k].symbol);
		if (temp > longest_symbol)
			longest_symbol = temp;
		temp = ft_strlen(operators[k].description);
		if (temp > longest_description)
			longest_description = temp;
	}
}

int main(int argc, char **argv) {
	(void) argc;
	(void) argv;

	update_globals();
	if (argc == 1) {
		print_operator_array();
	} else if (argc == 2) {
		t_list	*ops = get_relevant_operators(argv[1]);
		print_operators(ops);
		ft_lstclear(&ops, free);
	} else if (argc == 3) {
		t_list *a = get_relevant_operators(argv[1]);
		t_list *b = get_relevant_operators(argv[2]);
		compare_combinations(a, b);
		ft_lstclear(&a, free);
		ft_lstclear(&b, free);
	}
}
