// shortlst.c -- the short list of players, and a second one that nothing adds to

#include "common.h"

short ShortList2[72];

/*
================
ClearShortList
================
*/
void ClearShortList(void)
{
    short i;

    for (i = 0; i < 40; i++) {
        ShortList[i] = -1;
    }
}

/*
================
ShortList_Add_Player

Puts a player on the short list, in its last free place. FALSE if he is on it already.
================
*/
bool ShortList_Add_Player(short Player)
{
    short i;
    short freespace;

    if (Player < 0) {
        printf("ShortList_Add_Player(): Passed a negative player number\n");
        return FALSE;
    }
    for (i = 0; i < 40; i++) {
        if (ShortList[i] == Player) {
            return FALSE;
        }
        if (ShortList[i] < 0) {
            freespace = i;
        }
    }
    ShortList[freespace] = Player;    // BUG: a full list has no free place, and freespace was never set
    return TRUE;
}

/*
================
ShortList_Remove_Player

TRUE if the player was on the short list
================
*/
bool ShortList_Remove_Player(short Player)
{
    short i;

    for (i = 0; i < 40; i++) {
        if (ShortList[i] == Player) {
            ShortList[i] = -1;
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
ShortList_Verify

TRUE if the player is on the short list
================
*/
bool ShortList_Verify(short Player)
{
    short i;

    for (i = 0; i < 40; i++) {
        if (ShortList[i] == Player) {
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
ClearShortList2
================
*/
void ClearShortList2(void)
{
    short i;

    for (i = 0; i < 72; i++) {
        ShortList2[i] = -1;
    }
}

/*
================
ShortList2_Add_Player

Puts a player on the second short list, in its last free place. FALSE if he is on it already.
================
*/
bool ShortList2_Add_Player(short Player)
{
    short i;
    short freespace;

    if (Player < 0) {
        printf("ShortList2_Add_Player(): Passed a negative player number\n");
        return FALSE;
    }
    for (i = 0; i < 72; i++) {
        if (ShortList2[i] == Player) {
            return FALSE;
        }
        if (ShortList2[i] < 0) {
            freespace = i;
        }
    }
    ShortList2[freespace] = Player;    // BUG: a full list has no free place, and freespace was never set
    return TRUE;
}

/*
================
ShortList2_Remove_Player

TRUE if the player was on the second short list
================
*/
bool ShortList2_Remove_Player(short Player)
{
    short i;

    for (i = 0; i < 72; i++) {
        if (ShortList2[i] == Player) {
            ShortList2[i] = -1;
            return TRUE;
        }
    }
    return FALSE;
}

/*
================
ShortList2_Verify

TRUE if the player is on the second short list
================
*/
bool ShortList2_Verify(short Player)
{
    short i;

    for (i = 0; i < 72; i++) {
        if (ShortList2[i] == Player) {
            return TRUE;
        }
    }
    return FALSE;
}
