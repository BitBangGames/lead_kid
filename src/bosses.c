#pragma bank 255

#include <gbdk/platform.h>
#include <gbdk/metasprites.h>
#include <gbdk/far_ptr.h>
#include <rand.h>

#include "sfxplayer.h"
#include "hUGEDriver.h"
#include "bosses.h"
#include "lead_kid.h"
#include "levels.h"
#include "main.h"
#include "maps.h"
#include "sfx_data.h"

#include <gbdk/emu_debug.h>

BANKREF(BOSSES)

const metasprite_t META_BOSS_FACTORY[] = {
	{.dy = -0b1000, .dx = -0b10000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_BOSS_FACTORY_HURT[] = {
	{.dy = -0b1000, .dx = -0b10000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_BOSS_SEAFLOOR[] = {
	{.dy = -0b110000, .dx = -0b100000, .dtile = 0b111, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b111, .props = S_FLIPY},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b1000, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b101, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b101, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b11, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0, .dtile = 0b10, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0b1000, .dtile = 1, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0, .dtile = 0, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_BOSS_SEAFLOOR_HURT[] = {
	{.dy = -0b110000, .dx = -0b100000, .dtile = 0b111, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b111, .props = S_FLIPY},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b1001, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b1000, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b101, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0, .dx = 0b1000, .dtile = 0b101, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b100, .props = 0},
	{.dy = -0b1000, .dx = 0, .dtile = 0b1000, .props = S_FLIPX},
	{.dy = -0b1000, .dx = 0, .dtile = 0b1001, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0b1000, .dtile = 0b111, .props = S_FLIPX | S_FLIPY},
	{.dy = -0b1000, .dx = 0, .dtile = 0b111, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_BOSS_POWER_PLANT[] = {
	{.dy = 0, .dx = 0, .dtile = 0, .props = 0},
	METASPR_TERM
};

const metasprite_t META_BOSS_POWER_PLANT_HURT[] = {
	{.dy = 0, .dx = 0, .dtile = 1, .props = 0},
	METASPR_TERM
};

// Platinum Kid (funhouse boss) can just reuse Lead Kid's metasprite data

const metasprite_t META_BOSS_DUMP[] = {
	{.dy = -0b10000, .dx = -0b10000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b11000, .dx = 0b1000, .dtile = 1, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b11000, .dx = 0b1000, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b101, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = S_FLIPY},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b11000, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b10, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b110, .props = S_FLIPY},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	METASPR_TERM
};

const metasprite_t META_BOSS_DUMP_HURT[] = {
	{.dy = -0b10000, .dx = -0b10000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b11000, .dx = 0b1000, .dtile = 1, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b11000, .dx = 0b1000, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b111, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b100, .props = S_FLIPY},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b11000, .dx = 0b1000, .dtile = 0b110, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b10, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b110, .props = S_FLIPY},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	METASPR_TERM
};

const metasprite_t META_DR_AGON[] = {
	{.dy = -0b1000, .dx = -0b1000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_DR_AGON_PANIC[] = {
	{.dy = -0b1000, .dx = -0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b100, .props = S_FLIPX},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = S_FLIPX},
	METASPR_TERM
};

void init_boss(void) NONBANKED
{
	if (just_paused == 0) {
		boss_hp = BOSS_HP_MAX;
		if (cur_level == FACTORY)
			boss_hp++;
		BOSS_ATTACK_FALSE;
		boss_pos_x = boss_init_pos_x;
		boss_pos_y = boss_init_pos_y;
		boss_dmg_timer = 0;
		boss_atk_timer = 0;
		BOSS_DAMAGED_FALSE;
		BOSS_FLIPPED_FALSE;
	}

	switch (cur_level) {
	case FACTORY:
		boss_sprite = META_BOSS_FACTORY_HURT;
		BOSS_ATTACK_TRUE;
		break;

	case SEAFLOOR:
		boss_sprite = META_BOSS_SEAFLOOR_HURT;
		set_sprite_tile(SNAKEBALL_SPRITE_NO, 0b10010);
		break;

	case POWER_PLANT:
		boss_sprite = META_BOSS_POWER_PLANT_HURT;
		BOSS_PP_LEFT_TRUE;
		BOSS_PP_UP_FALSE;
		break;

	case FUNHOUSE:
		boss_sprite = META_LK_JUMP;
		break;

	case DUMP:
		boss_sprite = META_BOSS_DUMP_HURT;
	}
}

void hurt_boss(void) NONBANKED
{
	boss_hp--;
	PLAY_SOUND(SFX_BOSS_DMG);
	BOSS_DAMAGED_TRUE;
	if (boss_hp == 0)
		init_state(LV_CLEAR_STATE);
}

void boss_update(void) BANKED
{
	if (BOSS_DAMAGED) {
		boss_dmg_timer++;
		if (boss_dmg_timer == DMG_TIMER_MAX) {
			boss_dmg_timer = 0;
			BOSS_DAMAGED_FALSE;
		}
	}

	switch (cur_level) {
	case FACTORY:
		if (BOSS_ATTACK) {
			boss_pos_y += 0b100;

			if (boss_pos_y + (boss_height >> 1) >= BOSS_FACTORY_FLOOR_POS) {
				if ((boss_pos_x - (boss_width >> 1)) <= 0b101000
				|| boss_pos_x + (boss_width >> 1) >= (SCREEN_SIZE_X - 0b101000)) {
					hurt_boss();

				} else {
					PLAY_SOUND(SFX_BONK);
				}

				BOSS_ATTACK_FALSE;
			}

		} else {
			if (boss_pos_y > (BOSS_FACTORY_INIT_Y + (BOSS_HP_MAX << 0b10)
		 	- (boss_hp << 0b10))) {
		 		boss_pos_y -= 0b10;
			
			} else if (boss_pos_x > pos_x) {
				if ((boss_pos_x - (boss_width >> 1)) > 0b1000)
					boss_pos_x--;

			} else if (boss_pos_x < pos_x) {
				if ((boss_pos_x + (boss_width >> 1)) < (SCREEN_SIZE_X - 0b1000))
					boss_pos_x++;

			} else {
				BOSS_ATTACK_TRUE;
			}
		}

		if (BOSS_DAMAGED) {
			move_metasprite_ex(META_BOSS_FACTORY_HURT, 0b1000, 0, 0b1000,
			boss_pos_x + 0b1000, boss_pos_y + 0b10000);

		} else {
			move_metasprite_ex(META_BOSS_FACTORY, 0b1000, 0, 0b1000,
			boss_pos_x + 0b1000, boss_pos_y + 0b10000);
		}

		break;

	case SEAFLOOR:
		if (BOSS_ATTACK) {
			snakeball_pos_x += (pos_x < (SCREEN_SIZE_X >> 1)) ? ((int8_t)boss_hp - BOSS_SPEED_CAP)
			: (BOSS_SPEED_CAP - boss_hp);
			
			if (snakeball_pos_x > SCREEN_SIZE_X) {
				HIDE_SNAKEBALL
				BOSS_ATTACK_FALSE;
			}

			
		} else {
			boss_atk_timer++;

			if (boss_atk_timer == 0b1000000 && pos_y > (boss_pos_y - boss_height)) {
				boss_atk_timer = 0;
				BOSS_ATTACK_TRUE;
				PLAY_SOUND(SFX_BONK);

				snakeball_pos_x = (pos_x < 0b1010000) ? (boss_pos_x - (boss_width >> 1)) - 0b1000
				: (boss_pos_x + (boss_width >> 1) + 0b1000);
				snakeball_pos_y = pos_y;
			}
		}

		if (abs((int16_t)snakeball_pos_x - (int16_t)boss_pos_x) < (boss_width >> 1)
		&& abs((int16_t)snakeball_pos_y - (int16_t)boss_pos_y) < boss_height) {
			hurt_boss();
			HIDE_SNAKEBALL
			BOSS_ATTACK_FALSE;
		}

		move_sprite(SNAKEBALL_SPRITE_NO, snakeball_pos_x + 0b1000, snakeball_pos_y + 0b10000);
		// Snake takes up tiles 8-17; ball is 18

		if (BOSS_DAMAGED) {
			move_metasprite_ex(META_BOSS_SEAFLOOR_HURT, 0b1000, 0, 0b1000,
			boss_pos_x + 0b1000, boss_pos_y + 0b10000);

		} else if (pos_x < 0b1010000) {
			move_metasprite_ex(META_BOSS_SEAFLOOR, 0b1000, 0, 0b1000,
			boss_pos_x + 0b1000, boss_pos_y + 0b10000);

		} else {
			move_metasprite_flipx(META_BOSS_SEAFLOOR, 0b1000, 0, 0b1000,
			boss_pos_x + 0b1000, boss_pos_y + 0b10000);
		}
	
		break;

	case POWER_PLANT:
		for (uint8_t i = BOSS_SPEED_CAP; i > boss_hp; i--) {
			boss_pos_x += (BOSS_PP_LEFT) ? -1 : 1;
			boss_pos_y += (BOSS_PP_UP) ? -1 : 1;

			if (SCREEN_SIZE_Y - boss_pos_y - (boss_height >> 1) <= 0b10000) {
				hurt_boss();
				BOSS_PP_UP_TRUE;
				(pos_x < SCREEN_SIZE_X >> 1) ? (BOSS_PP_LEFT_FALSE) : (BOSS_PP_LEFT_TRUE);
				break;
			}

			if (SCREEN_SIZE_Y - boss_pos_y - (boss_height >> 1) <= 0b11000
			&& ((ON_OFF_SWAPPED && boss_pos_x >= SCREEN_SIZE_X >> 1)
			|| (!(ON_OFF_SWAPPED) && boss_pos_x < SCREEN_SIZE_X >> 1))) {
				PLAY_SOUND(SFX_BONK);
				BOSS_PP_UP_TRUE;
				(pos_x < SCREEN_SIZE_X >> 1) ? (BOSS_PP_LEFT_TRUE) : (BOSS_PP_LEFT_FALSE);
				break;
			}

			if (boss_pos_y - (boss_height >> 1) <= 0b10000) {
				PLAY_SOUND(SFX_BONK);
				BOSS_PP_UP_FALSE;
				(pos_x < SCREEN_SIZE_X >> 1) ? (BOSS_PP_LEFT_TRUE) : (BOSS_PP_LEFT_FALSE);
				break;
			}

			if (SCREEN_SIZE_X - boss_pos_x - (boss_width >> 1) <= 0b10000) {
				PLAY_SOUND(SFX_BONK);
				BOSS_PP_LEFT_TRUE;
				break;
			}

			if (boss_pos_x - (boss_width >> 1) <= 0b10000) {
				PLAY_SOUND(SFX_BONK);
				BOSS_PP_LEFT_FALSE;
				break;
			}
		}

		if (BOSS_DAMAGED) {
			move_metasprite_ex(META_BOSS_POWER_PLANT_HURT, 0b1000, 0, 0b1000,
			boss_pos_x + 0b100, boss_pos_y + 0b1100);
			// subtract 4 from regular position offset because boss is 1 tile

		} else {
			move_metasprite_ex(META_BOSS_POWER_PLANT, 0b1000, 0, 0b1000,
			boss_pos_x + 0b100, boss_pos_y + 0b1100);
		}
		
		break;

	case FUNHOUSE:
		if (pos_y >= 0b111010) {
			if (boss_dmg_timer > 0) {
				(boss_hp & 1) ? (BOSS_FLIPPED_TRUE)
				: (BOSS_FLIPPED_FALSE);
			}
			(BOSS_FLIPPED) ? (boss_pos_x -= (BOSS_SPEED_CAP - boss_hp))
			: (boss_pos_x += (BOSS_SPEED_CAP - boss_hp));

			if (boss_pos_x > 0b10001000 || boss_pos_x < 0b11000) {
				hurt_boss();
				boss_state ^= (BOSS_FLIPPED);
			}
		}
	
		BOSS_FLIPPED ? move_metasprite_flipx(
			META_LK_IDLE, 0b1000, 0, 0b1000, boss_pos_x + 0b1000, boss_pos_y + 0b10000
		) : move_metasprite_ex(
			META_LK_IDLE, 0b1000, 0, 0b1000, boss_pos_x + 0b1000, boss_pos_y + 0b10000
		);

		break;

	case DUMP:
		if (MOVING || JUMPING) {
			boss_pos_x += 0b100;

		} else {
			(rand() & 1) ? (boss_pos_x++) : (boss_pos_x--);

			if (!(sys_time & 0b11111))
				boss_pos_y++;
		}

		if (is_solid(boss_pos_x - boss_width, boss_pos_y))
			boss_pos_x += 0b10;
		if (is_solid(boss_pos_x + boss_width, boss_pos_y))
			boss_pos_x -= 0b10;

		if (boss_pos_y + (boss_height >> 1) >= 0b10000000) {
			PLAY_SOUND(SFX_BOSS_DMG);
			init_state(LV_CLEAR_STATE);
		}

		move_metasprite_flipx(
			META_BOSS_DUMP, 0b1000, 0, 0b1000, boss_pos_x + 0b1000, boss_pos_y + 0b10000
		);	

		break;

	default:
		if (!(ESCAPE))
			move_metasprite_ex(
				META_DR_AGON, 0b1000, 0, 0b1000, boss_pos_x + 0b1000, boss_pos_y + 0b10000
			);

		else if (sys_time & 0b10000)
			move_metasprite_flipx(
				META_DR_AGON_PANIC, 0b1000, 0, 0b1000, boss_pos_x + 0b1000, boss_pos_y + 0b10000
			);

		else
			move_metasprite_ex(
				META_DR_AGON_PANIC, 0b1000, 0, 0b1000, boss_pos_x + 0b1000, boss_pos_y + 0b10000
			);
	}
}

void init_escape(void) BANKED
{
	write_text(0b11, 0b1001, "BOMB ACTIVATED");
	write_text(0b100, 0b1010, "GET OUT NOW");

	ESCAPE_TRUE;
}
