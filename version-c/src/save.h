#ifndef SAVE_H
# define SAVE_H

# include "portfolio.h"

int		save_load(t_portfolio *p, const t_market *m, const char *player);
int		save_write(const t_portfolio *p, const t_market *m, const char *player);
void	save_ranking(const t_market *m);

#endif
