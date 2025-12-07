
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

#define CMP_HEADER_COLOR	"64;64;64"

#define FIRST_ODD			"16;96;32"
#define FIRST_DESC_ODD		"16;32;32"

#define FIRST_EVEN			"16;128;32"
#define FIRST_DESC_EVEN		"16;64;32"

#define SECOND_ODD			"96;16;32"
#define SECOND_DESC_ODD		"32;16;32"

#define SECOND_EVEN			"128;16;32"
#define SECOND_DESC_EVEN	"64;16;32"

static void	compare_operators(t_operator *first, t_operator *second, int details, int k) {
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

	ft_printf("\e[48;2;%sm%*s \e[48;2;%sm%*s\e[0m > \e[48;2;%sm%-*s\e[48;2;%sm %-*s\e[0m\n", (k % 2) ? FIRST_DESC_ODD : FIRST_DESC_EVEN, longest_description, (details & FIRST) ? first->description : "", (k % 2) ? FIRST_ODD : FIRST_EVEN, longest_symbol, first->symbol, (k % 2) ? SECOND_ODD : SECOND_EVEN, longest_symbol, second->symbol, (k % 2) ? SECOND_DESC_ODD : SECOND_DESC_EVEN, longest_description, (details & SECOND) ? second->description : "");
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
	int	index;

	if (has_twice_symbol(a))
		details |= FIRST;
	if (has_twice_symbol(b))
		details |= SECOND;

	ft_printf("\e[48;2;%sm%*s %*s   %-*s %-*s\e[0m\n", CMP_HEADER_COLOR, longest_description, "", longest_symbol, "FIRST", longest_symbol, "SECOND", longest_description, "");
	index = 0;
	for (t_list *k = a; k; k = k->next) {
		for (t_list *l = b; l; l = l->next) {
			if (get_operator(k) == get_operator(l))
				continue ;
			compare_operators(get_operator(k), get_operator(l), details, index++);
		}
	}

}

//TODO: Add swag colors & auto details toggle
//
//    B& A&
// M*
// D*
