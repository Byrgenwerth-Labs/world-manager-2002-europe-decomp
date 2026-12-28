// s_mn17.c -- an agent offers a player: his letter, and yes or no

// This file has no prototypes of GetLeft() and GetRight()
#define GetLeft SharedGetLeft
#define GetRight SharedGetRight
#include "common.h"
#undef GetLeft
#undef GetRight

static short Func_Sign(HOTSPOT_ITEM *HS_Ptr);
static short Func_Reject(HOTSPOT_ITEM *HS_Ptr);
static void SMN17Special(short x, short y, short w, short h, short tabrow);

static int AgentPlayerNumber;
static long Wage;
static long Length;
static long Contract;
static long ThePriceOfFishNowadays;
static char YearText[20];

/*
================
Init_S_MN17

Takes the player that the agent offers; he offers each one only once
================
*/
void Init_S_MN17(void)
{
    if (IsItNewMenu()) {
        AgentPlayerNumber = PMW_GetHumanAgentAvailableValue();
        PMW_SetHumanAgentAvailableValue(-1);
    }
}

/*
================
Func_Sign

Signs the player. His wage was never set, so it is 0.
================
*/
static short Func_Sign(HOTSPOT_ITEM *HS_Ptr)
{
    NewAgent(AgentPlayerNumber, ViewSquad, Wage / 25, Length * 12, Contract, ThePriceOfFishNowadays);
    return MENU_EXIT;
}

/*
================
Func_Reject

Leaves the player to the others
================
*/
static short Func_Reject(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_EXIT;
}

/*
================
SMN17Special

The letter of an agent who offers a player: who he is, what he costs, for how long he would sign, which are his better foot and his best abilities
================
*/
static void SMN17Special(short x, short y, short w, short h, short tabrow)
{
    short ability;
    short temp;
    short value;
    char *every_breath_you_take;

    temp = 0;
    value = 0;

    PMW_SetClub(AgentPlayerNumber, 1);
    ThePriceOfFishNowadays = PMW_FindRealValuationByCalculation(AgentPlayerNumber);
    SetMessage(ViewSquad, -1, AgentPlayerNumber, -1, -1, ThePriceOfFishNowadays, PMW_GetPositionType(AgentPlayerNumber) + 300,
            PMW_GetNationalityNo(PMW_GetNationality(AgentPlayerNumber)), PMW_GetAge(AgentPlayerNumber), -1);
    Length = rand() % 3 + 1;
    Contract = rand() % 2;
    if (Length == 1) {
        sprintf(YearText, "%d %s", 1, GetTextAddr(1906));
    } else {
        sprintf(YearText, "%d %s", Length, GetTextAddr(1905));
    }
    if (Contract) {
        Var1[0] = 283;
    } else {
        Var1[0] = 402;
    }
    PMW_SetClub(AgentPlayerNumber, 251);

    XDoTextAddr(x, y, Make_Msg(175), ALIGN_TOP, w, 50);
    XDoTextAddr(x, y + 190, GetTextAddr(1174), ALIGN_BOTTOM, w, 50);

    AllocateMemory(&every_breath_you_take, 1024, 0x13246579);
    SetMessage(ViewSquad, -1, AgentPlayerNumber, -1, -1, -1, -1, -1, -1, -1);
    if (GetLeft(AgentPlayerNumber) == 3 && GetRight(AgentPlayerNumber) == 3) {
        strcpy(every_breath_you_take, Make_Msg(176));
    } else if (GetLeft(AgentPlayerNumber) == 3) {
        strcpy(every_breath_you_take, Make_Msg(177));
    } else if (GetRight(AgentPlayerNumber) == 3) {
        strcpy(every_breath_you_take, Make_Msg(178));
    } else {
        strcpy(every_breath_you_take, Make_Msg(179));
    }
    strcat(every_breath_you_take, " ");

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_PASSING);
    if (ability > value) {
        value = ability;
        temp = 1183;
    }

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_SHOOTING);
    if (ability > value) {
        value = ability;
        temp = 1184;
    }

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_HEADING);
    if (ability > value) {
        value = ability;
        temp = 1185;
    }

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_DRIBBLING);
    if (ability > value) {
        value = ability;
        temp = 1186;
    }

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_CONTROL);
    if (ability > value) {
        value = ability;
        temp = 1187;
    }

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_DEADBALL);
    if (ability > value) {
        value = ability;
        temp = 1188;
    }

    ability = PMW_GetAbilityStat(AgentPlayerNumber, STAT_TACKLING);
    if (ability > value) {
        value = ability;
        temp = 1858;
    }

    if (value < 75) {
        value = 1238;
    } else if (value < 90) {
        value = 1239;
    } else {
        value = 1240;
    }
    SetMessage(ViewSquad, -1, -1, -1, -1, -1, value, -1, -1, -1);
    strcat(every_breath_you_take, BuildMessage(GetTextAddr(temp)));
    strcat(every_breath_you_take, " ");

    value = 0;
    ability = PMW_GetPhysicalStat(AgentPlayerNumber, STAT_PACE);
    if (ability > value) {
        value = ability;
        temp = 49;
    }

    ability = PMW_GetPhysicalStat(AgentPlayerNumber, STAT_VISION);
    if (ability > value) {
        value = ability;
        temp = 54;
    }

    ability = PMW_GetPhysicalStat(AgentPlayerNumber, STAT_POWER);
    if (ability > value) {
        value = ability;
        temp = 51;
    }

    ability = PMW_GetPhysicalStat(AgentPlayerNumber, STAT_AGILITY);
    if (ability > value) {
        value = ability;
        temp = 50;
    }

    ability = PMW_GetPhysicalStat(AgentPlayerNumber, STAT_COMPOSURE);
    if (ability > value) {
        value = ability;
        temp = 55;
    }

    ability = PMW_GetPersonalityStat(AgentPlayerNumber, STAT_SPIRIT) / 2;
    if (ability > value) {
        value = ability;
        temp = 833;
    }

    if (value < 75) {
        value = 1190;
    } else if (value < 90) {
        value = 1191;
    } else {
        value = 1192;
    }
    SetMessage(ViewSquad, -1, -1, -1, -1, -1, value, temp, -1, -1);
    strcat(every_breath_you_take, BuildMessage(GetTextAddr(1189)));
    XDoTextAddr(x, y + 100, every_breath_you_take, ALIGN_TOP, w, 50);
    FreeMemory(&every_breath_you_take);
}

MENU_ITEM Menu_S_MN17[] = {
    { M_INIT, { { 0, 0, 0, 0 } }, Init_S_MN17, NULL },
    { M_BACKGROUND_IMM, { { 0, 0, 0, 0 } }, (void *) B_New2, NULL },
    { M_SPECIAL, { { 35, 75, 570, 350 } }, Draw_ShadedBox_OutlineSpecial, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 1, NULL },
    { M_FONTCOLOUR_IMM, { { 0, 0, 0, 0 } }, (void *) FCOL_White, NULL },
    { M_TEXT_IMM, { { 320, 21, ALIGN_CENTRE, 0 } }, (void *) 1166, NULL },
    { M_FONT_IMM, { { 0, 0, 0, 0 } }, (void *) 2, NULL },
    { M_SPECIAL, { { 50, 85, 540, 200 } }, SMN17Special, NULL },
    { M_TEXT_IMM, { { 320, 330, ALIGN_TOPRIGHT, 0 } }, (void *) 240, NULL },
    { M_TEXT_IMM, { { 320, 350, ALIGN_TOPRIGHT, 0 } }, (void *) 1193, NULL },
    { M_TEXT_IMM, { { 320, 370, ALIGN_TOPRIGHT, 0 } }, (void *) 281, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, (void *) 0x1, NULL },
    { M_NUMBER_LPTR, { { 330, 330, ALIGN_TOPLEFT, 0 } }, &Wage, NULL },
    { M_NUMBERTYPE_IMM, { { 0, 0, 0, 0 } }, NULL, NULL },
    { M_TEXT_CPTR, { { 330, 350, ALIGN_TOPLEFT, 0 } }, YearText, NULL },
    { M_TEXT_SPTR, { { 330, 370, ALIGN_TOPLEFT, 0 } }, Var1, NULL },
    { EXMTP_BUTTON_IMM, { { 65, 457, 253, 20 } }, (void *) 1170, Func_Sign },
    { EXMTP_BUTTON_IMM, { { 318, 457, 253, 20 } }, (void *) 83, Func_Reject },
    { M_END, { { 320, 452, ALIGN_CENTRE, 0 } }, NULL, Func_NoExit }
};
