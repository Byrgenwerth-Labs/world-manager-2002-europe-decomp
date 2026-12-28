// ps2cam.c -- the cameras of the match: where they stand, what they look at, and how large the picture is

#include "common.h"

static int rsin(int a);
static int rcos(int a);
static int SquareRoot0(int a);
static void ApplyCameraAngles(long lang1, long lang2, long dist, Point3DT *Camera, Point3DT *Target);
static void ReturnTargetPos(Point3DT *CamPos, short TargetType, short TargetNo);
static void CameraView_EastWing(CurrentCameraViewT *CamPtr);
static void CameraView_WestWing(CurrentCameraViewT *CamPtr);
static void CameraView_BehindGoalNorth(CurrentCameraViewT *CamPtr);
static void CameraView_BehindGoalSouth(CurrentCameraViewT *CamPtr);
static void CameraView_Corner(CurrentCameraViewT *CamPtr, short Corner);
static void CameraView_Scan45ZoomOut2(CurrentCameraViewT *CamPtr);
static byte GetCameraFromTable(Point3DT Target);
static void CameraView_TV(CurrentCameraViewT *CamPtr);
static long LimitRange(long Val, long Min, long Max);
static void LimitCamView(long r, Point3DT *CamPos);

CurrentCameraViewT CurrentCameraView;
int StandToScissor;

static Point3DT InitCamPos[];

/*
================
rsin

The sine of an angle, 4096 being the full circle and also the result for 1
================
*/
static int rsin(int a)
{
    return sinf(a / 4096.0f * 3.1415927f * 2.0f) * 4096.0f;
}

/*
================
rcos

The cosine of an angle, 4096 being the full circle and also the result for 1
================
*/
static int rcos(int a)
{
    return cosf(a / 4096.0f * 3.1415927f * 2.0f) * 4096.0f;
}

/*
================
SquareRoot0

The integer square root of a
================
*/
static int SquareRoot0(int a)
{
    return sqrtf(a);
}

/*
================
ProcessViewPoint

Moves the camera to where it belongs in this frame. The ball gets its height first, because the camera follows a sprite.
================
*/
void ProcessViewPoint(void)
{
    CurrentCameraViewT *CamPtr;

    CamPtr = &CurrentCameraView;

    sprite[35].zpos = zball;

    ChooseCameraView(CamPtr);
    ApplyCameraView(CamPtr);
}

/*
================
ChooseCameraView

Finds the view that is chosen and places the camera with it. The quick match, but not a replay in it, has a view of its own.
================
*/
void ChooseCameraView(CurrentCameraViewT *CamPtr)
{
    StandToScissor = -1;

    if (PS22001ScannerQWatch == 1 && !ReplayOn) {
        CameraView_Scan45ZoomOut2(CamPtr);
        return;
    }

    switch (CamPtr->CurrentView) {
    case 0:
        CameraView_BehindGoalNorth(CamPtr);
        return;

    case 1:
        CameraView_Corner(CamPtr, 0);
        return;

    case 2:
        CameraView_WestWing(CamPtr);
        return;

    case 3:
        CameraView_Corner(CamPtr, 1);
        return;

    case 4:
        CameraView_BehindGoalSouth(CamPtr);
        return;

    case 5:
        CameraView_Corner(CamPtr, 3);
        return;

    case 6:
        CameraView_EastWing(CamPtr);
        return;

    case 7:
        CameraView_Corner(CamPtr, 2);
        return;

    case 8:
        CameraView_TV(CamPtr);
        return;

    default:
        ExitPrintf("Error:ProcessViewPoint not a valid view %d", CamPtr->CurrentView);
        return;
    }
}

/*
================
ApplyCameraView

Turns the camera's place and the point that it looks at into two angles, and hands them on for the drawing. The width of the lens is kept between 1
and 20.
================
*/
void ApplyCameraView(CurrentCameraViewT *CamPtr)
{
    float ang1;
    float ang2;
    float xdist;
    float ydist;
    float zdist;
    float dist;    // our name

    CamPtr->CameraDetails.lLensWidth = LimitRange(CamPtr->CameraDetails.lLensWidth, 4096, 4096 * 20);

    xdist = CamPtr->Camera.X - CamPtr->Target.X;
    ydist = CamPtr->Camera.Y - CamPtr->Target.Y;
    zdist = CamPtr->Camera.Z - CamPtr->Target.Z;

    dist = sqrtf(xdist * xdist + ydist * ydist);

    ang2 = atan2f(dist, zdist);
    ang1 = atan2f(xdist, ydist);

    ApplyViewPoint(CamPtr->Camera.X, CamPtr->Camera.Y, CamPtr->Camera.Z, ang1, ang2, CamPtr->CameraDetails.lLensWidth / 4096.0f);
}

/*
================
SelectCamera

Chooses one of the nine views, 0 to 8. Nobody calls it.
================
*/
void SelectCamera(short ViewNo)
{
    CurrentCameraView.CurrentView = ViewNo;
}

/*
================
InitCameraView

Starts a match with the view from the side, number 6
================
*/
void InitCameraView(void)
{
    CurrentCameraViewT *CamPtr;

    CamPtr = &CurrentCameraView;

    CamPtr->CameraDetails.lLensWidth = 4096;
    CamPtr->lTargetSpeed = 16;
    CamPtr->lZoomSpeed = 44;
    CamPtr->StoreView = 6;
    CamPtr->CurrentView = 6;
    CamPtr->Target.X = 600;
    CamPtr->Target.Y = 600;
    CamPtr->Target.Z = 10;
    CamPtr->UserZoom = 7782;
    CamPtr->CameraDetails.ldist = 200;
    CamPtr->CameraDetails.lang1 = 1024;
    CamPtr->CameraDetails.lang2 = 1024;
    CamPtr->TargetType = 0;
}

/*
================
ApplyCameraAngles

Places the camera around the point that it looks at, from two angles (4096 is the full circle) and the distance. Nothing calls it.
================
*/
static void ApplyCameraAngles(long lang1, long lang2, long dist, Point3DT *Camera, Point3DT *Target)
{
    long coffsx;
    long coffsy;
    long coffsz;    // our name

    coffsx = rsin(lang1);
    coffsy = rcos(lang1);
    coffsz = 4096;

    coffsx *= rsin(lang2);
    coffsy *= rsin(lang2);
    coffsz *= rcos(lang2);

    coffsx /= 4096;
    coffsy /= 4096;
    coffsz /= 4096;

    coffsx *= dist;
    coffsy *= dist;
    coffsz *= dist;

    Camera->X = Target->X - coffsx / 4096;
    Camera->Y = Target->Y - coffsy / 4096;
    Camera->Z = Target->Z - coffsz / 4096;
}

/*
================
LimitRange

Gives Val, or the nearer end of the range from Min to Max when it lies outside
================
*/
static long LimitRange(long Val, long Min, long Max)
{
    if (Val < Min) {
        Val = Min;
    }
    if (Val > Max) {
        Val = Max;
    }
    return Val;
}

/*
================
ReturnTargetPos

The point that the camera looks at: TargetType 0 is the sprite scroll_target, 1 the ball and 2 the sprite TargetNo. A low height counts as 0.
================
*/
static void ReturnTargetPos(Point3DT *CamPos, short TargetType, short TargetNo)
{
    switch (TargetType) {
    case 0:
        CamPos->X = sprite[scroll_target].xpos;
        CamPos->Y = sprite[scroll_target].ypos;
        CamPos->Z = sprite[scroll_target].zpos * STEVE_Z_SCALE;
        break;

    case 1:
        CamPos->X = sprite[35].xpos;
        CamPos->Y = sprite[35].ypos;
        CamPos->Z = sprite[35].zpos * STEVE_Z_SCALE;
        break;

    case 2:
        CamPos->X = sprite[TargetNo].xpos;
        CamPos->Y = sprite[TargetNo].ypos;
        CamPos->Z = sprite[TargetNo].zpos * STEVE_Z_SCALE;
        break;

    default:
        ExitPrintf("Error: ProcessViewPoint has No Targettype");
        break;
    }

    if (CamPos->Z < 30 * STEVE_Z_SCALE) {
        CamPos->Z = 0;
    } else {
        CamPos->Z -= 30 * STEVE_Z_SCALE;
    }
}

/*
================
ModifyZoomDist

Gives the zoom as the player has set it. It is much closer while somebody celebrates a goal and when the referee shows a card or speaks to a player.
================
*/
long ModifyZoomDist(long CurrentZoom)
{
    if (scroll_target < 0 || scroll_target > 35) {
        return CurrentZoom * CurrentCameraView.UserZoom / 4096;
    }

    if (scroll_target < 32) {
        if (sprite[scroll_target].action == ACTION_PLAYER_CELEBRATION) {
            return CurrentZoom * 23 / 10;
        }
    }

    switch (sprite[32].action) {
    case EXTRA_REFEREE_IS_TICK_OFF:
    case EXTRA_REFEREE_IS_YELLOW:
    case EXTRA_REFEREE_IS_RED:
        return CurrentZoom * 23 / 10;
    }

    return CurrentZoom * CurrentCameraView.UserZoom / 4096;
}

/*
================
CameraView_EastWing

The view from the stand on the right, half way between the middle of the pitch and what the camera looks at
================
*/
static void CameraView_EastWing(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    long distsq;
    long ZoomDist;    // our name

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(100, &TargetPos);

    CamPtr->Camera.X = STADIUM_RIGHT - 44;
    CamPtr->Camera.Y = (CENTRELINE_Y + TargetPos.Y) / 2;
    CamPtr->Camera.Z = 358;

    distsq = (CamPtr->Camera.X - TargetPos.X) * (CamPtr->Camera.X - TargetPos.X) +
            (CamPtr->Camera.Y - TargetPos.Y) * (CamPtr->Camera.Y - TargetPos.Y);
    CamPtr->CameraDetails.ldist = SquareRoot0(distsq + (TargetPos.Z - CamPtr->Camera.Z) * (TargetPos.Z - CamPtr->Camera.Z));
    CamPtr->Target = TargetPos;

    ZoomDist = CamPtr->CameraDetails.ldist * 4096 / 435;
    ZoomDist = ModifyZoomDist(ZoomDist);
    CamPtr->CameraDetails.lLensWidth = ZoomDist;

    StandToScissor = 3;
}

/*
================
CameraView_WestWing

The view from the stand on the left, half way between the middle of the pitch and what the camera looks at
================
*/
static void CameraView_WestWing(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    long distsq;
    long ZoomDist;    // our name

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    LimitCamView(100, &TargetPos);

    CamPtr->Camera.X = 44;
    CamPtr->Camera.Y = (CENTRELINE_Y + TargetPos.Y) / 2;
    CamPtr->Camera.Z = 358;

    distsq = (CamPtr->Camera.X - TargetPos.X) * (CamPtr->Camera.X - TargetPos.X) +
            (CamPtr->Camera.Y - TargetPos.Y) * (CamPtr->Camera.Y - TargetPos.Y);
    CamPtr->CameraDetails.ldist = SquareRoot0(distsq + (TargetPos.Z - CamPtr->Camera.Z) * (TargetPos.Z - CamPtr->Camera.Z));
    CamPtr->Target = TargetPos;

    ZoomDist = CamPtr->CameraDetails.ldist * 4096 / 435;
    ZoomDist = ModifyZoomDist(ZoomDist);
    CamPtr->CameraDetails.lLensWidth = ZoomDist;

    StandToScissor = 2;
}

/*
================
CameraView_BehindGoalNorth

The view from behind the upper goal, half way between the middle of the pitch and what the camera looks at
================
*/
static void CameraView_BehindGoalNorth(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    long distsq;
    long ZoomDist;    // our name

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    TargetPos.X = LimitRange(TargetPos.X,
            TOUCHLINE_LEFT + 240 * 4096 / CamPtr->UserZoom,
            PITCH_WIDTH + TOUCHLINE_LEFT - 240 * 4096 / CamPtr->UserZoom);
    TargetPos.Y = LimitRange(TargetPos.Y,
            GOALLINE_TOP + 130 * 4096 / CamPtr->UserZoom,
            PITCH_LENGTH + GOALLINE_TOP - 130 * 4096 / CamPtr->UserZoom);

    CamPtr->Camera.X = (CENTRELINE_X + TargetPos.X) / 2;
    CamPtr->Camera.Y = GOALLINE_TOP - 100;
    CamPtr->Camera.Z = 358;

    distsq = (CamPtr->Camera.X - TargetPos.X) * (CamPtr->Camera.X - TargetPos.X) +
            (CamPtr->Camera.Y - TargetPos.Y) * (CamPtr->Camera.Y - TargetPos.Y);
    CamPtr->CameraDetails.ldist = SquareRoot0(distsq + (TargetPos.Z - CamPtr->Camera.Z) * (TargetPos.Z - CamPtr->Camera.Z));
    CamPtr->Target = TargetPos;

    ZoomDist = CamPtr->CameraDetails.ldist * 4096 / 435;
    ZoomDist = ModifyZoomDist(ZoomDist);
    CamPtr->CameraDetails.lLensWidth = ZoomDist;

    StandToScissor = 1;
}

/*
================
CameraView_BehindGoalSouth

The view from behind the lower goal, half way between the middle of the pitch and what the camera looks at
================
*/
static void CameraView_BehindGoalSouth(CurrentCameraViewT *CamPtr)
{
    Point3DT TargetPos;
    long distsq;
    long ZoomDist;    // our name

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    TargetPos.X = LimitRange(TargetPos.X,
            TOUCHLINE_LEFT + 240 * 4096 / CamPtr->UserZoom,
            PITCH_WIDTH + TOUCHLINE_LEFT - 240 * 4096 / CamPtr->UserZoom);
    TargetPos.Y = LimitRange(TargetPos.Y,
            GOALLINE_TOP + 130 * 4096 / CamPtr->UserZoom,
            PITCH_LENGTH + GOALLINE_TOP - 130 * 4096 / CamPtr->UserZoom);

    CamPtr->Camera.X = (CENTRELINE_X + TargetPos.X) / 2;
    CamPtr->Camera.Y = GOALLINE_BOTTOM + 100;
    CamPtr->Camera.Z = 358;

    distsq = (CamPtr->Camera.X - TargetPos.X) * (CamPtr->Camera.X - TargetPos.X) +
            (CamPtr->Camera.Y - TargetPos.Y) * (CamPtr->Camera.Y - TargetPos.Y);
    CamPtr->CameraDetails.ldist = SquareRoot0(distsq + (TargetPos.Z - CamPtr->Camera.Z) * (TargetPos.Z - CamPtr->Camera.Z));
    CamPtr->Target = TargetPos;

    ZoomDist = CamPtr->CameraDetails.ldist * 4096 / 435;
    ZoomDist = ModifyZoomDist(ZoomDist);
    CamPtr->CameraDetails.lLensWidth = ZoomDist;

    StandToScissor = 0;
}

/*
================
CameraView_Corner

The view from a corner of the pitch: 0 is the upper left one, 1 the lower left, 2 the upper right and 3 the lower right
================
*/
static void CameraView_Corner(CurrentCameraViewT *CamPtr, short Corner)
{
    Point3DT TargetPos;
    long distsq;
    long ZoomDist;    // our name

    ReturnTargetPos(&TargetPos, CamPtr->TargetType, CamPtr->TargetNo);
    TargetPos.X = LimitRange(TargetPos.X,
            TOUCHLINE_LEFT + 240 * 4096 / CamPtr->UserZoom,
            PITCH_WIDTH + TOUCHLINE_LEFT - 240 * 4096 / CamPtr->UserZoom);
    TargetPos.Y = LimitRange(TargetPos.Y,
            GOALLINE_TOP + 130 * 4096 / CamPtr->UserZoom,
            PITCH_LENGTH + GOALLINE_TOP - 130 * 4096 / CamPtr->UserZoom);

    CamPtr->Camera.X = TOUCHLINE_LEFT + (Corner / 2) * PITCH_WIDTH;
    CamPtr->Camera.Y = GOALLINE_TOP + (Corner % 2) * PITCH_LENGTH;
    CamPtr->Camera.Z = 358;

    distsq = (CamPtr->Camera.X - TargetPos.X) * (CamPtr->Camera.X - TargetPos.X) +
            (CamPtr->Camera.Y - TargetPos.Y) * (CamPtr->Camera.Y - TargetPos.Y);
    CamPtr->CameraDetails.ldist = SquareRoot0(distsq + (TargetPos.Z - CamPtr->Camera.Z) * (TargetPos.Z - CamPtr->Camera.Z));
    CamPtr->Target = TargetPos;

    ZoomDist = CamPtr->CameraDetails.ldist * 4096 / 435;
    ZoomDist = ModifyZoomDist(ZoomDist);
    CamPtr->CameraDetails.lLensWidth = ZoomDist;
}

/*
================
CameraView_Scan45ZoomOut2

The view of the quick match: the whole pitch from above, from one corner. The camera doesn't move.
================
*/
static void CameraView_Scan45ZoomOut2(CurrentCameraViewT *CamPtr)
{
    static Point3DT CamPos;    // nothing reads it

    ReturnTargetPos(&CamPos, CamPtr->TargetType, CamPtr->TargetNo);

    CamPtr->CameraDetails.lLensWidth = 5734;
    CamPtr->CameraDetails.lang1 = 512;
    CamPtr->CameraDetails.lang2 = 2560;
    CamPtr->CameraDetails.ldist = 2670;

    CamPtr->Target.X = CENTRELINE_X + 100;
    CamPtr->Target.Y = CENTRELINE_Y + 200;
    CamPtr->Target.Z = 0;

    ApplyCameraAngles(CamPtr->CameraDetails.lang1, CamPtr->CameraDetails.lang2, CamPtr->CameraDetails.ldist, &CamPtr->Camera, &CamPtr->Target);
}

/*
================
GetCameraFromTable

Which of the three cameras of CameraView_TV() shows a place on the pitch: 0 the one in the middle, 1 the upper and 2 the lower one
================
*/
static byte GetCameraFromTable(Point3DT Target)
{
    static byte CamTable[8][12] = {
        { 1, 1, 1, 1, 0, 0, 0, 0, 2, 2, 2, 2 },
        { 1, 1, 1, 0, 0, 0, 0, 0, 0, 2, 2, 2 },
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };
    short ix;
    short iy;

    ix = (Target.X - TOUCHLINE_LEFT) * 8 / PITCH_WIDTH;
    iy = (Target.Y - GOALLINE_TOP) * 12 / PITCH_LENGTH;

    if (ix < 0) {
        ix = 0;
    }
    if (ix > 7) {
        ix = 7;
    }
    if (iy < 0) {
        iy = 0;
    }
    if (iy > 11) {
        iy = 11;
    }

    return CamTable[ix][iy];
}

static Point3DT InitCamPos[] = {
    { 1531, 1082, 220 },
    { 1531, 562, 130 },
    { 1531, 1602, 130 }
};

/*
================
CameraView_TV

The view of a television picture: one of three cameras in the stand on the right, which follow the ball slowly. At a kickoff, a set piece and when
the referee stops the game the picture is closer or wider.
================
*/
static void CameraView_TV(CurrentCameraViewT *CamPtr)
{
    Point3DT TPos;
    static short WhichTVCamera = 0;
    static long LensFactor = 4096;
    long diffx;
    long diffy;

    ReturnTargetPos(&TPos, CamPtr->TargetType, CamPtr->TargetNo);

    CamPtr->Target.X += (TPos.X - CamPtr->Target.X) * 164 / 4096;
    CamPtr->Target.Y += (TPos.Y - CamPtr->Target.Y) * 164 / 4096;
    CamPtr->Target.Z = 5;

    switch (game_status) {
    case STATUS_WAITING_FOR_KICKOFF:
        LensFactor += (3277 - LensFactor) / 100;
        break;

    case STATUS_ACTIVATE_THROW_IN:
    case STATUS_ACTIVATE_REFEREE:
        LensFactor += (4096 - LensFactor) / 50;
        break;

    case STATUS_ACTIVATE_GOALKICK:
    case STATUS_ACTIVATE_CORNER:
    case STATUS_ACTIVATE_GOAL:
    case STATUS_ACTIVATE_KICK_FROM_HANDS:
    case STATUS_ACTIVATE_FREEKICK:
    case STATUS_ACTIVATE_PENALTY:
        LensFactor += (2867 - LensFactor) / 50;
        break;

    case STATUS_GAME_IN_PROGRESS:
    default:
        WhichTVCamera = GetCameraFromTable(CamPtr->Target);
        LensFactor += (CurrentCameraView.UserZoom - LensFactor) / 20;
        break;
    }

    CamPtr->Camera = InitCamPos[WhichTVCamera];

    diffx = CamPtr->Camera.X - CamPtr->Target.X;
    diffy = CamPtr->Camera.Y - CamPtr->Target.Y;
    CamPtr->CameraDetails.ldist = SquareRoot0(diffx * diffx + diffy * diffy);

    CamPtr->CameraDetails.lLensWidth = CamPtr->CameraDetails.ldist * 4096 / 435 * LensFactor / 4096;

    StandToScissor = 3;
}

/*
================
SetCameraOnPlayer

Lets the camera look at one player, until SetCameraBackFromPlayer(). Nobody calls it.
================
*/
void SetCameraOnPlayer(long Player)
{
    CurrentCameraView.TargetNo = Player;

    if (CurrentCameraView.TargetType != 2) {
        CurrentCameraView.StoreTargetType = CurrentCameraView.TargetType;
    }

    CurrentCameraView.TargetType = 2;
}

/*
================
SetCameraBackFromPlayer

Lets the camera look again at what it looked at before SetCameraOnPlayer(). Nobody calls it.
================
*/
void SetCameraBackFromPlayer(void)
{
    CurrentCameraView.TargetType = CurrentCameraView.StoreTargetType;
}

/*
================
LimitCamView

Keeps the point that the camera looks at within the pitch, at least r away from its lines
================
*/
static void LimitCamView(long r, Point3DT *CamPos)
{
    CamPos->X = LimitRange(CamPos->X, TOUCHLINE_LEFT + r, PITCH_WIDTH + TOUCHLINE_LEFT - r);
    CamPos->Y = LimitRange(CamPos->Y, GOALLINE_TOP + r, PITCH_LENGTH + GOALLINE_TOP - r);
    CamPos->Z = LimitRange(CamPos->Z, 0, 3200);
}
