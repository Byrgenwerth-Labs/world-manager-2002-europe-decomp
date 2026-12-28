// dataconv.c -- the lists of clubs and players that a new game is made from

#include "common.h"

#define PLAYER_ENTRIES 30000    // the room for players in PS2.DAT and in PlayerData[]. TotalNumPlayers says how many there are

short TotalNumClubs = 0;
int32 TotalNumPlayers = 0;
ClubSourceT *ClubData;
PlayerSourceT *PlayerData;

/*
================
Convert

Loads the lists of clubs and players, PS2.DAT, into ClubData[] and PlayerData[]. FreeConversion() gives the memory back.
================
*/
void Convert(void)
{
    int MyHovercraftIsFullOfEels;

    AllocateMemory((void **) &ClubData, MAX_TEAMS * sizeof(ClubSourceT), MEMORY_MANUAL_NO_MOVE);
    AllocateMemory((void **) &PlayerData, PLAYER_ENTRIES * sizeof(PlayerSourceT), MEMORY_MANUAL_NO_MOVE);
    printf("sizeof(ClubData) = %d\n", MAX_TEAMS * sizeof(ClubSourceT));
    printf("sizeof(PlayerData) = %d\n", PLAYER_ENTRIES * sizeof(PlayerSourceT));

    MyHovercraftIsFullOfEels = OpenFile("\\PS2.DAT;1");
    FileRead(MyHovercraftIsFullOfEels, MAX_TEAMS * sizeof(ClubSourceT), ClubData);
    FileRead(MyHovercraftIsFullOfEels, PLAYER_ENTRIES * sizeof(PlayerSourceT), PlayerData);
    FileRead(MyHovercraftIsFullOfEels, sizeof(TotalNumClubs), &TotalNumClubs);
    FileRead(MyHovercraftIsFullOfEels, sizeof(TotalNumPlayers), &TotalNumPlayers);
    CloseFile(MyHovercraftIsFullOfEels);
    printf("TotalNumClubs = %d\n", TotalNumClubs);
    printf("TotalNumPlayers = %ld\n", TotalNumPlayers);
}

/*
================
FreeConversion
================
*/
void FreeConversion(void)
{
    FreeMemory((void **) &PlayerData);
    FreeMemory((void **) &ClubData);
}

/*
================
ConvertPSX2

Puts the numbers in the lists right for this game. Players without a club, -1 and -2 in the file, get 255 and 254; numbers of 5,000 and more are
clubs that don't count, and become -10. Always returns 0.
================
*/
short ConvertPSX2(void)
{
    short player_index;
    short player;

    player_index = 0;
    while (player_index < TotalNumPlayers) {
        if (PlayerData[player_index].club == -1) {
            PlayerData[player_index].club = 255;
        }
        if (PlayerData[player_index].club == -2) {
            PlayerData[player_index].club = 254;
        }
        if (PlayerData[player_index].club == 254 && PlayerData[player_index].nationality == 0 && Base == 1) {
            PlayerData[player_index].nationality = 1;
        }
        if (PlayerData[player_index].club == 254 && PlayerData[player_index].position == POSITION_MANAGER) {
            PlayerData[player_index].nationality = Base + 1;
        }
        if (PlayerData[player_index].club >= 5000) {
            PlayerData[player_index].club = -10;
        }
        player_index++;
    }
    for (player = 0; player < MAX_TEAMS; player++) {
        if (ClubData[player].club_no >= 5000) {
            ClubData[player].club_no = -10;
        }
    }
    return 0;
}

/*
================
PSXFilter

Leaves out the weakest players of clubs that have too many: a club may keep 18 to 24 of them, by its division, and more with a better reputation.
Who is left out gets -10 as his club and nationality.
================
*/
void PSXFilter(void)
{
    short teams;
    short count;
    short max;
    short TempRegister[100];
    short i;
    short j;
    short player;
    short swap;    // our name

    for (teams = 0; teams < MAX_TEAMS; teams++) {
        if (GetClubReputation(teams)) {
            max = GetClubReputation(teams) / 7 + 18;
            switch (GetDivision(teams)) {
            case 0:
                if (max < 24) {
                    max = 24;
                }
                break;
            case 1:
                if (max < 22) {
                    max = 22;
                }
                break;
            case 2:
                if (max < 20) {
                    max = 20;
                }
                break;
            case 3:
                if (max < 19) {
                    max = 19;
                }
                break;
            default:
                if (max < 18) {
                    max = 18;
                }
                break;
            }

            count = 0;
            for (i = 0; i < TotalNumPlayers; i++) {
                if (PlayerData[i].club == teams && PlayerData[i].position < POSITION_MANAGER) {
                    TempRegister[count] = i;
                    count++;
                }
            }
            if (count > max) {
                for (i = 0; i < count; i++) {
                    for (j = 0; j < count - 1; j++) {
                        if (PlayerData[TempRegister[j]].rating < PlayerData[TempRegister[j + 1]].rating) {
                            swap = TempRegister[j];
                            TempRegister[j] = TempRegister[j + 1];
                            TempRegister[j + 1] = swap;
                        }
                    }
                }
                for (player = max; player < count; player++) {
                    PlayerData[TempRegister[player]].club = -10;
                    PlayerData[TempRegister[player]].nationality = -10;
                }
            }
        }
    }
}

/*
================
PSXCutOff

Leaves out players who aren't needed: those without a club or in clubs without a reputation who come from another country than the managed one, and
those in clubs of the first 13 countries, or weak ones in clubs of the countries from 32 on. Who is left out gets -10 as his club and nationality.
More than 6,990 players that are left are too many for the game, and it stops with a message.
================
*/
void PSXCutOff(void)
{
    short player;
    short cut_off;
    short extra_dudes;

    extra_dudes = 0;
    cut_off = 0;
    for (player = 0; player < TotalNumPlayers; player++) {
        if (player == 15598) {
            printf("");
        }
        if (PlayerData[player].club < 0 && PlayerData[player].nationality != Base) {
            PlayerData[player].club = -10;
            PlayerData[player].nationality = -10;
        }
        if (PlayerData[player].club >= 0 && PlayerData[player].club < 5000) {
            if (GetClubReputation(PlayerData[player].club) == 0 && PlayerData[player].nationality != Base) {
                PlayerData[player].club = -10;
                PlayerData[player].nationality = -10;
            } else if (GetNation(PlayerData[player].club) != Base && GetDivision(PlayerData[player].club) &&
                    GetNation(PlayerData[player].club) < 13) {
                PlayerData[player].club = -10;
                PlayerData[player].nationality = -10;
            } else if (GetNation(PlayerData[player].club) != Base && GetDivision(PlayerData[player].club) &&
                    GetNation(PlayerData[player].club) > 31 && PlayerData[player].rating < 41) {
                PlayerData[player].club = -10;
                PlayerData[player].nationality = -10;
            } else if (GetNation(PlayerData[player].club) != Base && GetDivision(PlayerData[player].club) &&
                    GetNation(PlayerData[player].club) > 31) {
                extra_dudes++;
            }
        }
    }

    for (player = 0; player < TotalNumPlayers; player++) {
        if (PlayerData[player].club >= -2 && PlayerData[player].club < 5000) {
            cut_off++;
        }
    }
    printf("New Player Total %d\n", cut_off);
    printf("New Agent Players %d\n", extra_dudes);
    if (cut_off > 6990) {
        printf("cut_off %d > (MAX_PLAYERS-10) %d\n", cut_off, 6990);
        DebugEscape();
    }
}
