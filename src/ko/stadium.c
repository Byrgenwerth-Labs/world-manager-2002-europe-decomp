// stadium.c -- the pitch, stands, goals, corner flags, skid marks and flares

#include "common.h"

typedef union {
    u_long128 ul128;                                // 0x0
    u_long ul64[2];                                 // 0x0
    u_int ui32[4];                                  // 0x0
    sceVu0FVECTOR fvect;                            // 0x0
} QWdata;    // 0x10 bytes

static void StoreNetPoints(float *vertex, int num_tris);
static void BuildDMAChainForObject(ObjData *obj, int **ptr, short scissor, short tex_set, short aa, short stand_num, short net_points);
static void NewMatrixInDMAChain(int **ptr, float xscale, float yscale, float zscale, float yrot, float xtrans, float ztrans);
static void SetViewScreenClipMatrix(float (*m)[4], float (*mc)[4], float (*mcs)[4], float scrz,
        float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);
static int CalcXYZPadding(int vertexnum, int ntpg);
static int CalcUVPadding(int vertexnum, int ntpg);
static int CalcRGBPadding(int vertexnum, int ntpg);
static void NetWobbling(void);
static void PlaceSkidInternal(int x, int y, int Scale, int Angle);
static void InitFlareDisplay(void);

volatile sceDmaChan *dmaGif;
volatile sceDmaChan *dmaVif1;
NetWobbleT NetWobble;
static ObjData Obj[18];
static u_int *WorldData;
static u_int *PitchData;
sceVu0FMATRIX view_clip;
sceGsLoadImage pTex;
static int NumKValues;
KValueInfoT KValueInfo[128];
static int NumTexAnims;
TexAnimInfoT TexAnimInfo[32];
static int NumScissorFlags;
ScissorFlagInfoT ScissorFlagInfo[300];
static int NumUAnims;
UAnimInfoT UAnimInfo[256];
static int NumNetPoints;
NetPointsT NetPoints[20];
sceVu0FMATRIX *pVU1_DMA_WorldScreenMatrix;
sceVu0FMATRIX *pVU1_DMA_WorldClipMatrix;
sceVu0FMATRIX *pVU1_DMA_ClipScreenMatrix;
QWdata *DMABase;
static u_int *FlaresAndPieces;
static float *SkidWorldPtrs[64];
static int NextSkid;
static byte *PreloadedStadTextures;
static byte *PreloadedGrassTextures;
static byte *PreloadedFlareTextures;
static byte *PreloadedNetTexture;
static byte *PreloadedCrowdTextures;
static int NumFlares;
static FlarePosnT FlarePosns[32];

static const TexInfoT SkidInfo;
static const TexInfoT FlareInfo;
static const TexInfoT CrowdAnimInfo[1][8];

/*
================
StoreNetPoints

Saves one group of net triangles at rest and marks the points that can move when the ball hits the net
================
*/
static void StoreNetPoints(float *vertex, int num_tris)
{
    NetPointsT *a;
    int i;
    float *c;

    if (NumNetPoints >= 20) {
        printf("Run out of net points!\n");
        exit(0);
    }

    a = &NetPoints[NumNetPoints++];
    a->Ptr = (float *) (((u_int) vertex & 0x0FFFFFFF) | 0x20000000);
    a->NumNetPoints = num_tris * 3;
    memcpy(a->OriginalNetPoints, vertex, a->NumNetPoints * sizeof(a->OriginalNetPoints[0]));

    c = a->OriginalNetPoints[0];
    for (i = 0; i < a->NumNetPoints; i++, c += 3) {
        if (c[0] < -7600.0 && c[1] > 7600.0 && (c[2] > 7600.0 || c[2] < -7600.0)) {
            a->BoingFactor[i] = 0.0f;
        } else if (c[0] > -400.0) {
            a->BoingFactor[i] = 0.0f;
        } else {
            a->BoingFactor[i] = 1.0f;
        }
    }
}

/*
================
BuildDMAChainForObject

Appends the VU1 drawing commands for one model to the DMA chain and advances *ptr past them.
Registers any animated textures, mipmap k values, scissor flags and moving net points along the way.
================
*/
static void BuildDMAChainForObject(ObjData *obj, int **ptr, short scissor, short tex_set, short aa,
        short stand_num, short net_points)
{
    int num;
    int j;
    int k;
    float *vertex;
    float *texUVorRGB;
    u_int *clamp;
    int nxyzs;
    int nuvs;
    int nrgbs;
    int drawprim;
    int tex_addr;
    int tex_w;
    int clut_base;
    int log_of_tex_w;
    int log_of_tex_h;    // our name
    int animate_us;
    int u;
    int store_net_points;

    if (tex_set == 0) {
        tex_addr = 0x1EE8;
        tex_w = 1024;
        clut_base = 0x1E00;
        log_of_tex_w = 10;
        log_of_tex_h = 10;
    } else {
        tex_addr = 0x302C;
        tex_w = 512;
        clut_base = 0x1E80;
        log_of_tex_w = 9;
        log_of_tex_h = 10;
    }

    for (num = 0; num < obj->blockNum; num++) {
        vertex = obj->vertexData[num];
        texUVorRGB = obj->uvorrgbData[num];
        clamp = (u_int *) obj->pTileData[num];

        store_net_points = 0;

        if (obj->blockInfo[num].paltype == -1) {
            drawprim = SCE_GS_SET_PRIM(0, 0, 0, 0, 0, 1, 0, 0, 0);
        } else if (obj->blockInfo[num].paltype > 0) {
            drawprim = SCE_GS_SET_PRIM(0, 0, 1, 0, 1, 0, 0, 0, 0);
            if (net_points) {
                store_net_points = 1;
            }
        } else {
            if (aa) {
                drawprim = SCE_GS_SET_PRIM(0, 0, 1, 0, 0, 1, 0, 0, 0);
            } else {
                drawprim = SCE_GS_SET_PRIM(0, 0, 1, 0, 0, 0, 0, 0, 0);
            }
        }

        // Send CLAMP_1, TEX0_1 and TEX1_1 for this block before its triangle chunks.
        ((sceDmaTag *) *ptr)->id = 0x10;
        ((sceDmaTag *) *ptr)->qwc = 5;
        ((sceDmaTag *) *ptr)->next = NULL;
        *ptr += 4;

        *(*ptr)++ = SCE_VIF1_SET_NOP(0);
        *(*ptr)++ = SCE_VIF1_SET_NOP(0);
        *(*ptr)++ = 0x11000000;    // FLUSH
        *(*ptr)++ = SCE_VIF1_SET_DIRECT(4, 0);

        *(u_long *) *ptr = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 3);
        *ptr += 2;
        *(u_long *) *ptr = 0x0E68;    // CLAMP_1, TEX0_1, A+D
        *ptr += 2;

        animate_us = 0;

        if (obj->blockInfo[num].animation) {
            if (obj->blockInfo[num].animation == 4) {
                animate_us = 1;
            } else {
                if (NumTexAnims >= 32) {
                    printf("Run out of texture animations!\n");
                    exit(0);
                }
                TexAnimInfo[NumTexAnims].Ptr = (u_long *) (((u_int) *ptr & 0x0FFFFFFF) | 0x20000000);
                TexAnimInfo[NumTexAnims].AnimNumber = obj->blockInfo[num].animation - 1;
                NumTexAnims++;
            }
        }

        *(u_long *) *ptr = SCE_GS_SET_CLAMP(3, 3, clamp[0], clamp[1], clamp[2], clamp[3]);
        *ptr += 4;

        if (obj->blockInfo[num].paltype == 1) {
            *(u_long *) *ptr = SCE_GS_SET_TEX0(tex_addr, tex_w >> 6, SCE_GS_PSMT8, log_of_tex_w, log_of_tex_h, 1, 0,
                    clut_base + obj->blockInfo[num].palpos, SCE_GS_PSMCT32, 0, 0, 1);
        } else {
            *(u_long *) *ptr = SCE_GS_SET_TEX0(tex_addr, tex_w >> 6, SCE_GS_PSMT8, log_of_tex_w, log_of_tex_h, 1, 0,
                    clut_base + obj->blockInfo[num].palpos, SCE_GS_PSMCT16, 0, 0, 1);
        }
        *ptr += 4;

        if (NumKValues >= 128) {
            printf("Run out of k values!\n");
            exit(0);
        }
        KValueInfo[NumKValues].Ptr = (u_long *) (((u_int) *ptr & 0x0FFFFFFF) | 0x20000000);
        KValueInfo[NumKValues].KValue = obj->blockInfo[num].k_value;
        NumKValues++;

        *ptr += 2;
        *(u_long *) *ptr = SCE_GS_TEX1_1;
        *ptr += 2;

        for (j = 0; j < obj->blockInfo[num].vertexNum / 3; j += 28) {
            if (j + 28 > obj->blockInfo[num].vertexNum / 3) {
                k = obj->blockInfo[num].vertexNum / 3 % 28;
            } else {
                k = 28;
            }

            ((sceDmaTag *) *ptr)->id = 0x10;
            ((sceDmaTag *) *ptr)->qwc = 4;
            ((sceDmaTag *) *ptr)->next = NULL;
            *ptr += 4;

            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = 0x01000404;    // STCYCL 4, 4
            *(*ptr)++ = 0x6C028000;    // UNPACK two GIF tags to the start of the VU1 buffer

            if (scissor == 1) {
                *(u_long *) *ptr = SCE_GIF_SET_TAG(11, 1, 1, drawprim | 5, 0, 3);
            } else {
                *(u_long *) *ptr = 0;
                if (scissor == 2) {
                    if (NumScissorFlags >= 300) {
                        printf("Run out of scissor flags!\n");
                        exit(0);
                    }
                    ScissorFlagInfo[NumScissorFlags].Ptr = (u_long *) (((u_int) *ptr & 0x0FFFFFFF) | 0x20000000);
                    ScissorFlagInfo[NumScissorFlags].GifTag = SCE_GIF_SET_TAG(11, 1, 1, drawprim | 5, 0, 3);
                    ScissorFlagInfo[NumScissorFlags].StandNum = stand_num;
                    NumScissorFlags++;
                }
            }
            *ptr += 2;

            *(u_long *) *ptr = 0x512;    // ST, RGBAQ, XYZ2
            *ptr += 2;

            *(u_long *) *ptr = SCE_GIF_SET_TAG(k * 3, 1, 1, drawprim | 3, 0, 3);
            *ptr += 2;

            *(u_long *) *ptr = 0x512;    // ST, RGBAQ, XYZ2
            *ptr += 2;

            nxyzs = (k * 3 + 3) & 0xFFFC;
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = 0x68008002 | (nxyzs << 16);

            ((sceDmaTag *) *ptr)->id = 0x30;
            ((sceDmaTag *) *ptr)->qwc = (nxyzs * 3) / 4;
            ((sceDmaTag *) *ptr)->next = (sceDmaTag *) vertex;
            *ptr += 4;

            if (store_net_points) {
                StoreNetPoints(vertex, k);
            }

            if (obj->blockInfo[num].paltype == -1) {
                ((sceDmaTag *) *ptr)->id = 0x10;
                ((sceDmaTag *) *ptr)->next = NULL;
                ((sceDmaTag *) *ptr)->qwc = 1;
                *ptr += 4;

                nrgbs = (k + 7) & 0xFFF8;
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = 0x01000404;    // STCYCL 4, 4
                *(*ptr)++ = 0x6F008056 | (nrgbs << 16);

                ((sceDmaTag *) *ptr)->id = 0x30;
                ((sceDmaTag *) *ptr)->qwc = nrgbs / 8;
                ((sceDmaTag *) *ptr)->next = (sceDmaTag *) texUVorRGB;
                *ptr += 4;
            } else {
                ((sceDmaTag *) *ptr)->id = 0x10;
                ((sceDmaTag *) *ptr)->next = NULL;
                ((sceDmaTag *) *ptr)->qwc = 1;
                *ptr += 4;

                nuvs = (k * 3 + 1) & 0xFFFE;
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = 0x01000404;    // STCYCL 4, 4
                *(*ptr)++ = 0x64008056 | (nuvs << 16);

                ((sceDmaTag *) *ptr)->id = 0x30;
                ((sceDmaTag *) *ptr)->qwc = nuvs / 2;
                ((sceDmaTag *) *ptr)->next = (sceDmaTag *) texUVorRGB;
                *ptr += 4;

                if (animate_us) {
                    for (u = 0; u < k * 3; u++) {
                        if (NumUAnims >= 256) {
                            printf("Run out of U animations!\n");
                            exit(0);
                        }
                        UAnimInfo[NumUAnims].Ptr = (float *) (((u_int) &texUVorRGB[u * 2 + 1] & 0x0FFFFFFF) | 0x20000000);
                        UAnimInfo[NumUAnims].OriginalUValue = texUVorRGB[u * 2 + 1];
                        NumUAnims++;
                    }
                }
            }

            ((sceDmaTag *) *ptr)->id = 0x10;
            ((sceDmaTag *) *ptr)->next = NULL;
            ((sceDmaTag *) *ptr)->qwc = 1;
            *ptr += 4;

            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = 0x17000000;    // MSCNT

            vertex = (float *) (((u_int) (vertex + 28 * 3 * 3) + 15) & ~15);

            if (obj->blockInfo[num].paltype == -1) {
                texUVorRGB = (float *) (((u_int) (texUVorRGB + ((28 + 7) / 8) * 4) + 15) & ~15);
            } else {
                texUVorRGB = (float *) (((u_int) (texUVorRGB + 28 * 3 * 2) + 15) & ~15);
            }
        }
    }
}

/*
================
NewMatrixInDMAChain

Adds a transform for the next object and advances *ptr past it. The rotation is in radians about the vertical axis.
================
*/
static void NewMatrixInDMAChain(int **ptr, float xscale, float yscale, float zscale, float yrot, float xtrans, float ztrans)
{
    sceVu0FVECTOR goals_trans;
    sceVu0FVECTOR goals_rot;

    ((sceDmaTag *) *ptr)->id = 0x10;
    ((sceDmaTag *) *ptr)->qwc = 5;
    ((sceDmaTag *) *ptr)->next = NULL;
    *ptr += 4;

    *(*ptr)++ = SCE_VIF1_SET_NOP(0);
    *(*ptr)++ = SCE_VIF1_SET_NOP(0);
    *(*ptr)++ = 0x10000000;    // FLUSHE
    *(*ptr)++ = 0x6C040000;    // UNPACK the four rows at the start of VU1 memory

    sceVu0UnitMatrix((sceVu0FVECTOR *) *ptr);
    ((sceVu0FVECTOR *) *ptr)[0][0] = xscale;
    ((sceVu0FVECTOR *) *ptr)[1][1] = yscale;
    ((sceVu0FVECTOR *) *ptr)[2][2] = zscale;

    goals_rot[0] = 0.0f;
    goals_rot[1] = yrot;
    goals_rot[2] = 0.0f;
    goals_rot[3] = 0.0f;
    sceVu0RotMatrix((sceVu0FVECTOR *) *ptr, (sceVu0FVECTOR *) *ptr, goals_rot);

    goals_trans[0] = xtrans;
    goals_trans[1] = 0.0f;
    goals_trans[2] = ztrans;
    goals_trans[3] = 0.0f;
    sceVu0TransMatrix((sceVu0FVECTOR *) *ptr, (sceVu0FVECTOR *) *ptr, goals_trans);
    *ptr += 16;
}

/*
================
GetThatDMAChainBuilt

Rebuilds the drawing commands for the pitch and stadium. Both goals share one model, as do the four corner flags.
================
*/
void GetThatDMAChainBuilt(ObjData *obj)
{
    int *ptr;
    int queremos_que_mueras;
    int hay_que_comer_dos_tomates;
    int i;

    if (DMABase) {
        FreeMemory((void **) &DMABase);
    }

    if (NumUAnims) {
        // Start each animation at the original place in the texture.
        for (i = 0; i < NumUAnims; i++) {
            *UAnimInfo[i].Ptr = UAnimInfo[i].OriginalUValue;
        }
    }

    queremos_que_mueras = Gfxlib_GetMemorySize(5);
    AllocateMemory((void **) &DMABase, queremos_que_mueras, MEMORY_MANUAL_FREE);
    ptr = (int *) DMABase;

    NumKValues = 0;
    NumTexAnims = 0;
    NumScissorFlags = 0;
    NumUAnims = 0;
    NumNetPoints = 0;

    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_ConstData;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndConstData - VU1_DMA_ConstData;
    ptr += 4;

    // Set up the stadium texture and draw the ground with depth writes off.
    ((sceDmaTag *) ptr)->id = 0x10;
    ((sceDmaTag *) ptr)->qwc = 10;
    ((sceDmaTag *) ptr)->next = NULL;
    ptr += 4;

    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = 0x10000000;    // FLUSHE
    *ptr++ = SCE_VIF1_SET_DIRECT(9, 0);
    *(u_long *) ptr = SCE_GIF_SET_TAG(8, 1, 1, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), 0, 1);
    ptr += 2;
    *(u_long *) ptr = SCE_GIF_PACKED_AD;
    ptr += 2;
    *(u_long *) ptr = 0;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_TEXFLUSH;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_SET_TEX0(0x1EE8, 16, SCE_GS_PSMT8, 10, 10, 1, 0, 0x1E00, SCE_GS_PSMCT16, 0, 0, 0);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_TEX0_1;
    ptr += 2;

    // MIPTBP1 holds the addresses and widths of the three smaller textures loaded by ReinitStadiumDrawing.
    *(u_long *) ptr = 0x00AFF812F2822BE8UL;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_MIPTBP1_1;
    ptr += 2;

    *(u_long *) ptr = SCE_GS_SET_ZBUF(0xA0, SCE_GS_PSMZ32, 1);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_ZBUF_1;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_TEST_1;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_ALPHA_1;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_SET_TEXA(0, 0, 128);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_TEXA;
    ptr += 2;
    *(u_long *) ptr = 0;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_FBA_1;
    ptr += 2;

    NewMatrixInDMAChain(&ptr, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);

    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;

    ((sceDmaTag *) ptr)->id = 0x10;
    ((sceDmaTag *) ptr)->qwc = 3;
    ((sceDmaTag *) ptr)->next = NULL;
    ptr += 4;
    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = 0x11000000;    // FLUSH
    *ptr++ = SCE_VIF1_SET_DIRECT(2, 0);
    *(u_long *) ptr = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), 0, 1);
    ptr += 2;
    *(u_long *) ptr = SCE_GIF_PACKED_AD;
    ptr += 2;

    // The practice pitch uses the stadium's mipmaps. The match pitch has its own grass texture.
    if (PracticeGroundsFlag) {
        *(u_long *) ptr = 0x00AFF812F2822BE8UL;
    } else {
        *(u_long *) ptr = 0x00B6BC0B66C1352CUL;
    }
    ptr += 2;
    *(u_long *) ptr = SCE_GS_MIPTBP1_1;
    ptr += 2;

    if (PracticeGroundsFlag) {
        BuildDMAChainForObject(&obj[1], &ptr, 1, 0, 0, -1, 0);
        BuildDMAChainForObject(&obj[10], &ptr, 1, 0, 1, -1, 0);
    } else {
        BuildDMAChainForObject(&obj[11], &ptr, 1, 1, 0, -1, 0);
        BuildDMAChainForObject(&obj[12], &ptr, 1, 1, 0, -1, 0);
        BuildDMAChainForObject(&obj[13], &ptr, 1, 1, 0, -1, 0);
        if (GrassCondition > 0) {
            BuildDMAChainForObject(&obj[14], &ptr, 1, 1, 0, -1, 0);
        }
    }

    if (!PracticeGroundsFlag) {
        BuildDMAChainForObject(&obj[17], &ptr, 1, 1, 0, -1, 0);
    }

    // Switch back to the stadium mipmaps and write depths for the remaining objects.
    ((sceDmaTag *) ptr)->id = 0x10;
    ((sceDmaTag *) ptr)->qwc = 5;
    ((sceDmaTag *) ptr)->next = NULL;
    ptr += 4;

    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = 0x10000000;
    *ptr++ = SCE_VIF1_SET_DIRECT(4, 0);
    *(u_long *) ptr = SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), 0, 1);
    ptr += 2;
    *(u_long *) ptr = SCE_GIF_PACKED_AD;
    ptr += 2;
    *(u_long *) ptr = 0x00AFF812F2822BE8UL;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_MIPTBP1_1;
    ptr += 2;

    *(u_long *) ptr = SCE_GS_SET_ZBUF(0xA0, SCE_GS_PSMZ24, 0);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_ZBUF_1;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 3);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_TEST_1;
    ptr += 2;

    if (PracticeGroundsFlag) {
        BuildDMAChainForObject(&obj[8], &ptr, 1, 0, 1, -1, 0);
        if (PS22001ScannerQWatch != 1) {
            BuildDMAChainForObject(&obj[9], &ptr, 1, 0, 1, -1, 0);
        }
        BuildDMAChainForObject(&obj[4], &ptr, 2, 0, 1, -1, 0);
        if (PS22001ScannerQWatch != 1) {
            BuildDMAChainForObject(&obj[7], &ptr, 2, 0, 1, -1, 0);
        }
        BuildDMAChainForObject(&obj[3], &ptr, 2, 0, 1, -1, 0);
        if (PS22001ScannerQWatch != 1) {
            BuildDMAChainForObject(&obj[6], &ptr, 2, 0, 1, -1, 0);
        }
        BuildDMAChainForObject(&obj[2], &ptr, 2, 0, 1, -1, 0);
        if (PS22001ScannerQWatch != 1) {
            BuildDMAChainForObject(&obj[5], &ptr, 2, 0, 1, -1, 0);
        }
    }
    BuildDMAChainForObject(&obj[0], &ptr, 2, 0, 1, 0, 0);

    // The two goals face each other and share the same net points.
    NewMatrixInDMAChain(&ptr, 0.028f, 0.0448f, ((GOALPOST_RIGHT - GOALPOST_LEFT) / 2) / 1000.0f,
            1.5707964f, 0.0f, (GOALLINE_BOTTOM - CENTRELINE_Y) * 8);
    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;
    BuildDMAChainForObject(&obj[15], &ptr, 1, 0, 1, -1, 1);

    NewMatrixInDMAChain(&ptr, 0.028f, 0.0448f, ((GOALPOST_RIGHT - GOALPOST_LEFT) / 2) / 1000.0f,
            -1.5707964f, 0.0f, (GOALLINE_TOP - CENTRELINE_Y) * 8);
    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;
    BuildDMAChainForObject(&obj[15], &ptr, 1, 0, 1, -1, 0);

    // Use the same flag at each corner, a quarter turn apart.
    NewMatrixInDMAChain(&ptr, 0.0448f, 0.0448f, 0.0448f, 0.7853982f,
            (TOUCHLINE_LEFT - CENTRELINE_X) * 8, (GOALLINE_TOP - CENTRELINE_Y) * 8);
    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;
    BuildDMAChainForObject(&obj[16], &ptr, 1, 0, 1, -1, 0);

    NewMatrixInDMAChain(&ptr, 0.0448f, 0.0448f, 0.0448f, -0.7853982f,
            (TOUCHLINE_LEFT - CENTRELINE_X) * 8, (GOALLINE_BOTTOM - CENTRELINE_Y) * 8);
    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;
    BuildDMAChainForObject(&obj[16], &ptr, 1, 0, 1, -1, 0);

    NewMatrixInDMAChain(&ptr, 0.0448f, 0.0448f, 0.0448f, 2.3561945f,
            (TOUCHLINE_RIGHT - CENTRELINE_X) * 8, (GOALLINE_TOP - CENTRELINE_Y) * 8);
    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;
    BuildDMAChainForObject(&obj[16], &ptr, 1, 0, 1, -1, 0);

    NewMatrixInDMAChain(&ptr, 0.0448f, 0.0448f, 0.0448f, -2.3561945f,
            (TOUCHLINE_RIGHT - CENTRELINE_X) * 8, (GOALLINE_BOTTOM - CENTRELINE_Y) * 8);
    ((sceDmaTag *) ptr)->id = 0x30;
    ((sceDmaTag *) ptr)->next = (sceDmaTag *) VU1_DMA_RedoProgram;
    ((sceDmaTag *) ptr)->qwc = VU1_DMA_EndRedoProgram - VU1_DMA_RedoProgram;
    ptr += 4;
    BuildDMAChainForObject(&obj[16], &ptr, 1, 0, 1, -1, 0);

    ((sceDmaTag *) ptr)->id = 0x10;
    ((sceDmaTag *) ptr)->qwc = 3;
    ((sceDmaTag *) ptr)->next = NULL;
    ptr += 4;

    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = SCE_VIF1_SET_NOP(0);
    *ptr++ = 0x10000000;
    *ptr++ = SCE_VIF1_SET_DIRECT(2, 0);
    *(u_long *) ptr = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(4, 0, 1, 0, 0, 0, 0, 0, 0), 0, 1);
    ptr += 2;
    *(u_long *) ptr = SCE_GIF_PACKED_AD;
    ptr += 2;
    *(u_long *) ptr = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 3);
    ptr += 2;
    *(u_long *) ptr = SCE_GS_TEST_1;
    ptr += 2;

    ((sceDmaTag *) ptr)->id = 0x70;
    ((sceDmaTag *) ptr)->next = NULL;
    ((sceDmaTag *) ptr)->qwc = 0;
    ptr += 4;

    hay_que_comer_dos_tomates = (u_int) ptr - (u_int) DMABase;
    if (hay_que_comer_dos_tomates >= queremos_que_mueras) {
        printf("Memory allocated for DMA chain %d bytes.\n", queremos_que_mueras);
        printf("Required memory for DMA chain %d bytes.\n", hay_que_comer_dos_tomates);
        printf("Yo creo que esto es malo. El programa termina.\n");
        exit(0);
    }

    SetMemType((void **) &DMABase, MEMORY_MANUAL_NO_MOVE);
    ResizeMemory((void **) &DMABase, hay_que_comer_dos_tomates);
}

/*
================
SetViewScreenClipMatrix

Builds the camera projection in m. For triangles that cross the edge of the view, mc projects into clip space
and mcs takes the clipped vertices to the screen.
================
*/
static void SetViewScreenClipMatrix(float (*m)[4], float (*mc)[4], float (*mcs)[4], float scrz,
        float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    static sceVu0FVECTOR clip_volume = { 2047.0f, 2047.0f, 16.0f, 16777215.0f };
    float az;
    float cz;
    float gsx;
    float gsy;
    sceVu0FMATRIX mt;

    gsx = nearz * clip_volume[0] / scrz;
    gsy = nearz * clip_volume[1] / scrz;

    // Map the near plane to zmax and the far plane to zmin.
    cz = -zmax * nearz + zmin * farz;
    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    cz /= -nearz + farz;

    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[2][2] = az;
    mt[1][1] = ay;
    mt[3][2] = cz;
    mt[3][0] = cx;
    mt[3][1] = cy;
    sceVu0MulMatrix(m, mt, m);

    sceVu0UnitMatrix(mc);
    mc[0][0] = (nearz + nearz) / (gsx + gsx);
    mc[2][2] = (farz + nearz) / (farz - nearz);
    mc[3][2] = farz * nearz * -2.0f / (farz - nearz);
    mc[3][3] = 0.0f;
    mc[2][3] = 1.0f;
    mc[1][1] = (nearz + nearz) / (gsy + gsy);

    sceVu0UnitMatrix(mcs);
    mcs[0][0] = scrz * ax * gsx / nearz;
    mcs[1][1] = scrz * ay * gsy / nearz;
    mcs[2][2] = (-zmax + zmin) * 0.5f;
    mcs[3][2] = (zmax + zmin) * 0.5f;
    mcs[3][0] = cx;
    mcs[3][1] = cy;
    mcs[3][3] = 1.0f;
}

/*
================
ViewScreenMatrices

Sets the stadium projection and clipping matrices from camera_lens. The lens argument is ignored.
================
*/
void ViewScreenMatrices(float lens)
{
    SetViewScreenClipMatrix(view_screen, view_clip, *pVU1_DMA_ClipScreenMatrix, camera_lens, 1.0f, 0.5f,
            2048.0f, 2048.0f, 1.0f, 2147483648.0f, 0.1f, 34576.0f);
}

/*
================
InitChannels

Sets up the GIF and VIF1 channels to send the drawing data without the DMA tags
================
*/
void InitChannels(void)
{
    dmaGif = sceDmaGetChan(SCE_DMA_GIF);
    dmaGif->chcr.TTE = 0;
    dmaVif1 = sceDmaGetChan(SCE_DMA_VIF1);
    dmaVif1->chcr.TTE = 0;
}

/*
================
InitStadiumDrawing

Loads the models and textures for the stadium or practice ground. Call ReinitStadiumDrawing before drawing the first frame.
================
*/
void InitStadiumDrawing(void)
{
    char fname[64];
    u_int *data;    // our name

    NumFlares = 0;
    printf("PracticeGroundsFlag=%d\n", PracticeGroundsFlag);

    if (PracticeGroundsFlag) {
        LoadObj(&Obj[0], "\\STAD\\MODELS\\STADS\\PRACTICE\\FENCING.PS2;1", 28);
        LoadObj(&Obj[1], "\\STAD\\MODELS\\STADS\\PRACTICE\\GRASS.PS2;1", 28);
        LoadObj(&Obj[8], "\\STAD\\MODELS\\STADS\\PRACTICE\\SHADOWS.PS2;1", 28);
        LoadObj(&Obj[9], "\\STAD\\MODELS\\STADS\\PRACTICE\\SHADOWS1.PS2;1", 28);
        LoadObj(&Obj[2], "\\STAD\\MODELS\\STADS\\PRACTICE\\TREE1.PS2;1", 28);
        LoadObj(&Obj[3], "\\STAD\\MODELS\\STADS\\PRACTICE\\TREE2.PS2;1", 28);
        LoadObj(&Obj[4], "\\STAD\\MODELS\\STADS\\PRACTICE\\TREE3.PS2;1", 28);
        LoadObj(&Obj[5], "\\STAD\\MODELS\\STADS\\PRACTICE\\TREE4.PS2;1", 28);
        LoadObj(&Obj[6], "\\STAD\\MODELS\\STADS\\PRACTICE\\TREE5.PS2;1", 28);
        LoadObj(&Obj[7], "\\STAD\\MODELS\\STADS\\PRACTICE\\TREE6.PS2;1", 28);
        LoadObj(&Obj[10], "\\STAD\\MODELS\\STADS\\PRACTICE\\LINES.PS2;1", 28);
    } else {
        LoadObj(&Obj[0], "\\STAD\\MODELS\\STADS\\LATEST.PS2;1", 28);
    }

    if (GrassCondition < 2) {
        sprintf(fname, "\\STAD\\MODELS\\PITCH1.PS2;1");
    } else {
        sprintf(fname, "\\STAD\\MODELS\\PITCH2.PS2;1");
    }
    ReadWholeFile(fname, (void **) &PitchData, MEMORY_MANUAL_NO_MOVE);

    data = CreateObj(&Obj[11], PitchData, 28);
    data = CreateObj(&Obj[12], data, 28);
    data = CreateObj(&Obj[13], data, 28);
    CreateObj(&Obj[14], data, 28);

    GoalPostStyle = 1;
    if (PracticeGroundsFlag) {
        sprintf(fname, "\\STAD\\MODELS\\WORLDPRA.PS2;1");
    } else {
        sprintf(fname, "\\STAD\\MODELS\\WORLD%d.PS2;1", GoalPostStyle + 1);
    }

    ReadWholeFile(fname, (void **) &WorldData, MEMORY_MANUAL_NO_MOVE);

    // The goal and the corner flag share a file.
    data = CreateObj(&Obj[15], WorldData, 28);
    CreateObj(&Obj[16], data, 28);
    CreateSkidObj(&Obj[17], 28);

    InitChannels();
    pVU1_DMA_WorldScreenMatrix = (sceVu0FMATRIX *) (((u_int) &VU1_DMA_WorldScreenMatrix & 0x0FFFFFFF) | 0x20000000);
    pVU1_DMA_WorldClipMatrix = (sceVu0FMATRIX *) (((u_int) &VU1_DMA_WorldClipMatrix & 0x0FFFFFFF) | 0x20000000);
    pVU1_DMA_ClipScreenMatrix = (sceVu0FMATRIX *) (((u_int) &VU1_DMA_ClipScreenMatrix & 0x0FFFFFFF) | 0x20000000);

    InitFlareDisplay();

    {
        char filename[80];
        char TheLang[80];

        switch (Language) {
        case 0:
            sprintf(TheLang, "ENG");
            break;
        case 1:
            sprintf(TheLang, "FRE");
            break;
        case 2:
            sprintf(TheLang, "GER");
            break;
        case 3:
            sprintf(TheLang, "ITA");
            break;
        case 4:
            sprintf(TheLang, "SPA");
            break;
        case 5:
            sprintf(TheLang, "POR");
            break;
        case 6:
            sprintf(TheLang, "CAT");
            break;
        default:
            sprintf(TheLang, "ENG");
            break;
        }

        if (PracticeGroundsFlag) {
            ReadWholeFile("\\STAD\\TEXS\\PRACTICE.DAT;1", (void **) &PreloadedStadTextures, MEMORY_MANUAL_FREE);
        } else if (TimeOfDay == 0) {
            sprintf(filename, "\\STAD\\TEXS\\%s_D.DAT;1", TheLang);
            ReadWholeFile(filename, (void **) &PreloadedStadTextures, MEMORY_MANUAL_FREE);
        } else {
            sprintf(filename, "\\STAD\\TEXS\\%s_N.DAT;1", TheLang);
            ReadWholeFile(filename, (void **) &PreloadedStadTextures, MEMORY_MANUAL_FREE);
        }
    }

    if (TimeOfDay == 0) {
        sprintf(fname, "\\STAD\\TEXS\\GRASS\\GR%d%dD.DAT;1", GrassCondition + 1, GrassPattern + 1);
    } else {
        sprintf(fname, "\\STAD\\TEXS\\GRASS\\GR%d%dN.DAT;1", GrassCondition + 1, GrassPattern + 1);
    }
    ReadWholeFile(fname, (void **) &PreloadedGrassTextures, MEMORY_MANUAL_FREE);
    ReadWholeFile("\\STAD\\TEXS\\FLARE.DAT;1", (void **) &PreloadedFlareTextures, MEMORY_MANUAL_FREE);

    sprintf(fname, "\\STAD\\TEXS\\NETS\\NET%d.DAT;1", 5);
    ReadWholeFile(fname, (void **) &PreloadedNetTexture, MEMORY_MANUAL_FREE);

    NetWobble.Damping = 0.0f;
    NumUAnims = 0;
}

/*
================
ReinitStadiumDrawing

Rebuilds the drawing commands for the stadium. Set load_textures to reload the stadium, grass and flare textures
and their palettes into graphics memory.
================
*/
void ReinitStadiumDrawing(int load_textures)
{
    byte *My_texture1;
    char fname[64];    // nothing reads it
    int strip;    // our name

    GetThatDMAChainBuilt(Obj);

    if (load_textures) {
        // Send the full-size stadium texture in four strips, then its three smaller mipmaps.
        My_texture1 = PreloadedStadTextures;
        for (strip = 0; strip < 4; strip++) {
            sceGsSetDefLoadImage(&pTex, 0x1EE8, 16, SCE_GS_PSMT8, 0, strip * 208, 1024, 208);
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&pTex, (u_long128 *) (My_texture1 + strip * 1024 * 208));
            sceGsSyncPath(0, 0);
        }

        My_texture1 += 1024 * 832;
        sceGsSetDefLoadImage(&pTex, 0x2BE8, 8, SCE_GS_PSMT8, 0, 0, 512, 416);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        My_texture1 += 512 * 416;
        sceGsSetDefLoadImage(&pTex, 0x2F28, 4, SCE_GS_PSMT8, 0, 0, 256, 208);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        My_texture1 += 256 * 208;
        sceGsSetDefLoadImage(&pTex, 0x2FF8, 2, SCE_GS_PSMT8, 0, 0, 128, 104);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        LoadTexmakePalFileBit(My_texture1 + 128 * 104, 64, 0x1E00);

        // The grass has its own mipmaps and palettes.
        My_texture1 = PreloadedGrassTextures;
        sceGsSetDefLoadImage(&pTex, 0x302C, 8, SCE_GS_PSMT8, 0, 0, 512, 640);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        My_texture1 += 512 * 640;
        sceGsSetDefLoadImage(&pTex, 0x352C, 4, SCE_GS_PSMT8, 0, 0, 256, 320);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        My_texture1 += 256 * 320;
        sceGsSetDefLoadImage(&pTex, 0x366C, 2, SCE_GS_PSMT8, 0, 0, 128, 160);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        My_texture1 += 128 * 160;
        sceGsSetDefLoadImage(&pTex, 0x36BC, 2, SCE_GS_PSMT8, 0, 0, 64, 80);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        LoadTexmakePalFileBit(My_texture1 + 64 * 80, 32, 0x1E80);

        My_texture1 = PreloadedFlareTextures;
        sceGsSetDefLoadImage(&pTex, 0x38E4, 2, SCE_GS_PSMT8, 0, 0, 128, 128);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&pTex, (u_long128 *) My_texture1);
        sceGsSyncPath(0, 0);

        LoadTexmakePalFileBit(My_texture1 + 128 * 128, 2, 0x1EE4);

        // Wait until the channel finishes sending the VU1 program.
        sceDmaSend(dmaVif1, VU1_DMA_Program);
        for (;;) {
            if (!dmaVif1->chcr.STR) {
                break;
            }
        }
    }
}

static const TexInfoT SkidInfo = { 0, 576, 64, 64, 22, 2 };

static const TexInfoT FlareInfo = { 0, 0, 128, 128, 0, 1 };

static const TexInfoT CrowdAnimInfo[1][8] = { { { 0 } } };

/*
================
CalcXYZPadding

Returns the space for the vertex positions in 32-bit words. Each group of ntpg triangles ends on a quadword boundary,
even if the last group is short.
================
*/
static int CalcXYZPadding(int vertexnum, int ntpg)
{
    int groups;    // our name
    int padding;

    groups = vertexnum / (ntpg * 3);
    if ((ntpg * 9) & 3) {
        padding = groups * (4 - ((ntpg * 9) & 3));
    } else {
        padding = 0;
    }

    if ((vertexnum * 3 % (ntpg * 9)) & 3) {
        return vertexnum * 3 + padding + (4 - ((vertexnum * 3 % (ntpg * 9)) & 3));
    }
    return vertexnum * 3 + padding;
}

/*
================
CalcUVPadding

Returns the space for texture coordinates in 32-bit words, including padding to a quadword after each group of ntpg triangles
================
*/
static int CalcUVPadding(int vertexnum, int ntpg)
{
    int groups;    // our name
    int padding;

    groups = vertexnum / (ntpg * 3);
    if ((ntpg * 6) & 3) {
        padding = groups * (4 - ((ntpg * 6) & 3));
    } else {
        padding = 0;
    }

    if ((vertexnum * 2 % (ntpg * 6)) & 3) {
        return vertexnum * 2 + padding + (4 - ((vertexnum * 2 % (ntpg * 6)) & 3));
    }
    return vertexnum * 2 + padding;
}

/*
================
CalcRGBPadding

Returns the space for triangle colours in 32-bit words. Each group of ntpg triangles packs eight colours to a quadword.
================
*/
static int CalcRGBPadding(int vertexnum, int ntpg)
{
    int groups;    // our name
    int qwordspergo;
    int qwordslastgo;

    groups = vertexnum / (ntpg * 3);
    qwordspergo = (ntpg + 7) / 8;
    qwordslastgo = (vertexnum / 3 % ntpg + 7) / 8;

    return (groups * qwordspergo + qwordslastgo) * 4;
}

/*
================
InitObj

Sets up the drawing blocks for one model and returns the start of the next one.
The vertices, colours and texture coordinates stay in the original buffer in groups of ntpg triangles.
================
*/
u_int *InitObj(ObjData *o, int ntpg)
{
    int i;
    u_int *pDataPtr;

    o->magic = o->pDataHead[0];
    o->blockNum = o->pDataHead[2] >> 16;
    o->prim = o->pDataHead[2] & 0xFFFF;
    o->dataNum = o->pDataHead[3];

    AllocateMemory((void **) &o->vertexData, o->blockNum * sizeof(float *), 0xBEAC093F);
    AllocateMemory((void **) &o->uvorrgbData, o->blockNum * sizeof(float *), 0xBEAC093F);
    AllocateMemory((void **) &o->pTileData, o->blockNum * sizeof(int *), 0xBEAC093F);
    AllocateMemory((void **) &o->blockInfo, o->blockNum * sizeof(ObjBlockInfoT), 0xBEAC093F);

    pDataPtr = o->pDataHead + 4;
    for (i = 0; i < o->blockNum; i++) {
        o->blockInfo[i].vertexNum = pDataPtr[0];
        o->blockInfo[i].paltype = pDataPtr[1];
        o->blockInfo[i].palpos = pDataPtr[2];
        o->blockInfo[i].k_value = ((float *) pDataPtr)[3];
        o->blockInfo[i].animation = pDataPtr[4];
        o->pTileData[i] = (int *) &pDataPtr[8];
        o->vertexData[i] = (float *) &pDataPtr[12];
        o->uvorrgbData[i] = (float *) &pDataPtr[12 + CalcXYZPadding(o->blockInfo[i].vertexNum, ntpg)];

        if (o->blockInfo[i].paltype == -1) {
            pDataPtr = (u_int *) o->uvorrgbData[i] + CalcRGBPadding(o->blockInfo[i].vertexNum, ntpg);
        } else {
            pDataPtr = (u_int *) o->uvorrgbData[i] + CalcUVPadding(o->blockInfo[i].vertexNum, ntpg);
        }
    }

    // Skip the count and the six words per entry, rounded up to a whole quadword.
    pDataPtr += (*pDataPtr * 6 + 1 + 3) / 4 * 4;
    return pDataPtr;
}

/*
================
LoadObj

Loads a model from disc into its own buffer. Pass 1 for head when releasing it.
================
*/
void LoadObj(ObjData *o, char *name, int ntpg)
{
    int rfd;
    int len;

    rfd = OpenFile(name);
    len = FileSize(rfd);
    AllocateMemory((void **) &o->pDataHead, len, 0xBEAC093F);

    FileRead(rfd, len, o->pDataHead);
    CloseFile(rfd);

    InitObj(o, ntpg);
}

/*
================
CreateObj

Reads one model from a shared buffer and returns the start of the next one. Pass 0 for head when releasing it.
================
*/
u_int *CreateObj(ObjData *o, u_int *data, int ntpg)
{
    o->pDataHead = data;
    return InitObj(o, ntpg);
}

/*
================
CreateSkidObj

Builds one model for 64 skid marks. Use an even group size (ntpg) so each pair of triangles stays together.
Call InitSkidMarksList to clear the marks before the first draw.
================
*/
void CreateSkidObj(ObjData *o, int ntpg)
{
    u_int *pDataPtr;
    int len;
    int i;
    int j;
    int k;
    int count;

    o->blockNum = 1;

    AllocateMemory((void **) &o->vertexData, o->blockNum * sizeof(float *), 0xBEAC093F);
    AllocateMemory((void **) &o->uvorrgbData, o->blockNum * sizeof(float *), 0xBEAC093F);
    AllocateMemory((void **) &o->pTileData, o->blockNum * sizeof(int *), 0xBEAC093F);
    AllocateMemory((void **) &o->blockInfo, o->blockNum * sizeof(ObjBlockInfoT), 0xBEAC093F);

    o->blockInfo[0].vertexNum = 64 * 2 * 3;
    o->blockInfo[0].paltype = SkidInfo.PalType;
    o->blockInfo[0].palpos = SkidInfo.PalPos;
    o->blockInfo[0].k_value = 15.0f;
    o->blockInfo[0].animation = 0;

    // The first four words select the skid mark's tile in the grass texture.
    len = 4 + CalcXYZPadding(o->blockInfo[0].vertexNum, ntpg) + CalcUVPadding(o->blockInfo[0].vertexNum, ntpg);
    AllocateMemory((void **) &o->pDataHead, len * sizeof(float), 0xBEAC093F);
    pDataPtr = o->pDataHead;

    o->pTileData[0] = (int *) pDataPtr;
    *pDataPtr++ = SkidInfo.Width - 1;
    *pDataPtr++ = SkidInfo.U;
    *pDataPtr++ = SkidInfo.Height - 1;
    *pDataPtr++ = SkidInfo.V;

    o->vertexData[0] = (float *) pDataPtr;
    count = 0;
    for (j = 0; j < o->blockInfo[0].vertexNum / 3; j += ntpg) {
        if (j + ntpg > o->blockInfo[0].vertexNum / 3) {
            k = o->blockInfo[0].vertexNum / 3 % ntpg;
        } else {
            k = ntpg;
        }

        // PlaceSkidInternal writes the positions through the uncached addresses.
        for (i = 0; i < k / 2; i++) {
            SkidWorldPtrs[count++] = (float *) (((u_int) pDataPtr & 0x0FFFFFFF) | 0x20000000);
            pDataPtr += 2 * 3 * 3;
        }

        if ((k * 9) & 3) {
            pDataPtr += 4 - ((k * 9) & 3);
        }
    }

    o->uvorrgbData[0] = (float *) pDataPtr;
    for (j = 0; j < o->blockInfo[0].vertexNum / 3; j += ntpg) {
        if (j + ntpg > o->blockInfo[0].vertexNum / 3) {
            k = o->blockInfo[0].vertexNum / 3 % ntpg;
        } else {
            k = ntpg;
        }

        // The two triangles share the diagonal from the top left to the bottom right.
        for (i = 0; i < k; i++) {
            if (i & 1) {
                *(float *) pDataPtr++ = 0.0f;
                *(float *) pDataPtr++ = 0.0f;
                *(float *) pDataPtr++ = (SkidInfo.Width - 1.0f) / 512.0f;
                *(float *) pDataPtr++ = (SkidInfo.Height - 1.0f) / 1024.0f;
                *(float *) pDataPtr++ = 0.0f;
                *(float *) pDataPtr++ = (SkidInfo.Height - 1.0f) / 1024.0f;
            } else {
                *(float *) pDataPtr++ = 0.0f;
                *(float *) pDataPtr++ = 0.0f;
                *(float *) pDataPtr++ = (SkidInfo.Width - 1.0f) / 512.0f;
                *(float *) pDataPtr++ = 0.0f;
                *(float *) pDataPtr++ = (SkidInfo.Width - 1.0f) / 512.0f;
                *(float *) pDataPtr++ = (SkidInfo.Height - 1.0f) / 1024.0f;
            }
        }

        if ((k * 6) & 3) {
            pDataPtr += 4 - ((k * 6) & 3);
        }
    }

    if ((int) pDataPtr - (int) o->pDataHead != len * sizeof(float)) {
        printf("(int)pDataPtr - (int)o->pDataHead (%d) != len*sizeof(float) (%d).",
                (int) pDataPtr - (int) o->pDataHead, len * sizeof(float));
    }
}

/*
================
ReleaseObj

Frees the model's drawing tables. Set head to free its data too, but only if the model owns the buffer.
================
*/
void ReleaseObj(ObjData *o, int head)
{
    FreeMemory((void **) &o->blockInfo);
    FreeMemory((void **) &o->pTileData);
    FreeMemory((void **) &o->uvorrgbData);
    FreeMemory((void **) &o->vertexData);

    if (head) {
        FreeMemory((void **) &o->pDataHead);
    }
}

/*
================
UninitStadium

Frees the textures, models and drawing commands for the stadium or practice ground
================
*/
void UninitStadium(void)
{
    short i;

    FreeMemory((void **) &PreloadedStadTextures);
    FreeMemory((void **) &PreloadedGrassTextures);
    FreeMemory((void **) &PreloadedFlareTextures);
    FreeMemory((void **) &PreloadedNetTexture);

    for (i = 17; i >= 0; i--) {
        if (!PracticeGroundsFlag) {
            // Only the practice ground has extra models between the stadium and the pitch.
            if (i < 11) {
                if (i > 0) {
                    continue;
                }
            }
        }

        // Models 11 to 14 share PitchData. The goal and flag share WorldData.
        ReleaseObj(&Obj[i], i < 11 || i > 16);
    }

    FreeMemory((void **) &PitchData);
    FreeMemory((void **) &WorldData);

    if (DMABase) {
        FreeMemory((void **) &DMABase);
    }
    FreeMemory((void **) &FlaresAndPieces);
}

/*
================
NetWobbling

Moves the net around the point where the ball hit it. Each frame starts from the resting shape saved by StoreNetPoints.
================
*/
static void NetWobbling(void)
{
    int i;
    int j;
    NetPointsT *a;
    float *b;
    float *c;
    float *d;
    float sinangle;
    float div;
    float xd;
    float yd;
    float zd;

    sinangle = NetWobble.Damping * -sinf(NetWobble.Angle);

    for (i = 0; i < NumNetPoints; i++) {
        a = &NetPoints[i];
        b = a->Ptr;
        c = a->OriginalNetPoints[0];
        d = a->BoingFactor;

        for (j = 0; j < a->NumNetPoints; j++) {
            xd = c[0] - NetWobble.HitPoint[0];
            yd = c[1] - NetWobble.HitPoint[1];
            zd = c[2] - NetWobble.HitPoint[2];

            div = sqrtf(xd * xd + yd * yd + zd * zd);
            div = 8000.0 - div;
            if (div < 0.0) {
                div = 0.0f;
            }

            div *= *d;
            div *= sinangle;

            *b++ = *c++ + div * NetWobble.Velocity[0];
            *b++ = *c++ + div * NetWobble.Velocity[1];
            *b++ = *c++ + div * NetWobble.Velocity[2];
            d++;
        }
    }
}

/*
================
DrawStadium

Updates the net and the textures for the current view, then starts drawing the stadium.
The drawing commands and model data must stay in memory until the transfer finishes.
================
*/
void DrawStadium(void)
{
    int i;
    float k_value_adjuster;
    static float scroll = 0.0f;
    static int countdown = 200;
    static int countdown2 = 62;

    // A lens of 512 leaves the model's choice of mipmap unchanged.
    k_value_adjuster = logf(camera_lens) / 0.69314718f - 9.0;

    sceVu0MulMatrix(*pVU1_DMA_WorldScreenMatrix, view_screen, world_view);
    sceVu0MulMatrix(*pVU1_DMA_WorldClipMatrix, view_clip, world_view);

    for (i = 0; i < NumKValues; i++) {
        *KValueInfo[i].Ptr = SCE_GS_SET_TEX1(0, 3, 1, 5, 0, 0, (int) ((-KValueInfo[i].KValue - k_value_adjuster) * 16.0f));
    }

    for (i = 0; i < NumScissorFlags; i++) {
        if (ScissorFlagInfo[i].StandNum == StandToScissor) {
            *ScissorFlagInfo[i].Ptr = ScissorFlagInfo[i].GifTag;
        } else {
            *ScissorFlagInfo[i].Ptr = 0;
        }
    }

    // The texture stands still for 200 frames and then moves on for 63.
    if (!StopStevesLogic) {
        if (countdown) {
            countdown--;
        } else {
            if (countdown2) {
                countdown2--;
                scroll += 0.001;
            } else {
                scroll += 0.0005;
                countdown2 = 62;
                countdown = 200;
            }
        }
    }

    if (scroll > 1.0) {
        scroll -= 1.0;
    }

    for (i = 0; i < NumUAnims; i++) {
        *UAnimInfo[i].Ptr = UAnimInfo[i].OriginalUValue + scroll;
    }

    NetWobbling();

    SYNC();
    sceDmaSend(dmaVif1, DMABase);
}

/*
================
InitSkidMarksList

Clears all 64 skid marks from the pitch. CreateSkidObj must set up their vertices first.
================
*/
void InitSkidMarksList(void)
{
    int i;

    NextSkid = 0;
    for (i = 0; i < 64; i++) {
        PlaceSkidInternal(CENTRELINE_X, CENTRELINE_Y, 0, 0);
    }
}

/*
================
PlaceSkidInternal

Replaces the oldest skid mark with one centred on the pitch coordinates x and y.
Scale is a percentage and Angle runs through 256 steps per turn.
================
*/
static void PlaceSkidInternal(int x, int y, int Scale, int Angle)
{
    float cos_ang;
    float sin_ang;
    float xpos;
    float zpos;
    int Xoffset;
    int Yoffset;
    float *ptr;
    float angle = Angle / 256.0f * 3.1415927f * 2.0f;

    ptr = SkidWorldPtrs[NextSkid];
    NextSkid = (NextSkid + 1) % 64;

    xpos = (x - CENTRELINE_X) * 8.0f;
    zpos = (y - CENTRELINE_Y) * 8.0f;

    cos_ang = cosf(angle);
    sin_ang = sinf(angle);

    Xoffset = 31;
    Yoffset = 75;

    // Scale in whole units, then reverse the sign of the Y offset before rotating onto the pitch.
    *ptr++ = xpos + ((-Xoffset * Scale / 100) * cos_ang + (-(Yoffset * Scale / 100)) * sin_ang);
    *ptr++ = 0.0f;
    *ptr++ = zpos + ((-Xoffset * Scale / 100) * sin_ang - (-(Yoffset * Scale / 100)) * cos_ang);

    *ptr++ = xpos + ((Xoffset * Scale / 100) * cos_ang + (-(Yoffset * Scale / 100)) * sin_ang);
    *ptr++ = 0.0f;
    *ptr++ = zpos + ((Xoffset * Scale / 100) * sin_ang - (-(Yoffset * Scale / 100)) * cos_ang);

    *ptr++ = xpos + ((Xoffset * Scale / 100) * cos_ang + (-(-Yoffset * Scale / 100)) * sin_ang);
    *ptr++ = 0.0f;
    *ptr++ = zpos + ((Xoffset * Scale / 100) * sin_ang - (-(-Yoffset * Scale / 100)) * cos_ang);

    // The second triangle uses the first and third corners again.
    *ptr++ = xpos + ((-Xoffset * Scale / 100) * cos_ang + (-(Yoffset * Scale / 100)) * sin_ang);
    *ptr++ = 0.0f;
    *ptr++ = zpos + ((-Xoffset * Scale / 100) * sin_ang - (-(Yoffset * Scale / 100)) * cos_ang);

    *ptr++ = xpos + ((Xoffset * Scale / 100) * cos_ang + (-(-Yoffset * Scale / 100)) * sin_ang);
    *ptr++ = 0.0f;
    *ptr++ = zpos + ((Xoffset * Scale / 100) * sin_ang - (-(-Yoffset * Scale / 100)) * cos_ang);

    *ptr++ = xpos + ((-Xoffset * Scale / 100) * cos_ang + (-(-Yoffset * Scale / 100)) * sin_ang);
    *ptr++ = 0.0f;
    *ptr++ = zpos + ((-Xoffset * Scale / 100) * sin_ang - (-(-Yoffset * Scale / 100)) * cos_ang);
}

/*
================
PlaceSkid

Leaves a skid mark on the pitch at x and y and plays its sound. Scale is a percentage and Angle runs through 256 steps per turn.
================
*/
void PlaceSkid(int x, int y, int Scale, int Angle)
{
    PlaceSkidInternal(x, y, Scale, Angle);
    IngameSFX(12);
}

/*
================
InitFlareDisplay

Prepares the drawing commands for up to 32 flares. The first two have positions and directions, but all start switched off.
================
*/
static void InitFlareDisplay(void)
{
    u_int *gif_ptr;
    int actual_length;
    int flare;
    int FlareUVs[4][2];

    AllocateMemory((void **) &FlaresAndPieces, 0x6400, MEMORY_MANUAL_NO_MOVE);
    gif_ptr = FlaresAndPieces;

    FlareUVs[0][0] = FlareInfo.U * 16;
    FlareUVs[0][1] = FlareInfo.V * 16;
    FlareUVs[1][0] = FlareUVs[0][0];
    FlareUVs[1][1] = (FlareInfo.V + FlareInfo.Height) * 16;
    FlareUVs[2][0] = (FlareInfo.U + FlareInfo.Width) * 16;
    FlareUVs[2][1] = FlareUVs[0][1];
    // The last corner has U and V reversed. Both are the same for this square texture.
    FlareUVs[3][0] = FlareUVs[1][1];
    FlareUVs[3][1] = FlareUVs[2][0];

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(4, 0, 1, 0, 1, 0, 1, 0, 0), 0, 4);
    gif_ptr += 2;
    *(u_long *) gif_ptr = 0x1EEE;    // Three register writes followed by RGBAQ
    gif_ptr += 2;

    *(u_long *) gif_ptr = SCE_GS_SET_TEX0(0x38E4, 2, SCE_GS_PSMT8, 7, 7, 1, 0, 0x1EE4, SCE_GS_PSMCT32, 0, 0, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEX0_1;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_CLAMP_1;
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_SET_TEST(1, 1, 0, 0, 0, 0, 1, 1);
    gif_ptr += 2;
    *(u_long *) gif_ptr = SCE_GS_TEST_1;
    gif_ptr += 2;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;
    *gif_ptr++ = 127;

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(32, 1, 0, 0, 0, 8);
    gif_ptr += 2;
    *(u_long *) gif_ptr = 0x53535353;    // UV and XYZ2 for each of the four corners
    gif_ptr += 2;

    // Leave room for the screen coordinates. The first two corners start a fresh triangle strip.
    for (flare = 0; flare < 32; flare++) {
        *gif_ptr++ = FlareUVs[0][0];
        *gif_ptr++ = FlareUVs[0][1];
        gif_ptr += 5;
        *gif_ptr++ = 0x8000;

        *gif_ptr++ = FlareUVs[1][0];
        *gif_ptr++ = FlareUVs[1][1];
        gif_ptr += 5;
        *gif_ptr++ = 0x8000;

        *gif_ptr++ = FlareUVs[2][0];
        *gif_ptr++ = FlareUVs[2][1];
        gif_ptr += 5;
        *gif_ptr++ = 0;

        *gif_ptr++ = FlareUVs[3][0];
        *gif_ptr++ = FlareUVs[3][1];
        gif_ptr += 5;
        *gif_ptr++ = 0;
    }

    actual_length = (u_int) gif_ptr - (u_int) FlaresAndPieces;
    if (actual_length >= 0x6400) {
        printf("Memory allocated for flares GIF chain %d bytes.\n", 0x6400);
        printf("Required memory for flares GIF chain %d bytes.\n", actual_length);
        printf("Yo creo que esto es malo. El programa termina.\n");
        exit(0);
    }

    FlushCache(WRITEBACK_DCACHE);

    FlarePosns[0].Position[0] = 0.0f;
    FlarePosns[0].Position[1] = 200.0f;
    FlarePosns[0].Position[2] = 0.0f;
    FlarePosns[0].Position[3] = 1.0f;

    FlarePosns[0].Direction[0] = 1.0f;
    FlarePosns[0].Direction[1] = 0.0f;
    FlarePosns[0].Direction[2] = 0.0f;
    FlarePosns[0].Direction[3] = 1.0f;
    FlarePosns[0].Bigness = 600.0f;

    FlarePosns[1].Position[0] = 220.0f;
    FlarePosns[1].Position[1] = 400.0f;
    FlarePosns[1].Position[2] = 220.0f;
    FlarePosns[1].Position[3] = 1.0f;

    FlarePosns[1].Direction[0] = 1.0f;
    FlarePosns[1].Direction[1] = 0.0f;
    FlarePosns[1].Direction[2] = 0.0f;
    FlarePosns[1].Direction[3] = 1.0f;
    FlarePosns[1].Bigness = 1200.0f;

    NumFlares = 0;
}

/*
================
DisplayFlares

Projects the active flares onto the screen, scales and rotates each visible one by the camera angle, and draws them
================
*/
void DisplayFlares(void)
{
    u_int *gif_ptr;
    int actual_length;
    int flare;
    int min_x = 0x54E0;    // our name
    int min_y = 0x6E70;    // our name
    int good_flares;
    sceVu0IVECTOR flare_screen[32];
    sceVu0IVECTOR flare_view[32];
    sceVu0FVECTOR flare_vector;
    float flare_sizes[32];
    float flare_angles[32];
    float flare_size;
    float a_squared;
    int flares_on_screen[32];
    int num_flares_on_screen;

    gif_ptr = (u_int *) (((u_int) FlaresAndPieces & 0x0FFFFFFF) | 0x20000000);
    gif_ptr += 20;

    num_flares_on_screen = 0;
    good_flares = NumFlares;

    for (flare = 0; flare < good_flares; flare++) {
        flares_on_screen[flare] = 0;
    }

    for (flare = 0; flare < good_flares; flare++) {
        sceVu0RotTransPers(flare_screen[flare], VU1_DMA_WorldScreenMatrix, FlarePosns[flare].Position, 0);
        sceVu0RotTransPers(flare_view[flare], world_view, FlarePosns[flare].Position, 0);

        if (flare_view[flare][2] > 0 &&
                flare_screen[flare][0] >= min_x &&
                flare_screen[flare][0] <= 0xFFFF - min_x &&
                flare_screen[flare][1] >= min_y &&
                flare_screen[flare][1] <= 0xFFFF - min_y) {
            flares_on_screen[flare] = 1;
            num_flares_on_screen++;

            flare_vector[0] = CameraDirection[0] - FlarePosns[flare].Direction[0];
            flare_vector[1] = CameraDirection[1] - FlarePosns[flare].Direction[1];
            flare_vector[2] = CameraDirection[2] - FlarePosns[flare].Direction[2];
            a_squared = flare_vector[0] * flare_vector[0] + flare_vector[1] * flare_vector[1]
                    + flare_vector[2] * flare_vector[2];
            flare_sizes[flare] = fabs((2.0 - a_squared) / 2.0) * FlarePosns[flare].Bigness + 100.0;
            flare_angles[flare] = acos((2.0 - a_squared) / 2.0);
        }
    }

    *(u_long *) gif_ptr = SCE_GIF_SET_TAG(num_flares_on_screen, 1, 0, 0, 0, 8);
    gif_ptr += 4;

    for (flare = 0; flare < NumFlares; flare++) {
        if (flares_on_screen[flare]) {
            flare_size = flare_sizes[flare] * camera_lens * 16.0f * 16.0f / flare_view[flare][2];

            gif_ptr += 4;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare]) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare]));
            *gif_ptr++ = flare_screen[flare][2];
            gif_ptr += 5;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare] + 1.5707964f) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare] + 1.5707964f));
            *gif_ptr++ = flare_screen[flare][2];
            gif_ptr += 5;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare] - 1.5707964f) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare] - 1.5707964f));
            *gif_ptr++ = flare_screen[flare][2];
            gif_ptr += 5;
            *gif_ptr++ = flare_screen[flare][0] + (int) (flare_size * cos(flare_angles[flare] + 3.1415927f) * 2.0);
            *gif_ptr++ = flare_screen[flare][1] + (int) (flare_size * sin(flare_angles[flare] + 3.1415927f));
            *gif_ptr++ = flare_screen[flare][2];
            gif_ptr++;
        }
    }

    gif_ptr = (u_int *) ((u_int) gif_ptr & 0x0FFFFFFF);
    actual_length = (u_int) gif_ptr - (u_int) FlaresAndPieces;
    sceDmaSendN(dmaGif, FlaresAndPieces, actual_length / 16);
}
