
#include "precope.h"
#include "ft_printf.h"

static void	swap(void **a, void **b) {
	void	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

static void	compare_operators(t_operator *first, t_operator *second, int details) {
	if (first->precedence == second->precedence)
		if (first->associativity == RIGHT)
			swap((void **)&first, (void **)&second);
	if (first->precedence > second->precedence)
		swap((void **)&first, (void **)&second);
	ft_printf("%50s %s > %s %-50s\n", (details & FIRST) ? first->description : "", first->symbol, second->symbol, (details & SECOND) ? second->description : "");
}

static void	compare_combinations_2(t_operator *o, t_list *b) {
	if (!b)
		return ;
	compare_operators(o, get_operator(b), BOTH);
	compare_combinations_2(o, b->next);
}

void	compare_combinations(t_list *a, t_list *b) {
	if (!a)
		return ;
	compare_combinations_2(get_operator(a), b);
	compare_combinations(a->next, b);
}


/*
void	compare_combinations(t_list *a, t_list *b) {
	int	details = NONE;
	
	if (ft_lstsize(a) )
}
*/

//TODO: Add swag colors & auto details toggle
//
//    B& A&
// M* 
// D*
