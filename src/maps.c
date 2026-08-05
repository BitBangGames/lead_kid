#pragma bank 255

#include <gbdk/platform.h>
#include <gbdk/far_ptr.h>
#include <gbdk/metasprites.h>

#include "hUGEDriver.h"
#include "bosses.h"
#include "lead_kid.h"
#include "levels.h"
#include "maps.h"
#include "main.h"
#include "treasure.h"
#include "map_data.h"
#include "spr_data.h"

BANKREF(MAPS)

inline void checkpoint_update(void) NONBANKED
{
	cur_checkpoint = 1;
	checkpoint_dmg = damage;
	hide_sprites_range(0b100, MAX_HARDWARE_SPRITES);
}

void init_map_nb(const FAR_PTR MAP) NONBANKED
{
	SWITCH_ROM(FAR_SEG(MAP));
	cur_map_ptr = FAR_OFS(MAP);
	set_bkg_tiles(0, 0, 0b10100, 0b10010, cur_map_ptr);
	ON_OFF_SWAPPED_FALSE;
	init_map(MAP);
}

void init_map(const FAR_PTR MAP) BANKED
{
	cur_map = MAP;
	TREASURE_APPEAR_FALSE

	switch (cur_level) {
	case FACTORY:
		if (cur_map == FP(MAP_FACTORY_0)) {
			right_map = FP(MAP_FACTORY_10);
			left_map = FP(MAP_FACTORY_1);
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_FACTORY_1)) {
			right_map = FP(MAP_FACTORY_0);
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_FACTORY_10)) {
			right_map = FP(MAP_FACTORY_11);
			left_map = FP(MAP_FACTORY_0);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1001000;

		} else if (cur_map == FP(MAP_FACTORY_11)) {
			right_map = FP(MAP_FACTORY_100);
			left_map = FP(MAP_FACTORY_10);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1010000;

		} else if (cur_map == FP(MAP_FACTORY_100)) {
			right_map = FP(MAP_FACTORY_101);
			left_map = FP(MAP_FACTORY_11);
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_FACTORY_101)) {
			right_map = NULL;
			left_map = FP(MAP_FACTORY_100);
			top_map = FP(MAP_FACTORY_110);
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1110000;

		} else if (cur_map == FP(MAP_FACTORY_110)) {
			right_map = FP(MAP_FACTORY_111);
			left_map = NULL;
			top_map = NULL;
			bottom_map = FP(MAP_FACTORY_101);

			init_pos_x = 0b110000;
			init_pos_y = 0b1111000;

		} else if (cur_map == FP(MAP_FACTORY_111)) {
			right_map = FP(MAP_FACTORY_1000);
			left_map = FP(MAP_FACTORY_110);
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_FACTORY_1000)) {
			checkpoint_update();

			right_map = FP(MAP_FACTORY_1001);
			left_map = FP(MAP_FACTORY_111);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1100000;

		} else if (cur_map == FP(MAP_FACTORY_1001)) {
			right_map = FP(MAP_FACTORY_1010);
			left_map = FP(MAP_FACTORY_1000);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1000000;

		} else if (cur_map == FP(MAP_FACTORY_1010)) {
			right_map = FP(MAP_FACTORY_1011);
			left_map = FP(MAP_FACTORY_1001);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1000000;
			
		} else if (cur_map == FP(MAP_FACTORY_1011)) {
			treasure_pos_x = 0b101000;
			treasure_pos_y = 0b101000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;

			right_map = FP(MAP_FACTORY_1100);
			left_map = FP(MAP_FACTORY_1010);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1101000;

		} else if (cur_map == FP(MAP_FACTORY_1100)) {
			right_map = FP(MAP_FACTORY_1110);
			left_map = FP(MAP_FACTORY_1011);
			top_map = FP(MAP_FACTORY_1101);
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_FACTORY_1101)) {
			right_map = NULL;
			left_map = NULL;
			top_map = NULL;
			bottom_map = FP(MAP_FACTORY_1100);

			init_pos_x = 0b10000;
			init_pos_y = 0b1110000;

		} else if (cur_map == FP(MAP_FACTORY_1110)) {
			right_map = FP(MAP_FACTORY_1111);
			left_map = FP(MAP_FACTORY_1100);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1100000;

		} else if (cur_map == FP(MAP_FACTORY_1111)) {
			right_map = NULL;
			left_map = FP(MAP_FACTORY_1110);
			top_map = NULL;
			bottom_map = FP(MAP_FACTORY_10000);

			init_pos_x = 0b1000;
			init_pos_y = 0b1010000;

		} else {
			cur_checkpoint = 0b10;
			
			boss_width = 0b100000;
			boss_height = 0b10000;
			boss_init_pos_x = 0b10001000;
			boss_init_pos_y = BOSS_FACTORY_INIT_Y;

			right_map = NULL;
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000000;
			init_pos_y = 0b1110000;

			init_boss();
		}

		break;

	case SEAFLOOR:
		if (cur_map == FP(MAP_SEAFLOOR_0)) {
			right_map = FP(MAP_SEAFLOOR_1);
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_SEAFLOOR_1)) {
			right_map = NULL;
			left_map = FP(MAP_SEAFLOOR_0);
			top_map = NULL;
			bottom_map = FP(MAP_SEAFLOOR_10);

			init_pos_x = 0b1000;
			init_pos_y = 0b1001000;

		} else if (cur_map == FP(MAP_SEAFLOOR_10)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_SEAFLOOR_1);
			bottom_map = FP(MAP_SEAFLOOR_11);
		
		} else if (cur_map == FP(MAP_SEAFLOOR_11)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_SEAFLOOR_10);
			bottom_map = FP(MAP_SEAFLOOR_100);

			init_pos_x = 0b1000000;
			init_pos_y = 0b110000;

		} else if (cur_map == FP(MAP_SEAFLOOR_100)) {
			right_map = FP(MAP_SEAFLOOR_101);
			left_map = NULL;
			top_map = FP(MAP_SEAFLOOR_11);
			bottom_map = NULL;

			init_pos_x = 0b1000000;
			init_pos_y = 0b1111000;
			
		} else if (cur_map == FP(MAP_SEAFLOOR_101)) {
			right_map = FP(MAP_SEAFLOOR_110);
			left_map = FP(MAP_SEAFLOOR_100);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b1001000;

		} else if (cur_map == FP(MAP_SEAFLOOR_110)) {
			right_map = FP(MAP_SEAFLOOR_111);
			left_map = FP(MAP_SEAFLOOR_101);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1100000;
		
		} else if (cur_map == FP(MAP_SEAFLOOR_111)) {
			right_map = NULL;
			left_map = FP(MAP_SEAFLOOR_110);
			top_map = NULL;
			bottom_map = FP(MAP_SEAFLOOR_1000);

			init_pos_x = 0b1000;
			init_pos_y = 0b1100000;

		} else if (cur_map == FP(MAP_SEAFLOOR_1000)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_SEAFLOOR_111);
			bottom_map = FP(MAP_SEAFLOOR_1001);

			init_pos_x = 0b10010000;
			init_pos_y = 0b11000;

		} else if (cur_map == FP(MAP_SEAFLOOR_1001)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_SEAFLOOR_1000);
			bottom_map = FP(MAP_SEAFLOOR_1010);

			init_pos_x = 0b10000;
			init_pos_y = 0b11000;

		} else if (cur_map == FP(MAP_SEAFLOOR_1010)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_SEAFLOOR_1001);
			bottom_map = FP(MAP_SEAFLOOR_1011);

			init_pos_x = 0b11000;
			init_pos_y = 0b1101000;

		} else if (cur_map == FP(MAP_SEAFLOOR_1011)) {
			checkpoint_update();
			
			right_map = NULL;
			left_map = FP(MAP_SEAFLOOR_1100);
			top_map = FP(MAP_SEAFLOOR_1010);
			bottom_map = NULL;

			init_pos_x = 0b1100000;
			init_pos_y = 0b100000;
		
		} else if (cur_map == FP(MAP_SEAFLOOR_1100)) {
			treasure_pos_x = 0b10001000;
			treasure_pos_y = 0b110000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;

			right_map = FP(MAP_SEAFLOOR_1011);
			left_map = FP(MAP_SEAFLOOR_1101);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;
		
		} else if (cur_map == FP(MAP_SEAFLOOR_1101)) {
			right_map = FP(MAP_SEAFLOOR_1100);
			left_map = FP(MAP_SEAFLOOR_1110);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b110000;
		
		} else if (cur_map == FP(MAP_SEAFLOOR_1110)) {
			right_map = FP(MAP_SEAFLOOR_1101);
			left_map = FP(MAP_SEAFLOOR_1111);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;
		
		} else if (cur_map == FP(MAP_SEAFLOOR_1111)) {
			right_map = FP(MAP_SEAFLOOR_1110);
			left_map = FP(MAP_SEAFLOOR_10000);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b1110000;
		
		} else if (cur_map == FP(MAP_SEAFLOOR_10000)) {
			right_map = FP(MAP_SEAFLOOR_1111);
			left_map = NULL;
			top_map = NULL;
			bottom_map = FP(MAP_SEAFLOOR_10001);

			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;
		
		} else {
			cur_checkpoint = 0b10;

			boss_width = 0b110000;
			boss_height = 0b1000000;
			boss_init_pos_x = 0b1010000;
			boss_init_pos_y = 0b1100000;

			right_map = NULL;
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b101000;
			init_pos_y = 0b1101000;

			init_boss();
		}

		break;

	case POWER_PLANT:
		if (cur_map == FP(MAP_POWER_PLANT_0)) {
			right_map = FP(MAP_POWER_PLANT_1);
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_POWER_PLANT_1)) {
			right_map = FP(MAP_POWER_PLANT_10);
			left_map = FP(MAP_POWER_PLANT_0);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b100000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_10)) {
			right_map = FP(MAP_POWER_PLANT_11);
			left_map = FP(MAP_POWER_PLANT_1);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b1000000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_11)) {
			right_map = NULL;
			left_map = FP(MAP_POWER_PLANT_10);
			top_map = NULL;
			bottom_map = FP(MAP_POWER_PLANT_100);

			init_pos_x = 0b1000;
			init_pos_y = 0b1001000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_100)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_11);
			bottom_map = FP(MAP_POWER_PLANT_101);

			init_pos_x = 0b1111000;
			init_pos_y = 0b100000;

		} else if (cur_map == FP(MAP_POWER_PLANT_101)) {
			right_map = FP(MAP_POWER_PLANT_110);
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_100);
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b1100000;

		} else if (cur_map == FP(MAP_POWER_PLANT_110)) {
			right_map = NULL;
			left_map = FP(MAP_POWER_PLANT_101);
			top_map = NULL;
			bottom_map = FP(MAP_POWER_PLANT_111);

			init_pos_x = 0b10000;
			init_pos_y = 0b101000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_111)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_110);
			bottom_map = FP(MAP_POWER_PLANT_1000);

			init_pos_x = 0b10000;
			init_pos_y = 0b1100000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1000)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_111);
			bottom_map = FP(MAP_POWER_PLANT_1001);

			init_pos_x = 0b1010000;
			init_pos_y = 0b110000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1001)) {
			checkpoint_update();
			
			right_map = FP(MAP_POWER_PLANT_1010);
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_1000);
			bottom_map = NULL;

			init_pos_x = 0b1010000;
			init_pos_y = 0b101000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1010)) {
			right_map = FP(MAP_POWER_PLANT_1011);
			left_map = FP(MAP_POWER_PLANT_1001);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b10000000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1011)) {
			right_map = FP(MAP_POWER_PLANT_1100);
			left_map = FP(MAP_POWER_PLANT_1010);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b111000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1100)) {
			right_map = FP(MAP_POWER_PLANT_1110);
			left_map = FP(MAP_POWER_PLANT_1011);
			top_map = NULL;
			bottom_map = FP(MAP_POWER_PLANT_1101);

			init_pos_x = 0b1000;
			init_pos_y = 0b111000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1101)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_1100);
			bottom_map = NULL;

			init_pos_x = 0b110000;
			init_pos_y = 0b1010000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1110)) {
			right_map = NULL;
			left_map = FP(MAP_POWER_PLANT_1100);
			top_map = NULL;
			bottom_map = FP(MAP_POWER_PLANT_1111);

			init_pos_x = 0b1000;
			init_pos_y = 0b110000;
			
		} else if (cur_map == FP(MAP_POWER_PLANT_1111)) {
			treasure_pos_x = 0b10000;
			treasure_pos_y = 0b1111000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;

			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_POWER_PLANT_1110);
			bottom_map = FP(MAP_POWER_PLANT_10000);

			init_pos_x = 0b10001000;
			init_pos_y = 0b101000;
			
		} else {
			cur_checkpoint = 0b10;

			boss_width = 0b1000;
			boss_height = 0b1000;
			boss_init_pos_x = 0b1010000;
			boss_init_pos_y = 0b11000;

			right_map = NULL;
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b100000;
			init_pos_y = 0b1110000;

			init_boss();
		}

		break;

	case FUNHOUSE:
		if (cur_map == FP(MAP_FUNHOUSE_0)) {
			right_map = FP(MAP_FUNHOUSE_1);
			left_map = FP(MAP_FUNHOUSE_1111);
			top_map = FP(MAP_FUNHOUSE_1110);
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_FUNHOUSE_1)) {
			right_map = FP(MAP_FUNHOUSE_10);
			left_map = FP(MAP_FUNHOUSE_0);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b1101000;

		} else if (cur_map == FP(MAP_FUNHOUSE_10)) {
			right_map = NULL;
			left_map = FP(MAP_FUNHOUSE_1);
			top_map = NULL;
			bottom_map = FP(MAP_FUNHOUSE_11);

			init_pos_x = 0b10000;
			init_pos_y = 0b1000000;

		} else if (cur_map == FP(MAP_FUNHOUSE_11)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_FUNHOUSE_10);
			bottom_map = FP(MAP_FUNHOUSE_100);

			init_pos_x = 0b10010000;
			init_pos_y = 0b1111000;

		} else if (cur_map == FP(MAP_FUNHOUSE_100)) {
			right_map = FP(MAP_FUNHOUSE_101);
			left_map = NULL;
			top_map = FP(MAP_FUNHOUSE_11);
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b1110000;

		} else if (cur_map == FP(MAP_FUNHOUSE_101)) {
			right_map = NULL;
			left_map = FP(MAP_FUNHOUSE_100);
			top_map = NULL;
			bottom_map = FP(MAP_FUNHOUSE_110);

			init_pos_x = 0b1000;
			init_pos_y = 0b1110000;

		} else if (cur_map == FP(MAP_FUNHOUSE_110)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_FUNHOUSE_101);
			bottom_map = FP(MAP_FUNHOUSE_111);

			init_pos_x = 0b10001000;
			init_pos_y = 0b11000;

		} else if (cur_map == FP(MAP_FUNHOUSE_111)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_FUNHOUSE_110);
			bottom_map = FP(MAP_FUNHOUSE_1000);

			init_pos_x = 0b1011000;
			init_pos_y = 0b10000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1000)) {
			right_map = NULL;
			left_map = FP(MAP_FUNHOUSE_1001);
			top_map = FP(MAP_FUNHOUSE_111);
			bottom_map = NULL;

			init_pos_x = 0b1100000;
			init_pos_y = 0b110000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1001)) {
			checkpoint_update();
			
			right_map = FP(MAP_FUNHOUSE_1000);
			left_map = FP(MAP_FUNHOUSE_1010);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1010)) {
			right_map = FP(MAP_FUNHOUSE_1001);
			left_map = NULL;
			top_map = FP(MAP_FUNHOUSE_1011);
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b1001000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1011)) {
			treasure_pos_x = 0b1010000;
			treasure_pos_y = 0b11000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;
			
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_FUNHOUSE_1100);
			bottom_map = FP(MAP_FUNHOUSE_1010);

			init_pos_x = 0b111000;
			init_pos_y = 0b1111000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1100)) {
			right_map = FP(MAP_FUNHOUSE_1101);
			left_map = NULL;
			top_map = NULL;
			bottom_map = FP(MAP_FUNHOUSE_1011);

			init_pos_x = 0b1001000;
			init_pos_y = 0b1111000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1101)) {
			right_map = FP(MAP_FUNHOUSE_1110);
			left_map = FP(MAP_FUNHOUSE_1100);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b1000;
			init_pos_y = 0b110000;

		} else if (cur_map == FP(MAP_FUNHOUSE_1110)) {
			right_map = NULL;
			left_map = FP(MAP_FUNHOUSE_1101);
			top_map = NULL;
			bottom_map = FP(MAP_FUNHOUSE_0);

			init_pos_x = 0b1000;
			init_pos_y = 0b11000;

		} else {
			cur_checkpoint = 0b10;

			right_map = NULL;
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

			boss_width = 0b1100;
			boss_height = 0b1000;
			boss_init_pos_x = 0b101000;
			boss_init_pos_y = 0b111010;

			init_pos_x = 0b1111000;
			init_pos_y = 0b111000;

			init_boss();
		}

		break;

	case DUMP:
		if (cur_map == FP(MAP_DUMP_0)) {
			right_map = FP(MAP_DUMP_1);
			left_map = NULL;
			top_map = NULL;
			bottom_map = NULL;

		} else if (cur_map == FP(MAP_DUMP_1)) {
			right_map = FP(MAP_DUMP_10);
			left_map = FP(MAP_DUMP_0);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b1110000;

		} else if (cur_map == FP(MAP_DUMP_10)) {
			right_map = NULL;
			left_map = FP(MAP_DUMP_1);
			top_map = NULL;
			bottom_map = FP(MAP_DUMP_11);

			init_pos_x = 0b10000;
			init_pos_y = 0b1001000;

		} else if (cur_map == FP(MAP_DUMP_11)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_DUMP_10);
			bottom_map = FP(MAP_DUMP_100);

			init_pos_x = 0b1110000;
			init_pos_y = 0b10000;

		} else if (cur_map == FP(MAP_DUMP_100)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_DUMP_11);
			bottom_map = FP(MAP_DUMP_101);

			init_pos_x = 0b1101000;
			init_pos_y = 0b101000;

		} else if (cur_map == FP(MAP_DUMP_101)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_DUMP_100);
			bottom_map = FP(MAP_DUMP_110);

			init_pos_x = 0b100000;
			init_pos_y = 0b11000;

		} else if (cur_map == FP(MAP_DUMP_110)) {
			checkpoint_update();

			treasure_pos_x = 0b10010000;
			treasure_pos_y = 0b10000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;
		
			right_map = NULL;
			left_map = FP(MAP_DUMP_111);
			top_map = FP(MAP_DUMP_101);
			bottom_map = NULL;

			init_pos_x = 0b1110000;
			init_pos_y = 0b101000;

		} else if (cur_map == FP(MAP_DUMP_111)) {
			right_map = FP(MAP_DUMP_110);
			left_map = NULL;
			top_map = FP(MAP_DUMP_1000);
			bottom_map = NULL;

			init_pos_x = 0b10011000;
			init_pos_y = 0b1111000;

		} else if (cur_map == FP(MAP_DUMP_1000)) {
			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_DUMP_1001);
			bottom_map = FP(MAP_DUMP_111);

			init_pos_x = 0b110000;
			init_pos_y = 0b1011000;

		} else if (cur_map == FP(MAP_DUMP_1001)) {
			right_map = FP(MAP_DUMP_1010);
			left_map = NULL;
			top_map = NULL;
			bottom_map = FP(MAP_DUMP_1000);

			init_pos_x = 0b1110000;
			init_pos_y = 0b1110000;

		} else if (cur_map == FP(MAP_DUMP_1010)) {
			right_map = FP(MAP_DUMP_1011);
			left_map = FP(MAP_DUMP_1001);
			top_map = NULL;
			bottom_map = NULL;

			init_pos_x = 0b10000;
			init_pos_y = 0b111000;

		} else if (cur_map == FP(MAP_DUMP_1011)) {
			right_map = NULL;
			left_map = FP(MAP_DUMP_1010);
			top_map = NULL;
			bottom_map = FP(MAP_DUMP_1100);

			init_pos_x = 0b1000;
			init_pos_y = 0b10000000;

		} else {
			cur_checkpoint = 0b10;

			right_map = NULL;
			left_map = NULL;
			top_map = FP(MAP_DUMP_1011);
			bottom_map = NULL;

			boss_width = 0b100000;
			boss_height = 0b100000;
			boss_init_pos_x = 0b1000000;
			boss_init_pos_y = 0b1010000;

			init_pos_x = 0b10010000;
			init_pos_y = 0b1011000;

			init_boss();
		}

		break;

	default:
		// tower
		right_map = NULL;
		left_map = NULL;

		if (cur_map == FP(MAP_TOWER_0)) {
			treasure_pos_x = 0b1010000;
			treasure_pos_y = 0b1100000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;

			top_map = FP(MAP_TOWER_1);
			bottom_map = NULL;

			init_pos_x = 0b110000;
			init_pos_y = 0b1100000;
		
		} else if (cur_map == FP(MAP_TOWER_0_ALT)) {
			treasure_pos_x = 0b1010000;
			treasure_pos_y = 0b1100000;
			if (!(P_RANK) && damage == 0)
				TREASURE_APPEAR_TRUE;

			top_map = FP(MAP_TOWER_1);
			bottom_map = NULL;

			if (pos_x >= SCREEN_SIZE_X)
				init_state(LV_CLEAR_STATE);

			init_pos_x = 0b110000;
			init_pos_y = 0b1100000;

		} else if (cur_map == FP(MAP_TOWER_1)) {
			top_map = FP(MAP_TOWER_10);
			bottom_map = (ESCAPE) ? FP(MAP_TOWER_0_ALT) : FP(MAP_TOWER_0);

		} else if (cur_map == FP(MAP_TOWER_10)) {
			top_map = FP(MAP_TOWER_11);
			bottom_map = FP(MAP_TOWER_1);

			init_pos_x = (ESCAPE) ? 0b111000 : 0b10010000;
			init_pos_y = (ESCAPE) ? 0b11000 : 0b1111000;
			
		} else if (cur_map == FP(MAP_TOWER_11)) {
			top_map = FP(MAP_TOWER_100);
			bottom_map = FP(MAP_TOWER_10);

			init_pos_x = 0b110000;
			init_pos_y = (ESCAPE) ? 0b1000 : 0b10001000;
			
		} else if (cur_map == FP(MAP_TOWER_100)) {
			top_map = FP(MAP_TOWER_101);
			bottom_map = FP(MAP_TOWER_11);

			init_pos_x = (ESCAPE) ? 0b1101000 : 0b1010000;
			init_pos_y = (ESCAPE) ? 0b1000000 : 0b1110000;
			
		} else if (cur_map == FP(MAP_TOWER_101)) {
			top_map = FP(MAP_TOWER_110);
			bottom_map = FP(MAP_TOWER_100);

			init_pos_x = (ESCAPE) ? 0b101000 : 0b1011000;
			init_pos_y = (ESCAPE) ? 0b100000 : 0b1111000;
			
		} else if (cur_map == FP(MAP_TOWER_110)) {
			top_map = FP(MAP_TOWER_111);
			bottom_map = FP(MAP_TOWER_101);

			init_pos_x = (ESCAPE) ? 0b10001000 : 0b111000;
			init_pos_y = (ESCAPE) ? 0b100000 : 0b1110000;
			
		} else if (cur_map == FP(MAP_TOWER_111)) {
			top_map = FP(MAP_TOWER_1000);
			bottom_map = FP(MAP_TOWER_110);

			init_pos_x = (ESCAPE) ? 0b1111000 : 0b10000000;
			init_pos_y = (ESCAPE) ? 0b1000 : 0b1111000;
			
		} else if (cur_map == FP(MAP_TOWER_1000)) {
			top_map = FP(MAP_TOWER_1001);
			bottom_map = FP(MAP_TOWER_111);

			init_pos_x = (ESCAPE) ? 0b1001000 : 0b1110000;
			init_pos_y = (ESCAPE) ? 0b1110000 : 0b1111000;
			
		} else if (cur_map == FP(MAP_TOWER_1001)) {
			top_map = FP(MAP_TOWER_1010);
			bottom_map = FP(MAP_TOWER_1000);

			init_pos_x = (ESCAPE) ? 0b101000 : 0b1001000;
			init_pos_y = (ESCAPE) ? 0b101000 : 0b1100000;
			
		} else if (cur_map == FP(MAP_TOWER_1010)) {
			top_map = FP(MAP_TOWER_1011);
			bottom_map = FP(MAP_TOWER_1001);

			init_pos_x = (ESCAPE) ? 0b11000 : 0b1111000;
			init_pos_y = (ESCAPE) ? 0b100000 : 0b1100000;
			
		} else if (cur_map == FP(MAP_TOWER_1011)) {
			top_map = FP(MAP_TOWER_1100);
			bottom_map = FP(MAP_TOWER_1010);

			init_pos_x = (ESCAPE) ? 0b11000 : 0b100000;
			init_pos_y = (ESCAPE) ? 0b1000 : 0b1010000;
			
		} else if (cur_map == FP(MAP_TOWER_1100)) {
			top_map = FP(MAP_TOWER_1101);
			bottom_map = FP(MAP_TOWER_1011);

			init_pos_x = 0b10010000;
			init_pos_y = (ESCAPE) ? 0b100000 : 0b1111000;
			
		} else if (cur_map == FP(MAP_TOWER_1101)) {
			top_map = FP(MAP_TOWER_1110);
			bottom_map = FP(MAP_TOWER_1100);

			init_pos_x = 0b10000000;
			init_pos_y = (ESCAPE) ? 0b11000 : 0b1101000;
			
		} else if (cur_map == FP(MAP_TOWER_1110)) {
			top_map = FP(MAP_TOWER_1111);
			bottom_map = FP(MAP_TOWER_1101);

			init_pos_x = 0b10001000;
			init_pos_y = (ESCAPE) ? 0b1000 : 0b10001000;
			
		} else {
			top_map = NULL;
			bottom_map = FP(MAP_TOWER_1110);

			init_pos_x = 0b1010000;
			init_pos_y = 0b1011000;

			ESCAPE_TRUE;
		}
	}
}

void map_update(void) NONBANKED
{
	if (pos_x > SCREEN_SIZE_X && pos_x <= 0b11000000) {
		if (cur_map == FP(MAP_TOWER_0_ALT)) {
			init_state(ENDING_STATE);

		} else {
			just_paused = 0;
			pos_x -= SCREEN_SIZE_X;
			if (right_map != NULL) {
				init_map_nb(right_map);
				switch_song();
			}
		}

	} else if (pos_x > 0b11000000) {
		just_paused = 0;
		pos_x += SCREEN_SIZE_X;
		if (left_map != NULL) {
			init_map_nb(left_map);
			switch_song();
		}

	} else if (pos_y > 0b11000000) {
		just_paused = 0;
		pos_y += SCREEN_SIZE_Y;
		if (top_map != NULL) {
			init_map_nb(top_map);
			switch_song();
		}

	} else if (pos_y > SCREEN_SIZE_Y && pos_y <= 0b11000000) {
		just_paused = 0;
		pos_y -= SCREEN_SIZE_Y;
		if (bottom_map != NULL) {
			init_map_nb(bottom_map);
			switch_song();
		}
	}


}
