// mfunc.c -- shared menu helpers: text lookup, panels and standard button callbacks

#include "common.h"

extern char String[10][200];
char *Debug_GetMessageAddr();    // GetTextAddr() hands over its number uncut, so what it saw had no parameters
short TextFlag = 0;
short PlayerShirtColours[4][3] = {
    { 56, 146, 56 },
    { 42, 140, 162 },
    { 184, 156, 50 },
    { 188, 67, 54 }
};
short FadedIn = 0;
char *PCVar1[32];
char *PCVar2[32];
char *PCVar3[32];
char *PCVar4[32];
char *PCVar5[32];
char *PCVar6[32];
MENU_ITEM *TablePtr1;
MENU_ITEM *TablePtr2;
MENU_ITEM *TablePtr3;
MENU_ITEM *TablePtr4;
MENU_ITEM *TablePtr5;
MENU_ITEM *TablePtr6;
MENU_ITEM *TablePtr7;
MENU_ITEM *TablePtr8;
short Var1[50];
short Var2[32];
short Var3[32];
short Var4[32];
short Var5[32];
short Var6[32];
short Var7[32];
short Var8[32];
short Var9[32];
short Var10[32];
short Var11[32];
short Var12[32];
short Var13[32];
short Var14[32];
short Var15[32];
short Var16[32];
short Var17[32];
short Var18[32];
short Var19[32];
short Var20[32];
short Var21[32];
short Var22[32];
short Var23[32];
short Var24[32];
short Var25[32];
short Var26[32];
short Var27[32];
short Var28[32];
long LVar1[32];
long LVar2[32];
long LVar3[32];
short *PVar1[32];
short *PVar2[32];
short *PVar3[32];
short ScreenSize;

/*
================
Team2Text

8000 more than the number of a team, or -1 for -1. guess: the number of a text with its name.
================
*/
short Team2Text(short Team)
{
    if (Team == -1) {
        return -1;
    }
    return Team + 8000;
}

/*
================
Team2LongText

9000 more than the number of a team, or -1 for -1. guess: the number of a text with its long name.
================
*/
short Team2LongText(short Team)
{
    if (Team == -1) {
        return -1;
    }
    return Team + 9000;
}

/*
================
Spec_SemiTransPanel

Lays the colour that DoColour(2, ...) has set half transparent over a rectangle
================
*/
void Spec_SemiTransPanel(short XPos, short YPos, short XSize, short YSize, short TabRow)
{
    DoSemiTransFill(XPos, YPos, XSize, YSize);
}

/*
================
Func_Exit

Leaves the current menu
================
*/
short Func_Exit(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_EXIT;
}

/*
================
Func_NoExit

Keeps the current menu open
================
*/
short Func_NoExit(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_NOEXIT;
}

/*
================
Func_Redraw

Redraws the current menu
================
*/
short Func_Redraw(HOTSPOT_ITEM *HS_Ptr)
{
    return MENU_REDRAW;
}

/*
================
DisplayBar

Draws nothing: it was never written
================
*/
void DisplayBar(short XPos, short YPos, short XSize, short YSize, short Value, short Average)
{
    printf("(MFUNC.C) Not yet implemented\n");
}

/*
================
TextHotspotText

Does nothing: its loop is empty
================
*/
short TextHotspotText(short Data)
{
    short ni;

    for (ni = 0; ni < 11; ni++) {
    }
    return 0;
}

/*
================
GetTextAddr

The text of a number: one of the current language, or from 3000 on the name of a player, a team or a nation, or a text of the debug screens. If
TextFlag is 1, the texts of the language are replaced by their numbers, in a buffer that the next call overwrites. A negative number is an empty text.
================
*/
byte *GetTextAddr(short TextNum)
{
    static char String[16];

    if (TextNum >= DEBUG_MSG_NO_FIXTURES_LEFT) {
        return Debug_GetMessageAddr(TextNum - DEBUG_MSG_NO_FIXTURES_LEFT);
    }
    if (TextNum >= 21000) {
        return PMW_GetNationalityStr(TextNum - 21000);
    }
    if (TextNum >= 13000) {
        return PMW_GetTeamNameStr(TextNum - 13000);
    }
    if (TextNum >= 3000) {
        return PMW_GetPlayerNameStr(TextNum - 3000);
    }

    if (TextFlag == 1 && TextNum >= 0) {
        sprintf(String, "*%d*", TextNum);
        return String;
    }

    if (TextNum >= 0) {
        return EngTextList[TextNum];
    }

    String[0] = '\0';
    return String;
}

/*
================
RemoveSpaces

Takes the spaces off the end of a text
================
*/
void RemoveSpaces(unsigned char *String)
{
    short i;

    i = strlen(String) - 1;

    while (String[i] == ' ') {
        String[i--] = '\0';
    }
}

/*
================
DrawTeamPanel_Special

Draws a panel with the name of the team PanelType next to a strip in its two colours, or an empty one if that is -1
================
*/
void DrawTeamPanel_Special(short x, short y, short w, short h, short tabrow)
{
    KitBallColoursT item;
    short R;
    short G;
    short B;
    short R2;
    short G2;
    short B2;
    short TeamNo;
    short TeamName;
    short TextXStart;
    short ShadeWidth;
    short ShadePercent;
    short ColourStart_X;
    short Col1;    // our name
    short Col2;    // our name

    if (PanelType != -1) {
        if (Team_Panel_X_Offset > 0) {
            ShadePercent = 5;
        } else {
            ShadePercent = 40;
        }

        TeamNo = PanelType;
        TeamName = PMW_GetTeamNameNo(TeamNo);

        ShadeWidth = w * ShadePercent / 100;

        if (Team_Panel_X_Offset > 0) {
            ColourStart_X = x + Team_Panel_X_Offset;
            TextXStart = ColourStart_X + ShadeWidth;
        } else {
            TextXStart = x + ShadeWidth * 75 / 200;
            ColourStart_X = x + Team_Panel_X_Offset;
        }

        Col1 = GetKit1ColForTeam(TeamNo);
        Col2 = GetKit2ColForTeam(TeamNo);

        item = KitBallColours2001[Col1];
        R = item.r;
        G = item.g;
        B = item.b;

        item = KitBallColours2001[Col2];
        R2 = item.r;
        G2 = item.g;
        B2 = item.b;
    } else {
        R = G = B = R2 = G2 = B2 = 0;
        TeamName = 0;
        TextXStart = x;
        ShadeWidth = 0;
        ColourStart_X = TextXStart;
    }

    DoColour(2, 0x474747);
    DoFill(x, y, w, 2);
    DoFill(x, y, 2, h);

    DoColour(2, 0);
    DoFill(x + w - 2, y, 2, h);
    DoFill(x, y + h - 2, w, 2);

    x += 2;
    y += 2;
    w -= 4;
    h -= 4;
    DoColour(2, 0x070707);
    DoShadedFill(x, y, w, h, 10, 10, 10, 10, 10, 10, 30, 30, 30, 30, 30, 30);

    if (PanelType != -1) {
        DoShadedFill(ColourStart_X, y, ShadeWidth, h, R2, G2, B2, 10, 10, 10, R, G, B, 30, 30, 30);
        DoText(TextXStart, y + h / 2 + 2, TeamName, ALIGN_LEFT);
    }
}

/*
================
DrawTeamNonPanel_Special

Writes the name of the team PanelType next to a strip in its two colours. If the strip would reach beyond the item, the name stands to its left.
================
*/
void DrawTeamNonPanel_Special(short x, short y, short w, short h, short tabrow)
{
    KitBallColoursT item;
    short TeamNo;
    short TeamName;
    short TextXStart;
    short ShadeWidth;
    short ShadePercent;
    short align;
    short ColourStart_X;
    short R;    // our name
    short G;    // our name
    short B;    // our name
    short R2;    // our name
    short G2;    // our name
    short B2;    // our name
    short Col1;    // our name
    short Col2;    // our name

    if (PanelType != -1) {
        if (Team_Panel_X_Offset > 0) {
            ShadePercent = 5;
        } else {
            ShadePercent = 20;
        }

        TeamNo = PanelType;
        TeamName = PMW_GetTeamNameNo(TeamNo);

        ShadeWidth = w * ShadePercent / 100;

        if (Team_Panel_X_Offset + ShadeWidth >= w) {
            align = ALIGN_RIGHT;
            TextXStart = x + Team_Panel_X_Offset - ShadeWidth;
            ColourStart_X = TextXStart + 2;
        } else {
            align = ALIGN_LEFT;
            TextXStart = x + ShadeWidth + Team_Panel_X_Offset;
            ColourStart_X = x + Team_Panel_X_Offset;
        }

        Col1 = GetKit1ColForTeam(TeamNo);
        Col2 = GetKit2ColForTeam(TeamNo);

        item = KitBallColours2001[Col1];
        R = item.r;
        G = item.g;
        B = item.b;

        item = KitBallColours2001[Col2];
        R2 = item.r;
        G2 = item.g;
        B2 = item.b;

        DoShadedFill(ColourStart_X, y, ShadeWidth, h, R2, G2, B2, 10, 10, 10, R, G, B, 10, 10, 10);
        DoText(TextXStart, y + h / 2 + 2, TeamName, align);
    }
}

/*
================
DrawPlayerPanel_Special

Draws a panel with the name of the player PanelType, its left half in the colour of the kind of player that he is
================
*/
void DrawPlayerPanel_Special(short x, short y, short w, short h, short tabrow)
{
    short ShadePercent;
    short PlayerName;    // our name
    short R;    // our name
    short G;    // our name
    short B;    // our name
    short TextXStart;    // our name
    short ShadeWidth;    // our name

    if (PanelType > 0) {
        ShadePercent = 50;

        PlayerName = PMW_GetPlayerNameNo(PanelType);

        ShadeWidth = w * ShadePercent / 100;
        TextXStart = x + w / 8;

        R = PlayerShirtColours[PMW_GetPositionType(PanelType)][0];
        G = PlayerShirtColours[PMW_GetPositionType(PanelType)][1];
        B = PlayerShirtColours[PMW_GetPositionType(PanelType)][2];

        DoColour(2, 0x5B4C7C);
        DoFill(x, y, w, 2);
        DoFill(x, y, 2, h);

        DoColour(2, 0x110233);
        DoFill(x + w - 2, y, 2, h);
        DoFill(x, y + h - 2, w, 2);

        x += 2;
        y += 2;
        w -= 4;
        h -= 4;
        DoColour(2, 0x1E0F3F);
        DoShadedFill(x + ShadeWidth, y, w - ShadeWidth, h, 64, 16, 32, 84, 36, 52, 64, 16, 32, 84, 36, 52);

        DoShadedFill(x, y, ShadeWidth, h, R, G, B, 64, 16, 32, 64, 16, 32, 64, 16, 32);

        DoText(TextXStart, y + h / 2 + 2, PlayerName, ALIGN_LEFT);
    }
}

/*
================
DrawPlayerNonPanel_Special

Writes the name of the player PanelType, with a strip behind it in the colour of the kind of player that he is. When tabrow is 200, both reach to
the left from x.
================
*/
void DrawPlayerNonPanel_Special(short x, short y, short w, short h, short tabrow)
{
    short R;
    short G;
    short B;
    short PlayerName;
    short TextXStart;
    short ShadeWidth;
    short ShadePercent;

    if (PanelType > 0) {
        ShadePercent = 50;

        PlayerName = PMW_GetPlayerNameNo(PanelType);

        ShadeWidth = w * ShadePercent / 100;

        R = PlayerShirtColours[PMW_GetPositionType(PanelType)][0];
        G = PlayerShirtColours[PMW_GetPositionType(PanelType)][1];
        B = PlayerShirtColours[PMW_GetPositionType(PanelType)][2];

        if (tabrow != 200) {
            TextXStart = x + w / 8;
            DoShadedTransFill(x, y, ShadeWidth, h, R, G, B, 32, 40, 72, 32, 40, 72, 32, 40, 72);
            DoText(TextXStart, y + h / 2, PlayerName, ALIGN_LEFT);
        } else {
            TextXStart = x - w / 8;
            DoShadedTransFill(x - ShadeWidth, y, ShadeWidth, h, 32, 40, 72, R, G, B, 32, 40, 72, 32, 40, 72);
            DoText(TextXStart, y + h / 2, PlayerName, ALIGN_RIGHT);
        }
    }
}

/*
================
DrawPlainPanel_Special

Draws an empty panel with raised edges
================
*/
void DrawPlainPanel_Special(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x28143D);
    DoFill(x, y, w, 2);
    DoFill(x, y, 2, h);

    DoColour(2, 0x110023);
    DoFill(x + w - 2, y, 2, h);
    DoFill(x, y + h - 2, w, 2);

    x += 2;
    y += 2;
    w -= 4;
    h -= 4;
    DoShadedFill(x, y, w, h, 50, 10, 30, 70, 30, 50, 50, 10, 30, 70, 30, 50);
}

MENU_ITEM EmptyTable[] = { { M_END, { { 0, 0, 0, 0 } }, NULL, NULL } };

/*
================
DrawLCR_Special

Writes for the player PanelType on which sides he plays: texts 36 to 38, each in a colour that says how well. A side that he doesn't play on is left
out.
================
*/
void DrawLCR_Special(short x, short y, short w, short h, short tabrow)
{
    short LCR[3];
    short i;
    static short FontCols[] = { FCOL_Blue, FCOL_spare1, FCOL_spare1, FCOL_Yellow };
    short OldFontColour;

    OldFontColour = GetColour();

    if (PanelType < 0) {
        return;
    }

    LCR[0] = PMW_GetLeft(PanelType);
    LCR[1] = PMW_GetCentre(PanelType);
    LCR[2] = PMW_GetRight(PanelType);

    for (i = 0; i < 3; i++) {
        if (FontCols[LCR[i]] != FCOL_Blue) {
            DoColour(1, FontCols[LCR[i]]);
            DoText(x, y, 36 + i, ALIGN_TOPLEFT);
            x += RetTextSize(36 + i, NULL, NULL);
        }
    }

    DoColour(1, OldFontColour);
}

/*
================
DrawBlankPanel_Special

DrawPlainPanel_Special() with other colours at the edges
================
*/
void DrawBlankPanel_Special(short x, short y, short w, short h, short tabrow)
{
    DoColour(2, 0x301C44);
    DoFill(x, y, w, 2);
    DoFill(x, y, 2, h);

    DoColour(2, 0x06F91C);
    DoFill(x + w - 2, y, 2, h);
    DoFill(x, y + h - 2, w, 2);

    x += 2;
    y += 2;
    w -= 4;
    h -= 4;
    DoColour(2, 0x1C0730);
    DoShadedFill(x, y, w, h, 50, 10, 30, 70, 30, 50, 50, 10, 30, 70, 30, 50);
}

/*
================
DoBoxWithBorder

Darkens a rectangle and draws a white frame around it. The colours and BorderThickness have no effect.
================
*/
void DoBoxWithBorder(short XPos, short YPos, short XSize, short YSize, short BorderThickness, short BorderRed, short BorderGreen, short BorderBlue,
        int BoxRed, int BoxGreen, int BoxBlue)
{
    Draw_ShadedBox_OutlineSpecial(XPos, YPos, XSize, YSize, 0);
}

/*
================
DisplayAdjustablePrice

Draws a price as nine buttons in a row: text 434 on the first and a digit of MaxPrice[] on each of the others, with a comma behind the third and the
sixth
================
*/
void DisplayAdjustablePrice(short *MaxPrice, short Startx, short y, short w, short h)
{
    short i;
    short x;

    DoColour(1, FCOL_Black);
    DoColour(2, 0xCCCCCC);

    for (i = 0; i < 9; i++) {
        x = Startx + i * (w + 2);
        if (i >= 6) {
            x += 8;
        } else if (i >= 3) {
            x += 4;
        }

        DoButton(x, y, w, h);
        if (i == 0) {
            DoText(x + w / 2, y + h / 2, 434, ALIGN_CENTRE);
        } else {
            DoNumber(x + w / 2, y + h / 2, MaxPrice[i - 1], ALIGN_CENTRE);
        }

        if (i == 5 || i == 2) {
            DoColour(1, FCOL_White);
            DoChar(x + w + 2, y + h - 4, ',', ALIGN_CENTRE);
            DoColour(1, FCOL_Black);
        }
    }

    DoColour(1, FCOL_White);
}
