#ifndef PRECOPE_H
# define PRECOPE_H

# include "lst.h"

# define HEADER_COLOR	"32;32;128"
# define EVEN_COLOR		"32;32;96"
# define ODD_COLOR		"32;32;64"

# define NONE	0b0000
# define FIRST	0b0001
# define SECOND	0b0010
# define BOTH	0b0011

typedef enum e_associativity {
	UNKNOWN,
	LEFT,
	RIGHT
}	t_associativity;

typedef struct s_operator {
	int				precedence;
	t_associativity	associativity;
	char			*symbol;
	char			*description;
}	t_operator;

typedef struct s_entry {
	int			relevance;
	t_operator	*operator;
}	t_entry;

// operators.c
extern t_operator	operators[];
extern unsigned int	operator_count;
extern unsigned int	longest_symbol;
extern unsigned int	longest_description;

// compare.c
void		compare_combinations(t_list *a, t_list *b);

// relevance.c
t_list		*get_relevant_operators(char *name);

// utils.c
int			get_relevance(t_list *lst);
t_operator	*get_operator(t_list *lst);
char		*get_symbol(t_list *lst);
const char	*get_associativity(t_operator *operator);

#endif
