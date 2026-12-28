// watch.c -- the picture of the match: the camera, the display, and what is written and drawn over it

#include "common.h"

#define SCREEN_X (2048 - 640 / 2)
#define SCREEN_Y (2048 - 256 / 2)

extern byte FrenchRemoveAccentsFromCapitalLettersLUT[2][224];
static void HoldYourHorses(void);
static void ProcessReplayInput(long AllMouseButtons, short *ButtonDownPtr);
static void WatchInput(void);
static void InitMiscGfxDrawing(void);
static void UninitMiscGfxDrawing(void);
static void ReinitMiscGfxDrawing(void);
static void MiscGfx(u_int **pgif_ptr, short gfx, int x, int y);
static void MiscGfxBit(u_int **pgif_ptr, short gfx, int x, int y, int n, int of);
static void ElOjoDelCulo(u_int **pgif_ptr, int x, int y, int w, int h);
static void IGTextCol(u_int **pgif_ptr, int col);
static void IGText(u_int **pgif_ptr, byte *text, int x, int y);
static void IGTextR(u_int **pgif_ptr, byte *text, int x, int y);
static void IGTextC(u_int **pgif_ptr, byte *text, int x, int y);
static void HePedidoDosCervezasYMeHaDadoDosCerezas(u_int **pgif_ptr, int x, int y, int w, int h,
        KitBallColoursT *TL, KitBallColoursT *TR, KitBallColoursT *BL, KitBallColoursT *BR);
static void LoveBarDrawing(u_int **pgif_ptr, short *stat, short ypos);
static void LoveBarNumbers(u_int **pgif_ptr, short *stat, short ypos);
static void DrawWatchPanels(void);
static sceVu0FVECTOR camera_p = { 0.0f, 0.0f, -1849.0f };
static sceVu0FVECTOR camera_rot = { 0.227f };
sceVu0FVECTOR camera_zd = { 0.0f, 0.0f, 1.0f, 1.0f };
sceVu0FVECTOR camera_yd = { 0.0f, -1.0f, 0.0f, 1.0f };
float camera_lens = 512.0f;
int FreeCamOn = 0;
static int SteveScreechDuermeConAlgunChicoJovenCadaMiercoles = 0;
static const int Speeds[3] = { 1, 2, 4 };
int CheatsActivated = 0;
sceVu0FMATRIX world_view;
sceVu0FMATRIX view_screen;
short PracticeGroundsFlag;
short TimeOfDay;
short GrassCondition;
short GrassPattern;
short StandTypes[4];
short CrowdLevel;
short BallTexture;
short GoalPostStyle;
short NetTexture;
short BottomPanelMessageNum;
static sceGsDBuff db;
u_int g_field;
static sceGsDBuff *p_db;
sceGsDBuff clearz_db;
sceGsDBuff *p_clearz_db;
static short ButtonDown;
static int LogicCounter;
static int QWatchSpeed;
static long HorsesHeldUntil;
static short TextCols[2];
static short HumanTeam;
static KitBallColoursT Cols[2][2];
static short current_goals[2];
static byte *PreloadedMiscgfxTextures;
static byte *PreloadedFontTextures;
static u_int *BitsAndPieces;
static u_int *BitsAndPieces2;
static int LaMariposaQuiereCasarseConmigo;
static int IGFontNum;

static char FontCols[][3];
static TexInfoT MiscGfxInfo[2];
static int IGFontHeights[];

/*
================
HoldYourHorses

Keeps the message at the bottom of the screen for 75 more ticks
================
*/
static void HoldYourHorses(void)
{
    HorsesHeldUntil = InterruptCounter + 75;
}

/*
================
ProcessReplayInput

The buttons of the replay: left and right choose one of its seven keys, the cross presses it, and start or select ends the replay. A key that is held
down counts once. R1, L1, R2 and L2 one after the other switch on the cheats.
================
*/
static void ProcessReplayInput(long AllMouseButtons, short *ButtonDownPtr)
{
    static const long Combo[4] = { BUTTON_R1, BUTTON_L1, BUTTON_R2, BUTTON_L2 };
    static int ComboCounter = 0;
    static int ComboDebouncing = 0;

    if (AllMouseButtons) {
        if (!ComboDebouncing) {
            if (AllMouseButtons == Combo[ComboCounter]) {
                ComboDebouncing = 1;
                ComboCounter++;
                if (ComboCounter >= 4) {
                    CheatsActivated = 1;
                    ComboCounter = 0;
                }
            } else {
                ComboCounter = 0;
            }
        }
    } else {
        ComboDebouncing = 0;
    }

    if ((AllMouseButtons & BUTTON_LEFT) && ReplayStyle != 4) {
        if (!*ButtonDownPtr) {
            if (ReplayHighLight > 0) {
                ReplayHighLight--;
            } else {
                ReplayHighLight = 6;
            }
            *ButtonDownPtr = 1;
        }
    } else if ((AllMouseButtons & BUTTON_RIGHT) && ReplayStyle != 4) {
        if (!*ButtonDownPtr) {
            ReplayHighLight = (ReplayHighLight + 1) % 7;
            *ButtonDownPtr = 1;
        }
    } else if ((AllMouseButtons & BUTTON_CROSS) && ReplayStyle != 4) {
        if (!ButtonDown) {
            ReplayType = ReplayHighLight;
            *ButtonDownPtr = 1;
            ReplayStep_HoldBut = 0;
        }
    } else if (AllMouseButtons & (BUTTON_START | BUTTON_SELECT)) {
        StopReplay = 1;
    } else {
        *ButtonDownPtr = 0;
    }
}

/*
================
WatchInput

Reads the pad for this frame. For a replay ProcessReplayInput() does the rest. Otherwise the buttons change the camera or the speed of the quick
match, choose the highlights, and start a replay, the pause and the substitutions. A button that is held down counts once.
================
*/
static void WatchInput(void)
{
    short MouseX;
    short MouseY;
    long MouseButtons;
    long AllMouseButtons;

    DoMouse(&MouseX, &MouseY, &MouseButtons);
    AllMouseButtons = DoAllMouseButtons();

    if (ReplayOn) {
        ProcessReplayInput(AllMouseButtons, &ButtonDown);
        return;
    }

    if (AllMouseButtons & BUTTON_L1) {
        if (!ButtonDown) {
            ButtonDown = 1;
            StartReplay = 1;
            ReplayStyle = 2;
        }
    } else if (AllMouseButtons & BUTTON_L2) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum == 4) {
                NextHighlightOption();
            } else {
                BottomPanelMessageNum = 4;
            }
            HoldYourHorses();
        }
    } else if (AllMouseButtons & BUTTON_TRIANGLE) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (PS22001ScannerQWatch == 2) {
                CurrentCameraView.CurrentView++;
                if (CurrentCameraView.CurrentView >= 9) {
                    CurrentCameraView.CurrentView = 0;
                }
                InfoBarCameraView(CurrentCameraView.CurrentView);
            } else {
                if (match_portion < 4) {
                    if (BottomPanelMessageNum == 2) {
                        QWatchSpeed = (QWatchSpeed + 1) % 3;
                    } else {
                        BottomPanelMessageNum = 2;
                    }
                    HoldYourHorses();
                }
            }
        }
    } else if (AllMouseButtons & BUTTON_START) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (match_portion < 4) {
                InGamePauseMenus();
            }
        }
    } else if (AllMouseButtons & BUTTON_SELECT) {
        if (!ButtonDown) {
            ButtonDown = 1;
            DoSubTacOnSelBut();
        }
    } else if ((AllMouseButtons & BUTTON_CIRCLE) && (PracticeGroundsFlag || CheatsActivated)) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (PS22001ScannerQWatch == 1) {
                PS22001ChangeToScannerQWatch = 2;
            } else {
                PM2001BottomPanelCameraView = -1;
                PS22001ChangeToScannerQWatch = 1;
            }
        }
    } else if (AllMouseButtons & BUTTON_LEFT) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum >= 0) {
                if (BottomPanelMessageNum == 2) {
                    QWatchSpeed--;
                    if (QWatchSpeed < 0) {
                        QWatchSpeed = 2;
                    }
                } else if (BottomPanelMessageNum == 4) {
                    PreviousHighlightOption();
                }
                HoldYourHorses();
            }
        }
    } else if (AllMouseButtons & BUTTON_RIGHT) {
        if (!ButtonDown) {
            ButtonDown = 1;
            if (BottomPanelMessageNum >= 0) {
                if (BottomPanelMessageNum == 2) {
                    QWatchSpeed = (QWatchSpeed + 1) % 3;
                } else if (BottomPanelMessageNum == 4) {
                    NextHighlightOption();
                }
                HoldYourHorses();
            }
        }
    } else {
        ButtonDown = 0;
    }
}

/*
================
ApplyViewPoint

Puts the camera at a place above the pitch. ang1 is the direction in which it looks, ang2 how far down, both in radians;
lens_w is the length of its lens, 1 for the normal picture.
================
*/
void ApplyViewPoint(float camx, float camy, float camz, float ang1, float ang2, float lens_w)
{
    ang1 += 3.1415927f;
    ang2 = 1.5707964f - ang2;
    while (ang1 > 3.1415927f) {
        ang1 -= 6.2831855f;
    }
    while (ang1 < -3.1415927f) {
        ang1 += 6.2831855f;
    }
    while (ang2 > 3.1415927f) {
        ang2 -= 6.2831855f;
    }
    while (ang2 < -3.1415927f) {
        ang2 += 6.2831855f;
    }

    camera_p[0] = (camx - CENTRELINE_X) * 8.0f;
    camera_p[1] = camz * 8.0f;
    camera_p[2] = (camy - CENTRELINE_Y) * 8.0f;
    camera_rot[0] = ang2;
    camera_rot[1] = ang1;
    camera_lens = lens_w * 512.0f;

    sceVu0RotCameraMatrix(world_view, camera_p, camera_zd, camera_yd, camera_rot);
    ViewScreenMatrices(camera_lens);
}

/*
================
UpdateWatchDisplay

Shows one frame of the match: waits for the television, reads the pad, swaps the two pictures and draws the next one. In a quick match only every
first, second or fourth frame is shown. Without a pad the match stands still, and a message asks for one.
================
*/
void UpdateWatchDisplay(void)
{
    u_int field;

    if (!AnyControllersConnected()) {
        strcpy(PM2001BottomPanelStr, GetTextAddr(2018));
        PM2001BottomPanelActive = StopStevesLogic = MissingControllers = 1;
    } else if (MissingControllers) {
        PM2001BottomPanelActive = StopStevesLogic = MissingControllers = 0;
    }

    if (PS22001ScannerQWatch == 1) {
        GenerateIGEvents = SoundsOkay = Speeds[QWatchSpeed] == 1;
        if (++LogicCounter < Speeds[QWatchSpeed]) {
            return;
        }
    } else {
        GenerateIGEvents = SoundsOkay = 1;
    }

    LogicCounter = 0;
    if (BottomPanelMessageNum >= 0 && InterruptCounter > HorsesHeldUntil) {
        BottomPanelMessageNum = -1;
    }

    ProcessViewPoint();
    field = sceGsSyncV(0);
    if (match_portion == 4 && QWatchSpeed) {
        QWatchSpeed = 0;
    }
    g_field = field;
    WatchInput();

    sceGsSwapDBuff(p_db, field == 0);
    sceGsSetHalfOffset((field & 1) ? &p_db->draw0 : &p_db->draw1, 2048, 2048, 1 - field);

    DrawStadium();
    DrawPolymen();
    DrawWatchPanels();
}

/*
================
InitMiscGfxDrawing

Loads the small pictures and the letters that are shown over the match, and gets the memory for drawing them
================
*/
static void InitMiscGfxDrawing(void)
{
    AllocateMemory(&BitsAndPieces, 0x3FC00, MEMORY_MANUAL_NO_MOVE);
    memset(BitsAndPieces, 0, 0x3FC00);
    AllocateMemory(&BitsAndPieces2, 0x3FC00, MEMORY_MANUAL_NO_MOVE);
    memset(BitsAndPieces2, 0, 0x3FC00);
    ReadWholeFile("\\STAD\\TEXS\\MISCGFX.DAT;1", &PreloadedMiscgfxTextures, MEMORY_MANUAL_FREE);
    ReadWholeFile("\\IGFONTS.DAT;1", &PreloadedFontTextures, MEMORY_MANUAL_FREE);
}

/*
================
UninitMiscGfxDrawing

Gives back what InitMiscGfxDrawing has got
================
*/
static void UninitMiscGfxDrawing(void)
{
    FreeMemory(&PreloadedMiscgfxTextures);
    FreeMemory(&PreloadedFontTextures);
    FreeMemory(&BitsAndPieces2);
    FreeMemory(&BitsAndPieces);
}

/*
================
ReinitMiscGfxDrawing

Copies the small pictures and the letters into the memory of the GS. The letters get two palettes, one for each colour of FontCols, in which they
fade from clear to full.
================
*/
static void ReinitMiscGfxDrawing(void)
{
    int i;
    byte *My_texture1;
    sceGsLoadImage pTex;
    u_char *TempFontBuffer;
    u_int font_palette[16];
    short paln;

    My_texture1 = PreloadedMiscgfxTextures;
    sceGsSetDefLoadImage(&pTex, 0x36E4, 8, SCE_GS_PSMT8, 0, 0, 512, 128);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
    sceGsSyncPath(0, 0);

    My_texture1 += 0x10000;
    LoadTexmakePalFileBit(My_texture1, 16, 7872);

    TempFontBuffer = PreloadedFontTextures;
    sceGsSetDefLoadImage(&pTex, 0x37E4, 4, SCE_GS_PSMT4, 0, 0, 256, 256);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&pTex, (u_long128 *) TempFontBuffer);
    sceGsSyncPath(0, 0);

    for (paln = 0; paln < 2; paln++) {
        int r = FontCols[paln][0] * 255 / 100;    // our name
        int g = FontCols[paln][1] * 255 / 100;    // our name
        int b = FontCols[paln][2] * 255 / 100;    // our name

        for (i = 0; i < 16; i++) {
            u_int alpha = (i << 3) + (i >> 1);

            font_palette[i] = (alpha << 24) + r + ((g << 8) + (b << 16));
        }
        sceGsSetDefLoadImage(&pTex, 7904 + paln, 1, SCE_GS_PSMCT32, 0, 0, 8, 2);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) font_palette);
        sceGsSyncPath(0, 0);
    }
}

static char FontCols[][3] = {
    { 80, 80, 80 },
    { 100, 100, 50 }
};

/*
================
UninitWatch

Frees everything that the picture of the match has loaded
================
*/
void UninitWatch(void)
{
    UninitStadium();
    UninitPolymanDrawing();
    UninitMiscGfxDrawing();
}

/*
================
InitWatch

Gets everything ready for showing a match: takes over the stadium, pitch, crowd and practice settings,
sets up the display buffers and loads the stadium, players and panel graphics
================
*/
void InitWatch(void)
{
    EnterGameInfoT *Enter;

    Enter = GetEnterInfo();
    TimeOfDay = Enter->LookOptions.StadiumInfo.TimeOfDay;
    GrassCondition = Enter->PlayOptions.PitchCondition;
    GrassPattern = Enter->LookOptions.PitchPattern;
    StandTypes[0] = Enter->LookOptions.StadiumInfo.StadiumLevel[0];
    StandTypes[1] = Enter->LookOptions.StadiumInfo.StadiumLevel[2];
    StandTypes[2] = Enter->LookOptions.StadiumInfo.StadiumLevel[1];
    StandTypes[3] = Enter->LookOptions.StadiumInfo.StadiumLevel[3];
    CrowdLevel = Enter->LookOptions.StadiumInfo.CrowdLevel;
    PracticeGroundsFlag = Enter->PlayOptions.WindCondition;
    BallTexture = 0;
    GoalPostStyle = rand() % 4;
    NetTexture = 0;

    p_db = (sceGsDBuff *) (((u_int) &db & 0x0FFFFFFF) | 0x20000000);
    p_clearz_db = (sceGsDBuff *) (((u_int) &clearz_db & 0x0FFFFFFF) | 0x20000000);
    sceGsSetDefDBuff(&db, SCE_GS_PSMCT32, 640, 256, 3, SCE_GS_PSMZ32, SCE_GS_CLEAR);

    clearz_db = db;
    clearz_db.clear0.testa.ATE = 1;
    clearz_db.clear0.testa.ATST = 6;
    clearz_db.clear0.testa.AREF = 0;
    clearz_db.clear0.testa.AFAIL = 2;
    clearz_db.clear1.testa.ATE = 1;
    clearz_db.clear1.testa.ATST = 6;
    clearz_db.clear1.testa.AREF = 0;
    clearz_db.clear1.testa.AFAIL = 2;
    clearz_db.clear0.rgbaq.A = 0;
    clearz_db.clear1.rgbaq.A = 0;

    InitStadiumDrawing();
    InitPolymanDrawing();
    InitMiscGfxDrawing();
    InitCameraView();

    LogicCounter = 0;
    QWatchSpeed = 2;
    BottomPanelMessageNum = -1;
    if (Enter->TeamInfo[0].HumanManaged) {
        HumanTeam = 0;
    } else {
        HumanTeam = 1;
    }

    Cols[0][0] = Enter->TeamInfo[0].PrimaryShirtCols[0];
    Cols[0][1] = Enter->TeamInfo[0].PrimaryShirtCols[1];
    Cols[1][0] = Enter->TeamInfo[1].PrimaryShirtCols[0];
    Cols[1][1] = Enter->TeamInfo[1].PrimaryShirtCols[1];
    if (HumanTeam == 0) {
        TextCols[0] = 1;
        TextCols[1] = 0;
    } else {
        TextCols[0] = 0;
        TextCols[1] = 1;
    }
}

/*
================
ReinitWatch

Sets up the picture again after the menus have used it, black for a quick match and otherwise with the colour of the sky for day or night. Without
load_textures the GS's memory stays as it is.
================
*/
void ReinitWatch(int load_textures)
{
    if (MenuSystemOperational) {
        sceGsSyncV(0);
        ClearScreenBuffers();
        PM_Uninit();
        DestroySetOfMenus();
        sceGsSyncV(0);
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, SCE_GS_FRAME);
        sceGsResetPath();
        sceDmaReset(1);
        InitInterruptCounter();
    }

    if (PS22001ScannerQWatch == 1) {
        *(u_long *) &db.clear0.rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 128, 0x3F800000);
        *(u_long *) &db.clear1.rgbaq = SCE_GS_SET_RGBAQ(0, 0, 0, 128, 0x3F800000);
    } else if (TimeOfDay == 0) {
        *(u_long *) &db.clear0.rgbaq = SCE_GS_SET_RGBAQ(20, 88, 127, 128, 0x3F800000);
        *(u_long *) &db.clear1.rgbaq = SCE_GS_SET_RGBAQ(20, 88, 127, 128, 0x3F800000);
    } else {
        *(u_long *) &db.clear0.rgbaq = SCE_GS_SET_RGBAQ(10, 44, 63, 128, 0x3F800000);
        *(u_long *) &db.clear1.rgbaq = SCE_GS_SET_RGBAQ(10, 44, 63, 128, 0x3F800000);
    }

    if (load_textures) {
        ReinitMiscGfxDrawing();
    }
    ReinitStadiumDrawing(load_textures);
    ReinitPolymanDrawing(load_textures);
    current_goals[0] = gamegoals[0];
    current_goals[1] = gamegoals[1];
    SteveScreechDuermeConAlgunChicoJovenCadaMiercoles = 0;
}

static TexInfoT MiscGfxInfo[2] = {
    { 342, 0, 52, 8, 0, 2 },
    { 0, 0, 342, 40, 2, 2 }
};

/*
================
MiscGfx

Draws one of the small pictures of MiscGfxInfo. This and the functions below write what they draw at *pgif_ptr and move the pointer behind it;
DrawWatchPanels() and DrawQWatchPanels() send all of it.
================
*/
static void MiscGfx(u_int **pgif_ptr, short gfx, int x, int y)
{
    TexInfoT *info;

    info = &MiscGfxInfo[gfx];
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x43431E;    // a register and its value, colour, two corners with their places in the picture
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(0x36E4, 8, SCE_GS_PSMT8, 9, 7, 1, 0, 7872 + gfx * 2,
            SCE_GS_PSMCT16, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = info->U * 16 + 8;
    *(*pgif_ptr)++ = info->V * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (info->U + info->Width) * 16 + 8;
    *(*pgif_ptr)++ = (info->V + info->Height - 1) * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X + info->Width) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + info->Height) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
MiscGfxBit

Draws part n of a small picture that is cut into `of` parts side by side
================
*/
static void MiscGfxBit(u_int **pgif_ptr, short gfx, int x, int y, int n, int of)
{
    TexInfoT *info;

    info = &MiscGfxInfo[gfx];
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x43431E;    // a register and its value, colour, two corners with their places in the picture
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(0x36E4, 8, SCE_GS_PSMT8, 9, 7, 1, 0, 7872 + gfx * 2,
            SCE_GS_PSMCT16, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (info->U + n * info->Width / of) * 16 + 8;
    *(*pgif_ptr)++ = info->V * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (info->U + (n + 1) * info->Width / of) * 16 + 8;
    *(*pgif_ptr)++ = (info->V + info->Height - 1) * 16 + 8;
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = (x + SCREEN_X + info->Width / of) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + info->Height) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
ElOjoDelCulo

Draws a black box with a white frame. Nobody calls it.
================
*/
static void ElOjoDelCulo(u_int **pgif_ptr, int x, int y, int w, int h)
{
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0), 0, 3);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x441;    // colour, two corners
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(2, 0, 0, 0, 0, 0, 0, 0, 0), 0, 6);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x444441;    // colour, five corners
    *pgif_ptr += 2;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 255;
    *(*pgif_ptr)++ = 63;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

UVWT IGUVWs[2][224] = {
    {
        { 134, 126, 4, 0 },
        { 138, 126, 5, 0 },
        { 144, 126, 7, 0 },
        { 152, 126, 10, 0 },
        { 162, 126, 7, 0 },
        { 170, 126, 12, 0 },
        { 182, 126, 8, 0 },
        { 190, 126, 4, 0 },
        { 194, 126, 6, 0 },
        { 200, 126, 6, 0 },
        { 206, 126, 7, 0 },
        { 214, 126, 10, 0 },
        { 224, 126, 5, 0 },
        { 230, 126, 7, 0 },
        { 238, 126, 5, 0 },
        { 244, 126, 6, 0 },
        { 0, 140, 8, 0 },
        { 8, 140, 8, 0 },
        { 16, 140, 8, 0 },
        { 24, 140, 8, 0 },
        { 32, 140, 8, 0 },
        { 40, 140, 8, 0 },
        { 48, 140, 8, 0 },
        { 56, 140, 8, 0 },
        { 64, 140, 8, 0 },
        { 72, 140, 8, 0 },
        { 80, 140, 5, 0 },
        { 86, 140, 5, 0 },
        { 92, 140, 10, 0 },
        { 102, 140, 10, 0 },
        { 112, 140, 10, 0 },
        { 122, 140, 7, 0 },
        { 130, 140, 12, 0 },
        { 142, 140, 8, 0 },
        { 150, 140, 8, 0 },
        { 158, 140, 6, 0 },
        { 164, 140, 8, 0 },
        { 172, 140, 7, 0 },
        { 180, 140, 7, 0 },
        { 188, 140, 8, 0 },
        { 196, 140, 8, 0 },
        { 204, 140, 4, 0 },
        { 208, 140, 5, 0 },
        { 214, 140, 8, 0 },
        { 222, 140, 6, 0 },
        { 228, 140, 9, 0 },
        { 238, 140, 8, 0 },
        { 246, 140, 8, 0 },
        { 0, 148, 8, 0 },
        { 8, 148, 8, 0 },
        { 16, 148, 8, 0 },
        { 24, 148, 7, 0 },
        { 32, 148, 7, 0 },
        { 40, 148, 8, 0 },
        { 48, 148, 8, 0 },
        { 56, 148, 10, 0 },
        { 66, 148, 8, 0 },
        { 74, 148, 8, 0 },
        { 82, 148, 7, 0 },
        { 90, 148, 6, 0 },
        { 96, 148, 6, 0 },
        { 102, 148, 6, 0 },
        { 108, 148, 9, 0 },
        { 118, 148, 8, 0 },
        { 126, 148, 5, 0 },
        { 132, 148, 8, 0 },
        { 140, 148, 8, 0 },
        { 148, 148, 6, 0 },
        { 154, 148, 8, 0 },
        { 162, 148, 7, 0 },
        { 170, 148, 7, 0 },
        { 178, 148, 8, 0 },
        { 186, 148, 8, 0 },
        { 194, 148, 4, 0 },
        { 198, 148, 5, 0 },
        { 204, 148, 8, 0 },
        { 212, 148, 6, 0 },
        { 218, 148, 9, 0 },
        { 228, 148, 8, 0 },
        { 236, 148, 8, 0 },
        { 244, 148, 8, 0 },
        { 0, 156, 8, 0 },
        { 8, 156, 8, 0 },
        { 16, 156, 7, 0 },
        { 24, 156, 7, 0 },
        { 32, 156, 8, 0 },
        { 40, 156, 8, 0 },
        { 48, 156, 10, 0 },
        { 58, 156, 8, 0 },
        { 66, 156, 8, 0 },
        { 74, 156, 7, 0 },
        { 82, 156, 6, 0 },
        { 88, 156, 9, 0 },
        { 98, 156, 6, 0 },
        { 104, 156, 10, 0 },
        { 114, 156, 11, 0 },
        { 126, 156, 7, 0 },
        { 134, 156, 11, 0 },
        { 146, 156, 5, 0 },
        { 152, 156, 8, 0 },
        { 160, 156, 8, 0 },
        { 168, 156, 15, 0 },
        { 184, 156, 7, 0 },
        { 192, 156, 7, 0 },
        { 200, 156, 5, 0 },
        { 206, 156, 17, 0 },
        { 224, 156, 7, 0 },
        { 232, 156, 3, 0 },
        { 236, 156, 12, 0 },
        { 0, 164, 11, 0 },
        { 12, 164, 11, 0 },
        { 24, 164, 11, 0 },
        { 36, 164, 11, 0 },
        { 48, 164, 5, 0 },
        { 54, 164, 5, 0 },
        { 60, 164, 8, 0 },
        { 68, 164, 8, 0 },
        { 76, 164, 5, 0 },
        { 82, 164, 8, 0 },
        { 90, 164, 15, 0 },
        { 106, 164, 5, 0 },
        { 112, 164, 15, 0 },
        { 128, 164, 6, 0 },
        { 134, 164, 3, 0 },
        { 138, 164, 11, 0 },
        { 150, 164, 11, 0 },
        { 162, 164, 11, 0 },
        { 174, 164, 8, 0 },
        { 182, 164, 4, 0 },
        { 186, 164, 5, 0 },
        { 192, 164, 6, 0 },
        { 198, 164, 8, 0 },
        { 206, 164, 10, 0 },
        { 216, 164, 8, 0 },
        { 224, 164, 9, 0 },
        { 234, 164, 8, 0 },
        { 242, 164, 5, 0 },
        { 0, 172, 11, 0 },
        { 12, 172, 5, 0 },
        { 18, 172, 6, 0 },
        { 24, 172, 10, 0 },
        { 34, 172, 6, 0 },
        { 40, 172, 11, 0 },
        { 52, 172, 8, 0 },
        { 60, 172, 6, 0 },
        { 66, 172, 10, 0 },
        { 76, 172, 6, 0 },
        { 82, 172, 6, 0 },
        { 88, 172, 5, 0 },
        { 94, 172, 8, 0 },
        { 102, 172, 8, 0 },
        { 110, 172, 6, 0 },
        { 116, 172, 5, 0 },
        { 122, 172, 6, 0 },
        { 128, 172, 5, 0 },
        { 134, 172, 6, 0 },
        { 140, 172, 12, 0 },
        { 152, 172, 12, 0 },
        { 164, 172, 12, 0 },
        { 176, 172, 7, 0 },
        { 184, 172, 8, 0 },
        { 192, 172, 8, 0 },
        { 200, 172, 8, 0 },
        { 208, 172, 8, 0 },
        { 216, 172, 8, 0 },
        { 224, 172, 8, 0 },
        { 232, 172, 11, 0 },
        { 244, 172, 6, 0 },
        { 0, 180, 7, 0 },
        { 8, 180, 7, 0 },
        { 16, 180, 7, 0 },
        { 24, 180, 7, 0 },
        { 32, 180, 4, 0 },
        { 36, 180, 4, 0 },
        { 40, 180, 4, 0 },
        { 44, 180, 5, 0 },
        { 50, 180, 8, 0 },
        { 58, 180, 8, 0 },
        { 66, 180, 8, 0 },
        { 74, 180, 8, 0 },
        { 82, 180, 8, 0 },
        { 90, 180, 8, 0 },
        { 98, 180, 8, 0 },
        { 106, 180, 10, 0 },
        { 116, 180, 8, 0 },
        { 124, 180, 8, 0 },
        { 132, 180, 8, 0 },
        { 140, 180, 8, 0 },
        { 148, 180, 8, 0 },
        { 156, 180, 8, 0 },
        { 164, 180, 8, 0 },
        { 172, 180, 8, 0 },
        { 180, 180, 7, 0 },
        { 188, 180, 7, 0 },
        { 196, 180, 7, 0 },
        { 204, 180, 7, 0 },
        { 212, 180, 7, 0 },
        { 220, 180, 7, 0 },
        { 228, 180, 10, 0 },
        { 238, 180, 6, 0 },
        { 244, 180, 7, 0 },
        { 0, 188, 7, 0 },
        { 8, 188, 7, 0 },
        { 16, 188, 7, 0 },
        { 24, 188, 4, 0 },
        { 28, 188, 4, 0 },
        { 32, 188, 4, 0 },
        { 36, 188, 5, 0 },
        { 42, 188, 8, 0 },
        { 50, 188, 7, 0 },
        { 58, 188, 7, 0 },
        { 66, 188, 7, 0 },
        { 74, 188, 7, 0 },
        { 82, 188, 7, 0 },
        { 90, 188, 7, 0 },
        { 98, 188, 10, 0 },
        { 108, 188, 7, 0 },
        { 116, 188, 7, 0 },
        { 124, 188, 7, 0 },
        { 132, 188, 7, 0 },
        { 140, 188, 7, 0 },
        { 148, 188, 7, 0 },
        { 156, 188, 7, 0 },
        { 164, 188, 7, 0 }
    },
    {
        { 0, 0, 5, 0 },
        { 6, 0, 6, 0 },
        { 12, 0, 10, 0 },
        { 22, 0, 14, 0 },
        { 36, 0, 10, 0 },
        { 46, 0, 16, 0 },
        { 62, 0, 11, 0 },
        { 74, 0, 5, 0 },
        { 80, 0, 9, 0 },
        { 90, 0, 9, 0 },
        { 100, 0, 10, 0 },
        { 110, 0, 14, 0 },
        { 124, 0, 6, 0 },
        { 130, 0, 8, 0 },
        { 138, 0, 6, 0 },
        { 144, 0, 8, 0 },
        { 152, 0, 11, 0 },
        { 164, 0, 11, 0 },
        { 176, 0, 11, 0 },
        { 188, 0, 11, 0 },
        { 200, 0, 11, 0 },
        { 212, 0, 11, 0 },
        { 224, 0, 11, 0 },
        { 236, 0, 11, 0 },
        { 0, 14, 11, 0 },
        { 12, 14, 11, 0 },
        { 24, 14, 6, 0 },
        { 30, 14, 6, 0 },
        { 36, 14, 14, 0 },
        { 50, 14, 14, 0 },
        { 64, 14, 14, 0 },
        { 78, 14, 9, 0 },
        { 88, 14, 17, 0 },
        { 106, 14, 11, 0 },
        { 118, 14, 11, 0 },
        { 130, 14, 9, 0 },
        { 140, 14, 11, 0 },
        { 152, 14, 10, 0 },
        { 162, 14, 9, 0 },
        { 172, 14, 10, 0 },
        { 182, 14, 11, 0 },
        { 194, 14, 6, 0 },
        { 200, 14, 7, 0 },
        { 208, 14, 10, 0 },
        { 218, 14, 9, 0 },
        { 228, 14, 13, 0 },
        { 242, 14, 11, 0 },
        { 0, 28, 11, 0 },
        { 12, 28, 10, 0 },
        { 22, 28, 11, 0 },
        { 34, 28, 10, 0 },
        { 44, 28, 9, 0 },
        { 54, 28, 10, 0 },
        { 64, 28, 11, 0 },
        { 76, 28, 11, 0 },
        { 88, 28, 14, 0 },
        { 102, 28, 11, 0 },
        { 114, 28, 10, 0 },
        { 124, 28, 10, 0 },
        { 134, 28, 8, 0 },
        { 142, 28, 8, 0 },
        { 150, 28, 8, 0 },
        { 158, 28, 12, 0 },
        { 170, 28, 11, 0 },
        { 182, 28, 7, 0 },
        { 190, 28, 9, 0 },
        { 200, 28, 10, 0 },
        { 210, 28, 8, 0 },
        { 218, 28, 10, 0 },
        { 228, 28, 10, 0 },
        { 238, 28, 6, 0 },
        { 244, 28, 10, 0 },
        { 0, 42, 10, 0 },
        { 10, 42, 6, 0 },
        { 16, 42, 6, 0 },
        { 22, 42, 9, 0 },
        { 32, 42, 6, 0 },
        { 38, 42, 14, 0 },
        { 52, 42, 10, 0 },
        { 62, 42, 10, 0 },
        { 72, 42, 10, 0 },
        { 82, 42, 10, 0 },
        { 92, 42, 7, 0 },
        { 100, 42, 8, 0 },
        { 108, 42, 7, 0 },
        { 116, 42, 10, 0 },
        { 126, 42, 8, 0 },
        { 134, 42, 13, 0 },
        { 148, 42, 9, 0 },
        { 158, 42, 9, 0 },
        { 168, 42, 9, 0 },
        { 178, 42, 8, 0 },
        { 186, 42, 12, 0 },
        { 198, 42, 8, 0 },
        { 206, 42, 13, 0 },
        { 220, 42, 15, 0 },
        { 236, 42, 10, 0 },
        { 0, 56, 15, 0 },
        { 16, 56, 6, 0 },
        { 22, 56, 11, 0 },
        { 34, 56, 11, 0 },
        { 46, 56, 20, 0 },
        { 66, 56, 10, 0 },
        { 76, 56, 10, 0 },
        { 86, 56, 7, 0 },
        { 94, 56, 24, 0 },
        { 118, 56, 9, 0 },
        { 128, 56, 5, 0 },
        { 134, 56, 16, 0 },
        { 150, 56, 15, 0 },
        { 166, 56, 15, 0 },
        { 182, 56, 15, 0 },
        { 198, 56, 15, 0 },
        { 214, 56, 6, 0 },
        { 220, 56, 6, 0 },
        { 226, 56, 11, 0 },
        { 238, 56, 11, 0 },
        { 0, 70, 7, 0 },
        { 8, 70, 10, 0 },
        { 18, 70, 20, 0 },
        { 38, 70, 7, 0 },
        { 46, 70, 20, 0 },
        { 66, 70, 8, 0 },
        { 74, 70, 5, 0 },
        { 80, 70, 15, 0 },
        { 96, 70, 15, 0 },
        { 112, 70, 15, 0 },
        { 128, 70, 10, 0 },
        { 138, 70, 5, 0 },
        { 144, 70, 6, 0 },
        { 150, 70, 8, 0 },
        { 158, 70, 11, 0 },
        { 170, 70, 14, 0 },
        { 184, 70, 10, 0 },
        { 194, 70, 12, 0 },
        { 206, 70, 11, 0 },
        { 218, 70, 7, 0 },
        { 226, 70, 15, 0 },
        { 242, 70, 6, 0 },
        { 248, 70, 8, 0 },
        { 0, 84, 14, 0 },
        { 14, 84, 8, 0 },
        { 22, 84, 15, 0 },
        { 38, 84, 12, 0 },
        { 50, 84, 8, 0 },
        { 58, 84, 14, 0 },
        { 72, 84, 8, 0 },
        { 80, 84, 8, 0 },
        { 88, 84, 7, 0 },
        { 96, 84, 10, 0 },
        { 106, 84, 11, 0 },
        { 118, 84, 8, 0 },
        { 126, 84, 7, 0 },
        { 134, 84, 8, 0 },
        { 142, 84, 7, 0 },
        { 150, 84, 8, 0 },
        { 158, 84, 17, 0 },
        { 176, 84, 17, 0 },
        { 194, 84, 17, 0 },
        { 212, 84, 9, 0 },
        { 222, 84, 11, 0 },
        { 234, 84, 11, 0 },
        { 0, 98, 11, 0 },
        { 12, 98, 11, 0 },
        { 24, 98, 11, 0 },
        { 36, 98, 11, 0 },
        { 48, 98, 15, 0 },
        { 64, 98, 9, 0 },
        { 74, 98, 10, 0 },
        { 84, 98, 10, 0 },
        { 94, 98, 10, 0 },
        { 104, 98, 10, 0 },
        { 114, 98, 6, 0 },
        { 120, 98, 6, 0 },
        { 126, 98, 6, 0 },
        { 132, 98, 6, 0 },
        { 138, 98, 11, 0 },
        { 150, 98, 11, 0 },
        { 162, 98, 11, 0 },
        { 174, 98, 11, 0 },
        { 186, 98, 11, 0 },
        { 198, 98, 11, 0 },
        { 210, 98, 11, 0 },
        { 222, 98, 14, 0 },
        { 236, 98, 11, 0 },
        { 0, 112, 11, 0 },
        { 12, 112, 11, 0 },
        { 24, 112, 11, 0 },
        { 36, 112, 11, 0 },
        { 48, 112, 10, 0 },
        { 58, 112, 10, 0 },
        { 68, 112, 10, 0 },
        { 78, 112, 9, 0 },
        { 88, 112, 9, 0 },
        { 98, 112, 9, 0 },
        { 108, 112, 9, 0 },
        { 118, 112, 9, 0 },
        { 128, 112, 9, 0 },
        { 138, 112, 14, 0 },
        { 152, 112, 8, 0 },
        { 160, 112, 10, 0 },
        { 170, 112, 10, 0 },
        { 180, 112, 10, 0 },
        { 190, 112, 10, 0 },
        { 200, 112, 6, 0 },
        { 206, 112, 6, 0 },
        { 212, 112, 6, 0 },
        { 218, 112, 6, 0 },
        { 224, 112, 11, 0 },
        { 236, 112, 10, 0 },
        { 246, 112, 10, 0 },
        { 0, 126, 10, 0 },
        { 10, 126, 10, 0 },
        { 20, 126, 10, 0 },
        { 30, 126, 10, 0 },
        { 40, 126, 14, 0 },
        { 54, 126, 10, 0 },
        { 64, 126, 10, 0 },
        { 74, 126, 10, 0 },
        { 84, 126, 10, 0 },
        { 94, 126, 10, 0 },
        { 104, 126, 9, 0 },
        { 114, 126, 10, 0 },
        { 124, 126, 9, 0 }
    }
};

static int IGFontHeights[] = { 8, 14 };

/*
================
IGTextCol

Chooses one of the two colours of FontCols for the letters that follow
================
*/
static void IGTextCol(u_int **pgif_ptr, int col)
{
    if (LaMariposaQuiereCasarseConmigo == col) {
        return;
    }
    LaMariposaQuiereCasarseConmigo = col;
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GIF_PACKED_AD;
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_SET_TEX0(0x37E4, 4, SCE_GS_PSMT4, 8, 8, 1, 0, 7904 + col,
            SCE_GS_PSMCT32, 0, 0, 1);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = SCE_GS_TEX0_1;
    *pgif_ptr += 2;
}

/*
================
IGText

Writes a text whose left end is at x. Its letters come from the font IGFontNum: 0 the small one, 1 the large one. When Language is 1 the capital
letters lose their accents.
================
*/
static void IGText(u_int **pgif_ptr, byte *text, int x, int y)
{
    byte *t;
    byte *LUT;
    int IGFONT_HEIGHT;
    UVWT *IGUVW;
    int len;    // our name
    byte c;    // our name

    len = strlen((char *) text);
    IGFONT_HEIGHT = IGFontHeights[IGFontNum];
    IGUVW = IGUVWs[IGFontNum];

    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(len, 0, 0, 0, 0, 4);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x4343;    // for each letter two corners with their places in the picture
    *pgif_ptr += 2;

    if (Language == 1) {
        LUT = FrenchRemoveAccentsFromCapitalLettersLUT[0];
    } else {
        LUT = FrenchRemoveAccentsFromCapitalLettersLUT[1];
    }

    for (t = text; *t; t++) {
        c = LUT[*t - 32] - 32;
        *(*pgif_ptr)++ = IGUVW[c].U * 16 + 8;
        *(*pgif_ptr)++ = IGUVW[c].V * 16 + 8;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
        *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = (IGUVW[c].U + IGUVW[c].Width) * 16 + 8;
        *(*pgif_ptr)++ = (IGUVW[c].V + IGFONT_HEIGHT) * 16 + 8;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = (x + SCREEN_X + IGUVW[c].Width) * 16;
        *(*pgif_ptr)++ = (y + SCREEN_Y + IGFONT_HEIGHT) * 16;
        *(*pgif_ptr)++ = 0;
        *(*pgif_ptr)++ = 0;
        x += IGUVW[c].Width;
    }
}

/*
================
IGTextR

Writes a text whose right end is at x
================
*/
static void IGTextR(u_int **pgif_ptr, byte *text, int x, int y)
{
    byte *t;
    UVWT *IGUVW;
    byte c;    // our name

    IGUVW = IGUVWs[IGFontNum];
    for (t = text; *t; t++) {
        c = *t - 32;
        x -= IGUVW[c].Width;
    }
    IGText(pgif_ptr, text, x, y);
}

/*
================
IGTextC

Writes a text with its middle at x
================
*/
static void IGTextC(u_int **pgif_ptr, byte *text, int x, int y)
{
    byte *t;
    int w;
    UVWT *IGUVW;
    byte c;    // our name

    w = 0;
    IGUVW = IGUVWs[IGFontNum];
    for (t = text; *t; t++) {
        c = *t - 32;
        w += IGUVW[c].Width;
    }
    IGText(pgif_ptr, text, x - w / 2, y);
}

/*
================
HePedidoDosCervezasYMeHaDadoDosCerezas

Draws a box with a colour of its own in each corner, which run into each other. Nobody calls it.
================
*/
static void HePedidoDosCervezasYMeHaDadoDosCerezas(u_int **pgif_ptr, int x, int y, int w, int h,
        KitBallColoursT *TL, KitBallColoursT *TR, KitBallColoursT *BL, KitBallColoursT *BR)
{
    *(u_long *) *pgif_ptr = SCE_GIF_SET_TAG(4, 0, 1, SCE_GS_SET_PRIM(4, 1, 0, 0, 0, 0, 0, 0, 0), 0, 2);
    *pgif_ptr += 2;
    *(u_long *) *pgif_ptr = 0x41;    // colour, corner
    *pgif_ptr += 2;

    *(*pgif_ptr)++ = TL->r;
    *(*pgif_ptr)++ = TL->g;
    *(*pgif_ptr)++ = TL->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0x8000;

    *(*pgif_ptr)++ = TR->r;
    *(*pgif_ptr)++ = TR->g;
    *(*pgif_ptr)++ = TR->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0x8000;

    *(*pgif_ptr)++ = BL->r;
    *(*pgif_ptr)++ = BL->g;
    *(*pgif_ptr)++ = BL->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;

    *(*pgif_ptr)++ = BR->r;
    *(*pgif_ptr)++ = BR->g;
    *(*pgif_ptr)++ = BR->b;
    *(*pgif_ptr)++ = 127;
    *(*pgif_ptr)++ = (x + SCREEN_X + w) * 16;
    *(*pgif_ptr)++ = (y + SCREEN_Y + h) * 16;
    *(*pgif_ptr)++ = 0;
    *(*pgif_ptr)++ = 0;
}

/*
================
LoveBarDrawing

Draws a bar that compares the two teams: each half, in the colours of the shirts, is as long as the team's part of the two numbers of stat, and both
are equal when these are 0
================
*/
static void LoveBarDrawing(u_int **pgif_ptr, short *stat, short ypos)
{
    short width;

    if (stat[0] + stat[1] != 0) {
        width = stat[0] * 132 / (stat[0] + stat[1]);
    } else {
        width = 66;
    }

    HePedidoDosCervezasYMeHaDadoDosCerezas(pgif_ptr, 582, ypos + 1, width - 132, 8,
            &Cols[1][1], &Cols[1][0], &Cols[1][0], &Cols[1][0]);
    HePedidoDosCervezasYMeHaDadoDosCerezas(pgif_ptr, 450, ypos + 1, width, 8,
            &Cols[0][1], &Cols[0][0], &Cols[0][0], &Cols[0][0]);
}

/*
================
LoveBarNumbers

Writes the two numbers of stat at the ends of the bar that LoveBarDrawing() draws
================
*/
static void LoveBarNumbers(u_int **pgif_ptr, short *stat, short ypos)
{
    char num[8];

    IGFontNum = 0;
    IGTextCol(pgif_ptr, TextCols[0]);
    sprintf(num, "%d", stat[0]);
    IGTextR(pgif_ptr, (byte *) num, 446, ypos - 2);
    IGTextCol(pgif_ptr, TextCols[1]);
    sprintf(num, "%d", stat[1]);
    IGText(pgif_ptr, (byte *) num, 586, ypos - 2);
}

/*
================
DrawWatchPanels

Draws what is shown over the match: the banner of a goal, the goals and the time, the names of the players on the ball, the line at the bottom with a
message or a choice, and the substitutions that are waiting
================
*/
static void DrawWatchPanels(void)
{
    u_int *gif_ptr;
    int actual_length;
    EnterGameInfoT *Enter;
    TeamInfoT *Teams;
    TeamInfoT *Teams2;
    char TempStr[80];
    short option;
    short RelevantEvents[5];    // unused in the original as well

    GetExitInfo();

    gif_ptr = (u_int *) (((u_int) BitsAndPieces & 0x0FFFFFFF) | 0x20000000);
    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(3, 0, 0, 0, 0, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GIF_PACKED_AD;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEST_1;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_ALPHA_1;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEXA(0, 0, 128);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEXA;
    gif_ptr += 2;

    if (match_portion == 4) {
        current_goals[0] = pen_gamegoals[0];
        current_goals[1] = pen_gamegoals[1];
    } else {
        if (current_goals[0] < gamegoals[0] || current_goals[1] < gamegoals[1]) {
            SteveScreechDuermeConAlgunChicoJovenCadaMiercoles = 150;
        }
        current_goals[0] = gamegoals[0];
        current_goals[1] = gamegoals[1];
    }

    if (SteveScreechDuermeConAlgunChicoJovenCadaMiercoles) {
        MiscGfx(&gif_ptr, 1, 149, 108);
        SteveScreechDuermeConAlgunChicoJovenCadaMiercoles--;
    }

    current_goals[0] = gamegoals[0];
    current_goals[1] = gamegoals[1];

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0), 0, 2);
    gif_ptr += 2;
    *(u_long *) gif_ptr = 0x1E;    // a register and its value, colour
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEX0(0x37E4, 4, SCE_GS_PSMT4, 8, 8, 1, 0, 7904,
            SCE_GS_PSMCT32, 0, 0, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEX0_1;
    gif_ptr += 2;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;

    Enter = GetEnterInfo();
    Teams = &Enter->TeamInfo[0];
    Teams2 = &Enter->TeamInfo[1];
    LaMariposaQuiereCasarseConmigo = 0;
    IGTextCol(&gif_ptr, 0);

    IGFontNum = 0;
    current_goals[0] = gamegoals[0];
    current_goals[1] = gamegoals[1];
    if (Enter->PlayOptions.AwayGoalsRule && match_portion < 4) {
        sprintf(TempStr, "%s %2d (%d)", Teams->Name, current_goals[0],
                Enter->TeamInfo[0].OldGoals + current_goals[0]);
        IGText(&gif_ptr, (byte *) TempStr, 64, 5);
        sprintf(TempStr, "%s %2d (%d)", Teams2->Name, current_goals[1],
                Enter->TeamInfo[1].OldGoals + current_goals[1]);
        IGText(&gif_ptr, (byte *) TempStr, 64, 13);
    } else {
        if (match_portion == 4) {
            current_goals[0] = pen_gamegoals[0];
            current_goals[1] = pen_gamegoals[1];
        }
        sprintf(TempStr, "%s %2d", Teams->Name, current_goals[0]);
        IGText(&gif_ptr, (byte *) TempStr, 64, 5);
        sprintf(TempStr, "%s %2d", Teams2->Name, current_goals[1]);
        IGText(&gif_ptr, (byte *) TempStr, 64, 13);
    }

    GetTimeText(TempStr);
    GetTimeText(TempStr);

    if (PS22001ScannerQWatch != 1) {
        IGFontNum = 1;
        if (TempStr[0]) {
            IGTextR(&gif_ptr, (byte *) TempStr, 250, 8);
        }
    }

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0), 0, 2);
    gif_ptr += 2;
    *(u_long *) gif_ptr = 0x1E;    // a register and its value, colour
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEX0(0x37E4, 4, SCE_GS_PSMT4, 8, 8, 1, 0, 7904,
            SCE_GS_PSMCT32, 0, 0, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEX0_1;
    gif_ptr += 2;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;

    IGFontNum = 1;
    if (MissingControllers) {
        IGTextC(&gif_ptr, (byte *) PM2001BottomPanelStr, 320, 223);
    } else if (!ReplayOn) {
        switch (BottomPanelMessageNum) {
        case -1:
            IGFontNum = 1;
            if (PM2001BottomPanelActive) {
                if (PM2001BottomPanelCameraView >= 0) {
                    IGTextR(&gif_ptr, (byte *) GetTextAddr(PM2001BottomPanelCameraView + 2420), 312, 224);
                    IGText(&gif_ptr, (byte *) GetTextAddr(PM2001BottomPanelCameraView + 2429), 328, 224);
                } else {
                    IGTextC(&gif_ptr, (byte *) PM2001BottomPanelStr, 320, 224);
                }
            }
            break;
        case 2:
            IGText(&gif_ptr, (byte *) GetTextAddr(829), 108, 224);
            if (QWatchSpeed == 0) {
                IGTextCol(&gif_ptr, 1);
            }
            IGText(&gif_ptr, (byte *) "x1", 252, 224);
            if (QWatchSpeed == 1) {
                IGTextCol(&gif_ptr, 1);
            } else {
                IGTextCol(&gif_ptr, 0);
            }
            IGText(&gif_ptr, (byte *) "x2", 352, 224);
            if (QWatchSpeed == 2) {
                IGTextCol(&gif_ptr, 1);
            } else {
                IGTextCol(&gif_ptr, 0);
            }
            IGText(&gif_ptr, (byte *) "x4", 452, 224);
            IGTextCol(&gif_ptr, 0);
            break;
        case 4:
            IGFontNum = 1;
            option = WhichHighlightOption();
            IGText(&gif_ptr, (byte *) GetTextAddr(550), 114, 224);
            IGFontNum = 0;
            if (option == 1) {
                IGTextCol(&gif_ptr, 1);
            }
            IGText(&gif_ptr, (byte *) GetTextAddr(1393), 220, 226);
            if (option == 2) {
                IGTextCol(&gif_ptr, 1);
            } else {
                IGTextCol(&gif_ptr, 0);
            }
            IGText(&gif_ptr, (byte *) GetTextAddr(627), 360, 226);
            if (option == 0) {
                IGTextCol(&gif_ptr, 1);
            } else {
                IGTextCol(&gif_ptr, 0);
            }
            IGText(&gif_ptr, (byte *) GetTextAddr(544), 480, 226);
            IGTextCol(&gif_ptr, 0);
            break;
        }
    }

    if (!PM2001BottomPanelActive && PS22001ScannerQWatch != 1) {
        IGTextCol(&gif_ptr, 0);
        IGFontNum = 0;
        sprintf(TempStr, "%d %s", last_team[0] + 1, Teams->PlayerInfo[last_team[0]].Name);
        IGText(&gif_ptr, (byte *) TempStr, 38, 240);
        sprintf(TempStr, "%d %s", last_team[1] - 15, Teams2->PlayerInfo[last_team[1] - 16].Name);
        IGTextR(&gif_ptr, (byte *) TempStr, 614, 240);

        sprintf(TempStr, "%s", GetTextAddr(2608));
        IGFontNum = 1;
        if (Football_AwaitingSubstitution[0]) {
            IGText(&gif_ptr, (byte *) TempStr, 30, 224);
        }

        sprintf(TempStr, "%s", GetTextAddr(2609));
        IGFontNum = 1;
        if (Football_AwaitingSubstitution[1]) {
            IGTextR(&gif_ptr, (byte *) TempStr, 610, 224);
        }
    }

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 0);
    gif_ptr += 2;
    gif_ptr = (u_int *) ((u_int) gif_ptr & 0x0FFFFFFF);
    actual_length = (u_int) gif_ptr - (u_int) BitsAndPieces;
    if (actual_length >= 0x3FC00) {
        printf("Memory allocated for miscgfx GIF chain %d bytes.\n", 0x3FC00);
        printf("Required memory for miscgfx GIF chain %d bytes.\n", actual_length);
        printf("Yo creo que esto es malo. El programa termina.\n");
        exit(0);
    }

    sceDmaSendN((sceDmaChan *) dmaGif, BitsAndPieces, actual_length / 16);
}

/*
================
DrawQWatchPanels

Draws what is shown over a quick match, for which PS22001ScannerQWatch is 1: the time, three bars that compare the shots, the good shots and the
offsides of the teams, and the last five events with their players and minutes
================
*/
void DrawQWatchPanels(void)
{
    u_int *gif_ptr;
    int actual_length;
    EnterGameInfoT *Enter;
    char TempStr[80];
    short CurrEventNum;
    short NumRelevantEvents;
    short RelevantEvents[5];
    ExitGameInfoT *ExitInfo;
    int i;
    int YPos;

    if (PS22001ScannerQWatch == 1) {
        ExitInfo = GetExitInfo();

        gif_ptr = (u_int *) (((u_int) BitsAndPieces2 & 0x0FFFFFFF) | 0x20000000);
        *(u_long *) gif_ptr = SCE_GIF_SET_TAG(3, 0, 0, 0, 0, 1);
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GIF_PACKED_AD;
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_TEST_1;
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_ALPHA_1;
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_SET_TEXA(0, 0, 128);
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_TEXA;
        gif_ptr += 2;

        ElOjoDelCulo(&gif_ptr, 426, 182, 180, 66);
        ElOjoDelCulo(&gif_ptr, 528, 166, 80, 12);
        ElOjoDelCulo(&gif_ptr, 30, 204, 158, 48);

        LoveBarDrawing(&gif_ptr, shots_team, 193);
        LoveBarDrawing(&gif_ptr, GoodShots, 213);
        LoveBarDrawing(&gif_ptr, offsides_team, 233);

        CurrEventNum = RecordGameEvent;
        NumRelevantEvents = 0;
        while (--CurrEventNum >= 0) {
            RelevantEvents[NumRelevantEvents++] = CurrEventNum;
            if (NumRelevantEvents >= 5) {
                break;
            }
        }

        for (i = 0; i < NumRelevantEvents; i++) {
            YPos = 198 + (NumRelevantEvents - i) * 8;
            if (ExitInfo->GameEvents[RelevantEvents[i]].EventType == GAME_EVENT_YELLOW_CARD) {
                MiscGfxBit(&gif_ptr, 0, 162, YPos, 3, 4);
            } else if (ExitInfo->GameEvents[RelevantEvents[i]].EventType == GAME_EVENT_RED_CARD) {
                MiscGfxBit(&gif_ptr, 0, 162, YPos, 2, 4);
            } else if (ExitInfo->GameEvents[RelevantEvents[i]].EventType == GAME_EVENT_INJURY) {
                MiscGfxBit(&gif_ptr, 0, 162, YPos, 0, 4);
            } else if (ExitInfo->GameEvents[RelevantEvents[i]].EventType == GAME_EVENT_HEAVY_KNOCK) {
                MiscGfxBit(&gif_ptr, 0, 162, YPos, 1, 4);
            }
        }

        *(u_long *) gif_ptr = SCE_GIF_SET_TAG(1, 0, 1, SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0), 0, 2);
        gif_ptr += 2;
        *(u_long *) gif_ptr = 0x1E;    // a register and its value, colour
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_SET_TEX0(0x37E4, 4, SCE_GS_PSMT4, 8, 8, 1, 0, 7904,
                SCE_GS_PSMCT32, 0, 0, 1);
        gif_ptr += 2;
        *(u_long *) gif_ptr = SCE_GS_TEX0_1;
        gif_ptr += 2;
        *gif_ptr++ = 127;
        *gif_ptr++ = 127;
        *gif_ptr++ = 127;
        *gif_ptr++ = 127;

        Enter = GetEnterInfo();
        LaMariposaQuiereCasarseConmigo = 0;
        IGTextCol(&gif_ptr, 0);

        GetTimeText(TempStr);
        if (TempStr[0]) {
            IGTextR(&gif_ptr, (byte *) TempStr, 600, 166);
        }

        LoveBarNumbers(&gif_ptr, shots_team, 193);
        LoveBarNumbers(&gif_ptr, GoodShots, 213);
        LoveBarNumbers(&gif_ptr, offsides_team, 233);

        IGTextCol(&gif_ptr, 0);
        IGTextC(&gif_ptr, (byte *) GetTextAddr(1838), 516, 184);
        IGTextC(&gif_ptr, (byte *) GetTextAddr(922), 516, 204);
        IGTextC(&gif_ptr, (byte *) GetTextAddr(1429), 516, 224);

        for (i = 0; i < NumRelevantEvents; i++) {
            YPos = 198 + (NumRelevantEvents - i) * 8;
            IGTextCol(&gif_ptr, TextCols[ExitInfo->GameEvents[RelevantEvents[i]].Team]);
            if (ExitInfo->GameEvents[RelevantEvents[i]].EventType == GAME_EVENT_SUB) {
                IGText(&gif_ptr, (byte *) Enter->TeamInfo[ExitInfo->GameEvents[RelevantEvents[i]].Team]
                        .PlayerInfo[ExitInfo->GameEvents[RelevantEvents[i]].Data % 16].Name, 34, YPos);
            } else {
                IGText(&gif_ptr, (byte *) Enter->TeamInfo[ExitInfo->GameEvents[RelevantEvents[i]].Player / 16]
                        .PlayerInfo[ExitInfo->GameEvents[RelevantEvents[i]].Player % 16].Name, 34, YPos);
            }
            sprintf(TempStr, "%d", ExitInfo->GameEvents[RelevantEvents[i]].Time);
            IGTextR(&gif_ptr, (byte *) TempStr, 154, YPos);
            if (ExitInfo->GameEvents[RelevantEvents[i]].EventType == GAME_EVENT_SUB) {
                IGText(&gif_ptr, (byte *) GetTextAddr(1839), 162, YPos);
            }
        }

        IGTextCol(&gif_ptr, 0);
        gif_ptr = (u_int *) ((u_int) gif_ptr & 0x0FFFFFFF);
        actual_length = (u_int) gif_ptr - (u_int) BitsAndPieces2;
        if (actual_length >= 0x3FC00) {
            printf("Memory allocated for miscgfx GIF chain %d bytes.\n", 0x3FC00);
            printf("Required memory for miscgfx GIF chain %d bytes.\n", actual_length);
            printf("Yo creo que esto es malo. El programa termina.\n");
            exit(0);
        }

        sceDmaSendN((sceDmaChan *) dmaGif, BitsAndPieces2, actual_length / 16);
    }
}

/*
================
LoadTexmakePalFileBit

Uploads the palettes packed in data into GS memory starting at block clut_base, adjusting each 16-bit or 32-bit
palette first. Prints an error and hangs if the file holds more than max_cluts palettes.
================
*/
void LoadTexmakePalFileBit(byte *data, int max_cluts, int clut_base)
{
    int palpos;
    int numpals;
    int i;
    int paltype;
    short Pal[256];
    uint32 TruPal[256];
    sceGsLoadImage pTex;

    palpos = 0;
    numpals = *(int *) data;
    data += 4;
    if (numpals > max_cluts) {
        printf("File has %d > %d cluts!\n", numpals, max_cluts);
        while (1) {
        }
    }

    for (i = 0; i < numpals; i++) {
        paltype = *(int *) data;
        data += 4;
        if (paltype == 1) {
            memcpy(TruPal, data, sizeof(TruPal));
            data += sizeof(TruPal);
            PS2PaletteAdjustment32(TruPal);
            sceGsSetDefLoadImage(&pTex, clut_base + palpos, 1, SCE_GS_PSMCT32, 0, 0, 16, 16);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&pTex, (u_long128 *) TruPal);
            palpos += 4;
        } else {
            memcpy(Pal, data, sizeof(Pal));
            data += sizeof(Pal);
            PS2PaletteAdjustment16(Pal, 8);
            sceGsSetDefLoadImage(&pTex, clut_base + palpos, 1, SCE_GS_PSMCT16, 0, 0, 16, 16);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&pTex, (u_long128 *) Pal);
            palpos += 2;
        }
        sceGsSyncPath(0, 0);
    }
}
