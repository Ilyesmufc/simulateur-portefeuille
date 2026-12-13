#ifndef PORTFOLIO_H
# define PORTFOLIO_H

# include "market.h"

# define START_CASH 100000.0
# define FEE_RATE 0.001		/* frais de courtage : 0,1 % par ordre */
# define MAX_DAYS 10000

typedef struct s_position
{
	long	qty;
	double	avg_cost;	/* prix de revient moyen, frais inclus */
}	t_position;

typedef struct s_portfolio
{
	double		cash;
	double		fees_paid;
	int			nb_orders;
	t_position	pos[NB_ASSETS];
	double		history[MAX_DAYS];	/* valeur totale à chaque séance */
	double		bench[MAX_DAYS];	/* indice de référence à chaque séance */
	int			nb_points;
}	t_portfolio;

void	pf_init(t_portfolio *p, const t_market *m);
double	pf_value(const t_portfolio *p, const t_market *m);
int		pf_buy(t_portfolio *p, const t_market *m, int i, long qty);
int		pf_sell(t_portfolio *p, const t_market *m, int i, long qty);
void	pf_record(t_portfolio *p, const t_market *m);
void	pf_print(const t_portfolio *p, const t_market *m);

#endif
