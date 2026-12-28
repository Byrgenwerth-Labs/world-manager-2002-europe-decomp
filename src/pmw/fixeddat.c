// fixeddat.c -- what never changes about the players: names, looks, skills. pmw/access.c reads and writes it

#include "common.h"

PlayersPermT PlayerPermanent[8000] = { { { 0 } } };
TeamsFixT TeamInfoFixed[140] = { { 0 } };
