
#include "precope.h"
#include "str.h"
#include "ft_printf.h"

static void	swap(void **a, void **b) {
	void	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	swap_bits(int *a) {
	int temp;

	temp = *a & 1;
	*a >>= 1;
	*a |= temp << 1;
}

static void	compare_operators(t_operator *first, t_operator *second, int details) {
	if (!ft_strncmp(first->symbol, second->symbol, ft_strlen(first->symbol)))
		details = BOTH;
	if (first->precedence == second->precedence && first->associativity == RIGHT)
	{
		swap((void **)&first, (void **)&second);
		swap_bits(&details);
	}
	if (first->precedence > second->precedence) {
		swap((void **)&first, (void **)&second);
		swap_bits(&details);
	}

	ft_printf("%50s %s > %s %-50s\n", (details & FIRST) ? first->description : "", first->symbol, second->symbol, (details & SECOND) ? second->description : "");
}

int	has_twice_symbol(t_list *lst) {
	for (t_list *k = lst; k; k = k->next)
		for (t_list *l = lst; l; l = l->next)
			if (k != l && !ft_strncmp(get_symbol(k), get_symbol(l), ft_strlen(get_symbol(k))))
				return (1);
	return (0);
}

void	compare_combinations(t_list *a, t_list *b) {
	int	details = NONE;

	if (has_twice_symbol(a))
		details |= FIRST;
	if (has_twice_symbol(b))
		details |= SECOND;

	for (t_list *k = a; k; k = k->next) {
		for (t_list *l = b; l; l = l->next) {
			if (get_operator(k) == get_operator(l))
				continue ;
			compare_operators(get_operator(k), get_operator(l), details);
		}
	}

}

//TODO: Add swag colors & auto details toggle
//
//    B& A&
// M*
// D*
