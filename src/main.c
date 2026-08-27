/*
Lead Kid
Copyright (C) 2026 Bit Bang Games

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.
*/

#include <gbdk/platform.h>
#include <gbdk/far_ptr.h>
#include <gbdk/metasprites.h>
#include <string.h>
#include <rand.h>

#include "sfxplayer.h"
#include "hUGEDriver.h"
#include "bosses.h"
#include "lead_kid.h"
#include "levels.h"
#include "main.h"
#include "maps.h"
#include "treasure.h"
#include "bkg_data.h"
#include "map_data.h"
#include "mus_data.h"
#include "sfx_data.h"
#include "spr_data.h"

const uint8_t const PAUSE_IDXS[0b100] = {0b11, 0b110, 0b1001, 0b1100};
const uint8_t const LV_SEL_IDXS[0b110] = {0, 0b11, 0b110, 0b1001, 0b1100, 0b1111};
const uint8_t SCREEN_SIZE_X = 0b10100000, SCREEN_SIZE_Y = 0b10010000;

State cur_state, prev_state, prev_prev_state;
uint8_t pause_idx = 0, just_paused, lv_sel_idx = 0, saved_bank = 1;
uint16_t lv_clear_timer;

FAR_PTR cur_map, right_map, left_map, top_map, bottom_map, cur_song;
const uint8_t *cur_map_ptr = NULL;
const hUGESong_t *cur_song_ptr = NULL;

uint8_t boss_pos_x, boss_pos_y, boss_hp, boss_state, boss_dmg_timer,
boss_init_pos_x, boss_init_pos_y, boss_atk_timer, boss_width, boss_height,
snakeball_pos_x, snakeball_pos_y;

const metasprite_t *boss_sprite;

void play_music(void)
{
	saved_bank = CURRENT_BANK;
	SWITCH_ROM(FAR_SEG(cur_song));
	hUGE_dosound();

	if (cur_state == GAME_STATE && (ESCAPE)) {
		for (uint8_t i = 0; i < rand(); i++)
			hUGE_dosound();
	}

	SWITCH_ROM(saved_bank);
}

inline void write_text(const uint8_t X, const uint8_t Y,
const char *const TEXT)
{
	set_bkg_tiles(X, Y, strlen(TEXT), 1, TEXT);
}

uint8_t log(uint8_t n)
{
	static uint8_t result;
	result = 0;

	while (n > 1) {
		n >>= 1;
		result++;
	}

	return result;
}

inline uint8_t abs(int16_t n)
{
	return (n < 0) ? -n : n;
}

inline void opt_update(const uint8_t OPT)
{
	write_text(0b10000, PAUSE_IDXS[log(OPT)],
	(options & OPT) ? "On " : "Off");
}

void reset_sound(void)
{
	if (SFX_ON)
		rAUDTERM |= 0b10001;
	else
		rAUDTERM &= ~(0b10001);
	if (MUSIC_ON)
		rAUDTERM |= 0b11101110;
	else
		rAUDTERM &= ~(0b11101110);
}

void init_state(const State STATE)
{
	prev_prev_state = prev_state;
	prev_state = cur_state;
	cur_state = STATE;

	switch (cur_state) {
	case TITLE_STATE:
		HIDE_SPRITES;
		HIDE_WIN;
		HIDE_BKG;
		
		SWITCH_ROM(BANK(BKG_TITLE_SCREEN));
		set_bkg_1bpp_data(0, 0b10011, BKG_TITLE_SCREEN);
		SWITCH_ROM(BANK(BKG_LK_SLEEP));
		set_bkg_1bpp_data(0b10011, 0b1000, BKG_LK_SLEEP);
		SWITCH_ROM(BANK(BKG_NUMBERS));
		set_bkg_1bpp_data(0b110000, 0b1010, BKG_NUMBERS);

		if ((lv_p_ranks & 0b111111) == 0b111111) {
			SWITCH_ROM(BANK(MAP_TITLE_SCREEN_COMPLETE));
			set_bkg_tiles(0, 0, 0b10100, 0b10010, MAP_TITLE_SCREEN_COMPLETE);
		} else {
			SWITCH_ROM(BANK(MAP_TITLE_SCREEN));
			set_bkg_tiles(0, 0, 0b10100, 0b10010, MAP_TITLE_SCREEN);
		}

		write_text(0b1000, 0b1111, "2026");
		write_text(0b10, 0b10000, "Bit Bang Games");
		write_text(0, 0, "v0p1");
		write_text(0, 1, "Code GPLv3");

		INIT_SONG(MUS_TITLE)

		SHOW_BKG;
		break;

	case GAME_STATE:
		init_map_nb(cur_map);

		if (P_RANK)
			SHOW_WIN;
		SHOW_SPRITES;
		break;

	case OPTIONS_STATE:
		BLANK_SCREEN;

		write_text(0b110, 0, "Options");

		write_text(0b10, PAUSE_IDXS[0], "Music");
		opt_update(OPT_MUSIC);

		write_text(0b10, PAUSE_IDXS[1], "Sound Effects");
		opt_update(OPT_SFX);

		write_text(0b10, PAUSE_IDXS[0b10], "Half Speed");
		opt_update(OPT_HALF_SPEED);

		write_text(0b10, PAUSE_IDXS[0b11], "Invincible");
		opt_update(OPT_INVINC);

		pause_idx = 0;
		set_bkg_tile_xy(0, PAUSE_IDXS[pause_idx], 0b1111111);
		break;

	case PAUSE_STATE:
		HIDE_WIN;
		HIDE_SPRITES;

		BLANK_SCREEN;

		write_text(0b1000, 0, "Pause");

		write_text(0b100, PAUSE_IDXS[0], "Restart from");
		write_text(0b101, PAUSE_IDXS[0] + 1, "Checkpoint");

		write_text(0b100, PAUSE_IDXS[1], "Restart from");
		write_text(0b101, PAUSE_IDXS[1] + 1, "Beginning");

		write_text(0b101, PAUSE_IDXS[0b10], "Return to");
		write_text(0b100, PAUSE_IDXS[0b10] + 1, "Level Select");

		write_text(0b110, PAUSE_IDXS[0b11], "Options");

		set_bkg_tile_xy(0b10, PAUSE_IDXS[pause_idx], 0b1111111);
		break;

	case LV_SEL_STATE:
		HIDE_BKG;
		HIDE_WIN;
		HIDE_SPRITES;
	
		snakeball_pos_x = 0;
		snakeball_pos_y = 0;

		INIT_SONG(MUS_LV_SEL)
		BLANK_SCREEN;

		write_text(0b10, LV_SEL_IDXS[FACTORY], "Forgotten Factory");
		write_text(0b10, LV_SEL_IDXS[SEAFLOOR], "Winding Waters");
		write_text(0b10, LV_SEL_IDXS[POWER_PLANT], "Gaudy Generator");
		write_text(0b10, LV_SEL_IDXS[FUNHOUSE], "Flippant Funhouse");
		write_text(0b10, LV_SEL_IDXS[DUMP], "Suffering Scraps");
		write_text(0b10, LV_SEL_IDXS[TOWER],
		((lv_clears & 0b11111) == 0b11111) ? "Agon Ascension" : "LOCKED");

		for (uint8_t i = 0; i < 0b110; i++) {
			if (lv_p_ranks & (1 << i))
				write_text(0b10, LV_SEL_IDXS[i] + 1, "PERFECT");
			else if (lv_clears & (1 << i))
				write_text(0b10, LV_SEL_IDXS[i] + 1, "CLEAR");
		}

		lv_sel_idx = cur_level;
		set_bkg_tile_xy(0, LV_SEL_IDXS[lv_sel_idx], 0b1111111);

		SHOW_BKG;
		break;

	case LV_CLEAR_STATE:
		if (lv_clears == 0)
			new_save = 0;

		lv_clears |= (1 << cur_level);
		if (P_RANK) {
			INIT_SONG(MUS_LV_CLEAR_P_RANK)
			lv_p_ranks |= (1 << cur_level);
		} else {
			INIT_SONG(MUS_LV_CLEAR)
		}
		break;

	case ENDING_STATE:
		HIDE_SPRITES;
		HIDE_WIN;
		HIDE_BKG;

		SWITCH_ROM(BANK(BKG_TITLE_SCREEN));
		set_bkg_1bpp_data(0, 0b10011, BKG_TITLE_SCREEN);
		INIT_SONG(MUS_TITLE)
		SWITCH_ROM(BANK(MAP_ENDING));
		cur_map = FP(MAP_ENDING);
		set_bkg_tiles(0, 0, 0b10100, 0b10010, MAP_ENDING);
		SHOW_BKG;
	}
}

void main(void)
{
	ENABLE_RAM;
	SWITCH_ROM(1);
	SWITCH_RAM(0);

	if (new_save) {
		options = 0b11;
		lv_clears = 0;
		lv_p_ranks = 0;
	}

	#ifdef DEBUG
	new_save = 0;
	lv_clears = UINT8_MAX;
	lv_p_ranks = UINT8_MAX;
	#endif

	rAUDENA = AUDENA_ON;
	if (SFX_ON)
		rAUDTERM |= 0b10001;
	add_VBL((int_handler)sfx_play_isr);
	if (MUSIC_ON)
		rAUDTERM |= 0b11101110;
	add_VBL((int_handler)play_music);
	rAUDVOL = 0b1110111;

	// Window layer displays at the bottom right
	WX_REG = 0b10010111;
	WY_REG = 0b10000000;

	SWITCH_ROM(BANK(BKG_UPPERCASE));
	set_bkg_1bpp_data(0b1000001, 0b11010, BKG_UPPERCASE);
	SWITCH_ROM(BANK(BKG_LOWERCASE));
	set_bkg_1bpp_data(0b1100001, 0b11010, BKG_LOWERCASE);
	SWITCH_ROM(BANK(BKG_CHECKPOINT));
	set_bkg_1bpp_data(0b1111011, 0b101, BKG_CHECKPOINT);

	init_state(TITLE_STATE);

	for (;;) {
		joy_prev = joy;
		joy = joypad();

		switch (cur_state) {
		case TITLE_STATE:
			if ((joy & J_UP) && (joy & J_SELECT) && (joy & J_B) && !(joy_prev & J_B)) {
				new_save = 1;
				lv_clears = 0;
				lv_p_ranks = 0;
				PLAY_SOUND(SFX_DAMAGE);
			}

			if (joy & (J_A | J_START) && !(joy_prev & (J_A | J_START))) {
				HIDE_BKG;
				
				SWITCH_ROM(BANK(BKG_P_RANK));
				set_bkg_1bpp_data(0b11100, 0b100, BKG_P_RANK);
				set_win_tile_xy(0, 0, 0b11100);
				set_win_tile_xy(0, 1, 0b11101);
				set_win_tile_xy(1, 0, 0b11110);
				set_win_tile_xy(1, 1, 0b11111);

				SWITCH_ROM(BANK(BKG_SPIKES_SPRING));
				set_bkg_1bpp_data(0b10, 0b101, BKG_SPIKES_SPRING);

				SWITCH_ROM(BANK(BKG_DR_AGON_LOGO));
				set_bkg_1bpp_data(0b100001, 0b1100, BKG_DR_AGON_LOGO);

				SWITCH_ROM(BANK(SPR_LEAD_KID));
				set_sprite_1bpp_data(0, 0b101, SPR_LEAD_KID);
				SWITCH_ROM(BANK(SPR_TREASURE));
				set_sprite_1bpp_data(0b101, 0b11, SPR_TREASURE);

				if (new_save) {
					cur_checkpoint = 0;
					checkpoint_dmg = 0;
					init_level(FACTORY);
				} else {
					init_state(LV_SEL_STATE);
				}

				SHOW_BKG;
			}
			break;

		case GAME_STATE:
			lead_kid_update();
			map_update();
			if (TREASURE_APPEAR)
				treasure_update();

			if (cur_checkpoint == 0b10) {
				if (abs((int16_t)pos_x - (int16_t)boss_pos_x) < (boss_width >> 1)
				&& abs((int16_t)pos_y - (int16_t)boss_pos_y) < (boss_height >> 1)) {
					take_damage();
				}
				if (abs((int16_t)pos_x - (int16_t)snakeball_pos_x) < 0b100
				&& abs((int16_t)pos_y - (int16_t)snakeball_pos_y) < 0b100) {
					take_damage();
					HIDE_SNAKEBALL
				}
				boss_update();
			}

			if (joy & J_START && !(joy_prev & J_START))
				init_state(PAUSE_STATE);

			if (joy & J_SELECT && !(joy_prev & J_SELECT)) {
				if (cur_checkpoint > 1)
					cur_checkpoint = 1;
				restart_from_checkpoint();
			}

			if (HALF_SPEED)
				vsync();

			break;

		case OPTIONS_STATE:
			if (joy & (J_B | J_START) && !(joy_prev & (J_B | J_START))) {
				just_paused = 1;
				init_state(prev_prev_state);
			}

			if (joy & J_DOWN && !(joy_prev & J_DOWN)) {
				set_bkg_tile_xy(0, PAUSE_IDXS[pause_idx], 0b100000);
				pause_idx = (pause_idx == 0b11) ? 0 : pause_idx + 1;
				set_bkg_tile_xy(0, PAUSE_IDXS[pause_idx], 0b1111111);
			}

			if (joy & J_UP && !(joy_prev & J_UP)) {
				set_bkg_tile_xy(0, PAUSE_IDXS[pause_idx], 0b100000);
				pause_idx = (pause_idx == 0) ? 0b11 : pause_idx - 1;
				set_bkg_tile_xy(0, PAUSE_IDXS[pause_idx], 0b1111111);
			}

			if (joy & J_A && !(joy_prev & J_A)) {
				options ^= 1 << pause_idx;
				opt_update(1 << pause_idx);

				if (HALF_SPEED || INVINCIBLE) {
					P_RANK_FALSE
				}

				if (1 << pause_idx == OPT_MUSIC)
					rAUDTERM ^= 0b11101110;

				else if (1 << pause_idx == OPT_SFX)
					rAUDTERM ^= 0b10001;
			}
			break;

		case PAUSE_STATE:
			if (joy & (J_B | J_START) && !(joy_prev & (J_B | J_START))) {
				just_paused = 1;
				init_state(prev_state);
			}

			if (joy & J_DOWN && !(joy_prev & J_DOWN)) {
				set_bkg_tile_xy(0b10, PAUSE_IDXS[pause_idx], 0b100000);
				pause_idx = (pause_idx == 0b11) ? 0: pause_idx + 1;
				set_bkg_tile_xy(0b10, PAUSE_IDXS[pause_idx], 0b1111111);
			}

			if (joy & J_UP && !(joy_prev & J_UP)) {
				set_bkg_tile_xy(0b10, PAUSE_IDXS[pause_idx], 0b100000);
				pause_idx = (pause_idx == 0) ? 0b11 : pause_idx - 1;
				set_bkg_tile_xy(0b10, PAUSE_IDXS[pause_idx], 0b1111111);
			}

			if (joy & J_A && !(joy_prev && J_A)) {
				switch (pause_idx) {
				case 0:
					if (cur_checkpoint > 1)
						cur_checkpoint = 1;
					restart_from_checkpoint();
					break;

				case 1:
					cur_checkpoint = 0;
					checkpoint_dmg = 0;
					restart_from_checkpoint();
					break;

				case 0b10:
					(lv_clears & 1) ? init_state(LV_SEL_STATE) : PLAY_SOUND(SFX_BONK);
					break;

				case 0b11:
					init_state(OPTIONS_STATE);
				}
			}
			break;

		case LV_SEL_STATE:
			if (joy & J_DOWN && !(joy_prev & J_DOWN)) {
				set_bkg_tile_xy(0, LV_SEL_IDXS[lv_sel_idx], 0b100000);
				lv_sel_idx = (lv_sel_idx == TOWER) ? 0 :  lv_sel_idx + 1;
				set_bkg_tile_xy(0, LV_SEL_IDXS[lv_sel_idx], 0b1111111);
			}

			if (joy & J_UP && !(joy_prev & J_UP)) {
				set_bkg_tile_xy(0, LV_SEL_IDXS[lv_sel_idx], 0b100000);
				lv_sel_idx = (lv_sel_idx == 0) ? TOWER :  lv_sel_idx - 1;
				set_bkg_tile_xy(0, LV_SEL_IDXS[lv_sel_idx], 0b1111111);
			}

			if (joy & (J_A | J_START) && !(joy_prev & (J_A | J_START))) {
				if ((lv_clears & 0b11111) != 0b11111 && lv_sel_idx == TOWER) {
					PLAY_SOUND(SFX_BONK);
				} else {
					P_RANK_FALSE
					cur_checkpoint = 0;
					init_level(lv_sel_idx);
				}
			}
	
			break;

		case LV_CLEAR_STATE:
			lv_clear_timer++;

			if (boss_pos_y < 0b11101111)
				boss_pos_y += 0b100;
			move_metasprite_flipy(boss_sprite, 0b1000, 0, 0b1000,
			boss_pos_x + 0b1000, boss_pos_y + 0b10000);

			if (lv_clear_timer == (P_RANK ? LV_CLEAR_TIMER_MAX << 1 : LV_CLEAR_TIMER_MAX)) {
				lv_clear_timer = 0;
				if (cur_level == TOWER)
					init_state(ENDING_STATE);
				else if ((lv_p_ranks & 0b111111) == 0b111111)
					init_state(TITLE_STATE);
				else
					init_state(LV_SEL_STATE);
			}

			break;

		case ENDING_STATE:
			if (joy & (J_A | J_B | J_START) && !(joy_prev & (J_A | J_B | J_START))) {
				if (cur_map == FP(MAP_ENDING)) {
					SWITCH_ROM(BANK(MAP_ENDING_ALT));
					set_bkg_tiles(0, 0, 0b10100, 0b10010, MAP_ENDING_ALT);
					cur_map = FP(MAP_ENDING_ALT);
					PLAY_SOUND(SFX_BOSS_DMG);

					write_text(0, 1, "Thanks for Playing");

				} else {
					init_state(TITLE_STATE);
				}
			}
		}

		vsync();
	}
}
