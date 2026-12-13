#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "market.h"
#include "rng.h"

/*
** Actions américaines suivies. Les paramètres drift / vol et le prix de départ
** ne servent qu'au mode démo (sans clé API).
*/
static const t_asset	g_init[NB_ASSETS] = {
	{"AAPL", "Apple", 230, 0, 0, 0.10, 0.25},
	{"MSFT", "Microsoft", 420, 0, 0, 0.10, 0.25},
	{"NVDA", "Nvidia", 140, 0, 0, 0.20, 0.50},
	{"GOOGL", "Alphabet", 170, 0, 0, 0.10, 0.30},
	{"AMZN", "Amazon", 190, 0, 0, 0.10, 0.32},
	{"META", "Meta", 560, 0, 0, 0.12, 0.38},
	{"TSLA", "Tesla", 250, 0, 0, 0.10, 0.60},
	{"JPM", "JPMorgan", 220, 0, 0, 0.07, 0.22},
	{"XOM", "ExxonMobil", 115, 0, 0, 0.06, 0.25},
	{"KO", "Coca-Cola", 65, 0, 0, 0.05, 0.15},
};

/* Cherche "cle": dans un JSON simple et lit le nombre qui suit. */
static int	json_number(const char *json, const char *key, double *out)
{
	char		pattern[32];
	const char	*p;

	snprintf(pattern, sizeof(pattern), "\"%s\":", key);
	p = strstr(json, pattern);
	if (!p)
		return (0);
	*out = strtod(p + strlen(pattern), NULL);
	return (1);
}

/*
** Récupère le cours d'une action avec l'API Finnhub (offre gratuite :
** 60 requêtes par minute). On passe par la commande curl, présente sur macOS.
*/
static int	fetch_quote(const char *key, t_asset *a)
{
	char	cmd[512];
	char	buf[1024];
	size_t	n;
	FILE	*f;
	double	c;
	double	pc;

	snprintf(cmd, sizeof(cmd), "curl -s --max-time 5 "
		"'https://finnhub.io/api/v1/quote?symbol=%s&token=%s'",
		a->ticker, key);
	f = popen(cmd, "r");
	if (!f)
		return (0);
	n = fread(buf, 1, sizeof(buf) - 1, f);
	pclose(f);
	buf[n] = '\0';
	if (!json_number(buf, "c", &c) || c <= 0)
		return (0);
	a->price = c;
	if (json_number(buf, "pc", &pc) && pc > 0)
		a->prev_close = pc;
	return (1);
}

/* Mode démo : une séance simulée (mouvement brownien géométrique). */
static void	simulate(t_asset *a)
{
	const double	dt = 1.0 / 252.0;

	a->prev_close = a->price;
	a->price *= exp((a->drift - 0.5 * a->vol * a->vol) * dt
			+ a->vol * sqrt(dt) * rng_normal());
}

int	market_update(t_market *m)
{
	int	i;
	int	ok;

	ok = 0;
	i = -1;
	while (++i < NB_ASSETS)
	{
		if (!m->live)
		{
			simulate(&m->assets[i]);
			ok++;
		}
		else
			ok += fetch_quote(m->api_key, &m->assets[i]);
	}
	m->updates++;
	return (ok);
}

/* Renvoie 1 en mode réel, 0 en mode démo. */
int	market_init(t_market *m)
{
	const char	*key;
	int			i;

	memset(m, 0, sizeof(*m));
	i = -1;
	while (++i < NB_ASSETS)
	{
		m->assets[i] = g_init[i];
		m->assets[i].prev_close = m->assets[i].price;
	}
	key = getenv("FINNHUB_API_KEY");
	if (key && *key)
	{
		snprintf(m->api_key, sizeof(m->api_key), "%s", key);
		m->live = 1;
		if (market_update(m) < NB_ASSETS)
		{
			fprintf(stderr, "  Impossible de récupérer tous les cours : "
				"vérifiez la clé et la connexion. Passage en mode démo.\n");
			m->live = 0;
		}
	}
	i = -1;
	while (++i < NB_ASSETS)
		m->assets[i].start_price = m->assets[i].price;
	return (m->live);
}

int	market_find(const t_market *m, const char *ticker)
{
	int	i;

	i = -1;
	while (++i < NB_ASSETS)
		if (strcasecmp(m->assets[i].ticker, ticker) == 0)
			return (i);
	return (-1);
}

/* Indice de référence : moyenne équipondérée des actions, base 100 au départ. */
double	market_index(const t_market *m)
{
	double	sum;
	int		i;

	sum = 0;
	i = -1;
	while (++i < NB_ASSETS)
		sum += m->assets[i].price / m->assets[i].start_price;
	return (100.0 * sum / NB_ASSETS);
}

void	market_print(const t_market *m)
{
	const t_asset	*a;
	int				i;

	printf("\n  %-6s %-12s %10s %9s %10s\n", "Code", "Nom", "Prix ($)",
		m->live ? "Jour" : "Séance", "Depuis 0");
	i = -1;
	while (++i < NB_ASSETS)
	{
		a = &m->assets[i];
		printf("  %-6s %-12s %10.2f %+8.2f%% %+9.2f%%\n", a->ticker, a->name,
			a->price, 100 * (a->price / a->prev_close - 1),
			100 * (a->price / a->start_price - 1));
	}
	printf("  Indice de référence : %.2f (base 100)  —  mode %s\n",
		market_index(m), m->live ? "COURS RÉELS (Finnhub)" : "DÉMO simulé");
}
