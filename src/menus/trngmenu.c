// trngmenu.c -- the menu with the club's staff, which the screens for training open

#include "common.h"

static short Func_InitStaffPopUp(DROP_MENU_HEADER *DMHPtr);

DROP_MENU_ITEM CoachList_Skills5[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStaffPopUp },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) StaffNamePtr1, Func_GoToSkillsCoach0, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[1], Func_GoToSkillsCoach1, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[2], Func_GoToSkillsCoach2, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[3], Func_GoToSkillsCoach3, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[4], Func_GoToSkillsCoach4, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[5], Func_GoToPhysio, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[6], Func_GoToDietician, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
DROP_MENU_ITEM CoachList_Skills4[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStaffPopUp },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) StaffNamePtr1, Func_GoToSkillsCoach0, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[1], Func_GoToSkillsCoach1, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[2], Func_GoToSkillsCoach2, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[3], Func_GoToSkillsCoach3, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[4], Func_GoToPhysio, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[5], Func_GoToDietician, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
DROP_MENU_ITEM CoachList_Skills3[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStaffPopUp },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) StaffNamePtr1, Func_GoToSkillsCoach0, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[1], Func_GoToSkillsCoach1, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[2], Func_GoToSkillsCoach2, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[3], Func_GoToPhysio, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[4], Func_GoToDietician, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
DROP_MENU_ITEM CoachList_Skills2[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStaffPopUp },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) StaffNamePtr1, Func_GoToSkillsCoach0, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[1], Func_GoToSkillsCoach1, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[2], Func_GoToPhysio, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[3], Func_GoToDietician, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
DROP_MENU_ITEM CoachList_Skills1[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStaffPopUp },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) StaffNamePtr1, Func_GoToSkillsCoach0, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[1], Func_GoToPhysio, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[2], Func_GoToDietician, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
DROP_MENU_ITEM CoachList_Skills0[] = {
    { DDMI_HEADER_IMM, DDMI_ACTIVE, -1, -1, -1, -1, NULL, (char *) 3, NULL, Func_InitStaffPopUp },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) StaffNamePtr1, Func_GoToPhysio, NULL },
    { DDMI_ITEM_PTRCPTR, DDMI_ACTIVE, 0, 0, 0, 0, NULL, (char *) &StaffNamePtr1[1], Func_GoToDietician, NULL },
    { DDMI_END, DDMI_INACTIVE, 0, 0, 0, 0, NULL, NULL, NULL, NULL }
};
MENU_ITEM CoachList_Skills5Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CoachList_Skills5, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM CoachList_Skills4Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CoachList_Skills4, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM CoachList_Skills3Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CoachList_Skills3, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM CoachList_Skills2Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CoachList_Skills2, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM CoachList_Skills1Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CoachList_Skills1, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
MENU_ITEM CoachList_Skills0Ptr[] = {
    { EXMTP_ADDCSMTOHOTSPOT, { { 0, 0, 0, 0 } }, CoachList_Skills0, NULL },
    { M_END, { { 0, 0, 0, 0 } }, NULL, NULL }
};
char *StaffNamePtr1[7];
char CoachNameBuffer2[7][30];
MENU_ITEM *StaffPopUpTablePtr1;
static short NumSkillsCoaches;
static CoachInfoT *TempViewCoach;
static CoachInfoT *StaffPopUpList[7];

/*
================
SetupStaffNameListForPopUp

Prepares the menu with the club's staff: its coaches for skills, the physiotherapist and the dietician, each with his name. view_coach is the one whose
screen is open, or NULL.
================
*/
void SetupStaffNameListForPopUp(CoachInfoT *view_coach)
{
    short i;
    short j;

    if (view_coach) {
        GetCoachId(view_coach);
    }

    TempViewCoach = view_coach;

    for (i = 0; i < 7; i++) {
        StaffPopUpList[i] = NULL;
        StaffNamePtr1[i] = GetTextAddr(-1);
        CoachNameBuffer2[i][0] = '\0';
    }

    for (i = 0, j = 0; i < 5; i++) {
        if (GetCoachStatus(&ClubCoach[i]) >= COACH_EMPLOYED) {
            StaffPopUpList[j] = &ClubCoach[i];

            sprintf(CoachNameBuffer2[j], "%c.%s", GetCoachInitial(StaffPopUpList[j]), GetCoachSurname(StaffPopUpList[j]));
            StaffNamePtr1[j] = CoachNameBuffer2[j];
            j++;
        }
    }

    NumSkillsCoaches = j;
    StaffPopUpList[5] = GetCoachFromStaffIndex(5);
    StaffNamePtr1[j] = GetTextAddr(416);
    j++;
    StaffPopUpList[6] = GetCoachFromStaffIndex(6);
    StaffNamePtr1[j] = GetTextAddr(418);

    switch (NumSkillsCoaches) {
    case 0:
        StaffPopUpTablePtr1 = CoachList_Skills0Ptr;
        break;
    case 1:
        StaffPopUpTablePtr1 = CoachList_Skills1Ptr;
        break;
    case 2:
        StaffPopUpTablePtr1 = CoachList_Skills2Ptr;
        break;
    case 3:
        StaffPopUpTablePtr1 = CoachList_Skills3Ptr;
        break;
    case 4:
        StaffPopUpTablePtr1 = CoachList_Skills4Ptr;
        break;
    case 5:
        StaffPopUpTablePtr1 = CoachList_Skills5Ptr;
        break;
    }
}

/*
================
Func_InitStaffPopUp

Fills the menu with the club's staff: only somebody who is there, and not the one whose screen is open, can be chosen
================
*/
static short Func_InitStaffPopUp(DROP_MENU_HEADER *DMHPtr)
{
    DROP_MENU_ITEM *MenuPtr;
    short j;
    PSize coach_id = 0;

    MenuPtr = ((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr;
    if (TempViewCoach) {
        coach_id = GetCoachId(TempViewCoach);
    }

    MenuPtr++;

    for (j = 0; j < 7; j++, MenuPtr++) {
        MenuPtr->Status = DDMI_INACTIVE;

        if (j == NumSkillsCoaches) {
            j = 5;
        }

        if (StaffPopUpList[j]) {
            if (!TempViewCoach) {
                MenuPtr->Status = DDMI_ACTIVE;
            } else if (GetCoachId(StaffPopUpList[j]) != coach_id) {
                MenuPtr->Status = DDMI_ACTIVE;
            }
        }
    }

    return MENU_DDM_STAY;
}

/*
================
Func_GoToSkillsCoach0

Shows the first of the coaches for skills, unless he is on the screen already
================
*/
short Func_GoToSkillsCoach0(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[0]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[0]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[0];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_GoToSkillsCoach1

Shows the second of the coaches for skills, unless he is on the screen already
================
*/
short Func_GoToSkillsCoach1(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[1]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[1]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[1];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_GoToSkillsCoach2

Shows the third of the coaches for skills, unless he is on the screen already
================
*/
short Func_GoToSkillsCoach2(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[2]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[2]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[2];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_GoToSkillsCoach3

Shows the fourth of the coaches for skills, unless he is on the screen already
================
*/
short Func_GoToSkillsCoach3(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[3]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[3]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[3];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_GoToSkillsCoach4

Shows the fifth of the coaches for skills, unless he is on the screen already
================
*/
short Func_GoToSkillsCoach4(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[4]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[4]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[4];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_GoToPhysio

Shows the physiotherapist, unless he is on the screen already
================
*/
short Func_GoToPhysio(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[5]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[5]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[5];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}

/*
================
Func_GoToDietician

Shows the dietician, unless he is on the screen already
================
*/
short Func_GoToDietician(HOTSPOT_ITEM *HS_Ptr)
{
    if (!StaffPopUpList[6]) {
        return MENU_NOEXIT;
    }

    if (GetCoachId(StaffPopUpList[6]) == GetCoachId(TempViewCoach)) {
        return MENU_NOEXIT;
    }

    ViewCoach = StaffPopUpList[6];
    MenuOption = MENU_J_MN21;
    return MENU_EXIT;
}
