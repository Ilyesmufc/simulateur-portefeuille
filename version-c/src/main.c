#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>
#include "market.h"
#include "portfolio.h"
#include "rng.h"
#include "save.h"
#include "stats.h"

/*
** Intervalle entre deux mises à jour des cours, en secondes.
** Mode réel : 10 actions toutes les 30 s = 20 requêtes par minute,
** sous la limite gratuite de Finnhub (60 par minute).
** Mode démo : une séance simulée toutes les 3 s.
*/
#define LIVE_REFRESH 30
#define DEMO_REFRESH 3

static void	help(void)
{
	printf("\n  Commandes :\n"
		"    marche                 afficher les cours\n"
		"    pf                     afficher mon portefeuille\n"
		"    achat <CODE> <QTE>     acheter, ex : achat NVDA 10\n"
		"    vente <CODE> <QTE>     vendre,  ex : vente NVDA 5\n"
		"    classement             classement des joueurs\n"
		"    bilan                  statistiques de la session\n"
		"    aide                   cette aide\n"
		"    quitter                sauvegarder et quitter\n");
}

static void	prompt(void)
{
	printf("> ");
	fflush(stdout);
}

/* Traite une ligne de commande. Renvoie 0 pour quitter. */
static int	command(char *line, t_portfolio *p, t_market *m, const char *player)
{
	char	cmd[32];
	char	ticker[16];
	long	qty;
	int		n;
	int		i;

	n = sscanf(line, "%31s %15s %ld", cmd, ticker, &qty);
	if (n <= 0)
		return (1);
	if (!strcmp(cmd, "quitter") || !strcmp(cmd, "q"))
		return (0);
	if (!strcmp(cmd, "marche"))
		market_print(m);
	else if (!strcmp(cmd, "pf"))
		pf_print(p, m);
	else if (!strcmp(cmd, "classement"))
	{
		save_write(p, m, player);
		save_ranking(m);
	}
	else if (!strcmp(cmd, "bilan"))
	{
		pf_record(p, m);
		stats_print(p);
	}
	else if (!strcmp(cmd, "aide"))
		help();
	else if ((!strcmp(cmd, "achat") || !strcmp(cmd, "vente")) && n == 3)
	{
		i = market_find(m, ticker);
		if (i < 0)
			printf("  Code inconnu : %s (tapez « marche »).\n", ticker);
		else if (cmd[0] == 'a')
			pf_buy(p, m, i, qty);
		else
			pf_sell(p, m, i, qty);
	}
	else
		printf("  Commande inconnue. Tapez « aide ».\n");
	return (1);
}

/*
** Lit l'entrée sans tampon caché (read), puis traite chaque ligne complète.
** Renvoie 0 si le joueur quitte ou si l'entrée est fermée.
*/
static int	read_input(t_portfolio *p, t_market *m, const char *player)
{
	static char	buf[1024];
	static int	len;
	char		*nl;
	ssize_t		r;

	r = read(STDIN_FILENO, buf + len, sizeof(buf) - 1 - len);
	if (r <= 0)
		return (0);
	len += r;
	buf[len] = '\0';
	while ((nl = strchr(buf, '\n')))
	{
		*nl = '\0';
		if (!command(buf, p, m, player))
			return (0);
		len -= nl + 1 - buf;
		memmove(buf, nl + 1, len + 1);
		prompt();
	}
	if (len >= (int)sizeof(buf) - 1)
		len = 0;
	return (1);
}

static void	tick(t_portfolio *p, t_market *m)
{
	char		hour[16];
	time_t		now;
	double		v;

	market_update(m);
	pf_record(p, m);
	now = time(NULL);
	strftime(hour, sizeof(hour), "%H:%M:%S", localtime(&now));
	v = pf_value(p, m);
	printf("\r  [%s] Cours mis à jour — portefeuille : %.2f $ (%+.2f %%)\n",
		hour, v, 100 * (v / START_CASH - 1));
	prompt();
}

int	main(int argc, char **argv)
{
	static t_market		m;
	static t_portfolio	p;
	char				player[64];
	struct timeval		tv;
	fd_set				fds;
	int					refresh;
	time_t				last;

	rng_seed((unsigned long)time(NULL) ^ (unsigned long)getpid());
	snprintf(player, sizeof(player), "%s", argc > 1 ? argv[1] : "joueur");
	printf("\n  === SIMULATEUR DE PORTEFEUILLE — ACTIONS US ===\n");
	if (market_init(&m))
		printf("  Mode COURS RÉELS : mise à jour toutes les %d s.\n",
			LIVE_REFRESH);
	else
		printf("  Mode DÉMO (pas de clé FINNHUB_API_KEY) : une séance "
			"simulée toutes les %d s.\n", DEMO_REFRESH);
	refresh = m.live ? LIVE_REFRESH : DEMO_REFRESH;
	if (save_load(&p, &m, player))
		printf("  Bon retour %s ! Partie chargée.\n", player);
	else
		printf("  Bienvenue %s ! Vous démarrez avec %.0f $.\n", player,
			START_CASH);
	market_print(&m);
	help();
	prompt();
	last = time(NULL);
	while (1)
	{
		FD_ZERO(&fds);
		FD_SET(STDIN_FILENO, &fds);
		tv.tv_sec = refresh - (time(NULL) - last);
		if (tv.tv_sec < 0)
			tv.tv_sec = 0;
		tv.tv_usec = 0;
		if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0
			&& !read_input(&p, &m, player))
			break ;
		if (time(NULL) - last >= refresh)
		{
			tick(&p, &m);
			last = time(NULL);
		}
	}
	pf_record(&p, &m);
	stats_print(&p);
	if (save_write(&p, &m, player))
		printf("  Partie sauvegardée pour %s.\n", player);
	return (0);
}
