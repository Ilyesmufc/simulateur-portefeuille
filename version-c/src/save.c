#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "save.h"

#define SAVE_DIR "sauvegardes"

/*
** Format d'une sauvegarde (texte) :
**   cash frais nb_ordres
**   TICKER quantite prix_de_revient   (une ligne par position)
*/
static void	path_for(char *buf, size_t size, const char *player)
{
	snprintf(buf, size, "%s/%s.txt", SAVE_DIR, player);
}

int	save_write(const t_portfolio *p, const t_market *m, const char *player)
{
	char	path[256];
	FILE	*f;
	int		i;

	mkdir(SAVE_DIR, 0755);
	path_for(path, sizeof(path), player);
	f = fopen(path, "w");
	if (!f)
		return (0);
	fprintf(f, "%.2f %.2f %d\n", p->cash, p->fees_paid, p->nb_orders);
	i = -1;
	while (++i < NB_ASSETS)
		if (p->pos[i].qty > 0)
			fprintf(f, "%s %ld %.4f\n", m->assets[i].ticker, p->pos[i].qty,
				p->pos[i].avg_cost);
	fclose(f);
	return (1);
}

static int	read_file(const char *path, t_portfolio *p, const t_market *m)
{
	char	ticker[16];
	long	qty;
	double	cost;
	FILE	*f;
	int		i;

	f = fopen(path, "r");
	if (!f)
		return (0);
	if (fscanf(f, "%lf %lf %d", &p->cash, &p->fees_paid, &p->nb_orders) != 3)
	{
		fclose(f);
		return (0);
	}
	while (fscanf(f, "%15s %ld %lf", ticker, &qty, &cost) == 3)
	{
		i = market_find(m, ticker);
		if (i >= 0)
		{
			p->pos[i].qty = qty;
			p->pos[i].avg_cost = cost;
		}
	}
	fclose(f);
	return (1);
}

/* Charge la partie d'un joueur. Renvoie 1 si une sauvegarde existait. */
int	save_load(t_portfolio *p, const t_market *m, const char *player)
{
	char	path[256];
	int		found;

	pf_init(p, m);
	path_for(path, sizeof(path), player);
	found = read_file(path, p, m);
	p->nb_points = 0;
	pf_record(p, m);
	return (found);
}

typedef struct s_rank
{
	char	name[64];
	double	value;
}	t_rank;

/* Classement de tous les joueurs, valorisés aux cours actuels. */
void	save_ranking(const t_market *m)
{
	static t_portfolio	tmp;
	t_rank				r[100];
	t_rank				swap;
	struct dirent		*e;
	char				path[512];
	DIR					*d;
	int					n;
	int					i;
	int					j;
	size_t				len;

	d = opendir(SAVE_DIR);
	if (!d)
	{
		printf("  Aucun joueur enregistré pour l'instant.\n");
		return ;
	}
	n = 0;
	while ((e = readdir(d)) && n < 100)
	{
		len = strlen(e->d_name);
		if (len < 5 || strcmp(e->d_name + len - 4, ".txt") != 0)
			continue ;
		snprintf(path, sizeof(path), "%s/%s", SAVE_DIR, e->d_name);
		memset(&tmp, 0, sizeof(tmp));
		if (!read_file(path, &tmp, m))
			continue ;
		snprintf(r[n].name, sizeof(r[n].name), "%.*s", (int)(len - 4),
			e->d_name);
		r[n++].value = pf_value(&tmp, m);
	}
	closedir(d);
	i = -1;
	while (++i < n)
	{
		j = i;
		while (++j < n)
			if (r[j].value > r[i].value)
			{
				swap = r[i];
				r[i] = r[j];
				r[j] = swap;
			}
	}
	printf("\n  ===== CLASSEMENT =====\n");
	i = -1;
	while (++i < n)
		printf("  %2d. %-16s %12.2f $  (%+.2f %%)\n", i + 1, r[i].name,
			r[i].value, 100 * (r[i].value / START_CASH - 1));
}
