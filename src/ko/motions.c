// motions.c -- loading and freeing the player motion-capture frames

#include "common.h"

const int MotionLengths[143] = {
    49, 33, 179, 143, 53, 56, 33, 29, 24, 40, 37, 53, 44, 37, 57, 55, 55, 57, 70, 66, 58, 50, 84, 85, 60, 56, 53,
    68, 61, 59, 104, 91, 82, 63, 113, 72, 74, 76, 61, 56, 56, 52, 163, 75, 144, 86, 61, 87, 70, 73, 78, 69, 61, 38,
    99, 91, 67, 87, 144, 119, 223, 167, 223, 138, 58, 45, 92, 173, 237, 133, 29, 127, 112, 264, 346, 339, 54, 162,
    254, 160, 123, 93, 102, 187, 102, 108, 107, 84, 172, 182, 199, 174, 168, 174, 105, 216, 79, 102, 181, 187, 191,
    185, 192, 216, 159, 148, 188, 184, 170, 196, 155, 196, 161, 188, 171, 190, 63, 114, 233, 153, 168, 165, 84, 89,
    85, 67, 80, 63, 59, 59, 60, 111, 92, 102, 77, 60, 77, 78, 74, 79, 56, 50, 57
};
OSMFrameT *MotionCaptureList[143];
static OSMFrameT *OSMMotions;

/*
================
LoadOSMMotionFiles

Loads all 143 motions from disc into one block and points MotionCaptureList at the first stored frame of each one.
Further calls use the same block until FreeOSMMotionFiles frees it.
================
*/
void LoadOSMMotionFiles(void)
{
    int File;
    long i;
    long j;

    if (!OSMMotions) {
        File = OpenFile("\\TOPTAIL.MOT;1");
        i = FileSize(File);
        AllocateMemory((void **) &OSMMotions, i, MEMORY_MANUAL_NO_MOVE);
        FileRead(File, i, OSMMotions);
        CloseFile(File);

        j = 0;
        for (i = 0; i < 143; i++) {
            MotionCaptureList[i] = &OSMMotions[j];
            // The file keeps every fourth frame plus the end frame for interpolation.
            j += (MotionLengths[i] - 1) / 4 + 2;
        }
    }
}

/*
================
FreeOSMMotionFiles

Frees the frames shared by all the motions. The pointers in MotionCaptureList are invalid until the next load.
================
*/
void FreeOSMMotionFiles(void)
{
    if (OSMMotions) {
        FreeMemory((void **) &OSMMotions);
    }
}

/*
================
ReturnNumMotionFrames

Gives the frame count even before the motions are loaded. MotionNum must be between 0 and 142.
================
*/
int ReturnNumMotionFrames(int MotionNum)
{
    return MotionLengths[MotionNum];
}
