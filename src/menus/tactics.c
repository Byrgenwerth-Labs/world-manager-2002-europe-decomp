// tactics.c -- the tactics of the manager game: those of TACTICS.DAT and the three that the player makes himself

#include "common.h"

PlayerTacticsT InGameTactics[2][11];
byte *PSXLoadedTacticData;
short PSXTacticDataShouldBeLoaded;
static PlayerTacticsT ConstantTactics[11];

/*
================
GetComputerTactics

Fetches one of the 40 tactics of TACTICS.DAT, from memory or from the disc (see PSXLoadTacticDataFile). A number above 39 ends the program.
================
*/
void GetComputerTactics(PlayerTacticsT *tactics, short formation_no)
{
    int Phial;
    int t;

    if (formation_no < 40) {
        if (PSXTacticDataShouldBeLoaded) {
            if (!PSXLoadedTacticData) {
                PSXLoadTacticDataFileNow();
            }
            memcpy(tactics, &PSXLoadedTacticData[formation_no * (11 * sizeof(PlayerTacticsT))],
                    11 * sizeof(PlayerTacticsT));
        } else {
            Phial = OpenFile("\\TACTICS.DAT;1");
            for (t = 0; t <= formation_no; t++) {
                FileRead(Phial, 11 * sizeof(PlayerTacticsT), tactics);
            }
            CloseFile(Phial);
        }
    } else {
        ExitPrintf("Invalid formation requested in GetComputerTactics()");
    }
}

/*
================
InitialiseHumanTactics

Marks the player's three own tactics as not set, and chooses tactic 0
================
*/
void InitialiseHumanTactics(void)
{
    short k;

    for (k = 0; k < 3; k++) {
        HumanTactics[k][0].HoldX = -1;
    }

    HumanTacticNumber = 0;
    HumanTacticApproach = 0;
}

/*
================
GetHumanTacticData

A tactic by its number: 0 to 39 are those of the game, and the next call overwrites such a one; 40 to 42 are the player's own
================
*/
PlayerTacticsT *GetHumanTacticData(short TacticNumber)
{
    if (TacticNumber < 40) {
        GetComputerTactics(ConstantTactics, TacticNumber);
        return ConstantTactics;
    }
    return HumanTactics[TacticNumber - 40];
}

/*
================
Tactic2FormationTextNo

The number of the text with the name of a tactic's formation. Five tactics each of the 40 share one.
================
*/
short Tactic2FormationTextNo(short Tactic)
{
    static const short Formations[8] = { 267, 268, 269, 270, 271, 272, 583, 584 };
    static const short CustomFormations[3] = { 1302, 1303, 1304 };

    if (Tactic < 40) {
        return Formations[Tactic / 5];
    }
    return CustomFormations[Tactic - 40];
}

/*
================
Tactic2StyleTextNo

The number of the text with the name of a tactic's style, or -1 for one of the player's own
================
*/
short Tactic2StyleTextNo(short Tactic)
{
    static const short Styles[5] = { 702, 703, 704, 705, 706 };

    if (Tactic < 40) {
        return Styles[Tactic % 5];
    }
    return -1;
}

/*
================
PSXLoadTacticDataFileNow

Reads TACTICS.DAT into memory if it isn't there yet
================
*/
void PSXLoadTacticDataFileNow(void)
{
    int Phial;

    if (!PSXLoadedTacticData) {
        Phial = OpenFile("\\TACTICS.DAT;1");
        AllocateMemory((void **) &PSXLoadedTacticData, 40 * 11 * sizeof(PlayerTacticsT), MEMORY_AUTO_FREE);
        FileRead(Phial, 40 * 11 * sizeof(PlayerTacticsT), PSXLoadedTacticData);
        CloseFile(Phial);
    }
}

/*
================
PSXLoadTacticDataFile

Reads TACTICS.DAT into memory, from where the tactics come until PSXDumpTacticDataFile()
================
*/
void PSXLoadTacticDataFile(void)
{
    PSXTacticDataShouldBeLoaded = 1;
    PSXLoadTacticDataFileNow();
}

/*
================
PSXDumpTacticDataFile

Frees the memory of TACTICS.DAT. From here on the tactics come from the disc.
================
*/
void PSXDumpTacticDataFile(void)
{
    PSXTacticDataShouldBeLoaded = 0;
    if (PSXLoadedTacticData) {
        FreeMemory((void **) &PSXLoadedTacticData);
    }
}
