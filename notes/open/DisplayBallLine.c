// DisplayBallLine (ko/polyman.c, 1276 bytes): 5 of 319 instructions differ, only in their order
//
// OPEN: the order of four instructions in front of the loop that sets up the two DMA tags (line 2319). The original has lui, lw, sd, addiu
// (1F4700 to 1F470C): the store of the GIF tag's first half (line 2315) stands behind the load of p_dma_tag, which had no register and lies on
// the stack; here it stands in front of the address of SPRDoubleBuffers. The records give NumLines the register of SkipLines ($s0), here it has
// $v1, so the number of lines is probably not worked out in a statement of its own as below: the original subtracts on line 2315, behind the call
// of sceVu0MulMatrix. Tried: `NumLines = SkipLines;` with `400 - NumLines` in the tag, the two names exchanged, no NumLines at all, the two
// pointers in the other order, the tag's halves as u_long, six ways to write the DMA tag in the loop (its parts in other orders, by member,
// through QWdata): 5 of 319 as well, by member 77.
/*
================
DisplayBallLine

Draws a green ribbon along the ball's recent path using the recorded replay frames
================
*/
static void DisplayBallLine(void)
{
    static QWdata gif_tag[2];
    static sceDmaTag dma_tag[2];
    QWdata *p_gif_tag;
    sceDmaTag *p_dma_tag;
    static sceVu0IVECTOR c01 = { 0, 200, 0, 127 };
    sceVu0FVECTOR BallFrameTranslation;
    int i;
    sceVu0FMATRIX world_screen;
    sceVu0IVECTOR BallScreen[2];
    sceVu0IVECTOR line_view;
    int LastFrame;
    int SkipLines;
    int NumLines;
    int dbs;
    int tcd;
    QWdata *bufptr;

    if (ReplayHeader.OnceThrough) {
        if (ReplayOn) {
            LastFrame = (ReplayHeader.CurrentFrame + ReplayFrame) % ReplayHeader.OnceThrough;
        } else {
            LastFrame = (ReplayHeader.CurrentFrame + 399) % 400;
        }

        if (ReplayOn) {
            i = ReplayHeader.CurrentFrame % ReplayHeader.OnceThrough;
        } else if (ReplayHeader.CurrentFrame >= ReplayHeader.OnceThrough) {
            if (ReplayHeader.CurrentFrame < 100) {
                i = 0;
            } else {
                i = ReplayHeader.CurrentFrame - 100;
            }
        } else {
            i = (ReplayHeader.CurrentFrame + 300) % ReplayHeader.OnceThrough;
        }

        if (i != LastFrame) {
            if (i < LastFrame) {
                SkipLines = i + 400 - LastFrame;
            } else {
                SkipLines = i - LastFrame;
            }

            sceVu0MulMatrix(world_screen, view_screen, world_view);
            BallFrameTranslation[3] = 1.0f;

            p_gif_tag = (QWdata *) ((u_int) gif_tag | 0x20000000);
            p_dma_tag = (sceDmaTag *) ((u_int) dma_tag | 0x20000000);

            NumLines = 400 - SkipLines;

            p_gif_tag[0].ul128 = 0;
            p_gif_tag[0].ui32[0] = 0x70000001;
            p_gif_tag[1].ul64[0] = SCE_GIF_SET_TAG(NumLines, 1, 1,
                    SCE_GS_SET_PRIM(4, 0, 0, 0, 0, 0, 0, 0, 0), 0, 3);
            p_gif_tag[1].ul64[1] = 0x551;    // one colour and two vertices per step

            for (dbs = 0; dbs < 2; dbs++) {
                *(u_long *) &p_dma_tag[dbs] = 170 * 3 | ((u_long) SPRDoubleBuffers[dbs] << 32) | 0x8000000000000000UL;
            }

            sceDmaSend(dmaGif, gif_tag);

            dbs = 0;
            tcd = 170;
            bufptr = SPRDoubleBuffers[dbs];

            BallScreen[1][0] = 0;
            BallScreen[1][1] = 0;

            while (i != LastFrame) {
                BallScreen[0][0] = BallScreen[1][0];
                BallScreen[0][1] = BallScreen[1][1];

                BallFrameTranslation[0] = (Replay[i].BallSpriteReplay.xpos - CENTRELINE_X) * 8;
                BallFrameTranslation[1] = Replay[i].BallHeight * (0.28 * 8);
                BallFrameTranslation[2] = (Replay[i].BallSpriteReplay.ypos - CENTRELINE_Y) * 8;
                sceVu0RotTransPers(BallScreen[1], world_screen, BallFrameTranslation, 0);
                sceVu0RotTransPers(line_view, world_view, BallFrameTranslation, 0);

                if (line_view[2] <= 0 || BallScreen[1][0] < 0x6C00 || BallScreen[1][0] > 0x93FF ||
                        BallScreen[1][1] < 0x7800 || BallScreen[1][1] > 0x87FF) {
                    BallScreen[1][3] = 0x8000;
                } else {
                    BallScreen[1][3] = 0;
                }

                if (i != LastFrame) {
                    i = (i + 1) % 400;
                }

                bufptr++->ul128 = *(u_long128 *) c01;

                if ((BallScreen[1][0] <= BallScreen[0][0]) != (BallScreen[0][1] < BallScreen[1][1])) {
                    bufptr->ui32[0] = BallScreen[1][0];
                    bufptr->ui32[1] = BallScreen[1][1] + 16;
                    bufptr->ui32[2] = BallScreen[1][2];
                    bufptr++->ui32[3] = BallScreen[1][3];

                    bufptr->ui32[0] = BallScreen[1][0] + 32;
                    bufptr->ui32[1] = BallScreen[1][1];
                    bufptr->ui32[2] = BallScreen[1][2];
                    bufptr++->ui32[3] = BallScreen[1][3];
                } else {
                    bufptr->ui32[0] = BallScreen[1][0] + 32;
                    bufptr->ui32[1] = BallScreen[1][1] + 16;
                    bufptr->ui32[2] = BallScreen[1][2];
                    bufptr++->ui32[3] = BallScreen[1][3];

                    bufptr->ui32[0] = BallScreen[1][0];
                    bufptr->ui32[1] = BallScreen[1][1];
                    bufptr->ui32[2] = BallScreen[1][2];
                    bufptr++->ui32[3] = BallScreen[1][3];
                }

                if (--tcd <= 0) {
                    tcd = 170;

                    while (dmaGif->chcr.STR == 1) {
                        continue;
                    }
                    sceDmaSend(dmaGif, &dma_tag[dbs]);

                    dbs = !dbs;
                    bufptr = SPRDoubleBuffers[dbs];
                }
            }

            if (tcd < 170) {
                *(u_long *) &p_dma_tag[dbs] = (170 - tcd) * 3 | ((u_long) SPRDoubleBuffers[dbs] << 32) | 0x8000000000000000UL;

                while (dmaGif->chcr.STR == 1) {
                    continue;
                }
                sceDmaSend(dmaGif, &dma_tag[dbs]);
            }
        }
    }
}
