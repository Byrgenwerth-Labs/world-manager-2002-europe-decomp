// units.h -- puts the names of the source files into the debug records, in the copy of the executable that a tool has read into memory.
//
// For seven files of intro/ the compiler got what the preprocessor had written: the records name C:\WINDOWS\TEMP\ccZWBHQe.i as the source, the same for
// several files. The real name is in the N_SOL records, which say where the lines come from: the first one there with a .c is the file itself.
// tools/stabs.py does the same: change both.

#ifndef HH_UNITS_H
#define HH_UNITS_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "game.h"

static uint32_t un_get(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t) p[3] << 24;
}

static __attribute__((unused)) void name_units(uint8_t *d, size_t size)
{
    if (size < 52 || un_get(d + 16) << 16 != 2u << 16) {     // a program, not an object file
        return;
    }
    uint32_t head = un_get(d + 32), num = d[48] | d[49] << 8, strx = d[50] | d[51] << 8, names = un_get(d + head + 40 * strx + 16), at = 0;
    for (uint32_t i = 0; i < num; i++) {
        const uint8_t *s = d + head + 40 * i;
        at = !strcmp((char *) d + names + un_get(s), ".mdebug") ? un_get(s + 16) : at;
    }
    if (!at || d[at] != 9 || d[at + 1] != 0x70) {
        return;
    }
    uint8_t *h = d + at + 4;
    uint32_t syms = un_get(h + 32), strs = un_get(h + 56), nfile = un_get(h + 68), files = un_get(h + 72);
    __attribute__((unused)) uint32_t room = un_get(h + 80);     // room: a table of 1,280 bytes that no tool reads, for the names of game_data_files
    for (uint32_t i = 0; i < nfile; i++) {
        uint8_t *fd = d + files + 72 * i, *temporary = NULL;
        uint32_t base = un_get(fd + 8), first = un_get(fd + 16), count = un_get(fd + 20), own = 0xFFFFFFFF;
        __attribute__((unused)) const char *variable = NULL;                         // the first one, for a file without lines
        for (uint32_t j = 0; j < count && own == 0xFFFFFFFF; j++) {
            uint8_t *r = d + syms + 12 * (first + j);
            uint32_t index = un_get(r + 8) >> 12, code = index & 0xFF;
            if ((index & 0xFFF00) != 0x8F300 || un_get(r) == 0xFFFFFFFF) {
                continue;
            }
            const char *s = (const char *) d + strs + base + un_get(r);
            size_t n = strlen(s);
            if (code == 0x64 && n > 2 && !strcmp(s + n - 2, ".i")) {
                temporary = r;
            } else if ((code == 0x20 || code == 0x26 || code == 0x28) && !variable) {
                variable = s;
            } else if (code == 0x84 && n > 2 && !strcmp(s + n - 2, ".c")) {
                own = un_get(r);
            }
        }
#ifdef GAME_DATA_FILES                                       // only a game that needs it has the list
        for (int k = 0; temporary && own == 0xFFFFFFFF && variable && game_data_files[k][0]; k++) {
            size_t n = strlen(game_data_files[k][0]);
            if (!strncmp(variable, game_data_files[k][0], n) && variable[n] == ':') {
                strcpy((char *) d + room, game_data_files[k][1]);
                own = room - strs - base;
                room += strlen(game_data_files[k][1]) + 1;
            }
        }
#endif
        for (int b = 0; temporary && own != 0xFFFFFFFF && b < 4; b++) {
            temporary[b] = fd[4 + b] = (uint8_t) (own >> 8 * b);
        }
    }
}

#endif
