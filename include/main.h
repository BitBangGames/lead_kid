#pragma once

#define DEBUG "Wow, you just 100%ed the game!"

// #define TITLE_STATE 0
// #define GAME_STATE 1
// #define OPTIONS_STATE 0b10
// #define PAUSE_STATE 0b11
// #define LV_SEL_STATE 0b100
// #define LV_CLEAR_STATE 0b101
// #define ENDING_STATE 0b110
// #define CREDITS_STATE 0b111

#define LV_CLEAR_TIMER_MAX 0b11000000

#define OPT_MUSIC 1
#define OPT_SFX 0b10
#define OPT_HALF_SPEED 0b100
#define OPT_INVINC 0b1000
#define OPT_QUICK 0b10000

#define MUSIC_ON options & OPT_MUSIC
#define SFX_ON options & OPT_SFX
#define HALF_SPEED options & OPT_HALF_SPEED
#define INVINCIBLE options & OPT_INVINC

#define PLAY_SOUND(s) sfx_set_sample(BANK(s), s)

#define BLANK_SCREEN init_bkg(0b100000)

#define FP(p) TO_FAR_PTR(p, BANK(p))
#define SONG_FP(s) TO_FAR_PTR(&s, BANK(s))

#define INIT_SONG(s) \
if (cur_song != SONG_FP(s)) { \
	saved_bank = CURRENT_BANK; \
	cur_song = SONG_FP(s); \
	SWITCH_ROM(BANK(s)); \
	cur_song_ptr = FAR_OFS(cur_song); \
	hUGE_init(cur_song_ptr); \
	reset_sound(); \
	SWITCH_ROM(saved_bank); \
}

typedef enum {
	TITLE_STATE = (uint8_t)0,
	GAME_STATE = (uint8_t)1,
	OPTIONS_STATE = (uint8_t)0b10,
	PAUSE_STATE = (uint8_t)0b11,
	LV_SEL_STATE = (uint8_t)0b100,
	LV_CLEAR_STATE = (uint8_t)0b101,
	ENDING_STATE = (uint8_t)0b110,
	CREDITS_STATE = (uint8_t)0b111,
} State;

extern uint8_t new_save, options, lv_clears, lv_p_ranks;

extern const uint8_t SCREEN_SIZE_X, SCREEN_SIZE_Y;

extern State cur_state;
extern uint8_t num_boss_tiles, just_paused, saved_bank;

extern FAR_PTR cur_map, right_map, left_map, top_map, bottom_map, cur_song;
extern const uint8_t *cur_map_ptr;
extern const hUGESong_t *cur_song_ptr;

extern uint8_t boss_pos_x, boss_pos_y, boss_hp, boss_dmg_timer, boss_state,
boss_init_pos_x, boss_init_pos_y, boss_atk_timer, boss_width, boss_height,
snakeball_pos_x, snakeball_pos_y;
extern const metasprite_t *boss_sprite;

inline void write_text(const uint8_t X, const uint8_t Y,
const char *const TEXT);
inline uint8_t abs(int16_t n);
void reset_sound(void);
void init_state(const uint8_t STATE);
