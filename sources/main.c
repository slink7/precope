
#include <stdlib.h>

#include "libft.h"

typedef enum e_associativity {
	NONE,
	LEFT,
	RIGHT
}	t_associativity;

typedef struct s_operator {
	int				precedence;
	t_associativity	associativity;
	char			*label;
	char			*description;
}	t_operator;

t_operator	operators[] = {
	(t_operator) {1,	LEFT,	"++",			"Postfix increment"},
	(t_operator) {1,	LEFT,	"--",			"Postfix decrement"},
	(t_operator) {1,	LEFT,	"()",			"Function call"},
	(t_operator) {1,	LEFT,	"[]",			"Array subscripting"},
	(t_operator) {1,	LEFT,	".",			"Structure and union member access"},
	(t_operator) {1,	LEFT,	"->",			"Structure and union member access through pointer"},
	(t_operator) {1,	LEFT,	"(type){list}",	"Compound literal"},
	(t_operator) {2,	RIGHT,	"++",			"Prefix increment"},
	(t_operator) {2,	RIGHT,	"--",			"Prefix increment"},
	(t_operator) {2,	RIGHT,	"+",			"Unary plus"},
	(t_operator) {2,	RIGHT,	"-",			"Unary minus"},
	(t_operator) {2,	RIGHT,	"!",			"Logical NOT"},
	(t_operator) {2,	RIGHT,	"~",			"Bitwise NOT"},
	(t_operator) {2,	RIGHT,	"(type)",		"Cast"},
	(t_operator) {2,	RIGHT,	"*",			"Indirection (dereference)"},
	(t_operator) {2,	RIGHT,	"&",			"Address-of"},
	(t_operator) {2,	RIGHT,	"sizeof",		"Size-of"},
	(t_operator) {2,	RIGHT,	"_Alignof",		"Alignment requirement"},
	(t_operator) {3,	LEFT,	"*",			"Mutiplication"},
	(t_operator) {3,	LEFT,	"/",			"Division"},
	(t_operator) {3,	LEFT,	"%",			"Remainder"},
	(t_operator) {4,	LEFT,	"+",			"Addition"},
	(t_operator) {4,	LEFT,	"-",			"Substraction"},
	(t_operator) {5,	LEFT,	"<<",			"Bitwise left shift"},
	(t_operator) {5,	LEFT,	">>",			"Bitwise right shift"},
	(t_operator) {6,	LEFT,	"<",			"Smaller"},
	(t_operator) {6,	LEFT,	"<=",			"Smaller or equal"},
	(t_operator) {6,	LEFT,	">",			"Greater"},
	(t_operator) {6,	LEFT,	">=",			"Greater or equal"},
	(t_operator) {7,	LEFT,	"==",			"Equal"},
	(t_operator) {7,	LEFT,	"!=",			"Different"},
	(t_operator) {8,	LEFT,	"&",			"Bitwise AND"},
	(t_operator) {9,	LEFT,	"^",			"Bitwise XOR"},
	(t_operator) {10,	LEFT,	"|",			"Bitwise OR"},
	(t_operator) {11,	LEFT,	"&&",			"Logical AND"},
	(t_operator) {12,	LEFT,	"||",			"Logical ||"},
	(t_operator) {13,	RIGHT,	"?:",			"Ternary conditional"},
	(t_operator) {14,	RIGHT,	"=",			"Assignment"},
	(t_operator) {14,	RIGHT,	"+=",			"Assignment by sum"},
	(t_operator) {14,	RIGHT,	"-=",			"Assignment by difference"},
	(t_operator) {14,	RIGHT,	"*=",			"Assignment by product"},
	(t_operator) {14,	RIGHT,	"/=",			"Assignment by quotient"},
	(t_operator) {14,	RIGHT,	"%=",			"Assignment by remainder"},
	(t_operator) {14,	RIGHT,	"<<=",			"Assignment by bitwise left shift"},
	(t_operator) {14,	RIGHT,	">>=",			"Assignment by bitwise right shift"},
	(t_operator) {14,	RIGHT,	"&=",			"Assignment by bitwise AND"},
	(t_operator) {14,	RIGHT,	"^=",			"Assignment by bitwise XOR"},
	(t_operator) {14,	RIGHT,	"|=",			"Assignment by bitwise OR"},
	(t_operator) {15,	LEFT,	",",			"Comma"},
};

int	str_relevance(char *label, char *query) {
	int	query_len;
	int	out;
	int	k;

	k = 0;
	while (label[k] && query[k] && label[k] == query[k])
		++k;
	out = k * 16;
	k = 0;
	while (query[k]) {
		out += 2 * ft_strcount(label, query[k]);
		++k;
	}
	query_len = ft_strlen(query);
	if (ft_strncmp(label, query, ft_max(ft_strlen(label), query_len)) == 0)
		out += 1024;
	if (k == query_len)
		out += 64;
	return (out);
}

typedef struct s_entry {
	int			relevance;
	t_operator	*operator;
}	t_entry;

int	get_relevance(t_list *lst) {
	return (((t_entry *)lst->content)->relevance);
}

t_operator	*get_operator(t_list *lst) {
	return (((t_entry *)lst->content)->operator);
}

static t_list	*get_relevant_operators(char *name) {
	t_list	*out;
	t_entry	*entry;
	int		relevance;
	int		most_relevant;

	out = 0;
	for (unsigned int k = 0; k < sizeof(operators) / sizeof(t_operator); ++k) {
		relevance = str_relevance(operators[k].label, name);
		if (!out || relevance >= most_relevant) {
			most_relevant = relevance;
			entry = ft_calloc(1, sizeof(t_entry));
			entry->relevance = relevance;
			entry->operator = operators + k;
			ft_lstadd_front(&out, ft_lstnew(entry));
		}
	}
	for (t_list *k = out; k->next; k = k->next) {
		if (get_relevance(k->next) < most_relevant) {
			ft_lstclear(&k->next, free);
			break ;
		}
	}
	return (out);
}

const char	*get_associativity(t_operator *operator) {
	const char	*outs[] = {
		"Unknown",
		"Left-to-right",
		"Right-to-left"
	};

	return (outs[operator->associativity]);
}

#define HEADER_COLOR	"32;32;128"
#define EVEN_COLOR		"32;32;96"
#define ODD_COLOR		"32;32;64"

void	print_operators_rec(t_list *lst, int k) {
	t_operator	*op;

	if (!lst)
		return ;
	op = get_operator(lst);
	ft_printf("\e[48;2;%sm%13s %10d %12s   %-50s\e[0m\n", (k % 2) ? EVEN_COLOR : ODD_COLOR, get_associativity(op), op->precedence, op->label, op->description);
	print_operators_rec(lst->next, k + 1);
}

void	print_operators(t_list *lst) {
	ft_printf("\e[1m\e[48;2;%sm%13s %10s %12s   %-50s\e[0m\n", HEADER_COLOR, "Associativity", "Precedence", "Symbol", "Description");
	print_operators_rec(lst, 0);
}

int	has_same_label(t_operator *a, t_operator *b) {
	return (!ft_strncmp(a->label, b->label, ft_strlen(a->label)));
}

#define NONE	0b0000
#define FIRST	0b0001
#define SECOND	0b0010
#define BOTH	0b0011

void	ft_swap(void **a, void **b) {
	void	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	compare_operators(t_operator *first, t_operator *second, int details) {
	if (first->precedence == second->precedence)
		if (first->associativity == RIGHT)
			ft_swap((void **)&first, (void **)&second);
	if (first->precedence > second->precedence)
		ft_swap((void **)&first, (void **)&second);
	ft_printf("%50s %s > %s %-50s\n", (details & FIRST) ? first->description : "", first->label, second->label, (details & SECOND) ? second->description : "");
}

void	for_each2(t_operator *o, t_list *b) {
	if (!b)
		return ;
	compare_operators(o, get_operator(b), BOTH);
	for_each2(o, b->next);
}

void	for_each(t_list *a, t_list *b) {
	if (!a)
		return ;
	for_each2(get_operator(a), b);
	for_each(a->next, b);
}

void	print_operator_array() {
	ft_printf("\e[1m\e[48;2;%sm%10s %12s   %-50s\e[0m\n", HEADER_COLOR, "Precedence", "Symbol", "Description");
	for (unsigned int k = 0; k < sizeof(operators) / sizeof(t_operator); ++k) {
		t_operator *o = operators + k;
		ft_printf("\e[48;2;%sm%10d %12s   %-50s\e[0m\n", (k % 2) ? EVEN_COLOR : ODD_COLOR, o->precedence, o->label, o->description);
	}
}

int main(int argc, char **argv) {
	(void) argc;
	(void) argv;

	if (argc == 1) {
		print_operator_array();
	} else if (argc == 2) {
		t_list	*ops = get_relevant_operators(argv[1]);
		print_operators(ops);
		ft_lstclear(&ops, free);
	} else if (argc == 3) {
		t_list *a = get_relevant_operators(argv[1]);
		t_list *b = get_relevant_operators(argv[2]);
		for_each(a, b);
		ft_lstclear(&a, free);
		ft_lstclear(&b, free);
	}
}
