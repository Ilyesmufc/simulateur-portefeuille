#ifndef RNG_H
# define RNG_H

# include <stdint.h>

void	rng_seed(uint64_t seed);
double	rng_uniform(void);
double	rng_normal(void);

#endif
