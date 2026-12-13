#ifndef MARKET_H
# define MARKET_H

# define NB_ASSETS 10

typedef struct s_asset
{
	const char	*ticker;
	const char	*name;
	double		price;
	double		prev_close;	/* clôture de la veille */
	double		start_price;	/* prix au lancement du jeu */
	double		drift;		/* mode démo : rendement annuel moyen */
	double		vol;		/* mode démo : volatilité annuelle */
}	t_asset;

typedef struct s_market
{
	t_asset	assets[NB_ASSETS];
	int		live;		/* 1 = vrais cours via l'API, 0 = démo simulée */
	char	api_key[128];
	int		updates;
}	t_market;

int		market_init(t_market *m);
int		market_update(t_market *m);
int		market_find(const t_market *m, const char *ticker);
void	market_print(const t_market *m);
double	market_index(const t_market *m);

#endif
