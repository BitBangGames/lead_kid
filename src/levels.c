#include <gbdk/platform.h>
#include <gbdk/far_ptr.h>
#include <gbdk/metasprites.h>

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
#include "spr_data.h"

Level cur_level;
uint8_t cur_checkpoint, num_solid_tiles;

void restart_from_checkpoint(void)
{
	TREASURE_APPEAR_FALSE
	if (p_rank_on_checkpoint && !((INVINCIBLE) || (HALF_SPEED))) {
		P_RANK_TRUE
	} else {
		P_RANK_FALSE
	}

	init_level(cur_level);
}

void init_level(const Level LEVEL)
{
	cur_level = LEVEL;
	HIDE_SNAKEBALL
	hide_sprites_range(0b100, MAX_HARDWARE_SPRITES);
	if (cur_checkpoint == 0) {
		checkpoint_dmg = 0;
		checkpoint_reached = 0;
		p_rank_on_checkpoint = 0;
	}
	damage = checkpoint_dmg;
	ESCAPE_FALSE;

	switch (cur_level) {
	case FACTORY:
		SWITCH_ROM(BANK(BKG_FACTORY));
		set_bkg_1bpp_data(0, 0b10, BKG_FACTORY);
		SWITCH_ROM(BANK(BKG_CONVEYORS));
		set_bkg_1bpp_data(0b111, 0b10, BKG_CONVEYORS);
		SWITCH_ROM(BANK(SPR_BOSS_FACTORY));
		set_sprite_1bpp_data(0b1000, 0b101, SPR_BOSS_FACTORY);

		num_solid_tiles = 0b1001;

		switch (cur_checkpoint) {
		case 0:
			cur_map = FP(MAP_FACTORY_0);
			init_pos_x = 0b1000000;
			init_pos_y = 0b1111000;
			break;
		default:
			cur_map = FP(MAP_FACTORY_111);
			init_pos_x = 0b1000;
			init_pos_y = 0b1101000;
		}

		break;

	case SEAFLOOR:
		SWITCH_ROM(BANK(BKG_SEAFLOOR));
		set_bkg_1bpp_data(0, 0b10, BKG_SEAFLOOR);
		SWITCH_ROM(BANK(BKG_CURRENT));
		set_bkg_1bpp_data(0b111, 1, BKG_CURRENT);
		SWITCH_ROM(BANK(SPR_BOSS_SEAFLOOR));
		set_sprite_1bpp_data(0b1000, 0b1010, SPR_BOSS_SEAFLOOR);
		SWITCH_ROM(BANK(SPR_SNAKEBALL));
		set_sprite_1bpp_data(0b10010, 1, SPR_SNAKEBALL);

		num_solid_tiles = 0b111;

		switch (cur_checkpoint) {
		case 0:
			cur_map = FP(MAP_SEAFLOOR_0);
			init_pos_x = 0b110000;
			init_pos_y = 0b1101000;
			break;
		default:
			cur_map = FP(MAP_SEAFLOOR_1011);
			init_pos_x = 0b1100000;
			init_pos_y = 0b100000;
		}
		break;

	case POWER_PLANT:
		SWITCH_ROM(BANK(BKG_POWER_PLANT));
		set_bkg_1bpp_data(0, 0b10, BKG_POWER_PLANT);
		SWITCH_ROM(BANK(BKG_ON_OFF));
		set_bkg_1bpp_data(0b111, 0b10, BKG_ON_OFF);
		SWITCH_ROM(BANK(SPR_BOSS_POWER_PLANT));
		set_sprite_1bpp_data(0b1000, 0b10, SPR_BOSS_POWER_PLANT);

		num_solid_tiles = 0b1000;

		switch (cur_checkpoint) {
		case 0:
			cur_map = FP(MAP_POWER_PLANT_0);
			init_pos_x = 0b1000000;
			init_pos_y = 0b1110000;
			break;
		default:
			cur_map = FP(MAP_POWER_PLANT_1001);
			init_pos_x = 0b1010000;
			init_pos_y = 0b101000;
		}
		break;

	case FUNHOUSE:
		SWITCH_ROM(BANK(BKG_FUNHOUSE));
		set_bkg_1bpp_data(0, 0b10, BKG_FUNHOUSE);
		SWITCH_ROM(BANK(SPR_BOSS_FUNHOUSE));
		set_sprite_1bpp_data(0b1000, 0b101, SPR_BOSS_FUNHOUSE);

		num_solid_tiles = 0b111;

		switch (cur_checkpoint) {
		case 0:
			cur_map = FP(MAP_FUNHOUSE_0);
			init_pos_x = 0b111000;
			init_pos_y = 0b01010000;
			break;

		default:
			cur_map = FP(MAP_FUNHOUSE_1001);
			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;
			
		}

		break;

	case DUMP:
		SWITCH_ROM(BANK(BKG_DUMP));
		set_bkg_1bpp_data(0, 0b10, BKG_DUMP);
		SWITCH_ROM(BANK(BKG_SINK));
		set_bkg_1bpp_data(0b111, 1, BKG_SINK);
		SWITCH_ROM(BANK(SPR_BOSS_DUMP));
		set_sprite_1bpp_data(0b1000, 0b1100, SPR_BOSS_DUMP);

		num_solid_tiles = 0b1000;

		switch (cur_checkpoint) {
		case 0:
			cur_map = FP(MAP_DUMP_0);
			init_pos_x = 0b100000;
			init_pos_y = 0b1010000;
			break;

		default:
			cur_map = FP(MAP_DUMP_111);
			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;
		}

		break;

	default:
		SWITCH_ROM(BANK(BKG_TOWER));
		set_bkg_1bpp_data(0, 0b10, BKG_TOWER);
		SWITCH_ROM(BANK(SPR_DR_AGON));
		set_sprite_1bpp_data(0b1000, 0b101, SPR_DR_AGON);

		num_solid_tiles = 0b111;

		switch (cur_checkpoint) {
		case 0:
			cur_map = FP(MAP_TOWER_0);
			init_pos_x = 0b110000;
			init_pos_y = 0b1100000;
			break;

		default:
			cur_map = FP(MAP_TOWER_1000);
			init_pos_x = 0b1101000;
			init_pos_y = 0b1111000;
		}
	}
	
	pos_x = init_pos_x;
	pos_y = init_pos_y;
	vel_y = 0;

	init_state(GAME_STATE);
	switch_song();
}

void switch_song(void)
{
	if (cur_level == TOWER) {
		INIT_SONG(MUS_TOWER);

	} else if (cur_checkpoint == 0b10) {
		INIT_SONG(MUS_BOSS)

	} else {
		switch (cur_level) {
		case FACTORY:
			INIT_SONG(MUS_FACTORY)
			break;

		case POWER_PLANT:
			INIT_SONG(MUS_POWER_PLANT)
			break;

		case FUNHOUSE:
			INIT_SONG(MUS_FUNHOUSE)
			break;

		default:
			INIT_SONG(MUS_SEAFLOOR)
		}
	}
}
