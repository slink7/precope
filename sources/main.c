
#include "libft.h"

typedef struct s_operator {
	int		precedence;
	char	*label;
	char	*description;
}	t_operator;

const t_operator	operators[] = {
	(t_operator) {1,	"++",			"Postfix increment"},
	(t_operator) {1,	"--",			"Postfix decrement"},
	(t_operator) {1,	"()",			"Function call"},
	(t_operator) {1,	"[]",			"Array subscripting"},
	(t_operator) {1,	".",			"Structure and union member access"},
	(t_operator) {1,	"->",			"Structure and union member access through pointer"},
	(t_operator) {1,	"(type){list}",	"Compound literal"},
	(t_operator) {2,	"++",			"Prefix increment"},
	(t_operator) {2,	"--",			"Suffix increment"},
	(t_operator) {2,	"+",			"Unary plus"},
	(t_operator) {2,	"-",			"Unary minus"},
	(t_operator) {2,	"!",			"Logical NOT"},
	(t_operator) {2,	"~",			"Bitwise NOT"},
	(t_operator) {2,	"(type)",		"Cast"},
	(t_operator) {2,	"*",			"Indirection (dereference)"},
	(t_operator) {2,	"&",			"Address-of"},
	(t_operator) {2,	"sizeof",		"Size-of"},
	(t_operator) {2,	"_Alignof",		"Alignment requirement"},
	(t_operator) {3,	"*",			"Mutiplication"},
	(t_operator) {3,	"/",			"Division"},
	(t_operator) {3,	"%",			"Remainder"},
	(t_operator) {4,	"+",			"Addition"},
	(t_operator) {4,	"-",			"Substraction"},
	(t_operator) {5,	"<<",			"Bitwise left shift"},
	(t_operator) {5,	">>",			"Bitwise right shift"},
	(t_operator) {6,	"<",			"Smaller"},
	(t_operator) {6,	"<=",			"Smaller or equal"},
	(t_operator) {6,	">",			"Greater"},
	(t_operator) {6,	">=",			"Greater or equal"},
	(t_operator) {7,	"==",			"Equal"},
	(t_operator) {7,	"!=",			"Different"},
	(t_operator) {8,	"&",			"Bitwise AND"},
	(t_operator) {9,	"^",			"Bitwise XOR"},
	(t_operator) {10,	"|",			"Bitwise OR"},
	(t_operator) {11,	"&&",			"Logical AND"},
	(t_operator) {12,	"||",			"Logical ||"},
	(t_operator) {13,	"?:",			"Ternary conditional"},
	(t_operator) {14,	"=",			"Assignment"},
	(t_operator) {14,	"+=",			"Assignment by sum"},
	(t_operator) {14,	"-=",			"Assignment by difference"},
	(t_operator) {14,	"*=",			"Assignment by product"},
	(t_operator) {14,	"/=",			"Assignment by quotient"},
	(t_operator) {14,	"%=",			"Assignment by remainder"},
	(t_operator) {14,	"<<=",			"Assignment by bitwise left shift"},
	(t_operator) {14,	">>=",			"Assignment by bitwise right shift"},
	(t_operator) {14,	"&=",			"Assignment by bitwise AND"},
	(t_operator) {14,	"^=",			"Assignment by bitwise XOR"},
	(t_operator) {14,	"|=",			"Assignment by bitwise OR"},
	(t_operator) {15,	",",			"Comma"},
};

int	ft_strcmp2(char *a, char *b) {
	int	out;

	for (out = 0; a[out] && b[out] && a[out] == b[out]; ++out)
		;
	return (256 * out - ft_abs(a[out] - b[out]));
}

const t_operator	*find_closest_operator(char *op) {
	const t_operator	*max;
	int					max_delta;
	int					delta;

	max = operators;
	max_delta = 0x0;
	for (unsigned int k = 1u; k < (sizeof(operators) / sizeof(const t_operator)); ++k) {
		delta = ft_abs(ft_strcmp2(operators[k].label, op));
		if (max_delta < delta) {
			max_delta = delta;
			max = operators + k;
		}
	}
	return (max);
}

int main(int argc, char **argv) {
	(void) argc;
	(void) argv;

	if (argc == 1) {
		for (unsigned int k = 0; k < sizeof(operators) / sizeof(t_operator); ++k) {
			const t_operator *a = operators + k;
			ft_printf("%d \t%s \t%s%s\n", a->precedence, a->label, "", a->description);
		}
	} else if (argc == 2) {
		const t_operator *a = find_closest_operator(argv[1]);
		ft_printf("%d \t%s \t%s%s\n", a->precedence, a->label, "", a->description);
	} else if (argc == 3) {
		const t_operator *a = find_closest_operator(argv[1]);
		const t_operator *b = find_closest_operator(argv[2]);

		ft_printf("%d \t%s \t%s%s\n", a->precedence, a->label, "", a->description);
		ft_printf("%d \t%s \t%s%s\n", b->precedence, b->label, "", b->description);
		ft_printf("First operator: %s.\n", (a->precedence < b->precedence) ? a->label : b->label);
	}
}
