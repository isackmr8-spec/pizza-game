/**
 * Global Guess Adventure - Audio Module
 * 
 * Handles all audio playback including sound effects and background music.
 */

#ifndef AUDIO_H
#define AUDIO_H

#include <SDL2/SDL_mixer.h>
#include <stdbool.h>

/* Sound Effect IDs */
typedef enum {
    SOUND_NONE = 0,
    SOUND_CORRECT,
    SOUND_WRONG,
    SOUND_LEVEL_UP,
    SOUND_HINT,
    SOUND_BUTTON_CLICK,
    SOUND_GAME_OVER,
    SOUND_VICTORY,
    SOUND_COUNTDOWN,
    SOUND_MAX
} SoundEffect;

/* Music Track IDs */
typedef enum {
    MUSIC_NONE = 0,
    MUSIC_TITLE,
    MUSIC_GAMEPLAY,
    MUSIC_MENU,
    MUSIC_MAX
} MusicTrack;

/* Audio State */
typedef struct {
    bool initialized;
    bool music_enabled;
    bool sfx_enabled;
    float music_volume;
    float sfx_volume;
    MusicTrack current_music;
} AudioState;

/* Function Prototypes */

/* Initialization & Shutdown */
int init_audio(void);
void shutdown_audio(void);
bool is_audio_initialized(void);

/* Sound Effects */
int load_sound_effects(void);
void free_sound_effects(void);
int play_sound(SoundEffect sound);
void stop_sound(SoundEffect sound);
void stop_all_sounds(void);

/* Music */
int load_music_tracks(void);
void free_music_tracks(void);
int play_music(MusicTrack track, int loops);
void pause_music(void);
void resume_music(void);
void stop_music(void);
void fade_in_music(MusicTrack track, int loops, int ms);
void fade_out_music(int ms);

/* Volume Control */
void set_music_volume(float volume);
void set_sfx_volume(float volume);
float get_music_volume(void);
float get_sfx_volume(void);

/* Toggle */
void toggle_music(bool enable);
void toggle_sfx(bool enable);
bool is_music_enabled(void);
bool is_sfx_enabled(void);

/* State */
MusicTrack get_current_music(void);
bool is_music_playing(void);

/* Utility */
const char* get_sound_name(SoundEffect sound);
const char* get_music_name(MusicTrack track);

#endif /* AUDIO_H */

