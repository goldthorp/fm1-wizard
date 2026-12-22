/* SPDX-License-Identifier: MPL-2.0 */
project_t proj;

const char *piece_name(int i)
{
    return (unsigned)i < NPIECES && proj.slot[i].used ? proj.slot[i].name : "New vibe";
}

void project_defaults(void)
{
    memset(&proj, 0, sizeof proj);
    proj.magic = PROJ_MAGIC;
    proj.format = PROJ_FORMAT;
    proj.piece = -1;
    proj.leds = 1;
    wiz_vibe(W_SLOW, &proj.sound, 1);
    proj.vibe = W_SLOW;
}

int project_load(void)
{
    int i, n = plat_store_load(OBJ_PROJ, &proj, sizeof proj);
    if (n == (int)sizeof proj && proj.magic == PROJ_MAGIC && proj.format == PROJ_FORMAT &&
        (proj.piece == -1 || (proj.piece >= 0 && proj.piece < NPIECES && proj.slot[proj.piece].used)) &&
        (unsigned)proj.vibe < W_NVIBES && proj.leds <= 2 && wiz_valid(&proj.sound)) {
        for (i = 0; i < NPIECES; i++)
            if (proj.slot[i].used && (!wiz_name_valid(proj.slot[i].name) ||
                (unsigned)proj.slot[i].vibe >= W_NVIBES || !wiz_valid(&proj.slot[i].sound)))
                break;
        if (i == NPIECES) return 0;
    }
    project_defaults();
    return -1;
}

int project_save(void) { return plat_store_save(OBJ_PROJ, &proj, sizeof proj); }

void project_new(void)
{
    proj.piece = -1;
}

int project_vibe(int vibe, uint32_t seed)
{
    wiz_sound_t sound;
    int tune = proj.sound.par[P_TUNE], midi = proj.sound.par[P_MIDI];
    if (wiz_vibe(vibe, &sound, seed)) return -1;
    sound.par[P_TUNE] = (int16_t)tune;
    sound.par[P_MIDI] = (int16_t)midi;
    proj.sound = sound;
    proj.vibe = (uint8_t)vibe;
    project_new();
    return 0;
}

int project_save_named(const char *name)
{
    wiz_slot_t old;
    int old_piece = proj.piece, slot, rc;
    if (proj.piece >= 0) old = proj.slot[proj.piece];
    slot = wiz_slot_save(proj.slot, proj.piece, name, proj.vibe, &proj.sound);
    if (slot < 0) return slot;
    proj.piece = (int8_t)slot;
    rc = project_save();
    if (rc) {
        if (old_piece >= 0) proj.slot[old_piece] = old;
        if (old_piece != slot) memset(&proj.slot[slot], 0, sizeof proj.slot[slot]);
        proj.piece = (int8_t)old_piece;
    }
    return rc ? -4 : 0;
}

void project_piece(int i)
{
    if ((unsigned)i >= NPIECES || !proj.slot[i].used) return;
    {
        int tune = proj.sound.par[P_TUNE], midi = proj.sound.par[P_MIDI];
        wiz_slot_load(&proj.slot[i], &proj.sound);
        proj.sound.par[P_TUNE] = (int16_t)tune;
        proj.sound.par[P_MIDI] = (int16_t)midi;
    }
    proj.vibe = proj.slot[i].vibe;
    proj.piece = (int8_t)i;
}

void project_piece_reset(void) { project_vibe(proj.vibe, 1); }

void project_apply(void)
{
    int i;
    for (i = 0; i < P_NPARAMS; i++) en_set(i, proj.sound.par[i]);
    en_pool(proj.sound.pool);
}
