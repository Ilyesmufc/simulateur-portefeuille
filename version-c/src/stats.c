#include <math.h>
#include <stdio.h>
#include "stats.h"

/* Rendements journaliers -> moyenne et écart-type annualisés (252 séances). */
static void	annualize(const double *v, int n, double *mean, double *vol)
{
	double	sum;
	double	sq;
	double	r;
	int		i;

	sum = 0;
	sq = 0;
	i = 0;
	while (++i < n)
	{
		r = v[i] / v[i - 1] - 1;
		sum += r;
		sq += r * r;
	}
	*mean = 0;
	*vol = 0;
	if (n < 3)
		return ;
	*mean = sum / (n - 1);
	*vol = sqrt((sq - (n - 1) * *mean * *mean) / (n - 2)) * sqrt(252.0);
	*mean *= 252.0;
}

/* Perte maximale entre un plus haut et le plus bas qui suit. */
static double	max_drawdown(const double *v, int n)
{
	double	peak;
	double	worst;
	int		i;

	peak = v[0];
	worst = 0;
	i = -1;
	while (++i < n)
	{
		if (v[i] > peak)
			peak = v[i];
		if (v[i] / peak - 1 < worst)
			worst = v[i] / peak - 1;
	}
	return (worst);
}

void	stats_print(const t_portfolio *p)
{
	const double	rf = 0.02;	/* taux sans risque annuel supposé */
	double			mean;
	double			vol;
	double			bmean;
	double			bvol;
	int				n;

	n = p->nb_points;
	annualize(p->history, n, &mean, &vol);
	annualize(p->bench, n, &bmean, &bvol);
	printf("\n  ======== BILAN ========\n");
	printf("  Séances jouées        : %d\n", n - 1);
	printf("  Valeur finale         : %.2f $\n", p->history[n - 1]);
	printf("  Performance           : %+.2f %%\n",
		100 * (p->history[n - 1] / p->history[0] - 1));
	printf("  Indice de référence   : %+.2f %%\n",
		100 * (p->bench[n - 1] / p->bench[0] - 1));
	printf("  Volatilité annualisée : %.1f %%  (indice : %.1f %%)\n",
		100 * vol, 100 * bvol);
	if (vol > 1e-9)
		printf("  Ratio de Sharpe       : %.2f\n", (mean - rf) / vol);
	printf("  Perte maximale        : %.1f %%\n",
		100 * max_drawdown(p->history, n));
	printf("  Ordres passés         : %d  (frais : %.2f $)\n", p->nb_orders,
		p->fees_paid);
	if (p->history[n - 1] / p->history[0] > p->bench[n - 1] / p->bench[0])
		printf("  Bravo : vous avez battu l'indice !\n");
	else
		printf("  L'indice a fait mieux que vous cette fois.\n");
}
