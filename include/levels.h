#pragma once

typedef enum {
	FACTORY = (uint8_t)0,
	SEAFLOOR = (uint8_t)1,
	POWER_PLANT = (uint8_t)0b10,
	FUNHOUSE = (uint8_t)0b11,
	DUMP = (uint8_t)0b100,
	TOWER = (uint8_t)0b101,
} Level;

extern Level cur_level;
extern uint8_t cur_checkpoint, num_solid_tiles;

void restart_from_checkpoint(void);
void init_level(const uint8_t LEVEL);
void switch_song(void);
