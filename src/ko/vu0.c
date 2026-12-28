// vu0.c -- the matrix of the camera

#include "common.h"

sceVu0FVECTOR CameraDirection;

// Five functions stood here that the original has in assembly for vector unit 0 (config/original_asm.csv). For each of the n points v1[]:
//   Anacoluthon(v0, m0, v1, n)                               projects it with m0. The result, with four fractional bits, goes into each second vector of v0
//   Ignarus(v0, m0, v1, nv, ll, colours, n)                  the same, and lights it: the first of colours by its normal nv[] and the light ll, the second is always there
//   ALifeApart(v0, m0, v1, rgb, n)                           the same as Anacoluthon, with one colour for all
//   SilverAndGold(v0, m0, v1, nv, ll, colours, clipvectors, n)   the same as Ignarus, and marks a point outside of the view with 0x8000 in its fourth number
//   TheModernThings(v0, m0, v1, clipvectors, n)              projects and marks it. The results stand one behind the other

/*
================
sceVu0RotCameraMatrix

Builds the view from the camera position and the rotated forward and up directions.
CameraDirection keeps the direction the camera faces.
================
*/
void sceVu0RotCameraMatrix(float (*m)[4], float *p, float *zd, float *yd, float *rot)
{
    sceVu0FMATRIX work;
    sceVu0FVECTOR vertical;
    sceVu0FVECTOR position;    // nothing reads it

    sceVu0UnitMatrix(work);
    sceVu0RotMatrixX(work, work, rot[0]);
    sceVu0RotMatrixY(work, work, rot[1]);
    sceVu0RotMatrixZ(work, work, rot[2]);
    sceVu0ApplyMatrix(CameraDirection, work, zd);
    sceVu0ApplyMatrix(vertical, work, yd);

    sceVu0CameraMatrix(m, p, CameraDirection, vertical);
}

/*
================
sceVu0RotCameraMatrix2

Builds the view from a camera that turns around the target at the given distance
================
*/
void sceVu0RotCameraMatrix2(float (*m)[4], float dist, float *target, float *rot)
{
    sceVu0FVECTOR p = { 0.0f };
    sceVu0FVECTOR zd = { 0.0f, 0.0f, 1.0f, 1.0f };
    sceVu0FVECTOR yd = { 0.0f, -1.0f, 0.0f, 1.0f };
    sceVu0FMATRIX work;
    sceVu0FVECTOR direction;
    sceVu0FVECTOR vertical;
    sceVu0FVECTOR position;

    p[2] = -dist;

    sceVu0UnitMatrix(work);
    sceVu0RotMatrixX(work, work, rot[0]);
    sceVu0RotMatrixY(work, work, rot[1]);
    sceVu0RotMatrixZ(work, work, rot[2]);
    sceVu0ApplyMatrix(direction, work, zd);
    sceVu0ApplyMatrix(vertical, work, yd);

    sceVu0ApplyMatrix(position, work, p);
    position[0] += target[0];
    position[1] += target[1];
    position[2] += target[2];
    sceVu0CameraMatrix(m, position, direction, vertical);
}
