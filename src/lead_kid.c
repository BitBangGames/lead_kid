#pragma bank 255

#include <gbdk/platform.h>
#include <gbdk/metasprites.h>
#include <gbdk/far_ptr.h>

#include "sfxplayer.h"
#include "hUGEDriver.h"
#include "bosses.h"
#include "lead_kid.h"
#include "levels.h"
#include "main.h"
#include "maps.h"
#include "map_data.h"
#include "sfx_data.h"

BANKREF(LEAD_KID)

const metasprite_t META_LK_IDLE[] = {
	{.dy = -0b1000, .dx = -0b1000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_LK_JUMP[] = {
	{.dy = -0b1000, .dx = -0b1000, .dtile = 0b100, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_LK_WALK1[] = {
	{.dy = -0b1000, .dx = -0b1000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = S_FLIPX},
	METASPR_TERM
};

const metasprite_t META_LK_WALK2[] = {
	{.dy = -0b1000, .dx = -0b1000, .dtile = 0, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 1, .props = 0},
	{.dy = -0b1000, .dx = 0b1000, .dtile = 0b10, .props = 0},
	{.dy = 0b1000, .dx = 0, .dtile = 0b11, .props = S_FLIPX},
	METASPR_TERM
};

uint8_t pos_x, pos_y, joy, joy_prev, lk_state, damage, jump_buf,
coyote_time, init_pos_x, init_pos_y, checkpoint_dmg, cur_tile,
collided, collided_prev;
int8_t vel_y;

void take_damage(void) NONBANKED
{
	if (!(INVINCIBLE)) {
		PLAY_SOUND(SFX_DAMAGE);
		if (damage < UINT8_MAX)
			damage++;
		TREASURE_APPEAR_FALSE
		P_RANK_FALSE
		delay(0b100000000);

		pos_x = init_pos_x;
		pos_y = init_pos_y;
		vel_y = 0;

		just_paused = 0;
		init_map_nb(cur_map);
	}
}

inline uint16_t tile_index(uint8_t x, uint8_t y) NONBANKED
{
	return ((x >> 0b11) + ((y >> 0b11)*0b10100));
}

uint8_t is_solid(uint8_t x, uint8_t y) NONBANKED
{
	if (x >= SCREEN_SIZE_X || y >= SCREEN_SIZE_Y)
		return 0;

	if (cur_level == POWER_PLANT) {
		if (cur_map_ptr[tile_index(x, y)] == OFF_TILE)
			return (ON_OFF_SWAPPED);
		if (cur_map_ptr[tile_index(x, y)] == ON_TILE)
			return (ON_OFF_SWAPPED) ? 0 : 1;
	}

	return cur_map_ptr[tile_index(x, y)] < num_solid_tiles;
}

void move_right(void) NONBANKED
{
	for (uint8_t i = 0; i < SPD_X; i++) {
		if (!is_solid(pos_x + 0b110, pos_y)
		&& !is_solid(pos_x + 0b110, pos_y - 0b110)
		&& !is_solid(pos_x + 0b110, pos_y + 0b101)) {
			pos_x++;
		} else {
			collided = 1;
			if (!collided_prev)
				PLAY_SOUND(SFX_BONK);
			break;
		}
	}
}

void move_left(void) NONBANKED
{
	for (uint8_t i = 0; i < SPD_X; i++) {
		if (!is_solid(pos_x - 0b111, pos_y)
		&& !is_solid(pos_x - 0b111, pos_y - 0b110)
		&& !is_solid(pos_x - 0b111, pos_y + 0b101)) {
			pos_x--;
		} else {
			collided = 1;
			if (!collided_prev)
				PLAY_SOUND(SFX_BONK);
			break;
		}
	}
}

void on_off_swap(const uint8_t *map_ptr) NONBANKED
{
	ON_OFF_SWAPPED_TOGGLE;

	for (uint8_t y = 0; y < 0b10010; y++) {
		for (uint8_t x = 0; x < 0b10100; x++) {
			cur_tile = *(map_ptr + x + (y*0b10100));

			if (cur_tile == ON_TILE)
				set_bkg_tile_xy(x, y, (ON_OFF_SWAPPED) ? OFF_TILE : ON_TILE);
			else if (cur_tile == OFF_TILE)
				set_bkg_tile_xy(x, y, (ON_OFF_SWAPPED) ? ON_TILE : OFF_TILE);
		}
	}
}

void jump(void) NONBANKED
{
	PLAY_SOUND(SFX_JUMP);
	JUMPING_TRUE;
	vel_y = JUMP_HEIGHT;

	if (cur_level == POWER_PLANT)
		on_off_swap(cur_map_ptr);
}

void lead_kid_update(void) NONBANKED
{
	MOVING_FALSE;

	collided_prev = collided;
	collided = 0;

	if ((cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == SPIKE_UP_TILE ||
	cur_map_ptr[tile_index(pos_x - 0b111, pos_y)] == SPIKE_LEFT_TILE ||
	cur_map_ptr[tile_index(pos_x, pos_y - 0b111)] == SPIKE_DOWN_TILE ||
	cur_map_ptr[tile_index(pos_x + 0b110, pos_y)] == SPIKE_RIGHT_TILE)) {
		take_damage();
	}

	if (JUMPING) {
		if ((is_solid(pos_x, pos_y - 0b111)
		|| is_solid(pos_x + 0b101, pos_y - 0b111)
		|| is_solid(pos_x - 0b110, pos_y - 0b111)) && vel_y < 1) {
			PLAY_SOUND(SFX_BONK);
			vel_y = ~(vel_y);
		}

		pos_y += vel_y;
		vel_y += ACL_Y;
	}

	if ((is_solid(pos_x, pos_y + 0b110 + vel_y)
	|| is_solid(pos_x + 0b101, pos_y + 0b110 + vel_y)
	|| is_solid(pos_x - 0b110, pos_y + 0b110 + vel_y))) {
		for (int8_t i = 1; i <= vel_y; i++) {
			if ((is_solid(pos_x, pos_y + 0b110 + i)
			|| is_solid(pos_x + 0b101, pos_y + 0b110 + i)
			|| is_solid(pos_x - 0b110, pos_y + 0b110 + i))) {
				pos_y += i;
				break;
			}
		}
		if ((cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == SPRING_TILE ||
		cur_map_ptr[tile_index(pos_x + 0b101, pos_y + 0b110)] == SPRING_TILE ||
		cur_map_ptr[tile_index(pos_x - 0b110, pos_y + 0b110)] == SPRING_TILE)
		&& vel_y > 0) {
			PLAY_SOUND(SFX_SPRING);

			vel_y = ~(vel_y);

		} else {
			JUMPING_FALSE;
			vel_y = 0;
			coyote_time = COYOTE_TIME_MAX;

			if (cur_map == FP(MAP_TOWER_1111) && !(ESCAPE))
				init_escape();
		}
	} else if (coyote_time > 0) {
		coyote_time--;
	} else {
		JUMPING_TRUE;
	}

	if (joy & J_RIGHT) {
		MOVING_TRUE;
		if (FLIPPED)
			FLIPPED_FALSE;

		move_right();
	}
	if (joy & J_LEFT) {
		MOVING_TRUE;
		if (!(FLIPPED))
			FLIPPED_TRUE;

		move_left();
	}

	switch (cur_level) {
	case FACTORY:
		if (cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == CONVEYOR_LEFT_TILE ||
		cur_map_ptr[tile_index(pos_x + 0b101, pos_y + 0b110)] == CONVEYOR_LEFT_TILE ||
		cur_map_ptr[tile_index(pos_x - 0b110, pos_y + 0b110)] == CONVEYOR_LEFT_TILE)
			move_left();
		else if (cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == CONVEYOR_RIGHT_TILE ||
		cur_map_ptr[tile_index(pos_x + 0b101, pos_y + 0b110)] == CONVEYOR_RIGHT_TILE ||
		cur_map_ptr[tile_index(pos_x - 0b110, pos_y + 0b110)] == CONVEYOR_RIGHT_TILE)
			move_right();
		
		break;

	case FUNHOUSE:
		if ((cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == SWITCH_TILE ||
		cur_map_ptr[tile_index(pos_x + 0b101, pos_y + 0b110)] == SWITCH_TILE ||
		cur_map_ptr[tile_index(pos_x - 0b110, pos_y + 0b110)] == SWITCH_TILE)
		&& !(UPSIDE_DOWN)) {
			UPSIDE_DOWN_TRUE;
			vel_y = 0;
		}

		if ((cur_map_ptr[tile_index(pos_x, pos_y - 0b110)] == SWITCH_TILE ||
		cur_map_ptr[tile_index(pos_x + 0b101, pos_y - 0b110)] == SWITCH_TILE ||
		cur_map_ptr[tile_index(pos_x - 0b110, pos_y - 0b110)] == SWITCH_TILE)
		&& (UPSIDE_DOWN)) {
			UPSIDE_DOWN_FALSE;
			vel_y = 0;
		}

		break;

	case DUMP:
		if (!(JUMPING) && (sys_time & 1)) {
			if (cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == SINK_TILE)
				pos_y++;
		}
	}

	if (joy & (J_A | J_B) && !(joy_prev & (J_A | J_B))) {
		if (JUMPING) {
			jump_buf = JUMP_BUF_MAX;
		} else {
			jump();
		}
	}
	
	if (jump_buf > 0) {
		jump_buf--;

		if (!(JUMPING)) {
			jump();
		}
	}

	if (JUMPING) {
		FLIPPED ? move_metasprite_flipx(
			META_LK_JUMP, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		) : move_metasprite_ex(
			META_LK_JUMP, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		);

	} else if (MOVING && (sys_time & 0b1000)) {
		if (sys_time & 0b10000)
			FLIPPED ? move_metasprite_flipx(
				META_LK_WALK1, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			) : move_metasprite_ex(
				META_LK_WALK1, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			);

		else
			FLIPPED ? move_metasprite_flipx(
				META_LK_WALK2, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			) : move_metasprite_ex(
				META_LK_WALK2, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			);

	} else {
		FLIPPED ? move_metasprite_flipx(
			META_LK_IDLE, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		) : move_metasprite_ex(
			META_LK_IDLE, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		);
	}
}

void lk_upside_down_update(void) BANKED
{
	MOVING_FALSE;

	collided_prev = collided;
	collided = 0;

	if ((cur_map_ptr[tile_index(pos_x, pos_y + 0b110)] == SPIKE_UP_TILE ||
	cur_map_ptr[tile_index(pos_x - 0b111, pos_y)] == SPIKE_LEFT_TILE ||
	cur_map_ptr[tile_index(pos_x, pos_y - 0b111)] == SPIKE_DOWN_TILE ||
	cur_map_ptr[tile_index(pos_x + 0b110, pos_y)] == SPIKE_RIGHT_TILE)) {
		take_damage();
	}

	if (JUMPING) {
		FLIPPED ? move_metasprite_flipxy(
			META_LK_JUMP, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		) : move_metasprite_ex(
			META_LK_JUMP, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		);

	} else if (MOVING && (sys_time & 0b1000)) {
		if (sys_time & 0b10000)
			FLIPPED ? move_metasprite_flipxy(
				META_LK_WALK1, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			) : move_metasprite_flipy(
				META_LK_WALK1, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			);

		else
			FLIPPED ? move_metasprite_flipxy(
				META_LK_WALK2, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			) : move_metasprite_flipy(
				META_LK_WALK2, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
			);

	} else {
		FLIPPED ? move_metasprite_flipxy(
			META_LK_IDLE, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		) : move_metasprite_flipy(
			META_LK_IDLE, 0, 0, 0, pos_x + 0b1000, pos_y + 0b10000
		);
	}
}
