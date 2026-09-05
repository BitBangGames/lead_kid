#pragma once

#define TREASURE_ELIGIBLE !((P_RANK) || (HALF_SPEED) || (INVINCIBLE)) \
&& damage == 0 \
&& (abs((int16_t)pos_x - (int16_t)treasure_pos_x) >= 0b1000 \
|| abs((int16_t)pos_y - (int16_t)treasure_pos_y) >= 0b1000)

BANKREF_EXTERN(MAPS)

extern uint8_t checkpoint_reached, p_rank_on_checkpoint;

void init_map_nb(const FAR_PTR MAP) NONBANKED;
void init_map(const FAR_PTR MAP) BANKED;
void map_update(void) NONBANKED;
