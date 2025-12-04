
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
	(t_operator) {2,	RIGHT,	"--",			"Suffix increment"},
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

static t_list	*get_relevant_operators(char *name) {
	t_list	*out;
	t_entry	*entry;
	int		relevance;

	out = 0;
	for (unsigned int k = 0; k < sizeof(operators) / sizeof(t_operator); ++k) {
		relevance = str_relevance(operators[k].label, name);
		if (!out || relevance >= ((t_entry *)out->content)->relevance) {
			entry = ft_calloc(1, sizeof(t_entry));
			entry->relevance = relevance;
			entry->operator = operators + k;
			ft_lstadd_front(&out, ft_lstnew(entry));
		}
	}
	return (out);
}

void	print_operator(t_operator *operator) {
	ft_printf("%d %s %s\n", operator->precedence, operator->label, operator->description);
}

void	print_operators(t_list *lst, int relevance) {
	if (!lst || !relevance)
		return ;
	if (((t_entry*)lst->content)->relevance < relevance)
		return ;
	print_operator(((t_entry*)lst->content)->operator);
	print_operators(lst->next, relevance);
}

int main(int argc, char **argv) {
	(void) argc;
	(void) argv;

	if (argc == 1) {
		for (unsigned int k = 0; k < sizeof(operators) / sizeof(t_operator); ++k) {
			t_operator *a = operators + k;
			ft_printf("%d \t%s \t%s%s\n", a->precedence, a->label, "", a->description);
		}
	} else if (argc == 2) {
		t_list	*ops = get_relevant_operators(argv[1]);
		print_operators(ops, ((t_entry *)ops->content)->relevance);
	} else if (argc == 3) {
	}
}
