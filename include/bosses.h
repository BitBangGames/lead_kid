#pragma once

#define BOSS_HP_MAX 0b100
#define BOSS_SPEED_CAP 0b101
#define BOSS_ATTACK boss_state & 1
#define BOSS_ATTACK_TRUE boss_state |= 1
#define BOSS_ATTACK_FALSE boss_state &= ~(1)
#define BOSS_DAMAGED boss_state & 0b10
#define BOSS_DAMAGED_TRUE boss_state |= 0b10
#define BOSS_DAMAGED_FALSE boss_state &= ~(0b10)

#define BOSS_PP_LEFT boss_state & 0b100
#define BOSS_PP_LEFT_TRUE boss_state |= 0b100
#define BOSS_PP_LEFT_FALSE boss_state &= ~(0b100)
#define BOSS_PP_UP boss_state & 0b1000
#define BOSS_PP_UP_TRUE boss_state |= 0b1000
#define BOSS_PP_UP_FALSE boss_state &= ~(0b1000)
#define BOSS_FLIPPED boss_state & 0b10000
#define BOSS_FLIPPED_TRUE boss_state |= 0b10000
#define BOSS_FLIPPED_FALSE boss_state &= ~(0b10000)

#define BOSS_FACTORY_INIT_Y 0b10000
#define BOSS_FACTORY_FLOOR_POS 0b1111000
#define SNAKEBALL_SPRITE_NO 0b100000

#define HIDE_SNAKEBALL \
snakeball_pos_x = 0b11111000; \
snakeball_pos_y = 0b11110000;

BANKREF_EXTERN(BOSSES)

extern const metasprite_t META_BOSS_FACTORY[], META_BOSS_FACTORY_HURT[],
META_BOSS_SEAFLOOR[], META_BOSS_SEAFLOOR_HURT[];

void init_boss(void) NONBANKED;
void boss_update(void) BANKED;
void init_escape(void) BANKED;

