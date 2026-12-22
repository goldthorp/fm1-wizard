/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>
#include <string.h>
#include "wizard.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

void en_midi_out(uint32_t st, uint32_t d1, uint32_t d2) { (void)st; (void)d1; (void)d2; }

int main(void)
{
    wiz_sound_t a, b;
    wiz_slot_t slots[WIZ_SLOTS];
    int i, j, n, choices[WIZ_CHOICES], prev, seen, c;
    char name[20];
    for (i = 0; i < W_NVIBES; i++) {
        CHECK(wiz_vibe(i, &a, 123) == 0 && wiz_valid(&a));
        CHECK(wiz_vibe(i, &b, 123) == 0 && !memcmp(&a, &b, sizeof a));
        CHECK(wiz_vibe(i, &b, 124) == 0 && memcmp(&a, &b, sizeof a));
        CHECK(wiz_vibe(i, &b, 0) == 0 && wiz_valid(&b));
    }
    CHECK(wiz_vibe(W_NVIBES, &a, 1) < 0);
    CHECK(wiz_vibe(W_SLOW, &a, 12) == 0);
    CHECK(wiz_vibe(W_UPBEAT, &b, 12) == 0 && b.par[P_TEMPO] > a.par[P_TEMPO] && b.par[P_PULSE] > a.par[P_PULSE]);
    CHECK(wiz_vibe(W_DARK, &a, 12) == 0);
    CHECK(wiz_vibe(W_BRIGHT, &b, 12) == 0 && b.par[P_BRIGHT] > a.par[P_BRIGHT]);
    CHECK(wiz_vibe(W_MINIMAL, &a, 12) == 0 && a.par[P_PULSE] == 0 && a.par[P_HITS] == 0);
    CHECK(!wiz_available(W_LESS_DRUMS, &a) && wiz_available(W_MORE_DRUMS, &a));
    CHECK(wiz_action(W_LESS_DRUMS, &a) < 0);
    CHECK(wiz_action(W_MORE_DRUMS, &a) == 0 && a.par[P_PULSE] > 0 && a.par[P_HITS] > 0);
    CHECK(wiz_action(W_LESS_DRUMS, &a) == 0);
    prev = a.par[P_BASS];
    CHECK(wiz_action(W_MORE_BASS, &a) == 0 && a.par[P_BASS] > prev);
    CHECK(wiz_action(W_LESS_BASS, &a) == 0 && a.par[P_BASS] == prev);
    prev = a.par[P_BRIGHT];
    CHECK(wiz_action(W_DARKER, &a) == 0 && a.par[P_BRIGHT] < prev);
    CHECK(wiz_action(W_LIGHTER, &a) == 0 && a.par[P_BRIGHT] == prev);
    a.par[P_PULSE] = a.par[P_HITS] = 100;
    CHECK(!wiz_available(W_MORE_DRUMS, &a) && wiz_available(W_LESS_DRUMS, &a));
    n = wiz_choices(&a, choices);
    for (i = 0; i < n; i++) {
        CHECK(wiz_available(choices[i], &a));
        for (j = 0; j < i; j++) CHECK(choices[i] != choices[j]);
        CHECK(choices[i] != W_MORE_DRUMS);
    }
    CHECK(n > 8);
    a.par[P_PULSE] = a.par[P_HITS] = 0;
    n = wiz_choices(&a, choices);
    seen = 0;
    for (i = 0; i < n; i++) if (choices[i] == W_MORE_DRUMS) seen = 1;
    CHECK(seen);
    memset(slots, 0, sizeof slots);
    CHECK(wiz_name_valid("Night Air") && !wiz_name_valid("") && !wiz_name_valid(" bad") && !wiz_name_valid("bad ") &&
          !wiz_name_valid("01234567890123456") && !wiz_name_valid("\x01"));
    CHECK(wiz_slot_save(slots, -1, "Night Air", W_SLOW, &a) == 0);
    CHECK(wiz_slot_find(slots, "NIGHT AIR") == 0);
    CHECK(wiz_slot_save(slots, -1, "night air", W_SLOW, &a) == -2);
    CHECK(wiz_slot_save(slots, 0, "NIGHT AIR", W_SLOW, &a) == 0);
    CHECK(wiz_slot_save(slots, 0, "Another", W_SLOW, &a) == 1);
    for (i = 2; i < WIZ_SLOTS; i++) {
        snprintf(name, sizeof name, "Vibe %d", i);
        CHECK(wiz_slot_save(slots, -1, name, W_SLOW, &a) == i);
    }
    CHECK(wiz_slot_save(slots, -1, "Full", W_SLOW, &a) == -3);
    CHECK(wiz_slot_save(slots, 0, "Night Air", W_SLOW, &a) == 0);
    wiz_slot_load(&slots[0], &b);
    CHECK(!memcmp(&a, &b, sizeof a));
    c = a.par[P_PAD];
    CHECK(wiz_action(W_MORE_PAD, &a) == 0 && a.par[P_PAD] > c);
    printf(fails ? "wizard: %d failed\n" : "wizard: ok\n", fails);
    return fails ? 1 : 0;
}
