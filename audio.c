/**
 * Global Guess Adventure - Audio Implementation
 * 
 * Implementation of audio playback using SDL2_mixer.
 */

#include "audio.h"

/* Global audio state */
static AudioState g_audio_state;
static bool g_audio_initialized = false;

/* Sound effect chunks */
static Mix_Chunk* g_sound_effects[SOUND_MAX];

/* Music chunks */
static Mix_Music* g_music_tracks[MUSIC_MAX];

/* Initialize audio subsystem */
int init_audio(void) {
    if (g_audio_initialized) {
        return 0;
    }
    
    /* Initialize SDL_mixer with default settings */
    int mix_flags = MIX_INIT_MP3 | MIX_INIT_OGG;
    int initted = Mix_Init(mix_flags);
    
    if ((initted & mix_flags) != mix_flags) {
        fprintf(stderr, "SDL_mixer initialization failed: %s\n", Mix_GetError());
        return -1;
    }
    
    /* Open audio device */
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        fprintf(stderr, "Audio device open failed: %s\n", Mix_GetError());
        Mix_Quit();
        return -1;
    }
    
    /* Initialize state */
    g_audio_state.initialized = true;
    g_audio_state.music_enabled = true;
    g_audio_state.sfx_enabled = true;
    g_audio_state.music_volume = 0.7f;  /* 70% */
    g_audio_state.sfx_volume = 1.0f;   /* 100% */
    g_audio_state.current_music = MUSIC_NONE;
    
    /* Initialize sound effect pointers */
    for (int i = 0; i < SOUND_MAX; i++) {
        g_sound_effects[i] = NULL;
    }
    
    /* Initialize music pointers */
    for (int i = 0; i < MUSIC_MAX; i++) {
        g_music_tracks[i] = NULL;
    }
    
    /* Set default volumes */
    Mix_MusicVolume(g_music_tracks[MUSIC_GAMEPLAY]);
    Mix_Volume(-1, (int)(MIX_MAX_VOLUME * g_audio_state.sfx_volume));
    
    g_audio_initialized = true;
    return 0;
}

/* Shutdown audio subsystem */
void shutdown_audio(void) {
    if (!g_audio_initialized) return;
    
    /* Free sound effects */
    free_sound_effects();
    
    /* Free music tracks */
    free_music_tracks();
    
    /* Close audio device */
    Mix_CloseAudio();
    
    /* Quit SDL_mixer */
    Mix_Quit();
    
    g_audio_initialized = false;
}

/* Check if audio is initialized */
bool is_audio_initialized(void) {
    return g_audio_initialized;
}

/* Load all sound effects */
int load_sound_effects(void) {
    if (!g_audio_initialized) return -1;
    
    /* Note: In a real implementation, you would load actual audio files
     * For now, we'll create placeholder functions that would load from files
     * 
     * Example loading:
     * g_sound_effects[SOUND_CORRECT] = Mix_LoadWAV("assets/sounds/correct.wav");
     */
    
    /* For demonstration, sounds would be loaded like this:
     * 
     * g_sound_effects[SOUND_CORRECT] = Mix_LoadWAV("assets/sounds/correct.wav");
     * g_sound_effects[SOUND_WRONG] = Mix_LoadWAV("assets/sounds/wrong.wav");
     * g_sound_effects[SOUND_LEVEL_UP] = Mix_LoadWAV("assets/sounds/levelup.wav");
     * g_sound_effects[SOUND_HINT] = Mix_LoadWAV("assets/sounds/hint.wav");
     * g_sound_effects[SOUND_BUTTON_CLICK] = Mix_LoadWAV("assets/sounds/click.wav");
     * g_sound_effects[SOUND_GAME_OVER] = Mix_LoadWAV("assets/sounds/gameover.wav");
     * g_sound_effects[SOUND_VICTORY] = Mix_LoadWAV("assets/sounds/victory.wav");
     * g_sound_effects[SOUND_COUNTDOWN] = Mix_LoadWAV("assets/sounds/countdown.wav");
     */
    
    return 0;
}

/* Free all sound effects */
void free_sound_effects(void) {
    if (!g_audio_initialized) return;
    
    for (int i = 0; i < SOUND_MAX; i++) {
        if (g_sound_effects[i] != NULL) {
            Mix_FreeChunk(g_sound_effects[i]);
            g_sound_effects[i] = NULL;
        }
    }
}

/* Play a sound effect */
int play_sound(SoundEffect sound) {
    if (!g_audio_initialized) return -1;
    if (!g_audio_state.sfx_enabled) return 0;
    if (sound <= SOUND_NONE || sound >= SOUND_MAX) return -1;
    
    /* If sound is not loaded, we could generate a simple beep
     * or return silently */
    if (g_sound_effects[sound] == NULL) {
        /* Generate a simple beep using SDL audio (optional) */
        return 0;
    }
    
    /* Play sound with volume */
    int channel = Mix_PlayChannel(-1, g_sound_effects[sound], 0);
    if (channel >= 0) {
        Mix_Volume(channel, (int)(MIX_MAX_VOLUME * g_audio_state.sfx_volume));
    }
    
    return channel;
}

/* Stop a specific sound */
void stop_sound(SoundEffect sound) {
    if (!g_audio_initialized) return;
    if (sound <= SOUND_NONE || sound >= SOUND_MAX) return;
    
    if (g_sound_effects[sound] != NULL) {
        Mix_HaltChannel(-1);  /* Stop all channels playing this chunk */
    }
}

/* Stop all playing sounds */
void stop_all_sounds(void) {
    if (!g_audio_initialized) return;
    Mix_HaltChannel(-1);
}

/* Load all music tracks */
int load_music_tracks(void) {
    if (!g_audio_initialized) return -1;
    
    /* Example loading:
     * 
     * g_music_tracks[MUSIC_TITLE] = Mix_LoadMUS("assets/music/title.mp3");
     * g_music_tracks[MUSIC_GAMEPLAY] = Mix_LoadMUS("assets/music/gameplay.mp3");
     * g_music_tracks[MUSIC_MENU] = Mix_LoadMUS("assets/music/menu.mp3");
     */
    
    return 0;
}

/* Free all music tracks */
void free_music_tracks(void) {
    if (!g_audio_initialized) return;
    
    /* Stop any playing music first */
    Mix_HaltMusic();
    
    for (int i = 0; i < MUSIC_MAX; i++) {
        if (g_music_tracks[i] != NULL) {
            Mix_FreeMusic(g_music_tracks[i]);
            g_music_tracks[i] = NULL;
        }
    }
}

/* Play music track */
int play_music(MusicTrack track, int loops) {
    if (!g_audio_initialized) return -1;
    if (!g_audio_state.music_enabled) return 0;
    if (track <= MUSIC_NONE || track >= MUSIC_MAX) return -1;
    
    /* If music is not loaded, return */
    if (g_music_tracks[track] == NULL) {
        return 0;
    }
    
    /* Stop current music */
    Mix_HaltMusic();
    
    /* Play new music */
    if (Mix_PlayMusic(g_music_tracks[track], loops) < 0) {
        fprintf(stderr, "Music playback failed: %s\n", Mix_GetError());
        return -1;
    }
    
    /* Set volume */
    Mix_VolumeMusic((int)(MIX_MAX_VOLUME * g_audio_state.music_volume));
    
    g_audio_state.current_music = track;
    return 0;
}

/* Pause music */
void pause_music(void) {
    if (!g_audio_initialized) return;
    Mix_PauseMusic();
}

/* Resume music */
void resume_music(void) {
    if (!g_audio_initialized) return;
    Mix_ResumeMusic();
}

/* Stop music */
void stop_music(void) {
    if (!g_audio_initialized) return;
    Mix_HaltMusic();
    g_audio_state.current_music = MUSIC_NONE;
}

/* Fade in music */
void fade_in_music(MusicTrack track, int loops, int ms) {
    if (!g_audio_initialized) return;
    if (!g_audio_state.music_enabled) return;
    if (track <= MUSIC_NONE || track >= MUSIC_MAX) return;
    if (g_music_tracks[track] == NULL) return;
    
    /* Stop current music */
    Mix_HaltMusic();
    
    /* Fade in new music */
    Mix_FadeInMusic(g_music_tracks[track], loops, ms);
    
    /* Set volume */
    Mix_VolumeMusic((int)(MIX_MAX_VOLUME * g_audio_state.music_volume));
    
    g_audio_state.current_music = track;
}

/* Fade out music */
void fade_out_music(int ms) {
    if (!g_audio_initialized) return;
    Mix_FadeOutMusic(ms);
}

/* Set music volume (0.0 to 1.0) */
void set_music_volume(float volume) {
    if (!g_audio_initialized) return;
    
    /* Clamp volume */
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    
    g_audio_state.music_volume = volume;
    Mix_VolumeMusic((int)(MIX_MAX_VOLUME * volume));
}

/* Set sound effect volume (0.0 to 1.0) */
void set_sfx_volume(float volume) {
    if (!g_audio_initialized) return;
    
    /* Clamp volume */
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    
    g_audio_state.sfx_volume = volume;
    Mix_Volume(-1, (int)(MIX_MAX_VOLUME * volume));
}

/* Get music volume */
float get_music_volume(void) {
    return g_audio_state.music_volume;
}

/* Get sound effect volume */
float get_sfx_volume(void) {
    return g_audio_state.sfx_volume;
}

/* Toggle music on/off */
void toggle_music(bool enable) {
    if (!g_audio_initialized) return;
    
    g_audio_state.music_enabled = enable;
    
    if (!enable) {
        Mix_VolumeMusic(0);
    } else {
        Mix_VolumeMusic((int)(MIX_MAX_VOLUME * g_audio_state.music_volume));
    }
}

/* Toggle sound effects on/off */
void toggle_sfx(bool enable) {
    if (!g_audio_initialized) return;
    g_audio_state.sfx_enabled = enable;
}

/* Check if music is enabled */
bool is_music_enabled(void) {
    return g_audio_state.music_enabled;
}

/* Check if sound effects are enabled */
bool is_sfx_enabled(void) {
    return g_audio_state.sfx_enabled;
}

/* Get current playing music */
MusicTrack get_current_music(void) {
    return g_audio_state.current_music;
}

/* Check if music is playing */
bool is_music_playing(void) {
    if (!g_audio_initialized) return false;
    return Mix_PlayingMusic() != 0;
}

/* Get sound name */
const char* get_sound_name(SoundEffect sound) {
    switch (sound) {
        case SOUND_CORRECT: return "CORRECT";
        case SOUND_WRONG: return "WRONG";
        case SOUND_LEVEL_UP: return "LEVEL_UP";
        case SOUND_HINT: return "HINT";
        case SOUND_BUTTON_CLICK: return "BUTTON_CLICK";
        case SOUND_GAME_OVER: return "GAME_OVER";
        case SOUND_VICTORY: return "VICTORY";
        case SOUND_COUNTDOWN: return "COUNTDOWN";
        default: return "UNKNOWN";
    }
}

/* Get music track name */
const char* get_music_name(MusicTrack track) {
    switch (track) {
        case MUSIC_TITLE: return "TITLE";
        case MUSIC_GAMEPLAY: return "GAMEPLAY";
        case MUSIC_MENU: return "MENU";
        default: return "NONE";
    }
}

