#pragma once

BANKREF_EXTERN(MAPS)

void init_map_nb(const FAR_PTR MAP) NONBANKED;
void init_map(const FAR_PTR MAP) BANKED;
void map_update(void) NONBANKED;
