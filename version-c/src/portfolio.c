#include <stdio.h>
#include <string.h>
#include "portfolio.h"

void	pf_init(t_portfolio *p, const t_market *m)
{
	memset(p, 0, sizeof(*p));
	p->cash = START_CASH;
	pf_record(p, m);
}

double	pf_value(const t_portfolio *p, const t_market *m)
{
	double	v;
	int		i;

	v = p->cash;
	i = -1;
	while (++i < NB_ASSETS)
		v += p->pos[i].qty * m->assets[i].price;
	return (v);
}

/* Achat au prix du marché. Renvoie 0 si l'ordre est refusé. */
int	pf_buy(t_portfolio *p, const t_market *m, int i, long qty)
{
	double	cost;
	double	fee;
	long	total;

	if (qty <= 0)
		return (0);
	cost = qty * m->assets[i].price;
	fee = cost * FEE_RATE;
	if (cost + fee > p->cash)
	{
		printf("  Fonds insuffisants : il faut %.2f $, vous avez %.2f $.\n",
			cost + fee, p->cash);
		return (0);
	}
	total = p->pos[i].qty + qty;
	p->pos[i].avg_cost = (p->pos[i].avg_cost * p->pos[i].qty + cost + fee)
		/ total;
	p->pos[i].qty = total;
	p->cash -= cost + fee;
	p->fees_paid += fee;
	p->nb_orders++;
	printf("  Achat de %ld %s à %.2f $ (frais %.2f $).\n", qty,
		m->assets[i].ticker, m->assets[i].price, fee);
	return (1);
}

int	pf_sell(t_portfolio *p, const t_market *m, int i, long qty)
{
	double	gain;
	double	fee;

	if (qty <= 0 || qty > p->pos[i].qty)
	{
		printf("  Vous n'avez que %ld %s.\n", p->pos[i].qty,
			m->assets[i].ticker);
		return (0);
	}
	gain = qty * m->assets[i].price;
	fee = gain * FEE_RATE;
	printf("  Vente de %ld %s à %.2f $ : plus-value %+.2f $.\n", qty,
		m->assets[i].ticker, m->assets[i].price,
		gain - fee - qty * p->pos[i].avg_cost);
	p->pos[i].qty -= qty;
	if (p->pos[i].qty == 0)
		p->pos[i].avg_cost = 0;
	p->cash += gain - fee;
	p->fees_paid += fee;
	p->nb_orders++;
	return (1);
}

void	pf_record(t_portfolio *p, const t_market *m)
{
	if (p->nb_points >= MAX_DAYS)
		return ;
	p->history[p->nb_points] = pf_value(p, m);
	p->bench[p->nb_points] = market_index(m);
	p->nb_points++;
}

void	pf_print(const t_portfolio *p, const t_market *m)
{
	const t_asset	*a;
	double			total;
	double			line;
	int				i;

	total = pf_value(p, m);
	printf("\n  %-5s %8s %12s %12s %12s %7s\n", "Code", "Qté", "Prix revient",
		"Valeur", "Plus-value", "Poids");
	i = -1;
	while (++i < NB_ASSETS)
	{
		if (p->pos[i].qty == 0)
			continue ;
		a = &m->assets[i];
		line = p->pos[i].qty * a->price;
		printf("  %-5s %8ld %12.2f %12.2f %+12.2f %6.1f%%\n", a->ticker,
			p->pos[i].qty, p->pos[i].avg_cost, line,
			line - p->pos[i].qty * p->pos[i].avg_cost, 100 * line / total);
	}
	printf("  %-5s %8s %12s %12.2f %12s %6.1f%%\n", "CASH", "", "", p->cash, "",
		100 * p->cash / total);
	printf("  Valeur totale : %.2f $  (%+.2f %% depuis le début)\n", total,
		100 * (total / START_CASH - 1));
}
