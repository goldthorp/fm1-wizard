/* SPDX-License-Identifier: MPL-2.0 */
#include "wizard.h"

const char *wiz_vibe_name(int vibe)
{
    static const char *const names[W_NVIBES] = {"Slow", "Upbeat", "Dreamy", "Dark", "Bright", "Minimal", "Airy", "Driving"};
    return (unsigned)vibe < W_NVIBES ? names[vibe] : "";
}

const char *wiz_action_name(int action)
{
    static const char *const names[W_NACTIONS] = {
        "Make it darker", "Make it lighter", "More drums", "Less drums", "More bass", "Less bass",
        "More bells", "Less bells", "More space", "Less space", "Make it faster", "Make it slower",
        "More movement", "Less movement", "More pad", "Less pad", "More swing", "Less swing"
    };
    return (unsigned)action < W_NACTIONS ? names[action] : "";
}

static int bound(int p, int v)
{
    const en_param_t *i = en_param_info(p);
    return v < i->lo ? i->lo : v > i->hi ? i->hi : v;
}

static uint32_t rnd(uint32_t *s)
{
    *s ^= *s << 13;
    *s ^= *s >> 17;
    *s ^= *s << 5;
    return *s;
}

static int jitter(uint32_t *s, int n) { return (int)(rnd(s) % (uint32_t)(2 * n + 1)) - n; }

int wiz_vibe(int vibe, wiz_sound_t *out, uint32_t seed)
{
    static const struct { int8_t recipe, mode, root, tempo, pad, bells, bass, pulse, bright, echo, reverb, motion; }
        v[W_NVIBES] = {
            {0, MODE_DORIAN, 2, 58, 60, 50, 45, 15, 35, 45, 70, 35},
            {3, MODE_LYDIAN, 7, 96, 50, 70, 55, 65, 65, 45, 55, 60},
            {7, MODE_MIXOLYDIAN, 10, 70, 65, 60, 35, 25, 55, 65, 85, 75},
            {4, MODE_AEOLIAN, 9, 72, 45, 45, 65, 45, 25, 50, 65, 50},
            {3, MODE_IONIAN, 0, 86, 55, 70, 40, 35, 80, 40, 55, 55},
            {1, MODE_PENT_MAJ, 4, 62, 30, 40, 15, 0, 40, 25, 65, 25},
            {5, MODE_PENT_MAJ, 4, 66, 50, 65, 20, 10, 60, 75, 90, 65},
            {4, MODE_DORIAN, 2, 108, 40, 55, 75, 80, 50, 40, 45, 65}
        };
    int p;
    if ((unsigned)vibe >= W_NVIBES)
        return -1;
    if (!seed) seed = 1;
    en_piece(v[vibe].recipe, out->par, &out->pool);
    out->par[P_MODE] = v[vibe].mode;
    out->pool = EN_MODE_POOL[v[vibe].mode];
    out->par[P_ROOT] = (v[vibe].root + jitter(&seed, 2) + 12) % 12;
    out->par[P_TEMPO] = v[vibe].tempo + jitter(&seed, 3);
    out->par[P_PAD] = v[vibe].pad + jitter(&seed, 6);
    out->par[P_BELLS] = v[vibe].bells + jitter(&seed, 6);
    out->par[P_BASS] = v[vibe].bass + jitter(&seed, 6);
    out->par[P_PULSE] = v[vibe].pulse + (v[vibe].pulse ? jitter(&seed, 6) : 0);
    out->par[P_BRIGHT] = v[vibe].bright + jitter(&seed, 6);
    out->par[P_ECHO] = v[vibe].echo + jitter(&seed, 6);
    out->par[P_REVERB] = v[vibe].reverb + jitter(&seed, 6);
    out->par[P_MOTION] = v[vibe].motion + jitter(&seed, 6);
    if (vibe == W_MINIMAL) out->par[P_HITS] = 0;
    if (vibe == W_AIRY) out->par[P_DENSITY] = 28 + jitter(&seed, 4);
    if (vibe == W_DREAMY) out->par[P_SWELL] = 75 + jitter(&seed, 5);
    if (vibe == W_DRIVING) out->par[P_HITS] = 70 + jitter(&seed, 5);
    for (p = 0; p < P_NPARAMS; p++)
        out->par[p] = (int16_t)bound(p, out->par[p]);
    return 0;
}

static int action_group(int a) { return a / 2; }

static int position(const wiz_sound_t *s, int g)
{
    const int16_t *p = s->par;
    switch (g) {
    case 0: return ((100 - p[P_BRIGHT]) + p[P_BTONE] + p[P_HATS]) / 3;
    case 1: return (p[P_PULSE] + p[P_HITS]) / 2;
    case 2: return p[P_BASS];
    case 3: return (p[P_BELLS] + p[P_DENSITY]) / 2;
    case 4: return (p[P_ECHO] + p[P_REVERB] + p[P_SIZE]) / 3;
    case 5: return (p[P_TEMPO] - 30) * 100 / 90;
    case 6: return (p[P_MOTION] + p[P_EVOLVE] + (100 - p[P_DRIFT])) / 3;
    case 7: return p[P_PAD];
    case 8: return p[P_SWING];
    }
    return 0;
}

static void move(wiz_sound_t *s, int p, int d)
{
    s->par[p] = (int16_t)bound(p, s->par[p] + d);
}

int wiz_available(int action, const wiz_sound_t *sound)
{
    int g, pos;
    if ((unsigned)action >= W_NACTIONS) return 0;
    g = action_group(action);
    pos = position(sound, g);
    return action % 2 ? pos > 0 : pos < 100;
}

int wiz_action(int action, wiz_sound_t *s)
{
    int g, d, p;
    if (!wiz_available(action, s)) return -1;
    g = action_group(action);
    d = action % 2 ? -1 : 1;
    switch (g) {
    case 0:
        move(s, P_BRIGHT, -d * 14); move(s, P_BTONE, d * 12); move(s, P_HATS, d * 10);
        if (s->pool == EN_MODE_POOL[s->par[P_MODE]]) {
            if (d > 0 && s->par[P_BRIGHT] < 28) s->par[P_MODE] = MODE_AEOLIAN;
            if (d < 0 && s->par[P_BRIGHT] > 72) s->par[P_MODE] = MODE_LYDIAN;
            if ((d > 0 && s->par[P_BRIGHT] < 28) || (d < 0 && s->par[P_BRIGHT] > 72)) s->pool = EN_MODE_POOL[s->par[P_MODE]];
        }
        break;
    case 1:
        if (d > 0 && !s->par[P_PULSE] && !s->par[P_HITS]) { s->par[P_PULSE] = 20; s->par[P_HITS] = 25; }
        else { move(s, P_PULSE, d * 15); move(s, P_HITS, d * 12); }
        if (d < 0 && s->par[P_PULSE] <= 8) { s->par[P_PULSE] = 0; s->par[P_HITS] = 0; }
        break;
    case 2: move(s, P_BASS, d * 15); break;
    case 3:
        if (d > 0 && !s->par[P_BELLS] && !s->par[P_DENSITY]) { s->par[P_BELLS] = 20; s->par[P_DENSITY] = 20; }
        else { move(s, P_BELLS, d * 15); move(s, P_DENSITY, d * 12); }
        if (d < 0 && s->par[P_BELLS] <= 8) { s->par[P_BELLS] = 0; s->par[P_DENSITY] = 0; }
        break;
    case 4: move(s, P_ECHO, d * 15); move(s, P_REVERB, d * 12); move(s, P_SIZE, d * 10); break;
    case 5: move(s, P_TEMPO, d * 8); break;
    case 6: move(s, P_MOTION, d * 15); move(s, P_EVOLVE, d * 12); move(s, P_DRIFT, -d * 10); break;
    case 7: move(s, P_PAD, d * 15); break;
    case 8: move(s, P_SWING, d * 20); break;
    }
    for (p = 0; p < P_NPARAMS; p++) s->par[p] = (int16_t)bound(p, s->par[p]);
    return 0;
}

int wiz_choices(const wiz_sound_t *s, int *out)
{
    static const int order[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    int g, n = 0;
    for (g = 0; g < (int)(sizeof order / sizeof order[0]); g++) {
        int a = order[g] * 2, pos = position(s, order[g]);
        if (g == 1 && pos > 0 && pos < 85) a++;
        if (g == 2 && pos > 0 && pos < 85) a++;
        if (g == 3 && pos > 0 && pos < 85) a++;
        if (g == 4 && pos > 65) a++;
        if (g == 5 && pos > 65) a++;
        if (g == 6 && pos > 65) a++;
        if (g == 7 && pos > 70) a++;
        if (g == 8 && pos > 65) a++;
        if (g == 0 && pos > 65) a++;
        if (wiz_available(a, s)) out[n++] = a;
        a = a % 2 ? a - 1 : a + 1;
        if (wiz_available(a, s)) out[n++] = a;
    }
    return n;
}

int wiz_valid(const wiz_sound_t *s)
{
    int p, n = 0;
    if (!(s->pool & 1u) || s->pool >> 12) return 0;
    for (p = 0; p < 12; p++) n += (s->pool >> p) & 1u;
    if (n < 3) return 0;
    for (p = 0; p < P_NPARAMS; p++)
        if (s->par[p] < en_param_info(p)->lo || s->par[p] > en_param_info(p)->hi) return 0;
    return 1;
}

int wiz_name_valid(const char *name)
{
    int i, chars = 0;
    for (i = 0; i < WIZ_NAME && name[i]; i++) {
        unsigned char c = (unsigned char)name[i];
        if (c < 32 || c > 126) return 0;
        if (c != ' ') chars = 1;
    }
    return !name[i] && chars && name[0] != ' ' && name[i - 1] != ' ';
}

static char lower(char c) { return c >= 'A' && c <= 'Z' ? (char)(c + 32) : c; }

int wiz_name_same(const char *a, const char *b)
{
    while (*a && *b && lower(*a) == lower(*b)) { a++; b++; }
    return !*a && !*b;
}

int wiz_slot_find(const wiz_slot_t *slots, const char *name)
{
    int i;
    for (i = 0; i < WIZ_SLOTS; i++)
        if (slots[i].used && wiz_name_same(slots[i].name, name)) return i;
    return -1;
}

int wiz_slot_save(wiz_slot_t *slots, int slot, const char *name, int vibe, const wiz_sound_t *sound)
{
    int i, found = wiz_slot_find(slots, name);
    if (!wiz_name_valid(name) || (unsigned)vibe >= W_NVIBES || !wiz_valid(sound)) return -1;
    if (found >= 0 && found != slot) return -2;
    if (slot >= 0 && slot < WIZ_SLOTS && slots[slot].used && !wiz_name_same(slots[slot].name, name)) slot = -1;
    if (slot < 0) {
        for (slot = 0; slot < WIZ_SLOTS && slots[slot].used; slot++) ;
        if (slot == WIZ_SLOTS) return -3;
    }
    if (slot >= WIZ_SLOTS) return -1;
    for (i = 0; name[i]; i++) slots[slot].name[i] = name[i];
    slots[slot].name[i] = 0;
    slots[slot].used = 1;
    slots[slot].vibe = (uint8_t)vibe;
    slots[slot].sound = *sound;
    return slot;
}

void wiz_slot_load(const wiz_slot_t *slot, wiz_sound_t *sound) { *sound = slot->sound; }
