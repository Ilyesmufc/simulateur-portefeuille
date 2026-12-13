#include <math.h>
#include "rng.h"

/* Générateur xorshift64* : rapide et reproductible avec une graine. */
static uint64_t	g_state = 88172645463325252ULL;

void	rng_seed(uint64_t seed)
{
	g_state = seed ? seed : 88172645463325252ULL;
}

static uint64_t	next(void)
{
	g_state ^= g_state >> 12;
	g_state ^= g_state << 25;
	g_state ^= g_state >> 27;
	return (g_state * 2685821657736338717ULL);
}

double	rng_uniform(void)
{
	return ((next() >> 11) * (1.0 / 9007199254740992.0));
}

/* Loi normale centrée réduite (méthode de Box-Muller). */
double	rng_normal(void)
{
	double	u1;
	double	u2;

	u1 = rng_uniform();
	while (u1 <= 1e-12)
		u1 = rng_uniform();
	u2 = rng_uniform();
	return (sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2));
}
