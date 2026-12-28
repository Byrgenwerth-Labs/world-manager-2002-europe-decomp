// mathfunc.c -- Sony's sample functions for vectors and matrices, in C for the main processor

#include "common.h"

/*
================
sceSamp0ApplyMatrix

The vector `v1` moved, turned and scaled by the matrix `m0`
================
*/
void sceSamp0ApplyMatrix(float *v0, float (*m0)[4], float *v1)
{
    sceSamp0FVECTOR v;

    v[0] = v1[0] * m0[0][0] + v1[1] * m0[0][1] + v1[2] * m0[0][2] + v1[3] * m0[0][3];
    v[1] = v1[0] * m0[1][0] + v1[1] * m0[1][1] + v1[2] * m0[1][2] + v1[3] * m0[1][3];
    v[2] = v1[0] * m0[2][0] + v1[1] * m0[2][1] + v1[2] * m0[2][2] + v1[3] * m0[2][3];
    v[3] = v1[0] * m0[3][0] + v1[1] * m0[3][1] + v1[2] * m0[3][2] + v1[3] * m0[3][3];
    sceSamp0CopyVector(v0, v);
}

/*
================
sceSamp0MulMatrix

The product of `m1` and `m2`: as a transformation, `m2` first and `m1` behind it
================
*/
void sceSamp0MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4])
{
    int i, j;
    sceSamp0FMATRIX m;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m[i][j] = m1[i][0] * m2[0][j] + m1[i][1] * m2[1][j] + m1[i][2] * m2[2][j] + m1[i][3] * m2[3][j];
        }
    }
    sceSamp0CopyMatrix(m0, m);
}

/*
================
sceSamp0OuterProduct

The cross product of `v1` and `v2`, a vector that stands upright on both
================
*/
void sceSamp0OuterProduct(float *v0, float *v1, float *v2)
{
    v0[0] = v1[1] * v2[2] - v1[2] * v2[1];
    v0[1] = v1[2] * v2[0] - v1[0] * v2[2];
    v0[2] = v1[0] * v2[1] - v1[1] * v2[0];
    v0[3] = 0.0f;
}

/*
================
sceSamp0InnerProduct

The dot product of the first three parts of `v0` and `v1`
================
*/
float sceSamp0InnerProduct(float *v0, float *v1)
{
    return v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
}

/*
================
sceSamp0Normalize

The vector `v1` with the length 1. A vector without a length leaves `v0` as it is.
================
*/
void sceSamp0Normalize(float *v0, float *v1)
{
    float norm;
    float dnorm;

    norm = sqrt(v1[0] * v1[0] + v1[1] * v1[1] + v1[2] * v1[2]);
    if (norm > 0.0f) {
        dnorm = 1.0 / norm;
        v0[0] = v1[0] * dnorm;
        v0[1] = v1[1] * dnorm;
        v0[2] = v1[2] * dnorm;
        v0[3] = v1[3];
    }
}

/*
================
sceSamp0TransposeMatrix

The matrix `m1` with its rows and columns exchanged
================
*/
void sceSamp0TransposeMatrix(float (*m0)[4], float (*m1)[4])
{
    int i, j;
    sceSamp0FMATRIX t;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            t[i][j] = m1[j][i];
        }
    }
    sceSamp0CopyMatrix(m0, t);
}

/*
================
sceSamp0InversMatrix

The matrix that undoes `m1`, which may only turn and move, not scale
================
*/
void sceSamp0InversMatrix(float (*m0)[4], float (*m1)[4])
{
    int i, j;
    sceSamp0FMATRIX m;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m[i][j] = m1[j][i];
        }
    }

    m[0][3] = -(m1[0][3] * m[0][0] + m1[1][3] * m[0][1] + m1[2][3] * m[0][2]);
    m[1][3] = -(m1[0][3] * m[1][0] + m1[1][3] * m[1][1] + m1[2][3] * m[1][2]);
    m[2][3] = -(m1[0][3] * m[2][0] + m1[1][3] * m[2][1] + m1[2][3] * m[2][2]);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceSamp0CopyMatrix(m0, m);
}

/*
================
sceSamp0AddVector
================
*/
void sceSamp0AddVector(float *v0, float *v1, float *v2)
{
    v0[0] = v1[0] + v2[0];
    v0[1] = v1[1] + v2[1];
    v0[2] = v1[2] + v2[2];
    v0[3] = v1[3] + v2[3];
}

/*
================
sceSamp0SubVector
================
*/
void sceSamp0SubVector(float *v0, float *v1, float *v2)
{
    v0[0] = v1[0] - v2[0];
    v0[1] = v1[1] - v2[1];
    v0[2] = v1[2] - v2[2];
    v0[3] = v1[3] - v2[3];
}

/*
================
sceSamp0MulVector

Each part of `v1` times the same part of `v2`
================
*/
void sceSamp0MulVector(float *v0, float *v1, float *v2)
{
    v0[0] = v1[0] * v2[0];
    v0[1] = v1[1] * v2[1];
    v0[2] = v1[2] * v2[2];
    v0[3] = v1[3] * v2[3];
}

/*
================
sceSamp0ScaleVector
================
*/
void sceSamp0ScaleVector(float *v0, float *v1, float t)
{
    v0[0] = v1[0] * t;
    v0[1] = v1[1] * t;
    v0[2] = v1[2] * t;
    v0[3] = v1[3] * t;
}

/*
================
sceSamp0TransMatrix

The matrix `m1`, moved by the vector `tv`
================
*/
void sceSamp0TransMatrix(float (*m0)[4], float (*m1)[4], float *tv)
{
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m0[i][j] = m1[i][j];
        }
    }

    m0[0][3] = m1[0][3] + tv[0];
    m0[1][3] = m1[1][3] + tv[1];
    m0[2][3] = m1[2][3] + tv[2];
    m0[3][3] = m1[3][3] + tv[3];
}

/*
================
sceSamp0CopyVector
================
*/
void sceSamp0CopyVector(float *v0, float *v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
}

/*
================
sceSamp0CopyMatrix
================
*/
void sceSamp0CopyMatrix(float (*m0)[4], float (*m1)[4])
{
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m0[i][j] = m1[i][j];
        }
    }
}

/*
================
sceSamp0FTOI0Vector

The four parts of `v1` as whole numbers
================
*/
void sceSamp0FTOI0Vector(int *v0, float *v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
}

/*
================
sceSamp0ITOF0Vector

The four whole numbers of `v1` as `float`
================
*/
void sceSamp0ITOF0Vector(float *v0, int *v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
}

/*
================
sceSamp0UnitMatrix

The matrix that changes nothing
================
*/
void sceSamp0UnitMatrix(float (*m0)[4])
{
    int i, j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            m0[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
}

/*
================
sceSamp0RotMatrixZ

The matrix `m1`, turned around the z axis by `rz` in radians
================
*/
void sceSamp0RotMatrixZ(float (*m0)[4], float (*m1)[4], float rz)
{
    sceSamp0FMATRIX rot;

    sceSamp0UnitMatrix(rot);
    rot[0][0] = cosf(rz);
    rot[0][1] = -sinf(rz);
    rot[1][0] = sinf(rz);
    rot[1][1] = cosf(rz);
    sceSamp0MulMatrix(m0, rot, m1);
}

/*
================
sceSamp0RotMatrixX

The matrix `m1`, turned around the x axis by `rx` in radians
================
*/
void sceSamp0RotMatrixX(float (*m0)[4], float (*m1)[4], float rx)
{
    sceSamp0FMATRIX rot;

    sceSamp0UnitMatrix(rot);
    rot[1][1] = cosf(rx);
    rot[1][2] = -sinf(rx);
    rot[2][1] = sinf(rx);
    rot[2][2] = cosf(rx);
    sceSamp0MulMatrix(m0, rot, m1);
}

/*
================
sceSamp0RotMatrixY

The matrix `m1`, turned around the y axis by `ry` in radians
================
*/
void sceSamp0RotMatrixY(float (*m0)[4], float (*m1)[4], float ry)
{
    sceSamp0FMATRIX rot;

    sceSamp0UnitMatrix(rot);
    rot[0][0] = cosf(ry);
    rot[2][0] = sinf(ry);
    rot[0][2] = -sinf(ry);
    rot[2][2] = cosf(ry);
    sceSamp0MulMatrix(m0, rot, m1);
}

/*
================
sceSamp0RotMatrix

The matrix `m1`, turned around the z, the y and the x axis, in this order
================
*/
void sceSamp0RotMatrix(float (*m0)[4], float (*m1)[4], float *rot)
{
    sceSamp0RotMatrixZ(m0, m1, rot[2]);
    sceSamp0RotMatrixY(m0, m0, rot[1]);
    sceSamp0RotMatrixX(m0, m0, rot[0]);
}

/*
================
sceSamp0ClampVector

The vector `v1` with each part kept between `min` and `max`
================
*/
void sceSamp0ClampVector(float *v0, float *v1, float min, float max)
{
    sceSamp0FVECTOR vect;

    vect[0] = (v1[0] < min) ? min : (v1[0] > max) ? max : v1[0];
    vect[1] = (v1[1] < min) ? min : (v1[1] > max) ? max : v1[1];
    vect[2] = (v1[2] < min) ? min : (v1[2] > max) ? max : v1[2];
    vect[3] = (v1[3] < min) ? min : (v1[3] > max) ? max : v1[3];
    sceSamp0CopyVector(v0, vect);
}

/*
================
sceSamp0CameraMatrix

The matrix that turns the world to a camera that stands at `p` and looks along `zd`; `yd` points down in its picture
================
*/
void sceSamp0CameraMatrix(float (*m)[4], float *p, float *zd, float *yd)
{
    sceSamp0FMATRIX m0;
    sceSamp0FVECTOR xd;

    sceSamp0UnitMatrix(m0);
    sceSamp0OuterProduct(xd, yd, zd);
    sceSamp0Normalize(m0[0], xd);
    sceSamp0Normalize(m0[2], zd);
    sceSamp0OuterProduct(m0[1], m0[2], m0[0]);
    sceSamp0TransposeMatrix(m0, m0);
    sceSamp0TransMatrix(m0, m0, p);
    sceSamp0InversMatrix(m, m0);
}

/*
================
sceSamp0RotCameraMatrix

The same as sceSamp0CameraMatrix() for a camera that is turned around the origin by the three angles of `rot`
================
*/
void sceSamp0RotCameraMatrix(float (*m)[4], float *p, float *zd, float *yd, float *rot)
{
    sceSamp0FMATRIX work;
    sceSamp0FVECTOR direction, vertical, position;

    sceSamp0UnitMatrix(work);
    sceSamp0RotMatrixX(work, work, rot[0]);
    sceSamp0RotMatrixY(work, work, rot[1]);
    sceSamp0RotMatrixZ(work, work, rot[2]);
    sceSamp0ApplyMatrix(direction, work, zd);
    sceSamp0ApplyMatrix(vertical, work, yd);
    sceSamp0ApplyMatrix(position, work, p);
    sceSamp0CameraMatrix(m, position, direction, vertical);
}

/*
================
sceSamp0NormalLightMatrix

The matrix that gives for the normal of a surface how much light falls on it from the directions `l0`, `l1` and `l2`
================
*/
void sceSamp0NormalLightMatrix(float (*m)[4], float *l0, float *l1, float *l2)
{
    sceSamp0FVECTOR t;

    sceSamp0ScaleVector(t, l0, -1.0f);
    sceSamp0Normalize(m[0], t);
    sceSamp0ScaleVector(t, l1, -1.0f);
    sceSamp0Normalize(m[1], t);
    sceSamp0ScaleVector(t, l2, -1.0f);
    sceSamp0Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

/*
================
sceSamp0LightColorMatrix

The matrix with the colours of the three lights and `a`, the light that is everywhere
================
*/
void sceSamp0LightColorMatrix(float (*m)[4], float *c0, float *c1, float *c2, float *a)
{
    sceSamp0CopyVector(m[0], c0);
    sceSamp0CopyVector(m[1], c1);
    sceSamp0CopyVector(m[2], c2);
    sceSamp0CopyVector(m[3], a);
    sceSamp0TransposeMatrix(m, m);
}

/*
================
sceSamp0NormalColorVector

The colour that a surface of colour `c1` and normal `v0` has in the light of the two matrices, with parts from 0 to 255
================
*/
void sceSamp0NormalColorVector(int *c0, float (*local_light)[4], float (*light_color)[4], float *v0, float *c1)
{
    sceSamp0FVECTOR vect;

    sceSamp0ApplyMatrix(vect, local_light, v0);
    sceSamp0ClampVector(vect, vect, 0.0f, 1.0f);
    sceSamp0ApplyMatrix(vect, light_color, vect);
    sceSamp0MulVector(vect, c1, vect);
    sceSamp0ClampVector(vect, vect, 0.0f, 255.0f);
    sceSamp0FTOI0Vector(c0, vect);
}

/*
================
sceSamp0ViewScreenMatrix

The matrix that projects what the camera sees on the screen. `scrz` is the distance of the screen, `ax` and `ay` the shape of a pixel, `cx` and `cy`
the middle of the picture. What is `nearz` away gets the depth `zmax`, what is `farz` away `zmin`.
================
*/
void sceSamp0ViewScreenMatrix(float (*m)[4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    float az;
    float cz;
    sceSamp0FMATRIX mt;

    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

    sceSamp0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    sceSamp0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[0][3] = cx;
    mt[1][3] = cy;
    mt[2][3] = cz;
    sceSamp0MulMatrix(m, mt, m);
}

/*
================
sceSamp0RotTransPers

Where the point `v1` lies on the screen, in sixteenths of a pixel; with `mode` the depth is a whole number instead. The result is 1 divided by the
point's distance.
================
*/
float sceSamp0RotTransPers(int *v0, float (*m0)[4], float *v1, int mode)
{
    float divw;
    sceSamp0FVECTOR retv;

    sceSamp0ApplyMatrix(retv, m0, v1);
    divw = 1.0 / retv[3];
    retv[0] = retv[0] * divw;
    retv[1] = retv[1] * divw;
    retv[2] = retv[2] * divw;

    if (mode == 0) {
        v0[0] = retv[0] * 16.0;
        v0[1] = retv[1] * 16.0;
        v0[2] = retv[2] * 16.0;
        v0[3] = retv[3] * 16.0;
    } else {
        v0[0] = retv[0] * 16.0;
        v0[1] = retv[1] * 16.0;
        v0[2] = retv[2];
        v0[3] = retv[3];
    }
    return divw;
}

/*
================
sceSamp0DumpVector

Prints the text `s` and the vector as whole numbers
================
*/
void sceSamp0DumpVector(char *s, float *v)
{
    printf(s);
    printf("\t[%8d,%8d,%8d,%8d]\n\r", (int) v[0], (int) v[1], (int) v[2], (int) v[3]);
}

/*
================
sceSamp0DumpMatrix

Prints the text `s` and the matrix, each number times ten
================
*/
void sceSamp0DumpMatrix(char *s, float (*m)[4])
{
    puts(s);
    printf("\t[%8d,%8d,%8d,%8d]\n\r", (int) (m[0][0] * 10.0f), (int) (m[0][1] * 10.0f), (int) (m[0][2] * 10.0f), (int) (m[0][3] * 10.0f));
    printf("\t[%8d,%8d,%8d,%8d]\n\r", (int) (m[1][0] * 10.0f), (int) (m[1][1] * 10.0f), (int) (m[1][2] * 10.0f), (int) (m[1][3] * 10.0f));
    printf("\t[%8d,%8d,%8d,%8d]\n\r", (int) (m[2][0] * 10.0f), (int) (m[2][1] * 10.0f), (int) (m[2][2] * 10.0f), (int) (m[2][3] * 10.0f));
    printf("\t[%8d,%8d,%8d,%8d]\n\r", (int) (m[3][0] * 10.0f), (int) (m[3][1] * 10.0f), (int) (m[3][2] * 10.0f), (int) (m[3][3] * 10.0f));
}
