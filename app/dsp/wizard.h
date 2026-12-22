/* SPDX-License-Identifier: MPL-2.0 */
#pragma once
#include "amb.h"

#define WIZ_SLOTS 16
#define WIZ_NAME 16
enum { W_SLOW, W_UPBEAT, W_DREAMY, W_DARK, W_BRIGHT, W_MINIMAL, W_AIRY, W_DRIVING, W_NVIBES };
enum { W_DARKER, W_LIGHTER, W_MORE_DRUMS, W_LESS_DRUMS, W_MORE_BASS, W_LESS_BASS,
       W_MORE_BELLS, W_LESS_BELLS, W_MORE_SPACE, W_LESS_SPACE, W_FASTER, W_SLOWER,
       W_MORE_MOVEMENT, W_LESS_MOVEMENT, W_MORE_PAD, W_LESS_PAD, W_MORE_SWING, W_LESS_SWING,
       W_NACTIONS };
#define WIZ_CHOICES W_NACTIONS

typedef struct {
    int16_t par[P_NPARAMS];
    uint16_t pool;
} wiz_sound_t;

typedef struct {
    char name[WIZ_NAME + 1];
    uint8_t used, vibe;
    wiz_sound_t sound;
} wiz_slot_t;

const char *wiz_vibe_name(int vibe);
const char *wiz_action_name(int action);
int wiz_vibe(int vibe, wiz_sound_t *out, uint32_t seed);
int wiz_action(int action, wiz_sound_t *sound);
int wiz_available(int action, const wiz_sound_t *sound);
int wiz_choices(const wiz_sound_t *sound, int *out);
int wiz_valid(const wiz_sound_t *sound);
int wiz_name_valid(const char *name);
int wiz_name_same(const char *a, const char *b);
int wiz_slot_find(const wiz_slot_t *slots, const char *name);
int wiz_slot_save(wiz_slot_t *slots, int slot, const char *name, int vibe, const wiz_sound_t *sound);
void wiz_slot_load(const wiz_slot_t *slot, wiz_sound_t *sound);
