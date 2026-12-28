// machine.c -- what the menus are drawn with: pictures, texts, lines, filled areas, the mouse pointer and message boxes, each sent to the GS as a
// packet of its own

#include "common.h"

// where the upper left corner of the screen, 640 by 256 points, lies in the GS's own coordinates: its centre is at 2048, 2048. The names are ours
#define SCREEN_X (2048 - 640 / 2)
#define SCREEN_Y (2048 - 256 / 2)

#define LIMIT_PERCENT(x) ((x) < 0 ? 0 : (x) > 100 ? 100 : (x))    // our name

extern sceGsDBuff db;
static void InitSprite(SpritePrimT *prim);
static void DoGraphicInternal(short XPos, short YPos, short GfxNum, short Align, SpritePrimT *prim);
static void DoGraphic2(short XPos, short YPos, short GfxNum, short Align, SpritePrimT *prim);
static SectionListT *RestoreScreenSectionInternal(int SectionNo);
static void HourGlassPollFunction(int voide);
static void ArrowHeadInternal(short X, short Y, short Width, short Height, short WierdFlag);
static u_int *BGBuffer;
static SpritePrimT DoGraphicSprite;
static SpritePrimT DoSemiTransGraphicSprite;
static SpritePrimT BGRestoreSprite;
static SpritePrimT FinishedDrawingSprite;
static SpritePrimT RemoveCursorSprite;
static DoDotPrimT DoDotPrim;
static DoLineOrFillPrimT DoLinePrim;
static DoLineOrFillPrimT DoFillPrim;
static DoShadedFillPrimT DoShadedFillPrim;
static DoTransFillPrimT DoTransFillPrim;
static DrawEnvT BGCompleteDrawEnv;
static DrawEnvT MouseBGDrawEnv;
static StartClippingPrimT StartClippingPrim;
static DoEllipsePrimT DoEllipsePrim;
static SpritePrimT *const DoGraphicSpriteU = UNCACHED(&DoGraphicSprite);
static SpritePrimT *const DoSemiTransGraphicSpriteU = UNCACHED(&DoSemiTransGraphicSprite);
static SpritePrimT *const BGRestoreSpriteU = UNCACHED(&BGRestoreSprite);
static SpritePrimT *const FinishedDrawingSpriteU = UNCACHED(&FinishedDrawingSprite);
static SpritePrimT *const RemoveCursorSpriteU = UNCACHED(&RemoveCursorSprite);
static DoDotPrimT *const DoDotPrimU = UNCACHED(&DoDotPrim);
static DoLineOrFillPrimT *const DoLinePrimU = UNCACHED(&DoLinePrim);
static DoLineOrFillPrimT *const DoFillPrimU = UNCACHED(&DoFillPrim);
static DoShadedFillPrimT *const DoShadedFillPrimU = UNCACHED(&DoShadedFillPrim);
static DoTransFillPrimT *const DoTransFillPrimU = UNCACHED(&DoTransFillPrim);
static DrawEnvT *const BGCompleteDrawEnvU = UNCACHED(&BGCompleteDrawEnv);
static DrawEnvT *const MouseBGDrawEnvU = UNCACHED(&MouseBGDrawEnv);
static StartClippingPrimT *const StartClippingPrimU = UNCACHED(&StartClippingPrim);
static DoEllipsePrimT *const DoEllipsePrimU = UNCACHED(&DoEllipsePrim);
static short ButtonType = 0;
static int PadInitialised = 0;
int MenuSystemButtons = 1;
static short HourGlassCounter = 0;
static short HourGlassHideCounter = 0;
static short HourGlassFrame = 0;
static short HourGlassFrame2 = 0;
int PanelType;
long TimerBarMax;
long TimerBarValue;
int MenuSystemOperational;
static short SavedMouseX;
static short SavedMouseY;
static short SavedMouseW;
static short SavedMouseH;
static short CursorVisible;
static short CurrentBGNo;
static SectionListT SectionList[8];
static volatile int LeaveError;    // volatile: Abort() waits until it changes. guess: somebody sets it in the debugger
static long TimerBarStart;
static short TimerBarAutomatic;

static byte FrenchRemoveAccentsFromCapitalLettersLUT[2][224];

/*
================
AlignItem

Moves the point that an item was given to the item's upper left corner. Align is one of the ALIGN_ values; X_Size and Y_Size are the item's size.
================
*/
void AlignItem(short Align, u_short X_Size, u_short Y_Size, u_short *X_Pos, u_short *Y_Pos)
{
    switch (Align) {
    case ALIGN_TOPLEFT:
    case ALIGN_LEFT:
    case ALIGN_BOTTOMLEFT:
        break;

    case ALIGN_TOP:
    case ALIGN_CENTRE:
    case ALIGN_BOTTOM:
        *X_Pos -= X_Size / 2;
        break;

    case ALIGN_TOPRIGHT:
    case ALIGN_RIGHT:
    case ALIGN_BOTTOMRIGHT:
        *X_Pos -= X_Size;
        break;
    }

    switch (Align) {
    case ALIGN_TOPLEFT:
    case ALIGN_TOP:
    case ALIGN_TOPRIGHT:
        break;

    case ALIGN_LEFT:
    case ALIGN_CENTRE:
    case ALIGN_RIGHT:
        *Y_Pos -= Y_Size / 2;
        break;

    case ALIGN_BOTTOMLEFT:
    case ALIGN_BOTTOM:
    case ALIGN_BOTTOMRIGHT:
        *Y_Pos -= Y_Size;
        break;
    }
}

/*
================
InitSprite

The parts of a picture's packet that stay the same: first the GS's settings, then a sprite with its colour and two corners. The picture's place in the
GS's memory and its test are left to the caller.
================
*/
static void InitSprite(SpritePrimT *prim)
{
    prim->gs_test1addr = SCE_GS_TEST_1;
    *(u_long *) &prim->texa = SCE_GS_SET_TEXA(0, 0, 255);
    prim->texaaddr = SCE_GS_TEXA;
    *(u_long *) &prim->alpha1 = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    prim->alpha1addr = SCE_GS_ALPHA_1;
    *(u_long *) &prim->pabe = 0;
    prim->pabeaddr = SCE_GS_PABE_1;
    *(u_long128 *) &prim->giftag1 = 0;
    prim->giftag1.NLOOP = 8;
    prim->giftag1.EOP = 0;
    prim->giftag1.NREG = 1;
    prim->giftag1.REGS0 = SCE_GIF_PACKED_AD;
    *(u_long128 *) &prim->giftag2 = 0;
    prim->giftag2.NLOOP = 1;
    prim->giftag2.EOP = 1;
    prim->giftag2.NREG = 5;
    prim->giftag2.PRE = 1;
    prim->giftag2.PRIM = SCE_GS_SET_PRIM(6, 0, 1, 0, 0, 0, 1, 0, 0);
    prim->giftag2.REGS0 = SCE_GS_RGBAQ;
    prim->giftag2.REGS1 = SCE_GS_UV;
    prim->giftag2.REGS2 = SCE_GS_XYZF2;
    prim->giftag2.REGS3 = SCE_GS_UV;
    prim->giftag2.REGS4 = SCE_GS_XYZF2;
}

/*
================
InitSetOfMenus

Makes the menus ready to draw: sets up the GS, the packets that everything is drawn with, and the memory for the background and the pictures.
DestroySetOfMenus() is its opposite.
================
*/
void InitSetOfMenus(void)
{
    short MouseW;
    short MouseH;
    short SleepW;
    short SleepH;

    printf("InitSetOfMenus()\n");

    sceGsSyncV(0);
    sceGsResetGraph(0, SCE_GS_NOINTERLACE, SCE_GS_PAL, SCE_GS_FRAME);

    InitInterruptCounter();

    IconBufferHeight = 768;

    sceGsSetDefDBuff(&db, SCE_GS_PSMCT32, 640, 256, 0, SCE_GS_PSMZ16S, 0);
    db.disp[1] = db.disp[0];

    // the background is a picture of its own at 5120, which BGComplete() draws into
    BGCompleteDrawEnv.giftag.NLOOP = sceGsSetDefDrawEnv(&BGCompleteDrawEnv.DrawEnv, SCE_GS_PSMCT32, 640, 256, 0, SCE_GS_PSMZ16S);
    BGCompleteDrawEnv.giftag.EOP = 1;
    BGCompleteDrawEnv.giftag.NREG = 1;
    BGCompleteDrawEnv.giftag.REGS0 = SCE_GIF_PACKED_AD;
    BGCompleteDrawEnv.DrawEnv.frame1.FBP = 5120 / 32;

    InitSprite(&DoGraphicSprite);
    sceGsSetDefTexEnv(&DoGraphicSprite.gs_tex, 1, 8128, 10, SCE_GS_PSMCT16, 10, 10, 0, 0, 0, 0, 0);
    *(u_long *) &DoGraphicSprite.gs_test = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 0, 0);

    InitSprite(&DoSemiTransGraphicSprite);
    *(u_long *) &DoSemiTransGraphicSprite.texa = SCE_GS_SET_TEXA(0, 0, 64);
    DoSemiTransGraphicSprite.giftag2.PRIM = SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0);
    sceGsSetDefTexEnv(&DoSemiTransGraphicSprite.gs_tex, 1, 8128, 10, SCE_GS_PSMCT16, 10, 10, 0, 0, 0, 0, 0);
    *(u_long *) &DoSemiTransGraphicSprite.gs_test = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 0, 0);

    InitSprite(&FinishedDrawingSprite);
    sceGsSetDefTexEnv(&FinishedDrawingSprite.gs_tex, 1, 2560, 10, SCE_GS_PSMCT32, 10, 8, 0, 0, 0, 0, 0);
    *(u_long *) &FinishedDrawingSprite.gs_test = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 0, 0);

    InitSprite(&BGRestoreSprite);
    sceGsSetDefTexEnv(&BGRestoreSprite.gs_tex, 0, 5120, 10, SCE_GS_PSMCT32, 10, 8, 0, 0, 0, 0, 0);
    *(u_long *) &BGRestoreSprite.gs_test = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1);

    InitSprite(&RemoveCursorSprite);
    sceGsSetDefTexEnv(&RemoveCursorSprite.gs_tex, 1, 8096, 2, SCE_GS_PSMCT32, 8, 8, 0, 0, 0, 0, 0);
    *(u_long *) &RemoveCursorSprite.gs_test = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 0, 0);

    printf("MOUSEBG_BUFFER_ADDR = %x (%d)\n", 8096, 8096);

    *(u_long128 *) &DoDotPrim.giftag = 0;
    DoDotPrim.giftag.NLOOP = 1;
    DoDotPrim.giftag.EOP = 1;
    DoDotPrim.giftag.NREG = 2;
    DoDotPrim.giftag.PRE = 1;
    DoDotPrim.giftag.PRIM = SCE_GS_SET_PRIM(0, 0, 0, 0, 0, 0, 0, 0, 0);
    DoDotPrim.giftag.REGS0 = SCE_GS_RGBAQ;
    DoDotPrim.giftag.REGS1 = SCE_GS_XYZF2;

    *(u_long128 *) &DoLinePrim.giftag = 0;
    DoLinePrim.giftag.NLOOP = 1;
    DoLinePrim.giftag.EOP = 1;
    DoLinePrim.giftag.NREG = 3;
    DoLinePrim.giftag.PRE = 1;
    DoLinePrim.giftag.PRIM = SCE_GS_SET_PRIM(1, 0, 0, 0, 0, 0, 0, 0, 0);
    DoLinePrim.giftag.REGS0 = SCE_GS_RGBAQ;
    DoLinePrim.giftag.REGS1 = SCE_GS_XYZF2;
    DoLinePrim.giftag.REGS2 = SCE_GS_XYZF2;

    *(u_long128 *) &DoFillPrim.giftag = 0;
    DoFillPrim.giftag.NLOOP = 1;
    DoFillPrim.giftag.EOP = 1;
    DoFillPrim.giftag.NREG = 3;
    DoFillPrim.giftag.PRE = 1;
    DoFillPrim.giftag.PRIM = SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0);
    DoFillPrim.giftag.REGS0 = SCE_GS_RGBAQ;
    DoFillPrim.giftag.REGS1 = SCE_GS_XYZF2;
    DoFillPrim.giftag.REGS2 = SCE_GS_XYZF2;

    *(u_long *) &DoShadedFillPrim.alpha1 = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    DoShadedFillPrim.alpha1addr = SCE_GS_ALPHA_1;
    *(u_long *) &DoShadedFillPrim.pabe = 0;
    DoShadedFillPrim.pabeaddr = SCE_GS_PABE_1;
    *(u_long128 *) &DoShadedFillPrim.giftag1 = 0;
    DoShadedFillPrim.giftag1.NLOOP = 2;
    DoShadedFillPrim.giftag1.EOP = 0;
    DoShadedFillPrim.giftag1.NREG = 1;
    DoShadedFillPrim.giftag1.REGS0 = SCE_GIF_PACKED_AD;
    *(u_long128 *) &DoShadedFillPrim.giftag2 = 0;
    DoShadedFillPrim.giftag2.NLOOP = 4;
    DoShadedFillPrim.giftag2.EOP = 1;
    DoShadedFillPrim.giftag2.NREG = 2;
    DoShadedFillPrim.giftag2.PRE = 1;
    DoShadedFillPrim.giftag2.PRIM = SCE_GS_SET_PRIM(4, 1, 0, 0, 1, 0, 0, 0, 0);
    DoShadedFillPrim.giftag2.REGS0 = SCE_GS_RGBAQ;
    DoShadedFillPrim.giftag2.REGS1 = SCE_GS_XYZF2;

    *(u_long *) &DoTransFillPrim.gs_test = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 0, 0);
    DoTransFillPrim.gs_test1addr = SCE_GS_TEST_1;
    *(u_long *) &DoTransFillPrim.alpha1 = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    DoTransFillPrim.alpha1addr = SCE_GS_ALPHA_1;
    *(u_long *) &DoTransFillPrim.pabe = 0;
    DoTransFillPrim.pabeaddr = SCE_GS_PABE_1;
    *(u_long128 *) &DoTransFillPrim.giftag1 = 0;
    DoTransFillPrim.giftag1.NLOOP = 3;
    DoTransFillPrim.giftag1.EOP = 0;
    DoTransFillPrim.giftag1.NREG = 1;
    DoTransFillPrim.giftag1.REGS0 = SCE_GIF_PACKED_AD;
    *(u_long128 *) &DoTransFillPrim.giftag2 = 0;
    DoTransFillPrim.giftag2.NLOOP = 1;
    DoTransFillPrim.giftag2.EOP = 1;
    DoTransFillPrim.giftag2.NREG = 3;
    DoTransFillPrim.giftag2.PRE = 1;
    DoTransFillPrim.giftag2.PRIM = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0);
    DoTransFillPrim.giftag2.REGS0 = SCE_GS_RGBAQ;
    DoTransFillPrim.giftag2.REGS1 = SCE_GS_XYZF2;
    DoTransFillPrim.giftag2.REGS2 = SCE_GS_XYZF2;

    *(u_long128 *) &StartClippingPrim.giftag = 0;
    StartClippingPrim.giftag.NLOOP = 1;
    StartClippingPrim.giftag.EOP = 1;
    StartClippingPrim.giftag.NREG = 1;
    StartClippingPrim.giftag.REGS0 = SCE_GIF_PACKED_AD;
    StartClippingPrim.scissor1addr = SCE_GS_SCISSOR_1;

    *(u_long *) &DoEllipsePrim.alpha1 = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    DoEllipsePrim.alpha1addr = SCE_GS_ALPHA_1;
    *(u_long *) &DoEllipsePrim.pabe = 0;
    DoEllipsePrim.pabeaddr = SCE_GS_PABE_1;
    *(u_long128 *) &DoEllipsePrim.giftag1 = 0;
    DoEllipsePrim.giftag1.NLOOP = 1;
    DoEllipsePrim.giftag1.EOP = 0;
    DoEllipsePrim.giftag1.NREG = 3;
    DoEllipsePrim.giftag1.PRE = 1;
    DoEllipsePrim.giftag1.PRIM = SCE_GS_SET_PRIM(5, 0, 0, 0, 1, 0, 0, 0, 0);
    DoEllipsePrim.giftag1.REGS0 = SCE_GIF_PACKED_AD;
    DoEllipsePrim.giftag1.REGS1 = SCE_GIF_PACKED_AD;
    DoEllipsePrim.giftag1.REGS2 = SCE_GS_RGBAQ;
    *(u_long128 *) &DoEllipsePrim.giftag2 = 0;
    DoEllipsePrim.giftag2.NLOOP = 34;
    DoEllipsePrim.giftag2.EOP = 1;
    DoEllipsePrim.giftag2.NREG = 1;
    DoEllipsePrim.giftag2.REGS0 = SCE_GS_XYZF2;

    dmaVif = sceDmaGetChan(SCE_DMA_GIF);
    dmaVif->chcr.TTE = 1;

    sceGsSetHalfOffset(&db.draw0, 2048, 2048, 0);
    sceGsSetHalfOffset(&db.draw1, 2048, 2048, 0);
    printf("Offsets %d, %d.\n", db.draw0.xyoffset1.OFX, db.draw0.xyoffset1.OFY);

    AllocateMemory(&BGBuffer, 640 * 256 * 4, MEMORY_MANUAL_FREE);
    memset(BGBuffer, 0, 640 * 256 * 4);

    DoSomeClearing(0, 256, BGBuffer);
    DoSomeClearing(2560, 256, BGBuffer);
    DoSomeClearing(5120, 256, BGBuffer);
    DoSomeClearing(8128, IconBufferHeight / 2, BGBuffer);
    DoSomeClearing(7680, 768, BGBuffer);

    // what is behind the mouse pointer is kept at 8096, in a place that is large enough for the pointer and for the hourglass
    IconSize(I_MousePointer, &MouseW, &MouseH);
    IconSize(I_HourGlass1, &SleepW, &SleepH);
    MouseW = MouseW > SleepW ? MouseW : SleepW;
    MouseH = MouseH > SleepH ? MouseH : SleepH;

    MouseBGDrawEnv.giftag.NLOOP = sceGsSetDefDrawEnv(&MouseBGDrawEnv.DrawEnv, SCE_GS_PSMCT32, MouseW, MouseH, 0, SCE_GS_PSMZ16S);
    MouseBGDrawEnv.giftag.EOP = 1;
    MouseBGDrawEnv.giftag.NREG = 1;
    MouseBGDrawEnv.giftag.REGS0 = SCE_GIF_PACKED_AD;
    MouseBGDrawEnv.DrawEnv.frame1.FBP = 8096 / 32;
    MouseBGDrawEnv.DrawEnv.xyoffset1.OFX = 0;
    MouseBGDrawEnv.DrawEnv.xyoffset1.OFY = 0;

    MouseStuff.X_Pos = 320;
    MouseStuff.Y_Pos = 128;
    CursorVisible = 0;
    CurrentBGNo = -1;

    InitialiseGraphicFile();
    VR_Init();
    FlushCache(WRITEBACK_DCACHE);

    CheckLoadGraphic(I_MousePointer, 1);
    CheckLoadGraphic(I_HourGlass1, 1);

    MenuSystemOperational = 1;
}

/*
================
DestroySetOfMenus

Gives back the memory of the menus
================
*/
void DestroySetOfMenus(void)
{
    FreeMemory(&BGBuffer);
    DeinitialiseGraphicFile();
    MenuSystemOperational = 0;
}

/*
================
DoBackground

Fills the screen with a background (BackGroundNums). The French and the Portuguese version have one of their own for B_New2. A new one is read from
the disc, together with the pictures that belong to it.
================
*/
void DoBackground(short BGNo)
{
    if (BGNo == B_New2) {
        if (Main_Lang == 6) {
            BGNo = B_NewBgF;
        } else if (Main_Lang == 7) {
            BGNo = B_NewBgP;
        }
    }

    if (BGNo != CurrentBGNo) {
        SearchGraphicFile(BGNo, 1);
        ReadGraphicFile(640 * 256 * 4, BGBuffer);
    }

    sceGsSetDefLoadImage(&LoadImage, 2560, 10, SCE_GS_PSMCT32, 0, 0, 640, 128);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&LoadImage, BGBuffer);
    sceGsSyncPath(0, 0);

    sceGsSetDefLoadImage(&LoadImage, 2560, 10, SCE_GS_PSMCT32, 0, 128, 640, 128);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&LoadImage, &BGBuffer[640 * 128]);
    sceGsSyncPath(0, 0);

    if (BGNo != CurrentBGNo) {
        CurrentBGNo = BGNo;
        VR_Free(1);
        LoadNextIcons(BGNo);
    }

    sceGsSwapDBuff(&db, 0);
}

/*
================
DoGraphicInternal

Draws a picture that is in the GS's memory already. prim is one of the uncached packets, with its colour filled in. The place is in points of the
screen, which has 256 lines.
================
*/
static void DoGraphicInternal(short XPos, short YPos, short GfxNum, short Align, SpritePrimT *prim)
{
    VRAM_GFX_ITEM *VRGIp;

    VRGIp = &VRamGFXItem[GfxNum];

    AlignItem(Align, VRGIp->XSize, VRGIp->YSize, &XPos, &YPos);

    prim->U0 = VRGIp->XPos * 16 + 8;
    prim->V0 = VRGIp->YPos * 16 + 8;
    prim->U3 = VRGIp->XPos * 16 + VRGIp->XSize * 16 + 8;
    prim->V3 = VRGIp->YPos * 16 + VRGIp->YSize * 16 + 8;
    prim->X0 = (XPos + SCREEN_X) * 16;
    prim->Y0 = (YPos + SCREEN_Y) * 16;
    prim->X3 = (XPos + SCREEN_X + VRGIp->XSize) * 16;
    prim->Y3 = (YPos + SCREEN_Y + VRGIp->YSize) * 16;

    sceDmaSendN(dmaVif, (SpritePrimT *) ((u_int) prim - 0x20000000), sizeof(SpritePrimT) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoGraphic2

Draws a picture (GraphicNums), after loading it if it isn't in the GS's memory yet. Numbers that don't stand for a picture draw nothing.
================
*/
static void DoGraphic2(short XPos, short YPos, short GfxNum, short Align, SpritePrimT *prim)
{
    VRAM_GFX_ITEM *VRGIp;

    if (GfxNum <= I_BlankIcon) {
        return;
    }
    if (GfxNum >= END_ICON) {
        return;
    }

    CheckLoadGraphic(GfxNum, 0);

    VRGIp = &VRamGFXItem[GfxNum];
    if (VRGIp->XPos < 0) {
        printf("Having problems fitting whole file in VRAM\n");
        exit(0);
    }

    YPos = YPos / 2 + 8;
    DoGraphicInternal(XPos, YPos, GfxNum, Align, prim);
}

/*
================
DoGraphic

Draws a picture (GraphicNums). The place is in the menus' coordinates, 640 by 512.
================
*/
void DoGraphic(short XPos, short YPos, short GfxNum, short Align)
{
    SpritePrimT *prim = DoGraphicSpriteU;

    prim->R = 128;
    prim->G = 128;
    prim->B = 128;
    prim->A = 128;

    DoGraphic2(XPos, YPos, GfxNum, Align, prim);
}

/*
================
DoSemiTransGraphic

Draws a picture (GraphicNums) that lets what is behind it show through
================
*/
void DoSemiTransGraphic(short XPos, short YPos, short GfxNum, short Align)
{
    SpritePrimT *prim = DoSemiTransGraphicSpriteU;

    prim->R = 128;
    prim->G = 128;
    prim->B = 128;
    prim->A = 128;

    DoGraphic2(XPos, YPos, GfxNum, Align, prim);
}

/*
================
FinishedDrawing

Copies the finished picture to the one that is shown
================
*/
void FinishedDrawing(void)
{
    sceGsSwapDBuff(&db, 1);

    FinishedDrawingSpriteU->R = 128;
    FinishedDrawingSpriteU->G = 128;
    FinishedDrawingSpriteU->B = 128;
    FinishedDrawingSpriteU->A = 128;
    FinishedDrawingSpriteU->U0 = 8;
    FinishedDrawingSpriteU->V0 = 8;
    FinishedDrawingSpriteU->U3 = 640 * 16 + 8;
    FinishedDrawingSpriteU->V3 = 256 * 16 + 8;
    FinishedDrawingSpriteU->X0 = SCREEN_X * 16;
    FinishedDrawingSpriteU->Y0 = SCREEN_Y * 16;
    FinishedDrawingSpriteU->X3 = (640 + SCREEN_X) * 16;
    FinishedDrawingSpriteU->Y3 = (256 + SCREEN_Y) * 16;

    sceDmaSendN(dmaVif, &FinishedDrawingSprite, sizeof(FinishedDrawingSprite) / 16);
    sceGsSyncPath(0, 0);

    sceGsSwapDBuff(&db, 0);
}

/*
================
DoMouse

Where the mouse pointer is, in the menus' coordinates, and which buttons are held. While no hourglass is shown it looks whether the pad is still
connected; the result is that of MenusControllerConnectedCheck(), or 0.
================
*/
short DoMouse(short *MouseX, short *MouseY, long *MouseButtons)
{
    short ret;

    if ((HourGlassCounter == 0 || HourGlassHideCounter > 0) && !DontCheckConnection && MenuSystemOperational) {
        ret = MenusControllerConnectedCheck();
    } else {
        ret = 0;
    }

    GetMouseStuff(&MouseStuff);

    *MouseX = MouseStuff.X_Pos;
    *MouseY = (MouseStuff.Y_Pos - 8) * 2;
    *MouseButtons = MouseStuff.Buttons;

    return ret;
}

/*
================
DoTextAddr

Writes a text in the font and the colour that DoFont() and DoColour(1, ...) have set. Align (ALIGN_) says which point of the text lies at XPos, YPos.
================
*/
void DoTextAddr(short XPos, short YPos, char *TextAddr, short Align)
{
    short XSize;
    short YSize;

    YPos = YPos / 2 + 8;
    if ((u_int) TextAddr < 100) {
        TextAddr = "Illegal text addr";
    }
    TextLength(TextAddr, &XSize, &YSize);
    AlignItem(Align, XSize, YSize, &XPos, &YPos);
    TextPtr((XPos + SCREEN_X) * 16, (YPos + SCREEN_Y) * 16, TextAddr);
}

/*
================
RetTextAddrSize

How large a text would be on the screen in the current font. The result is its width; XSize and YSize may be NULL.
================
*/
short RetTextAddrSize(char *TxtAddr, short *XSize, short *YSize)
{
    short XTemp;
    short YTemp;

    if ((u_int) TxtAddr < 100) {
        TxtAddr = "Illegal text addr";
    }
    TextLength(TxtAddr, &XTemp, &YTemp);
    if (XSize) {
        *XSize = XTemp;
    }
    if (YSize) {
        *YSize = YTemp * 2;
    }
    return XTemp;
}

/*
================
DoFont

Sets the font of the texts that follow, 0 to 2
================
*/
void DoFont(short FontNum)
{
    if (FontNum < 0 || FontNum > 2) {
        printf("Illegal font number %d.\n", FontNum);
        return;
    }
    CurrentFont = FontNum;
}

/*
================
DoColour

Sets one of the values that what is drawn next depends on. ColourNum says which: 1 is the colour of texts (FontColNumbers), 2 that of lines and areas
(red in the lowest 8 bits, then green and blue), 3 how numbers are written, 4 how buttons look, 5 to 9 the kind of panel.
================
*/
void DoColour(short ColourNum, uint32 ColourValue)
{
    switch (ColourNum) {
    case 1:
        if (ColourValue >= END_FONT_COLOUR) {
            printf("Illegal font colour number %d.\n", ColourValue);
        } else {
            CurrentFontColour = ColourValue;
        }
        break;

    case 2:
        CurrentDrawColour = ColourValue;
        break;

    case 3:
        NumberType = ColourValue;
        break;

    case 4:
        ButtonType = ColourValue;
        break;

    case 5:
    case 6:
    case 7:
    case 8:
        PanelType = ColourValue;
        break;

    case 9:
        PanelType = -1;
        break;
    }
}

/*
================
DoChar

Writes a single character in the current font and colour
================
*/
void DoChar(short XPos, short YPos, short AsciiNum, short Align)
{
    char Str[2];

    Str[0] = AsciiNum;
    Str[1] = '\0';
    DoTextAddr(XPos, YPos, Str, Align);
}

/*
================
DoText

Writes a text of the current language. TxtNum is its number, as in GetTextAddr().
================
*/
void DoText(short XPos, short YPos, short TxtNum, short Align)
{
    DoTextAddr(XPos, YPos, GetTextAddr(TxtNum), Align);
}

/*
================
DoNumber

Writes a number in the way that DoColour(3, ...) has set
================
*/
void DoNumber(short XPos, short YPos, int32 Num, short Align)
{
    DoTextAddr(XPos, YPos, Number2Str(Num), Align);
}

/*
================
DoDot

Draws a single point in the colour that DoColour(2, ...) has set
================
*/
void DoDot(short XPos, short YPos)
{
    YPos = YPos / 2 + 8;

    DoDotPrimU->R = CurrentDrawColour & 0xFF;
    DoDotPrimU->G = (CurrentDrawColour >> 8) & 0xFF;
    DoDotPrimU->B = (CurrentDrawColour >> 16) & 0xFF;
    DoDotPrimU->A = 128;
    DoDotPrimU->X0 = (XPos + SCREEN_X) * 16;
    DoDotPrimU->Y0 = (YPos + SCREEN_Y) * 16;

    sceDmaSendN(dmaVif, &DoDotPrim, sizeof(DoDotPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoLine

A line from a point to the one that lies XSize and YSize away from it, in the colour that DoColour(2, ...) has set
================
*/
void DoLine(short XPos, short YPos, short XSize, short YSize)
{
    YPos = YPos / 2 + 8;

    if (YSize > 0) {
        YSize = (YSize + 1) / 2;
    } else {
        YSize = (YSize - 1) / 2;
    }

    DoLinePrimU->R = CurrentDrawColour & 0xFF;
    DoLinePrimU->G = (CurrentDrawColour >> 8) & 0xFF;
    DoLinePrimU->B = (CurrentDrawColour >> 16) & 0xFF;
    DoLinePrimU->A = 128;
    DoLinePrimU->X0 = (XPos + SCREEN_X) * 16;
    DoLinePrimU->Y0 = (YPos + SCREEN_Y) * 16;
    DoLinePrimU->X1 = (XPos + SCREEN_X + XSize) * 16;
    DoLinePrimU->Y1 = (YPos + SCREEN_Y + YSize) * 16;

    sceDmaSendN(dmaVif, &DoLinePrim, sizeof(DoLinePrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoBox

The outline of a rectangle, in the colour that DoColour(2, ...) has set
================
*/
void DoBox(short XPos, short YPos, short XSize, short YSize)
{
    DoLine(XPos, YPos, XSize, 0);
    DoLine(XPos, YPos + YSize, XSize, 0);
    DoLine(XPos, YPos, 0, YSize);
    DoLine(XPos + XSize, YPos, 0, YSize);
}

/*
================
DoFill

Fills a rectangle with the colour that DoColour(2, ...) has set
================
*/
void DoFill(short XPos, short YPos, short XSize, short YSize)
{
    YPos = YPos / 2 + 8;
    YSize = YSize / 2;

    DoFillPrimU->R = CurrentDrawColour & 0xFF;
    DoFillPrimU->G = (CurrentDrawColour >> 8) & 0xFF;
    DoFillPrimU->B = (CurrentDrawColour >> 16) & 0xFF;
    DoFillPrimU->A = 128;
    DoFillPrimU->X0 = (XPos + SCREEN_X) * 16;
    DoFillPrimU->Y0 = (YPos + SCREEN_Y) * 16;
    DoFillPrimU->X1 = (XPos + SCREEN_X + XSize) * 16;
    DoFillPrimU->Y1 = (YPos + SCREEN_Y + YSize) * 16;

    sceDmaSendN(dmaVif, &DoFillPrim, sizeof(DoFillPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoTransFill

Lays the colour that DoColour(2, ...) has set over a rectangle. At 100 Percent nothing shows through.
================
*/
void DoTransFill(short XPos, short YPos, short XSize, short YSize, short Percent)
{
    YPos = YPos / 2 + 8;
    YSize = YSize / 2;

    DoTransFillPrimU->R = CurrentDrawColour & 0xFF;
    DoTransFillPrimU->G = (CurrentDrawColour >> 8) & 0xFF;
    DoTransFillPrimU->B = (CurrentDrawColour >> 16) & 0xFF;
    DoTransFillPrimU->A = Percent * 128 / 100;
    DoTransFillPrimU->X0 = (XPos + SCREEN_X) * 16;
    DoTransFillPrimU->Y0 = (YPos + SCREEN_Y) * 16;
    DoTransFillPrimU->X1 = (XPos + SCREEN_X + XSize) * 16;
    DoTransFillPrimU->Y1 = (YPos + SCREEN_Y + YSize) * 16;

    sceDmaSendN(dmaVif, &DoTransFillPrim, sizeof(DoTransFillPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoShadedFill

Fills a rectangle whose four corners have colours of their own: TL is the top left one, BR the bottom right one
================
*/
void DoShadedFill(short XPos, short YPos, short XSize, short YSize, short TL_Red, short TL_Green, short TL_Blue, short TR_Red, short TR_Green,
        short TR_Blue, short BL_Red, short BL_Green, short BL_Blue, short BR_Red, short BR_Green, short BR_Blue)
{
    YPos = YPos / 2 + 8;
    YSize = YSize / 2;

    DoShadedFillPrimU->R0 = TL_Red;
    DoShadedFillPrimU->G0 = TL_Green;
    DoShadedFillPrimU->B0 = TL_Blue;
    DoShadedFillPrimU->A0 = 128;
    DoShadedFillPrimU->R1 = TR_Red;
    DoShadedFillPrimU->G1 = TR_Green;
    DoShadedFillPrimU->B1 = TR_Blue;
    DoShadedFillPrimU->A1 = 128;
    DoShadedFillPrimU->R2 = BL_Red;
    DoShadedFillPrimU->G2 = BL_Green;
    DoShadedFillPrimU->B2 = BL_Blue;
    DoShadedFillPrimU->A2 = 128;
    DoShadedFillPrimU->R3 = BR_Red;
    DoShadedFillPrimU->G3 = BR_Green;
    DoShadedFillPrimU->B3 = BR_Blue;
    DoShadedFillPrimU->A3 = 128;
    DoShadedFillPrimU->X0 = (XPos + SCREEN_X) * 16;
    DoShadedFillPrimU->Y0 = (YPos + SCREEN_Y) * 16;
    DoShadedFillPrimU->X1 = (XPos + SCREEN_X + XSize) * 16;
    DoShadedFillPrimU->Y1 = (YPos + SCREEN_Y) * 16;
    DoShadedFillPrimU->X2 = (XPos + SCREEN_X) * 16;
    DoShadedFillPrimU->Y2 = (YPos + SCREEN_Y + YSize) * 16;
    DoShadedFillPrimU->X3 = (XPos + SCREEN_X + XSize) * 16;
    DoShadedFillPrimU->Y3 = (YPos + SCREEN_Y + YSize) * 16;

    sceDmaSendN(dmaVif, &DoShadedFillPrim, sizeof(DoShadedFillPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoShadedPoly

Fills an area with four corners, each with a colour of its own. The corners come in the order top left, top right, bottom left, bottom right.
================
*/
void DoShadedPoly(short X0, short Y0, short X1, short Y1, short X2, short Y2, short X3, short Y3, short TL_Red, short TL_Green, short TL_Blue,
        short TR_Red, short TR_Green, short TR_Blue, short BL_Red, short BL_Green, short BL_Blue, short BR_Red, short BR_Green, short BR_Blue)
{
    Y0 = Y0 / 2 + 8;
    Y1 = Y1 / 2 + 8;
    Y2 = Y2 / 2 + 8;
    Y3 = Y3 / 2 + 8;

    DoShadedFillPrimU->R0 = TL_Red;
    DoShadedFillPrimU->G0 = TL_Green;
    DoShadedFillPrimU->B0 = TL_Blue;
    DoShadedFillPrimU->A0 = 128;
    DoShadedFillPrimU->R1 = TR_Red;
    DoShadedFillPrimU->G1 = TR_Green;
    DoShadedFillPrimU->B1 = TR_Blue;
    DoShadedFillPrimU->A1 = 128;
    DoShadedFillPrimU->R2 = BL_Red;
    DoShadedFillPrimU->G2 = BL_Green;
    DoShadedFillPrimU->B2 = BL_Blue;
    DoShadedFillPrimU->A2 = 128;
    DoShadedFillPrimU->R3 = BR_Red;
    DoShadedFillPrimU->G3 = BR_Green;
    DoShadedFillPrimU->B3 = BR_Blue;
    DoShadedFillPrimU->A3 = 128;
    DoShadedFillPrimU->X0 = (X0 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y0 = (Y0 + SCREEN_Y) * 16;
    DoShadedFillPrimU->X1 = (X1 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y1 = (Y1 + SCREEN_Y) * 16;
    DoShadedFillPrimU->X2 = (X2 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y2 = (Y2 + SCREEN_Y) * 16;
    DoShadedFillPrimU->X3 = (X3 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y3 = (Y3 + SCREEN_Y) * 16;

    sceDmaSendN(dmaVif, &DoShadedFillPrim, sizeof(DoShadedFillPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoAlphaPoly

Fills an area with four corners, in the order of DoShadedPoly(), with the colour that DoColour(2, ...) has set. At an Alpha of 128 nothing shows
through.
================
*/
void DoAlphaPoly(short X0, short Y0, short X1, short Y1, short X2, short Y2, short X3, short Y3, short Alpha)
{
    Y0 = Y0 / 2 + 8;
    Y1 = Y1 / 2 + 8;
    Y2 = Y2 / 2 + 8;
    Y3 = Y3 / 2 + 8;

    DoShadedFillPrimU->R0 = CurrentDrawColour & 0xFF;
    DoShadedFillPrimU->G0 = (CurrentDrawColour >> 8) & 0xFF;
    DoShadedFillPrimU->B0 = (CurrentDrawColour >> 16) & 0xFF;
    DoShadedFillPrimU->A0 = Alpha;
    DoShadedFillPrimU->R1 = CurrentDrawColour & 0xFF;
    DoShadedFillPrimU->G1 = (CurrentDrawColour >> 8) & 0xFF;
    DoShadedFillPrimU->B1 = (CurrentDrawColour >> 16) & 0xFF;
    DoShadedFillPrimU->A1 = Alpha;
    DoShadedFillPrimU->R2 = CurrentDrawColour & 0xFF;
    DoShadedFillPrimU->G2 = (CurrentDrawColour >> 8) & 0xFF;
    DoShadedFillPrimU->B2 = (CurrentDrawColour >> 16) & 0xFF;
    DoShadedFillPrimU->A2 = Alpha;
    DoShadedFillPrimU->R3 = CurrentDrawColour & 0xFF;
    DoShadedFillPrimU->G3 = (CurrentDrawColour >> 8) & 0xFF;
    DoShadedFillPrimU->B3 = (CurrentDrawColour >> 16) & 0xFF;
    DoShadedFillPrimU->A3 = Alpha;
    DoShadedFillPrimU->X0 = (X0 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y0 = (Y0 + SCREEN_Y) * 16;
    DoShadedFillPrimU->X1 = (X1 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y1 = (Y1 + SCREEN_Y) * 16;
    DoShadedFillPrimU->X2 = (X2 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y2 = (Y2 + SCREEN_Y) * 16;
    DoShadedFillPrimU->X3 = (X3 + SCREEN_X) * 16;
    DoShadedFillPrimU->Y3 = (Y3 + SCREEN_Y) * 16;

    sceDmaSendN(dmaVif, &DoShadedFillPrim, sizeof(DoShadedFillPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoButton

Draws a button or a raised panel, as DoColour(4, ...) says. Kind 0 is filled with the colour that DoColour(2, ...) has set, with lighter edges at the
top and on the left and darker ones at the bottom and on the right. Kind 1 only darkens what is behind it.
================
*/
void DoButton(short XPos, short YPos, short XSize, short YSize)
{
    uint32 DrawColLight;
    uint32 DrawColDark;
    uint32 DrawCol;
    int32 r2;
    int32 g2;
    int32 b2;
    int32 r1;    // our name: the lighter colour, in percent like the darker one, r2, g2 and b2
    int32 g1;    // our name
    int32 b1;    // our name

    switch (ButtonType) {
    case 0:
        DrawCol = CurrentDrawColour;
        r1 = r2 = (DrawCol & 0xFF) * 100 / 255;
        g1 = g2 = ((DrawCol >> 8) & 0xFF) * 100 / 255;
        b1 = b2 = ((DrawCol >> 16) & 0xFF) * 100 / 255;

        r1 = LIMIT_PERCENT(r1 + 20);
        g1 = LIMIT_PERCENT(g1 + 20);
        b1 = LIMIT_PERCENT(b1 + 20);
        DrawColLight = r1 * 255 / 100 + (g1 * 255 / 100 << 8) + (b1 * 255 / 100 << 16);

        r2 = LIMIT_PERCENT(r2 - 20);
        g2 = LIMIT_PERCENT(g2 - 20);
        b2 = LIMIT_PERCENT(b2 - 20);
        DrawColDark = r2 * 255 / 100 + (g2 * 255 / 100 << 8) + (b2 * 255 / 100 << 16);

        DoColour(2, DrawColLight);
        DoFill(XPos, YPos, 2, YSize);
        DoColour(2, DrawColDark);
        DoFill(XPos, YPos + YSize - 2, XSize, 2);
        DoFill(XPos + XSize - 2, YPos, 2, YSize);
        DoColour(2, DrawColLight);
        DoFill(XPos, YPos, XSize, 2);

        r1 = r2 = (DrawCol & 0xFF) * 100 / 255;
        g1 = g2 = ((DrawCol >> 8) & 0xFF) * 100 / 255;
        b1 = b2 = ((DrawCol >> 16) & 0xFF) * 100 / 255;

        r1 = LIMIT_PERCENT(r1 + 10);
        g1 = LIMIT_PERCENT(g1 + 10);
        b1 = LIMIT_PERCENT(b1 + 10);

        r2 = LIMIT_PERCENT(r2 - 10);
        g2 = LIMIT_PERCENT(g2 - 10);
        b2 = LIMIT_PERCENT(b2 - 10);

        DoShadedFill(XPos + 2, YPos + 2, XSize - 4, YSize - 4, r2 * 2.55, g2 * 2.55, b2 * 2.55, r1 * 2.55, g1 * 2.55, b1 * 2.55, r2 * 2.55, g2 * 2.55,
                b2 * 2.55, r1 * 2.55, g1 * 2.55, b1 * 2.55);

        DoColour(2, DrawCol);
        break;

    case 1:
        DoTransFill(XPos + 2, YPos, XSize - 2, 2, 24);
        DoTransFill(XPos, YPos, 2, YSize - 2, 24);
        DoTransFill(XPos, YPos + YSize - 2, XSize - 2, 2, 74);
        DoTransFill(XPos + XSize - 2, YPos + 2, 2, YSize - 2, 74);
        DoTransFill(XPos + 2, YPos + 2, XSize - 4, YSize - 4, 49);
        break;

    default:
        ExitPrintf("DoButton(): unknown button type");
        break;
    }
}

/*
================
DoBGRestore

Puts the menu's background back over a rectangle
================
*/
void DoBGRestore(short XPos, short YPos, short XSize, short YSize, short Align)
{
    YPos = YPos / 2 + 8;
    YSize = YSize / 2;

    AlignItem(Align, XSize, YSize, &XPos, &YPos);

    BGRestoreSpriteU->R = 128;
    BGRestoreSpriteU->G = 128;
    BGRestoreSpriteU->B = 128;
    BGRestoreSpriteU->A = 128;
    BGRestoreSpriteU->U0 = XPos * 16 + 8;
    BGRestoreSpriteU->V0 = YPos * 16 + 8;
    BGRestoreSpriteU->U3 = XPos * 16 + XSize * 16 + 8;
    BGRestoreSpriteU->V3 = YPos * 16 + YSize * 16 + 8;
    BGRestoreSpriteU->X0 = (XPos + SCREEN_X) * 16;
    BGRestoreSpriteU->Y0 = (YPos + SCREEN_Y) * 16;
    BGRestoreSpriteU->X3 = (XPos + SCREEN_X + XSize) * 16;
    BGRestoreSpriteU->Y3 = (YPos + SCREEN_Y + YSize) * 16;

    sceDmaSendN(dmaVif, &BGRestoreSprite, sizeof(BGRestoreSprite) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
BGComplete

Keeps what has been drawn so far as the menu's background, which DoBGRestore() can put back
================
*/
void BGComplete(void)
{
    sceGsPutDrawEnv(&BGCompleteDrawEnv.giftag);

    FinishedDrawingSpriteU->R = 128;
    FinishedDrawingSpriteU->G = 128;
    FinishedDrawingSpriteU->B = 128;
    FinishedDrawingSpriteU->A = 128;
    FinishedDrawingSpriteU->U0 = 8;
    FinishedDrawingSpriteU->V0 = 8;
    FinishedDrawingSpriteU->U3 = 640 * 16 + 8;
    FinishedDrawingSpriteU->V3 = 256 * 16 + 8;
    FinishedDrawingSpriteU->X0 = SCREEN_X * 16;
    FinishedDrawingSpriteU->Y0 = SCREEN_Y * 16;
    FinishedDrawingSpriteU->X3 = (640 + SCREEN_X) * 16;
    FinishedDrawingSpriteU->Y3 = (256 + SCREEN_Y) * 16;

    sceDmaSendN(dmaVif, &FinishedDrawingSprite, sizeof(FinishedDrawingSprite) / 16);
    sceGsSyncPath(0, 0);

    sceGsSwapDBuff(&db, 0);
}

/*
================
RetCharSize

RetTextAddrSize() for a single character
================
*/
short RetCharSize(short AsciiNum, short *XSize, short *YSize)
{
    char Str[2];

    Str[0] = AsciiNum;
    Str[1] = '\0';
    return RetTextAddrSize(Str, XSize, YSize);
}

/*
================
RetTextSize

RetTextAddrSize() for a text by its number
================
*/
short RetTextSize(short TxtNum, short *XSize, short *YSize)
{
    return RetTextAddrSize(GetTextAddr(TxtNum), XSize, YSize);
}

/*
================
RetGraphicSize

How large a picture (GraphicNums) is on the screen. The result is its width; XSize and YSize may be NULL.
================
*/
short RetGraphicSize(short GfxNum, short *XSize, short *YSize)
{
    short x;
    short y;

    IconSize(GfxNum, &x, &y);
    if (XSize) {
        *XSize = x;
    }
    if (YSize) {
        *YSize = y * 2;
    }
    return x;
}

/*
================
RetLastNumSize

RetTextAddrSize() for the number that Number2Str() has made last
================
*/
short RetLastNumSize(short *XSize, short *YSize)
{
    return RetTextAddrSize(NumberBuff, XSize, YSize);
}

/*
================
InitOneMenu

The font and the colours that each menu starts with
================
*/
void InitOneMenu(void)
{
    CurrentFont = 0;
    CurrentFontColour = FCOL_White;
    CurrentDrawColour = 0xFF00FF;
}

/*
================
SplitTextForLayout

Breaks a text into lines that are at most XSize wide, at its line ends and at spaces. The text itself is changed: each line gets a zero at its end.
LinePtrs takes the start of each line. The result is their number. A word that is too long for a line ends the program.
================
*/
int SplitTextForLayout(char *String, char **LinePtrs, short XSize)
{
    long NumLines;
    char *p;
    char *NewlinePoint;
    short tx;
    short ty;
    char *StringEnd;    // our name

    NumLines = 0;
    LinePtrs[0] = String;

    StringEnd = String + strlen(String);

    while (LinePtrs[NumLines] <= StringEnd) {
        NewlinePoint = strchr(LinePtrs[NumLines], '\n');
        if (NewlinePoint) {
            *NewlinePoint = '\0';
        }

        strlen(LinePtrs[NumLines]);    // nothing uses the length

        RetTextAddrSize(LinePtrs[NumLines], &tx, &ty);

        if (tx <= XSize) {
            LinePtrs[NumLines + 1] = LinePtrs[NumLines] + strlen(LinePtrs[NumLines]) + 1;
            NumLines++;
        } else {
            p = strrchr(LinePtrs[NumLines], ' ');
            while (TRUE) {
                if (!p) {
                    ExitPrintf("SplitTextForLayout(): word too long for text box");
                }
                *p = '\0';
                RetTextAddrSize(LinePtrs[NumLines], &tx, &ty);

                if (tx <= XSize) {
                    LinePtrs[NumLines + 1] = LinePtrs[NumLines] + strlen(LinePtrs[NumLines]) + 1;
                    NumLines++;
                    break;
                }

                NewlinePoint = strrchr(LinePtrs[NumLines], ' ');
                *p = ' ';
                p = NewlinePoint;
            }
        }
    }

    return NumLines;
}

/*
================
XDoTextAddr

Writes a text into a rectangle, broken into lines. Align says where in the rectangle it stands (ALIGN_). The result is the number of lines.
================
*/
void XDoTextAddr(short XPos, short YPos, char *TxtAddr, short Align, short XSize, short YSize)
{
    char *TempStr;
    char *LinePtrs[513];
    long NumLines;
    short tx;
    short ty;
    short chr_y;
    short i;

    AllocateMemory(&TempStr, strlen(TxtAddr) + 2, MEMORY_MANUAL_NO_MOVE);
    strcpy(TempStr, TxtAddr);
    TempStr[strlen(TempStr) + 1] = '\0';

    NumLines = SplitTextForLayout(TempStr, LinePtrs, XSize);

    RetCharSize(' ', &tx, &ty);
    chr_y = ty;

    switch (Align & 3) {    // left, middle, right
    case 1:
        tx = XPos;
        break;
    case 2:
        tx = XPos + XSize / 2;
        break;
    case 3:
        tx = XPos + XSize;
        break;
    }

    switch (Align & 12) {    // top, middle, bottom
    case 4:
        ty = YPos;
        break;
    case 8:
        ty = YPos + YSize / 2 - (NumLines - 1) * chr_y / 2;
        break;
    case 12:
        ty = YPos + YSize - (NumLines - 1) * chr_y;
        break;
    }

    for (i = 0; i < NumLines; i++) {
        DoTextAddr(tx, ty, LinePtrs[i], Align);
        ty += chr_y;
    }

    FreeMemory(&TempStr);

    return NumLines;
}

/*
================
ReplaceCursor

Shows the mouse pointer, or the hourglass, where the mouse is, and keeps what is behind it for RemoveCursor(). Both parameters have no effect.
================
*/
void ReplaceCursor(short TI_Flag, short OverHSNum)
{
    short CurrentMouseIcon;
    SpritePrimT *Uncached_FinishedDrawingSprite = FinishedDrawingSpriteU;

    if (CursorVisible) {
        return;
    }

    if (HourGlassCounter && !HourGlassHideCounter) {
        CurrentMouseIcon = HourGlassFrame + I_HourGlass1;
    } else {
        CurrentMouseIcon = I_MousePointer;
    }

    IconSize(CurrentMouseIcon, &SavedMouseW, &SavedMouseH);

    if (HourGlassCounter && !HourGlassHideCounter) {
        SavedMouseX = MouseStuff.X_Pos - SavedMouseW / 2;
        SavedMouseY = MouseStuff.Y_Pos - SavedMouseH / 2;
    } else {
        SavedMouseX = MouseStuff.X_Pos;
        SavedMouseY = MouseStuff.Y_Pos;
    }

    if (SavedMouseX < 0) {
        SavedMouseW += SavedMouseX;
        SavedMouseX = 0;
    }
    if (SavedMouseY < 0) {
        SavedMouseH += SavedMouseY;
        SavedMouseY = 0;
    }

    sceGsPutDrawEnv(&MouseBGDrawEnv.giftag);

    Uncached_FinishedDrawingSprite->R = 128;
    Uncached_FinishedDrawingSprite->G = 128;
    Uncached_FinishedDrawingSprite->B = 128;
    Uncached_FinishedDrawingSprite->A = 128;
    Uncached_FinishedDrawingSprite->U0 = SavedMouseX * 16 + 8;
    Uncached_FinishedDrawingSprite->V0 = SavedMouseY * 16 + 8;
    Uncached_FinishedDrawingSprite->U3 = SavedMouseX * 16 + SavedMouseW * 16 + 8;
    Uncached_FinishedDrawingSprite->V3 = SavedMouseY * 16 + SavedMouseH * 16 + 8;
    Uncached_FinishedDrawingSprite->X0 = 0;
    Uncached_FinishedDrawingSprite->Y0 = 0;
    Uncached_FinishedDrawingSprite->X3 = SavedMouseW * 16;
    Uncached_FinishedDrawingSprite->Y3 = SavedMouseH * 16;

    sceDmaSendN(dmaVif, &FinishedDrawingSprite, sizeof(FinishedDrawingSprite) / 16);
    sceGsSyncPath(0, 0);

    sceGsSwapDBuff(&db, 0);

    DoGraphicSpriteU->R = 128;
    DoGraphicSpriteU->G = 128;
    DoGraphicSpriteU->B = 128;
    DoGraphicSpriteU->A = 128;

    if (HourGlassCounter && !HourGlassHideCounter) {
        DoGraphicInternal(MouseStuff.X_Pos, MouseStuff.Y_Pos, CurrentMouseIcon, ALIGN_CENTRE, DoGraphicSpriteU);
    } else {
        DoGraphicInternal(MouseStuff.X_Pos, MouseStuff.Y_Pos, CurrentMouseIcon, ALIGN_TOPLEFT, DoGraphicSpriteU);
    }

    sceGsSwapDBuff(&db, 1);

    Uncached_FinishedDrawingSprite->U0 = 8;
    Uncached_FinishedDrawingSprite->V0 = 8;
    Uncached_FinishedDrawingSprite->U3 = 640 * 16 + 8;
    Uncached_FinishedDrawingSprite->V3 = 256 * 16 + 8;
    Uncached_FinishedDrawingSprite->X0 = SCREEN_X * 16;
    Uncached_FinishedDrawingSprite->Y0 = SCREEN_Y * 16;
    Uncached_FinishedDrawingSprite->X3 = (640 + SCREEN_X) * 16;
    Uncached_FinishedDrawingSprite->Y3 = (256 + SCREEN_Y) * 16;

    sceDmaSendN(dmaVif, &FinishedDrawingSprite, sizeof(FinishedDrawingSprite) / 16);
    sceGsSyncPath(0, 0);

    sceGsSwapDBuff(&db, 0);

    CursorVisible = 1;
}

/*
================
RemoveCursor

Puts back what the mouse pointer or the hourglass has covered. The parameter has no effect.
================
*/
void RemoveCursor(short TI_Flag)
{
    SpritePrimT *Uncached_RemoveCursorSprite = RemoveCursorSpriteU;

    if (!CursorVisible) {
        return;
    }

    Uncached_RemoveCursorSprite->R = 128;
    Uncached_RemoveCursorSprite->G = 128;
    Uncached_RemoveCursorSprite->B = 128;
    Uncached_RemoveCursorSprite->A = 128;
    Uncached_RemoveCursorSprite->U0 = 8;
    Uncached_RemoveCursorSprite->V0 = 8;
    Uncached_RemoveCursorSprite->U3 = SavedMouseW * 16 + 8;
    Uncached_RemoveCursorSprite->V3 = SavedMouseH * 16 + 8;
    Uncached_RemoveCursorSprite->X0 = (SavedMouseX + SCREEN_X) * 16;
    Uncached_RemoveCursorSprite->Y0 = (SavedMouseY + SCREEN_Y) * 16;
    Uncached_RemoveCursorSprite->X3 = (SavedMouseX + SCREEN_X + SavedMouseW) * 16;
    Uncached_RemoveCursorSprite->Y3 = (SavedMouseY + SCREEN_Y + SavedMouseH) * 16;

    sceDmaSendN(dmaVif, &RemoveCursorSprite, sizeof(RemoveCursorSprite) / 16);
    sceGsSyncPath(0, 0);

    CursorVisible = 0;
}

/*
================
M_VSync

Waits until the next picture is shown
================
*/
void M_VSync(void)
{
    sceGsSyncV(0);
}

/*
================
MenuBeep
================
*/
void MenuBeep(void)
{
    PlaySound(0);
}

/*
================
TestEsc

Always 0: the PlayStation has no such key
================
*/
short TestEsc(void)
{
    return 0;
}

/*
================
TestReset

Always 0: the PlayStation has no such key
================
*/
short TestReset(void)
{
    return 0;
}

/*
================
HelpKeyRoutine

Does nothing
================
*/
void HelpKeyRoutine(void)
{
}

/*
================
DoMessageBox

Shows a message in the middle of the screen until a button is pressed, or until Timeout has passed if that isn't 0
================
*/
void DoMessageBox(char *Msg, long Timeout)
{
    long StartTime;
    short Done = FALSE;
    short MouseX;
    short MouseY;
    long MouseButtons;
    short NeedDebounce;
    short GfxX;
    short GfxY;
    short GfxW;
    short GfxH;

    HourGlassHide(1);
    RetGraphicSize(I_MessageBlock, &GfxW, &GfxH);
    GfxX = 320;
    GfxY = 240;
    AlignItem(ALIGN_CENTRE, GfxW, GfxH, &GfxX, &GfxY);
    PreserveScreenSection(5, GfxX, GfxY, GfxW, GfxH + 2);

    DoColour(1, FCOL_White);
    DoFont(2);
    DoGraphic(320, 240, I_MessageBlock, ALIGN_CENTRE);

    XDoTextAddr(130, 160, Msg, ALIGN_CENTRE, 380, 160);

    DoText(GfxX + GfxW / 2, GfxY + GfxH - 40, 1102, ALIGN_TOP);

    DoColour(1, FCOL_White);
    FinishedDrawing();
    StartTime = InterruptCounter;
    NeedDebounce = TRUE;

    do {
        ReplaceCursor(0, 0);
        M_VSync();
        RemoveCursor(0);
        DoMouse(&MouseX, &MouseY, &MouseButtons);

        if (MouseButtons) {
            if (!NeedDebounce) {
                Done = TRUE;
            }
        } else {
            NeedDebounce = FALSE;
        }

        if (Timeout) {
            if (InterruptCounter > StartTime + Timeout) {
                Done = TRUE;
            }
        }
    } while (!Done);

    DoColour(1, FCOL_White);
    RestoreScreenSection(5);
    HourGlassHide(0);
}

/*
================
HourGlassHide

Takes the hourglass off the screen for a while (Flag is 1) and brings it back (0), as when something is drawn in its place. The calls are counted: it
comes back when each hiding has been undone. Nothing happens on the screen while HourGlass() isn't on.
================
*/
void HourGlassHide(short Flag)
{
    if (Flag) {
        HourGlassHideCounter++;
        if (HourGlassHideCounter == 1 && HourGlassCounter) {
            RemoveCursor(0);
            FinishedDrawing();
        }
    } else {
        HourGlassHideCounter--;
        if (HourGlassHideCounter == 0 && HourGlassCounter) {
            ReplaceCursor(0, 0);
        }
    }
}

/*
================
PreserveScreenSection

Keeps what is on the screen in a rectangle, so that RestoreScreenSection() can put it back. SectionNo is one of eight places, 0 to 7. What a place
has kept so far is given up, and a rectangle that isn't on the screen as a whole isn't kept.
================
*/
void PreserveScreenSection(int SectionNo, short XPos, short YPos, short XSize, short YSize)
{
    SectionListT *info;
    sceGsStoreImage *store = &StoreImage;

    if (SectionNo < 0 || SectionNo > 7) {
        ExitPrintf("Error: PreserveScreenSection(): section index out of range: %d\n", SectionNo);
    }
    info = &SectionList[SectionNo];
    if (info->SectionData) {
        printf("Error: PreserveScreenSection(): section no %d already saved\n", SectionNo);
        FreeMemory(&info->SectionData);
    }
    if (XPos < 0 || YPos < 0 || XPos + XSize > 640 || YPos + YSize > 480) {
        printf("Error: PreserveScreenSection(): off screen coords for section %d - %d,%d (%dx%d)\n", SectionNo, XPos, YPos, XSize, YSize);
        return;
    }
    info->XPos = XPos;
    info->YPos = YPos / 2 + 8;
    info->XSize = XSize;
    info->YSize = YSize / 2;
    AllocateMemory(&info->SectionData, info->XSize * info->YSize * 4, MEMORY_MANUAL_FREE);
    if (info->XSize * info->YSize > 0) {
        sceGsSetDefStoreImage(store, 2560, 10, SCE_GS_PSMCT32, info->XPos, info->YPos, info->XSize, info->YSize);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecStoreImage(store, info->SectionData);
        sceGsSyncPath(0, 0);
    }
}

/*
================
RestoreScreenSectionInternal

Puts back what PreserveScreenSection() has kept. The result is its place, or NULL if nothing was kept there.
================
*/
static SectionListT *RestoreScreenSectionInternal(int SectionNo)
{
    SectionListT *info;
    sceGsLoadImage *load = &LoadImage;

    if (SectionNo < 0 || SectionNo > 7) {
        ExitPrintf("Error: RestoreScreenSection(): section index out of range\n");
    }
    info = &SectionList[SectionNo];
    if (!info->SectionData) {
        printf("Error: RestoreScreenSection(): section no %d not saved\n", SectionNo);
        return NULL;
    }
    if (info->XSize * info->YSize > 0) {
        sceGsSetDefLoadImage(load, 2560, 10, SCE_GS_PSMCT32, info->XPos, info->YPos, info->XSize, info->YSize);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(load, info->SectionData);
        sceGsSyncPath(0, 0);
    }
    return info;
}

/*
================
RestoreScreenSection

Puts back what PreserveScreenSection() has kept, and forgets it
================
*/
void RestoreScreenSection(int SectionNo)
{
    SectionListT *info;

    info = RestoreScreenSectionInternal(SectionNo);

    if (info) {
        FreeMemory(&info->SectionData);
    }
}

/*
================
RestoreScreenSection2

Puts back what PreserveScreenSection() has kept, and keeps it for another time
================
*/
void RestoreScreenSection2(int SectionNo)
{
    RestoreScreenSectionInternal(SectionNo);
}

/*
================
ResetScreenSection

Forgets what PreserveScreenSection() has kept, without putting it back
================
*/
void ResetScreenSection(int SectionNo)
{
    SectionListT *info;

    if (SectionNo < 0 || SectionNo > 7) {
        ExitPrintf("Error: ResetScreenSection(): section index out of range\n");
    }
    info = &SectionList[SectionNo];
    if (info->SectionData) {
        FreeMemory(&info->SectionData);
    }
}

/*
================
IsSavedScreenSection

Whether PreserveScreenSection() has kept something in this place
================
*/
int IsSavedScreenSection(int SectionNo)
{
    SectionListT *info;

    if (SectionNo < 0 || SectionNo > 7) {
        ExitPrintf("Error: ResetScreenSection(): section index out of range\n");
    }
    info = &SectionList[SectionNo];
    return info->SectionData != NULL;
}

/*
================
HourGlassPollFunction

Called again and again while the hourglass is shown: moves it with the mouse and turns it. The parameter has no effect.
================
*/
static void HourGlassPollFunction(int voide)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    if (!HourGlassCounter || HourGlassHideCounter) {
        return;
    }

    RemoveCursor(0);
    DoMouse(&MouseX, &MouseY, &MouseButtons);
    ReplaceCursor(0, 0);

    if (HourGlassFrame2++ > 2) {
        HourGlassFrame2 = 0;
        HourGlassFrame++;
        HourGlassFrame %= 20;    // I_HourGlass1 to I_HourGlass20
    }
}

/*
================
HourGlass

Shows the hourglass in the place of the mouse pointer (Flag is 1) and takes it away again (0). The calls are counted, so that they can be nested.
================
*/
void HourGlass(short Flag)
{
    if (Flag) {
        HourGlassCounter++;
        if (HourGlassCounter == 1 && !HourGlassHideCounter) {
            ReplaceCursor(0, 0);
            sceGsGetGParam();    // nothing uses the result
            SetPollFunction(HourGlassPollFunction);
        }
    } else {
        HourGlassCounter--;
        if (HourGlassCounter == 0 && !HourGlassHideCounter) {
            ClearPollFunction(HourGlassPollFunction);
            RemoveCursor(0);
            FinishedDrawing();
        }
    }
}

/*
================
DoSemiTransFill

Lays the colour that DoColour(2, ...) has set half transparent over a rectangle
================
*/
void DoSemiTransFill(short XPos, short YPos, short XSize, short YSize)
{
    DoTransFill(XPos, YPos, XSize, YSize, 50);
}

/*
================
StartClipping

From here on only what lies in this rectangle is drawn, until StopClipping()
================
*/
void StartClipping(short XPos, short YPos, short XSize, short YSize)
{
    YPos = YPos / 2 + 8;
    YSize = YSize / 2;

    if (XPos < 0) {
        XPos = 0;
    }
    if (YPos < 0) {
        YPos = 0;
    }
    if (XPos + XSize > 640) {
        XSize = 640 - XPos;
    }
    if (YPos + YSize > 256) {
        YSize = 256 - YPos;
    }

    *(u_long *) &StartClippingPrimU->scissor1 = SCE_GS_SET_SCISSOR(XPos, XPos + XSize - 1, YPos, YPos + YSize - 1);

    sceDmaSendN(dmaVif, &StartClippingPrim, sizeof(StartClippingPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
StopClipping

Ends what StartClipping() began: the whole screen is drawn on again
================
*/
void StopClipping(void)
{
    sceGsSwapDBuff(&db, 0);
}

/*
================
DoShadedTransFill

DoShadedFill(), but half of what is behind it shows through
================
*/
void DoShadedTransFill(short XPos, short YPos, short XSize, short YSize, short TL_Red, short TL_Green, short TL_Blue, short TR_Red, short TR_Green,
        short TR_Blue, short BL_Red, short BL_Green, short BL_Blue, short BR_Red, short BR_Green, short BR_Blue)
{
    YPos = YPos / 2 + 8;
    YSize = YSize / 2;

    DoShadedFillPrimU->R0 = TL_Red;
    DoShadedFillPrimU->G0 = TL_Green;
    DoShadedFillPrimU->B0 = TL_Blue;
    DoShadedFillPrimU->A0 = 64;
    DoShadedFillPrimU->R1 = TR_Red;
    DoShadedFillPrimU->G1 = TR_Green;
    DoShadedFillPrimU->B1 = TR_Blue;
    DoShadedFillPrimU->A1 = 64;
    DoShadedFillPrimU->R2 = BL_Red;
    DoShadedFillPrimU->G2 = BL_Green;
    DoShadedFillPrimU->B2 = BL_Blue;
    DoShadedFillPrimU->A2 = 64;
    DoShadedFillPrimU->R3 = BR_Red;
    DoShadedFillPrimU->G3 = BR_Green;
    DoShadedFillPrimU->B3 = BR_Blue;
    DoShadedFillPrimU->A3 = 64;
    DoShadedFillPrimU->X0 = (XPos + SCREEN_X) * 16;
    DoShadedFillPrimU->Y0 = (YPos + SCREEN_Y) * 16;
    DoShadedFillPrimU->X1 = (XPos + SCREEN_X + XSize) * 16;
    DoShadedFillPrimU->Y1 = (YPos + SCREEN_Y) * 16;
    DoShadedFillPrimU->X2 = (XPos + SCREEN_X) * 16;
    DoShadedFillPrimU->Y2 = (YPos + SCREEN_Y + YSize) * 16;
    DoShadedFillPrimU->X3 = (XPos + SCREEN_X + XSize) * 16;
    DoShadedFillPrimU->Y3 = (YPos + SCREEN_Y + YSize) * 16;

    sceDmaSendN(dmaVif, &DoShadedFillPrim, sizeof(DoShadedFillPrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
GetColour

The colour of the texts (FontColNumbers)
================
*/
char GetColour(void)
{
    return CurrentFontColour;
}

/*
================
ReplaceCursorAt

Moves the mouse pointer. It is drawn there by the next ReplaceCursor().
================
*/
void ReplaceCursorAt(short X, short Y)
{
    MouseStuff.X_Pos = X;
    MouseStuff.Y_Pos = Y / 2 + 8;
}

/*
================
DoMouseCoords

Where the mouse pointer is, in the menus' coordinates, and which buttons are held. Unlike DoMouse() it doesn't ask the pad again.
================
*/
void DoMouseCoords(short *MouseX, short *MouseY, long *MouseButtons)
{
    *MouseX = MouseStuff.X_Pos;
    *MouseY = (MouseStuff.Y_Pos - 8) * 2;
    *MouseButtons = MouseStuff.Buttons;
}

/*
================
DoAllMouseButtons

The buttons of the pad that are held, a BUTTON_ bit for each
================
*/
long DoAllMouseButtons(void)
{
    return MouseStuff.AllButtons;
}

/*
================
Abort

Shows two numbers at the lower edge of the screen and waits for LeaveError, which nothing sets
================
*/
void Abort(short Num, short Data)
{
    DoColour(2, 0);
    DoFill(0, 224, 320, 16);
    DoColour(2, 1);
    DoFont(0);
    DoTextAddr(0, 240, "Abort", ALIGN_BOTTOMLEFT);
    DoNumber(56, 240, Num, ALIGN_BOTTOMLEFT);
    DoNumber(104, 240, Data, ALIGN_BOTTOMLEFT);

    printf("Abort = %d %d\n", Num, Data);

    while (!LeaveError) {
    }

    printf("\n");
}

/*
================
Inform

Shows two numbers at the lower edge of the screen
================
*/
void Inform(short Value, long Data)
{
    short OldFont;    // our name: other functions call it OldFont

    OldFont = CurrentFont;

    DoColour(2, 0);
    DoFill(0, 224, 320, 16);
    DoColour(2, 1);
    DoFont(0);
    DoTextAddr(0, 240, "Inform", ALIGN_BOTTOMLEFT);
    DoNumber(56, 240, Value, ALIGN_BOTTOMLEFT);
    DoNumber(104, 240, Data, ALIGN_BOTTOMLEFT);
    DoFont(OldFont);
}

/*
================
InformStr

Shows two texts at the lower edge of the screen
================
*/
void InformStr(char *Thing, char *Problem)
{
    short OldFont;    // our name: other functions call it OldFont

    OldFont = CurrentFont;

    DoColour(2, 0);
    DoFill(0, 192, 320, 48);
    DoColour(2, 1);
    DoFont(1);
    DoTextAddr(0, 222, "Inform", ALIGN_BOTTOMLEFT);
    DoTextAddr(56, 222, Thing, ALIGN_BOTTOMLEFT);
    DoTextAddr(0, 250, Problem, ALIGN_BOTTOMLEFT);

    printf("InformStr : %s %s\n", Thing, Problem);

    DoFont(OldFont);
}

/*
================
DoLoadGraphic

Loads a picture (GraphicNums) into the GS's memory, so that drawing it takes no time later
================
*/
void DoLoadGraphic(short GraphicN)
{
    CheckLoadGraphic(GraphicN, 0);
}

/*
================
Delay

Waits for a number of pictures, with the mouse pointer on the screen
================
*/
void Delay(short Frames)
{
    int i;

    for (i = 0; i < Frames; i++) {
        ReplaceCursor(0, 0);
        M_VSync();
        RemoveCursor(0);
    }
}

short MoveProgressBarX = 0;
short MoveProgressBarY = 0;
short DontCheckConnection = 0;

/*
================
StartAutomaticTimerBar

A progress bar that moves with the time by itself and is full after NumSeconds
================
*/
void StartAutomaticTimerBar(short NumSeconds)
{
    TimerBarValue = 0;
    TimerBarMax = NumSeconds * 50;
    TimerBarStart = InterruptCounter;
    TimerBarAutomatic = 1;
}

/*
================
StopAutomaticTimerBar

Ends the bar that StartAutomaticTimerBar() began
================
*/
void StopAutomaticTimerBar(void)
{
    TimerBarValue = TimerBarMax = -1;
    TimerBarAutomatic = 0;
}

/*
================
RemoveProgressBar

Puts the menu's background back over the progress bar
================
*/
void RemoveProgressBar(void)
{
    short Progress_XPos;    // our name
    short Progress_YPos;    // our name

    Progress_XPos = MoveProgressBarX + 510;
    Progress_YPos = MoveProgressBarY + 47;

    DoBGRestore(Progress_XPos - 3, Progress_YPos - 3, 106, 21, ALIGN_TOPLEFT);
}

/*
================
DebounceButtons

Waits until no button is held
================
*/
void DebounceButtons(void)
{
    short MouseX;
    short MouseY;
    long MouseButtons;

    do {
        DoMouse(&MouseX, &MouseY, &MouseButtons);
    } while (MouseButtons != 0);
}

/*
================
EmptyMessageBox

Draws an empty message box in the middle of the screen
================
*/
void EmptyMessageBox(void)
{
    DoGraphic(320, 240, I_MessageBlock, ALIGN_CENTRE);
}

/*
================
ArrowHeadInternal

The two short lines of an arrow's head, at the end of a line from X, Y that is Width wide and Height high. The last parameter has no effect.
================
*/
static void ArrowHeadInternal(short X, short Y, short Width, short Height, short WierdFlag)
{
    float Angle;

    if (Width != 0 || Height != 0) {
        Angle = atan2(Width, Height);
        Angle += 3.1415927f / 8.0;
        DoLine(X + Width, Y + Height, sin(Angle) * -10.0, cos(Angle) * -10.0);
        Angle -= 3.1415927f / 4.0;
        DoLine(X + Width, Y + Height, sin(Angle) * -10.0, cos(Angle) * -10.0);
    }
}

/*
================
DoArrow

A line with an arrow's head at its end. WierdFlag has no effect.
================
*/
void DoArrow(short X, short Y, short Width, short Height, short WierdFlag)
{
    DoLine(X, Y, Width, Height);
    ArrowHeadInternal(X, Y, Width, Height, WierdFlag);
}

/*
================
DoCurvedArrow

A curved line from X, Y to the point that is Width and Height away from it, in eight pieces, with an arrow's head. CurveDirection says to which side
it bends; with WierdFlag the head points in the direction of the curve's end.
================
*/
void DoCurvedArrow(short X, short Y, short Width, short Height, short WierdFlag, short CurveDirection)
{
    short pointn;
    float curve_angle;
    short xx;
    short yy;
    short xx2;
    short yy2;
    float x;
    float radius;
    short draw;
    short X2;    // our name
    short Y2;    // our name

    draw = 0;

    xx = yy = 0;
    X2 = X + Width;
    Y2 = Y + Height;
    curve_angle = atan2(X2 - X, Y2 - Y);
    radius = sqrt((X2 - X) * (X2 - X) + (Y2 - Y) * (Y2 - Y));
    radius = radius / 16.0f;

    for (pointn = 0; pointn < 9; pointn++) {
        x = radius * sin(0.0f + pointn * 3.1415927f / 8.0f);
        xx2 = xx;
        yy2 = yy;

        if (CurveDirection) {
            xx = X + pointn * Width / 8 + cos(curve_angle) * x;
            yy = Y + pointn * Height / 8 - sin(curve_angle) * x;
        } else {
            xx = X + pointn * Width / 8 - cos(curve_angle) * x;
            yy = Y + pointn * Height / 8 + sin(curve_angle) * x;
        }

        if (draw) {
            DoLine(xx, yy, xx2 - xx, yy2 - yy);
        } else {
            draw = 1;
        }
    }

    x = radius * 0.7071067811865476;
    if (WierdFlag) {
        if (CurveDirection) {
            ArrowHeadInternal(X + cos(curve_angle) * x, Y - sin(curve_angle) * x, Width, Height, 1);
        } else {
            ArrowHeadInternal(X - cos(curve_angle) * x, Y + sin(curve_angle) * x, Width, Height, 1);
        }
    } else {
        ArrowHeadInternal(X, Y, Width, Height, 0);
    }
}

/*
================
DoEllipse

Lays an ellipse in the colour that DoColour(2, ...) has set, half transparent, over the line between two points. Radius is half its width, and how far
it reaches beyond the points.
================
*/
void DoEllipse(short X1, short Y1, short X2, short Y2, short Radius)
{
    float theta;
    float ellipse_angle;
    float b;
    short centre_x;
    short centre_y;
    short vertex_count = 1;
    short x;    // our name
    short y;    // our name
    short xx;    // our name
    short yy;    // our name

    printf("DoEllipse()\n");

    DoEllipsePrimU->R0 = CurrentDrawColour & 0xFF;
    DoEllipsePrimU->G0 = (CurrentDrawColour >> 8) & 0xFF;
    DoEllipsePrimU->B0 = (CurrentDrawColour >> 16) & 0xFF;
    DoEllipsePrimU->A0 = 64;

    ellipse_angle = atan2(X2 - X1, Y2 - Y1);
    b = sqrt((X2 - X1) * (X2 - X1) + (Y2 - Y1) * (Y2 - Y1)) / 2.0 + Radius;

    centre_x = (X1 + X2) / 2;
    centre_y = (Y1 + Y2) / 2;

    DoEllipsePrimU->Vertices[0].X = (centre_x + SCREEN_X) * 16;
    DoEllipsePrimU->Vertices[0].Y = (centre_y / 2 + 8 + SCREEN_Y) * 16;

    for (theta = 0.0f; vertex_count < 34; vertex_count++, theta += 2 * 3.1415927f / 32) {
        x = Radius * sin(theta);
        y = b * cos(theta);

        xx = centre_x + cos(ellipse_angle) * x + sin(ellipse_angle) * y;
        yy = centre_y - sin(ellipse_angle) * x + cos(ellipse_angle) * y;

        DoEllipsePrimU->Vertices[vertex_count].X = (xx + SCREEN_X) * 16;
        DoEllipsePrimU->Vertices[vertex_count].Y = (yy / 2 + 8 + SCREEN_Y) * 16;
    }

    printf("vertex_count = %d.\n", vertex_count);

    sceDmaSendN(dmaVif, &DoEllipsePrim, sizeof(DoEllipsePrim) / 16);
    sceGsSyncPath(0, 0);
}

/*
================
DoDarknessGraphic

Draws a picture (GraphicNums) darker or brighter. At 128 it has its own colours.
================
*/
void DoDarknessGraphic(short XPos, short YPos, short GfxNum, short Align, short Brightness)
{
    SpritePrimT *prim = DoGraphicSpriteU;

    prim->R = Brightness;
    prim->G = Brightness;
    prim->B = Brightness;
    prim->A = 128;

    DoGraphic2(XPos, YPos, GfxNum, Align, prim);
}

/*
================
GetButtonType

The kind of buttons that DoColour(4, ...) has set
================
*/
short GetButtonType(void)
{
    return ButtonType;
}

/*
================
MenusControllerConnectedCheck

When no pad is connected for 50 calls it shows a message and waits until there is one. The result is 1 if it has waited, so that the caller draws
again what the message has covered.
================
*/
short MenusControllerConnectedCheck(void)
{
    static short MissingControllersCountdown = 50;

    if (AnyControllersConnected() == 0) {
        if (MissingControllersCountdown >= 0) {
            MissingControllersCountdown--;
            if (MissingControllersCountdown == 0) {
                int OldRGBValue = CurrentDrawColour;
                short OldFont = CurrentFont;

                sceGsSwapDBuff(&db, 0);

                if (!HourGlassCounter) {
                    MousePointerNotOnVSync();
                } else {
                    HourGlassHide(1);
                }

                PreserveScreenSection(6, 0, 230, 640, 20);
                DoColour(2, 63);
                DoFill(0, 230, 640, 20);
                DoColour(2, 63);
                DoFont(2);
                DoText(320, 240, 2018, ALIGN_CENTRE);
                FinishedDrawing();

                while (AnyControllersConnected() == 0) {
                }

                RestoreScreenSection(6);
                DoColour(2, OldRGBValue);
                DoFont(OldFont);
                FinishedDrawing();

                if (HourGlassCounter) {
                    HourGlassHide(0);
                }

                return 1;
            }
        }
    } else {
        MissingControllersCountdown = 50;
    }

    return 0;
}

/*
================
GetNumberType

The form of numbers that DoColour(3, ...) has set
================
*/
short GetNumberType(void)
{
    return NumberType;
}

/*
================
GetDrawColour

The colour of lines and areas
================
*/
int32 GetDrawColour(void)
{
    return CurrentDrawColour;
}

/*
================
GetFont

The font that DoFont() has set
================
*/
short GetFont(void)
{
    return CurrentFont;
}

static byte FrenchRemoveAccentsFromCapitalLettersLUT[2][224] = {
    {
        32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58,
        59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85,
        86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109,
        110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130,
        131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151,
        152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172,
        173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 65, 65, 65,
        65, 65, 65, 198, 67, 69, 69, 69, 69, 73, 73, 73, 73, 208, 78, 79, 79, 79, 79, 79, 215, 216, 85, 85, 85, 85,
        89, 222, 223, 97, 97, 97, 97, 97, 97, 230, 99, 101, 101, 101, 101, 105, 105, 105, 105, 240, 110, 111, 111,
        111, 111, 111, 247, 248, 117, 117, 117, 117, 121, 254, 121
    }
};

/*
================
RemoveAccentsIfNecessary_strcpy

Copies a text. In French the capital letters lose their accents.
================
*/
void RemoveAccentsIfNecessary_strcpy(byte *To, byte *From)
{
    if (Language == 1) {
        do {
            if (*From >= 32) {
                *To = FrenchRemoveAccentsFromCapitalLettersLUT[0][*From - 32];
            } else {
                *To = *From;
            }
            From++;
            To++;
        } while (From[-1] != '\0');
    } else {
        strcpy(To, From);
    }
}

/*
================
RemoveAccentsIfNecessary_strncpy

Copies at most Len characters of a text. In French the capital letters lose their accents, and the copy always ends with a zero.
================
*/
void RemoveAccentsIfNecessary_strncpy(byte *To, byte *From, short Len)
{
    short Count;

    if (Language == 1) {
        Count = 0;
        while (*From != '\0' && Count < Len - 1) {
            if (*From >= 32) {
                *To = FrenchRemoveAccentsFromCapitalLettersLUT[0][*From - 32];
            } else {
                *To = *From;
            }
            From++;
            To++;
            Count++;
        }
        *To = '\0';
    } else {
        strncpy(To, From, Len);
    }
}

/*
================
ReinitVRAMAllocation

Sets how much of the GS's memory the pictures get, a third of it in mode 1 and all of it in mode 0, and forgets those that are loaded
================
*/
void ReinitVRAMAllocation(int mode)
{
    if (mode) {
        IconBufferHeight = 256;
    } else {
        IconBufferHeight = 768;
    }
    VR_Free(1);
}

/*
================
JustTurnTheFuckingHourglassOff

Takes back all calls of HourGlass() at once. The hourglass stays on the screen until something is drawn over it.
================
*/
void JustTurnTheFuckingHourglassOff(void)
{
    HourGlassCounter = 0;
}

/*
================
ClearScreenBuffers

Clears both screen buffers in the GS's memory
================
*/
void ClearScreenBuffers(void)
{
    int free_it = 0;

    if (!BGBuffer) {
        free_it = 1;
        AllocateMemory(&BGBuffer, 640 * 256 * 4, MEMORY_MANUAL_FREE);
    }

    memset(BGBuffer, 0, 640 * 256 * 4);
    DoSomeClearing(0, 256, BGBuffer);
    DoSomeClearing(2560, 256, BGBuffer);

    if (free_it) {
        FreeMemory(&BGBuffer);
    }
}
