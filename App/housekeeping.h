#ifndef HOUSEKEEPING_H
#define HOUSEKEEPING_H

#include "obc_types.h"

void housekeeping_init(obc_hk_t *p_hk);
void housekeeping_step(obc_hk_t *p_hk);

#endif /* HOUSEKEEPING_H */