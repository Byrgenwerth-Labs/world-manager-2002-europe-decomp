// tactics.c -- where the players of a team stand: from the tactic that the manager has set to a pattern of positions for each place of the ball

#include "common.h"

// The patterns of positions of a team in GameTacticT, one after the other: 5 by 6 for where the ball is, then Kickoff, GoalKick and Corners[2].
// The first BLOCKS are for the team with the ball
#define BLOCK_KICKOFF    30
#define BLOCK_GOALKICK   31
#define BLOCK_CORNER     32
#define BLOCKS           34

static short FindPlayerSquareX(short Pos);
static short FindPlayerSquareY(short Pos);
static float FindYRatio(short XResult, short YResult, float PlayerYPos, short Y);

PlayerTacticsT OrigTact[11];
PlayerTacticsT ReStoreTact[2][11];
GameTacticT GameTactic;

static PlrPosT CornersPos[270];

/*
================
ConvertTacticFromManagerToKickoff

Turns the tactic in OrigTact, as the manager set it, into the patterns of positions that a team uses in the match. team is 0 or 1.
================
*/
void ConvertTacticFromManagerToKickoff(short team)
{
    short temp;
    TeamInfoT *Teams;

    Teams = GetEnterInfo()->TeamInfo;

    FlipX();
    NewGenerate(0);
    NewGenerate(1);
    ConvertTactic(0);
    ConvertTactic(1);

    if (Teams[team].HumanManaged != OFF) {
        TacticShape();
    }

    if (team == 0) {
        memcpy(team_a_tactic_buffer, &GameTactic, sizeof(GameTactic));
    } else {
        memcpy(team_b_tactic_buffer, &GameTactic, sizeof(GameTactic));
    }

    // BUG: OrigTact has 11 elements, so the substitutes get what stands behind it
    for (temp = 0; temp < 16; temp++) {
        sprite[position_swap_table[team][temp]].FeedAreaX = OrigTact[temp].FeedAreaX;
        sprite[position_swap_table[team][temp]].FeedAreaY = OrigTact[temp].FeedAreaY;
    }
}

/*
================
FlipX

Turns the tactic in OrigTact round from left to right. A negative column means that the player has no such place.
================
*/
void FlipX(void)
{
    short i;

    for (i = 0; i < 11; i++) {
        OrigTact[i].HoldX = 14 - OrigTact[i].HoldX;
        if (OrigTact[i].FeedAreaX >= 0) {
            OrigTact[i].FeedAreaX = 14 - OrigTact[i].FeedAreaX;
        }
        if (OrigTact[i].RunToX >= 0) {
            OrigTact[i].RunToX = 14 - OrigTact[i].RunToX;
        }
        if (OrigTact[i].DefRunToX >= 0) {
            OrigTact[i].DefRunToX = 14 - OrigTact[i].DefRunToX;
        }
    }
}

static PlrPosT CornersPos[270] = {
    { 225, 565 },
    { 275, 665 },
    { 325, 765 },
    { 375, 1170 },
    { 425, 1270 },
    { 475, 1370 },
    { 525, 785 },
    { 540, 685 },
    { 555, 785 },
    { 605, 1375 },
    { 655, 1275 },
    { 705, 1175 },
    { 755, 770 },
    { 805, 670 },
    { 855, 570 },
    { 236, 655 },
    { 286, 755 },
    { 356, 855 },
    { 389, 1195 },
    { 439, 1295 },
    { 489, 1395 },
    { 500, 870 },
    { 520, 770 },
    { 530, 870 },
    { 542, 1395 },
    { 592, 1295 },
    { 642, 1195 },
    { 705, 840 },
    { 755, 740 },
    { 805, 640 },
    { 247, 745 },
    { 307, 845 },
    { 347, 945 },
    { 378, 1220 },
    { 428, 1320 },
    { 478, 1420 },
    { 500, 755 },
    { 510, 855 },
    { 520, 755 },
    { 530, 1420 },
    { 548, 1320 },
    { 558, 1220 },
    { 655, 910 },
    { 705, 810 },
    { 755, 710 },
    { 260, 940 },
    { 310, 840 },
    { 360, 740 },
    { 365, 1245 },
    { 415, 1345 },
    { 465, 1445 },
    { 490, 945 },
    { 510, 845 },
    { 530, 945 },
    { 532, 1445 },
    { 562, 1345 },
    { 592, 1245 },
    { 605, 990 },
    { 655, 890 },
    { 705, 790 },
    { 255, 875 },
    { 305, 975 },
    { 355, 1075 },
    { 442, 1245 },
    { 462, 1345 },
    { 482, 1445 },
    { 498, 885 },
    { 500, 985 },
    { 502, 885 },
    { 505, 1452 },
    { 525, 1352 },
    { 545, 1252 },
    { 565, 1050 },
    { 615, 950 },
    { 665, 850 },
    { 300, 910 },
    { 350, 1010 },
    { 400, 1110 },
    { 439, 1245 },
    { 449, 1345 },
    { 459, 1445 },
    { 475, 1125 },
    { 485, 1025 },
    { 495, 1125 },
    { 500, 1458 },
    { 510, 1358 },
    { 520, 1258 },
    { 535, 1110 },
    { 585, 1010 },
    { 635, 910 },
    { 400, 955 },
    { 410, 1055 },
    { 420, 1155 },
    { 435, 1255 },
    { 445, 1355 },
    { 455, 1455 },
    { 468, 1255 },
    { 488, 1055 },
    { 508, 1255 },
    { 525, 1465 },
    { 535, 1365 },
    { 545, 1265 },
    { 585, 1170 },
    { 595, 1070 },
    { 605, 970 },
    { 412, 1030 },
    { 422, 1130 },
    { 432, 1230 },
    { 450, 1305 },
    { 460, 1355 },
    { 470, 1405 },
    { 475, 1255 },
    { 480, 1155 },
    { 495, 1255 },
    { 505, 1425 },
    { 515, 1375 },
    { 525, 1325 },
    { 540, 1270 },
    { 560, 1170 },
    { 580, 1070 },
    { 414, 1150 },
    { 424, 1250 },
    { 434, 1350 },
    { 440, 1365 },
    { 450, 1335 },
    { 460, 1305 },
    { 472, 1255 },
    { 482, 1205 },
    { 492, 1255 },
    { 510, 1305 },
    { 520, 1385 },
    { 530, 1375 },
    { 535, 1370 },
    { 545, 1270 },
    { 555, 1170 },
    { 410, 1300 },
    { 420, 1310 },
    { 430, 1320 },
    { 440, 1335 },
    { 450, 1345 },
    { 460, 1355 },
    { 470, 1365 },
    { 480, 1365 },
    { 490, 1365 },
    { 505, 1355 },
    { 515, 1345 },
    { 525, 1335 },
    { 530, 1325 },
    { 540, 1315 },
    { 550, 1305 },
    { 419, 1350 },
    { 429, 1370 },
    { 439, 1390 },
    { 445, 1405 },
    { 455, 1415 },
    { 465, 1425 },
    { 470, 1435 },
    { 480, 1445 },
    { 490, 1435 },
    { 500, 1425 },
    { 510, 1415 },
    { 520, 1405 },
    { 530, 1380 },
    { 540, 1360 },
    { 550, 1340 },
    { 418, 1440 },
    { 428, 1435 },
    { 438, 1430 },
    { 443, 1425 },
    { 453, 1420 },
    { 463, 1415 },
    { 475, 1410 },
    { 485, 1405 },
    { 495, 1400 },
    { 505, 1395 },
    { 515, 1390 },
    { 525, 1385 },
    { 535, 1380 },
    { 545, 1375 },
    { 555, 1370 },
    { 417, 1405 },
    { 427, 1415 },
    { 437, 1425 },
    { 441, 1435 },
    { 451, 1445 },
    { 461, 1455 },
    { 470, 1465 },
    { 480, 1475 },
    { 490, 1465 },
    { 500, 1455 },
    { 510, 1445 },
    { 520, 1435 },
    { 534, 1425 },
    { 544, 1415 },
    { 554, 1405 },
    { 416, 1407 },
    { 426, 1417 },
    { 436, 1427 },
    { 449, 1431 },
    { 459, 1441 },
    { 469, 1451 },
    { 475, 1461 },
    { 485, 1471 },
    { 495, 1461 },
    { 505, 1457 },
    { 515, 1447 },
    { 525, 1437 },
    { 533, 1427 },
    { 543, 1417 },
    { 553, 1407 },
    { 415, 1404 },
    { 425, 1414 },
    { 435, 1424 },
    { 447, 1434 },
    { 457, 1444 },
    { 467, 1454 },
    { 476, 1464 },
    { 486, 1474 },
    { 496, 1464 },
    { 504, 1454 },
    { 514, 1444 },
    { 524, 1434 },
    { 532, 1424 },
    { 542, 1414 },
    { 552, 1404 },
    { 414, 1403 },
    { 424, 1413 },
    { 434, 1423 },
    { 445, 1433 },
    { 455, 1443 },
    { 465, 1453 },
    { 477, 1463 },
    { 487, 1473 },
    { 497, 1463 },
    { 503, 1453 },
    { 513, 1443 },
    { 523, 1433 },
    { 531, 1423 },
    { 541, 1413 },
    { 551, 1403 },
    { 413, 1402 },
    { 423, 1412 },
    { 433, 1422 },
    { 443, 1432 },
    { 453, 1442 },
    { 463, 1452 },
    { 478, 1462 },
    { 488, 1472 },
    { 498, 1462 },
    { 502, 1452 },
    { 512, 1442 },
    { 522, 1432 },
    { 530, 1422 },
    { 540, 1412 },
    { 550, 1402 },
    { 412, 1401 },
    { 422, 1411 },
    { 432, 1421 },
    { 441, 1431 },
    { 451, 1441 },
    { 461, 1451 },
    { 479, 1461 },
    { 489, 1471 },
    { 499, 1461 },
    { 501, 1451 },
    { 511, 1441 },
    { 521, 1431 },
    { 539, 1421 },
    { 549, 1411 },
    { 559, 1401 }
};

float ScaleGoalKick[18] = {
    0.6f, 0.65f, 0.7f, 0.75f, 0.78f, 0.81f, 0.85f, 0.95f, 1.05f, 1.1f, 1.17f, 1.24f, 1.3f, 1.5f, 1.7f, 1.9f, 2.3f,
    2.6f
};

float ScalePlayerDef[18] = {
    0.7f, 0.69f, 0.68f, 0.67f, 0.66f, 0.65f, 0.64f, 0.63f, 0.62f, 0.61f, 0.6f, 0.59f, 0.58f, 0.57f, 0.56f, 0.55f,
    0.54f, 0.53f
};

float ScalePlayerMid[18] = {
    0.75f, 0.74f, 0.73f, 0.72f, 0.71f, 0.7f, 0.69f, 0.68f, 0.67f, 0.66f, 0.65f, 0.64f, 0.63f, 0.62f, 0.61f, 0.6f,
    0.59f, 0.58f
};

float ScalePlayerFor[18] = {
    1.0f, 0.99f, 0.98f, 0.97f, 0.96f, 0.95f, 0.94f, 0.93f, 0.92f, 0.91f, 0.9f, 0.89f, 0.88f, 0.87f, 0.86f, 0.84f,
    0.82f, 0.8f
};

float ScalePlayerKickOff[18] = {
    0.5f, 0.53f, 0.56f, 0.6f, 0.62f, 0.65f, 0.68f, 0.7f, 0.72f, 0.75f, 0.8f, 0.85f, 0.9f, 0.92f, 0.94f, 0.96f,
    0.98f, 1.0f
};

float XScalePlayer[30][5] = {
    { 1.0f, 1.0f, 1.0f, 2.0f, 3.0f },
    { 0.7f, 0.87f, 1.0f, 1.3f, 1.54f },
    { 0.98f, 0.99f, 1.0f, 1.01f, 1.02f },
    { 0.78f, 0.89f, 1.0f, 1.07f, 1.14f },
    { 0.6f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 2.0f, 3.0f },
    { 0.7f, 0.87f, 1.0f, 1.3f, 1.54f },
    { 0.98f, 0.99f, 1.0f, 1.01f, 1.02f },
    { 0.78f, 0.89f, 1.0f, 1.07f, 1.14f },
    { 0.6f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 2.0f, 3.0f },
    { 0.7f, 0.87f, 1.0f, 1.3f, 1.54f },
    { 0.98f, 0.99f, 1.0f, 1.01f, 1.02f },
    { 0.78f, 0.89f, 1.0f, 1.07f, 1.14f },
    { 0.6f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 2.0f, 3.0f },
    { 0.7f, 0.87f, 1.0f, 1.3f, 1.54f },
    { 0.98f, 0.99f, 1.0f, 1.01f, 1.02f },
    { 0.78f, 0.89f, 1.0f, 1.07f, 1.14f },
    { 0.6f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 2.0f, 3.0f },
    { 0.7f, 0.87f, 1.0f, 1.3f, 1.54f },
    { 0.98f, 0.99f, 1.0f, 1.01f, 1.02f },
    { 0.78f, 0.89f, 1.0f, 1.07f, 1.14f },
    { 0.6f, 0.8f, 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f, 2.0f, 3.0f },
    { 0.7f, 0.87f, 1.0f, 1.3f, 1.54f },
    { 0.98f, 0.99f, 1.0f, 1.01f, 1.02f },
    { 0.78f, 0.89f, 1.0f, 1.07f, 1.14f },
    { 0.6f, 0.8f, 1.0f, 1.0f, 1.0f }
};

float YScalePlayer[30][6] = {
    { 0.9f, 2.18f, 3.46f, 4.88f, 5.56f, 6.94f },
    { 0.8f, 2.1f, 3.4f, 4.78f, 5.41f, 6.88f },
    { 0.74f, 2.05f, 3.36f, 4.7f, 5.34f, 6.78f },
    { 0.8f, 2.1f, 3.4f, 4.78f, 5.41f, 6.88f },
    { 0.9f, 2.18f, 3.46f, 4.88f, 5.56f, 6.94f },
    { 0.7f, 0.95f, 1.4f, 1.84f, 2.77f, 3.3f },
    { 0.65f, 0.9f, 1.3f, 1.63f, 2.54f, 3.15f },
    { 0.6f, 0.85f, 1.24f, 1.52f, 2.41f, 3.0f },
    { 0.65f, 0.9f, 1.3f, 1.63f, 2.54f, 3.15f },
    { 0.7f, 0.95f, 1.4f, 1.84f, 2.77f, 3.3f },
    { 0.25f, 0.57f, 1.19f, 1.44f, 1.92f, 2.7f },
    { 0.2f, 0.44f, 1.08f, 1.3f, 1.8f, 2.5f },
    { 0.15f, 0.38f, 0.96f, 1.3f, 1.76f, 2.44f },
    { 0.2f, 0.44f, 1.08f, 1.3f, 1.8f, 2.5f },
    { 0.25f, 0.57f, 1.19f, 1.44f, 1.92f, 2.7f },
    { 0.3f, 0.58f, 0.86f, 1.09f, 1.28f, 1.56f },
    { 0.5f, 0.7f, 0.9f, 1.08f, 1.28f, 1.41f },
    { 0.44f, 0.75f, 0.96f, 1.06f, 1.2f, 1.44f },
    { 0.5f, 0.7f, 0.9f, 1.08f, 1.28f, 1.41f },
    { 0.3f, 0.58f, 0.86f, 1.09f, 1.28f, 1.56f },
    { 0.3f, 0.52f, 0.74f, 0.88f, 1.19f, 1.3f },
    { 0.3f, 0.52f, 0.74f, 0.88f, 1.09f, 1.25f },
    { 0.3f, 0.52f, 0.74f, 0.88f, 0.99f, 1.2f },
    { 0.3f, 0.52f, 0.74f, 0.88f, 1.09f, 1.25f },
    { 0.3f, 0.52f, 0.74f, 0.88f, 1.19f, 1.3f },
    { 0.3f, 0.42f, 0.58f, 0.68f, 0.88f, 1.0f },
    { 0.3f, 0.42f, 0.58f, 0.68f, 0.88f, 1.0f },
    { 0.3f, 0.42f, 0.58f, 0.68f, 0.88f, 1.0f },
    { 0.3f, 0.42f, 0.58f, 0.68f, 0.88f, 1.0f },
    { 0.3f, 0.42f, 0.58f, 0.68f, 0.88f, 1.0f }
};

/*
================
NewGenerate

Works out where the ten players in front of the goalkeeper stand: at the kickoff, a corner and a goal kick, and for each of the 5 by 6 blocks that
the ball can be in. Possess is 0 for a team that has the ball and 1 for one that hasn't.

A tactic has 15 columns and 18 rows, the pitch is 1000 by 1500 here. With the ball a player's place moves towards the one that he runs to the
further the ball is up the pitch, without it towards the one that he falls back to.
================
*/
void NewGenerate(short Possess)
{
    AllPlayerPosnsT *posns;
    short i;
    short X;
    short Y;
    float ratioX;
    float ratioY;
    short YResult;
    short XResult;
    short XDiff;
    short YDiff;
    short RunPosY;
    short CurrentPosY;
    short RunPosX;
    short CurrentPosX;

    posns = &GameTactic.Possession[Possess].Kickoff;
    for (i = 0; i < 10; i++) {
        YResult = FindPlayerSquareY((17 - OrigTact[i + 1].HoldY) * 1500 / 18 + 41);
        posns->Player[i].x = OrigTact[i + 1].HoldX * 1000 / 15 + 33;
        posns->Player[i].y = (OrigTact[i + 1].HoldY * 1500 / 18 + 41) * ScalePlayerKickOff[YResult];
        if (Possess == 1 && posns->Player[i].y > 570 && posns->Player[i].x > 320 && posns->Player[i].x < 680) {
            posns->Player[i].y = 570;
        }
    }

    posns = &GameTactic.Possession[Possess].Corners[0];
    for (i = 0; i < 10; i++) {
        XResult = FindPlayerSquareX(OrigTact[i + 1].HoldX * 1000 / 15 + 33);
        YResult = FindPlayerSquareY(OrigTact[i + 1].HoldY * 1500 / 18 + 41);
        posns->Player[i].x = CornersPos[XResult + YResult * 15].x;
        posns->Player[i].y = CornersPos[XResult + YResult * 15].y;
    }

    posns = &GameTactic.Possession[Possess].Corners[1];
    for (i = 0; i < 10; i++) {
        XResult = FindPlayerSquareX(OrigTact[i + 1].HoldX * 1000 / 15 + 33);
        YResult = FindPlayerSquareY(OrigTact[i + 1].HoldY * 1500 / 18 + 41);
        posns->Player[i].x = CornersPos[XResult + YResult * 15].x;
        posns->Player[i].y = CornersPos[XResult + YResult * 15].y;
    }

    posns = &GameTactic.Possession[Possess].GoalKick;
    for (i = 0; i < 10; i++) {
        FindPlayerSquareX(OrigTact[i + 1].HoldX * 1000 / 15 + 33);    // nothing uses the column
        YResult = FindPlayerSquareY((17 - OrigTact[i + 1].HoldY) * 1500 / 18 + 41);
        posns->Player[i].x = OrigTact[i + 1].HoldX * 1000 / 15 + 33;
        posns->Player[i].y = (OrigTact[i + 1].HoldY * 1500 / 18 + 41) * ScaleGoalKick[YResult];
    }

    for (X = 0; X < 5; X++) {
        for (Y = 0; Y < 6; Y++) {
            posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
            for (i = 0; i < 10; i++) {
                XResult = FindPlayerSquareX(OrigTact[i + 1].HoldX * 1000 / 15 + 33);
                YResult = FindPlayerSquareY(OrigTact[i + 1].HoldY * 1500 / 18 + 41);
                ratioX = XScalePlayer[XResult / 3 + YResult / 3 * 5][X];
                posns->Player[i].x = (OrigTact[i + 1].HoldX * 1000 / 15 + 33) * ratioX;
                ratioY = FindYRatio(XResult / 3, YResult / 3, OrigTact[i + 1].HoldY * 1500 / 18 + 41, Y);
                if (Possess == 1) {
                    YResult = FindPlayerSquareY(OrigTact[i + 1].HoldY * 1500 / 18 + 41);
                    if (YResult < 6) {
                        ratioY *= ScalePlayerDef[YResult];
                    } else if (YResult < 12) {
                        ratioY *= ScalePlayerMid[YResult];
                    } else {
                        ratioY *= ScalePlayerFor[YResult];
                    }
                }
                posns->Player[i].y = (OrigTact[i + 1].HoldY * 1500 / 18 + 41) * ratioY;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        XDiff = OrigTact[i + 1].RunToX * 1000 / 15 - OrigTact[i + 1].HoldX * 1000 / 15;
        YDiff = OrigTact[i + 1].RunToY * 1500 / 18 - OrigTact[i + 1].HoldY * 1500 / 18;
        if (OrigTact[i + 1].RunToX >= 0) {
            if (YDiff > 0 && Possess == 0) {
                for (X = 0; X < 5; X++) {
                    for (Y = 3; Y < 6; Y++) {
                        XResult = FindPlayerSquareX(OrigTact[i + 1].RunToX * 1000 / 15 + 33);
                        YResult = FindPlayerSquareY(OrigTact[i + 1].RunToY * 1500 / 18 + 41);
                        posns = &GameTactic.Possession[Possess].BallGrid[0][X];
                        CurrentPosY = posns->Player[i].y;
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                        ratioY = FindYRatio(XResult / 3, YResult / 3, OrigTact[i + 1].RunToY * 1500 / 18 + 41, Y);
                        RunPosY = (OrigTact[i + 1].RunToY * 1500 / 18 + 41) * ratioY;
                        ratioY = abs(CurrentPosY - RunPosY);
                        ratioY = ratioY / 5.0f;
                        RunPosY = CurrentPosY + ratioY * Y;
                        posns->Player[i].y = RunPosY;
                    }
                }
            }

            if (XDiff < 0 && YDiff > 0 && Possess == 0) {
                for (X = 0; X < 5; X++) {
                    for (Y = 3; Y < 6; Y++) {
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][0];
                        XResult = FindPlayerSquareX(OrigTact[i + 1].RunToX * 1000 / 15 + 33);
                        YResult = FindPlayerSquareY(OrigTact[i + 1].RunToY * 1500 / 18 + 41);
                        ratioX = XScalePlayer[XResult / 3 + YResult / 3 * 5][X];
                        CurrentPosX = posns->Player[i].x;
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                        RunPosX = (OrigTact[i + 1].RunToX * 1000 / 15 + 33) * ratioX;
                        ratioX = abs(CurrentPosX - RunPosX);
                        ratioX = ratioX / 5.0f;
                        RunPosX = CurrentPosX - ratioX * (5 - Y);
                        posns->Player[i].x = RunPosX;
                    }
                }
            } else if (XDiff > 0 && YDiff > 0 && Possess == 0) {
                for (X = 0; X < 5; X++) {
                    for (Y = 3; Y < 6; Y++) {
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][4];
                        XResult = FindPlayerSquareX(OrigTact[i + 1].RunToX * 1000 / 15 + 33);
                        YResult = FindPlayerSquareY(OrigTact[i + 1].RunToY * 1500 / 18 + 41);
                        ratioX = XScalePlayer[XResult / 3 + YResult / 3 * 5][X];
                        CurrentPosX = posns->Player[i].x;
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                        RunPosX = (OrigTact[i + 1].RunToX * 1000 / 15 + 33) * ratioX;
                        ratioX = abs(CurrentPosX - RunPosX);
                        ratioX = ratioX / 5.0f;
                        RunPosX = CurrentPosX + ratioX * Y;
                        posns->Player[i].x = RunPosX;
                    }
                }
            }
        }
    }

    for (i = 0; i < 10; i++) {
        XDiff = OrigTact[i + 1].DefRunToX * 1000 / 15 - OrigTact[i + 1].HoldX * 1000 / 15;
        YDiff = OrigTact[i + 1].DefRunToY * 1500 / 18 - OrigTact[i + 1].HoldY * 1500 / 18;
        if (OrigTact[i + 1].DefRunToX >= 0) {
            if (YDiff < 0 && Possess == 1) {
                for (X = 0; X < 5; X++) {
                    for (Y = 0; Y < 3; Y++) {
                        XResult = FindPlayerSquareX(OrigTact[i + 1].DefRunToX * 1000 / 15 + 33);
                        YResult = FindPlayerSquareY(OrigTact[i + 1].DefRunToY * 1500 / 18 + 41);
                        posns = &GameTactic.Possession[Possess].BallGrid[5][X];
                        CurrentPosY = posns->Player[i].y;
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                        ratioY = FindYRatio(XResult / 3, YResult / 3, OrigTact[i + 1].DefRunToY * 1500 / 18 + 41, Y);
                        // BUG: this is the row that he runs forward to, not the one that he falls back to
                        YResult = FindPlayerSquareY(OrigTact[i + 1].RunToY * 1500 / 18 + 41);
                        if (YResult < 6) {
                            ratioY *= ScalePlayerDef[YResult];
                        } else if (YResult < 12) {
                            ratioY *= ScalePlayerMid[YResult];
                        } else {
                            ratioY *= ScalePlayerFor[YResult];
                        }
                        RunPosY = (OrigTact[i + 1].DefRunToY * 1500 / 18 + 41) * ratioY;
                        ratioY = abs(CurrentPosY - RunPosY);
                        ratioY = ratioY / 5.0f;
                        RunPosY = CurrentPosY - ratioY * (5 - Y);
                        posns->Player[i].y = RunPosY;
                    }
                }
            }

            if (XDiff < 0 && YDiff < 0 && Possess == 1) {
                for (X = 0; X < 5; X++) {
                    for (Y = 0; Y < 3; Y++) {
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][0];
                        XResult = FindPlayerSquareX(OrigTact[i + 1].DefRunToX * 1000 / 15 + 33);
                        YResult = FindPlayerSquareY(OrigTact[i + 1].DefRunToY * 1500 / 18 + 41);
                        ratioX = XScalePlayer[XResult / 3 + YResult / 3 * 5][X];
                        CurrentPosX = posns->Player[i].x;
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                        RunPosX = (OrigTact[i + 1].DefRunToX * 1000 / 15 + 33) * ratioX;
                        ratioX = abs(CurrentPosX - RunPosX);
                        ratioX = ratioX / 5.0f;
                        RunPosX = CurrentPosX - ratioX * (5 - Y);
                        posns->Player[i].x = RunPosX;
                    }
                }
            } else if (XDiff > 0 && YDiff < 0 && Possess == 1) {
                for (X = 0; X < 5; X++) {
                    for (Y = 0; Y < 3; Y++) {
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][4];
                        XResult = FindPlayerSquareX(OrigTact[i + 1].DefRunToX * 1000 / 15 + 33);
                        YResult = FindPlayerSquareY(OrigTact[i + 1].DefRunToY * 1500 / 18 + 41);
                        ratioX = XScalePlayer[XResult / 3 + YResult / 3 * 5][X];
                        CurrentPosX = posns->Player[i].x;
                        posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                        RunPosX = (OrigTact[i + 1].DefRunToX * 1000 / 15 + 33) * ratioX;
                        ratioX = abs(CurrentPosX - RunPosX);
                        ratioX = ratioX / 5.0f;
                        RunPosX = CurrentPosX + ratioX * Y;
                        posns->Player[i].x = RunPosX;
                    }
                }
            }
        }
    }
}

/*
================
ConvertTactic

Turns the positions of NewGenerate() into the units of the match, which are smaller by 126 to 100
================
*/
void ConvertTactic(short Possess)
{
    short i;
    short X;
    short Y;
    AllPlayerPosnsT *posns;

    for (i = 0; i < 10; i++) {
        for (X = 0; X < 5; X++) {
            for (Y = 0; Y < 6; Y++) {
                posns = &GameTactic.Possession[Possess].BallGrid[Y][X];
                posns->Player[i].x = posns->Player[i].x * 126 / 100;
                posns->Player[i].y = posns->Player[i].y * 126 / 100;
            }
        }
    }

    for (i = 0; i < 10; i++) {
        posns = &GameTactic.Possession[Possess].Corners[0];
        posns->Player[i].x = posns->Player[i].x * 126 / 100;
        posns->Player[i].y = posns->Player[i].y * 126 / 100;
        posns = &GameTactic.Possession[Possess].Corners[1];
        posns->Player[i].x = posns->Player[i].x * 126 / 100;
        posns->Player[i].y = posns->Player[i].y * 126 / 100;
        posns = &GameTactic.Possession[Possess].Kickoff;
        posns->Player[i].x = posns->Player[i].x * 126 / 100;
        posns->Player[i].y = posns->Player[i].y * 126 / 100;
        posns = &GameTactic.Possession[Possess].GoalKick;
        posns->Player[i].x = posns->Player[i].x * 126 / 100;
        posns->Player[i].y = posns->Player[i].y * 126 / 100;
    }
}

/*
================
FindPlayerSquareX

Gives back the column of the tactic, 0 to 14, that a place across the pitch lies in
================
*/
static short FindPlayerSquareX(short Pos)
{
    if (Pos < 66) {
        return 0;
    } else if (Pos < 132) {
        return 1;
    } else if (Pos < 198) {
        return 2;
    } else if (Pos < 264) {
        return 3;
    } else if (Pos < 330) {
        return 4;
    } else if (Pos < 396) {
        return 5;
    } else if (Pos < 462) {
        return 6;
    } else if (Pos < 528) {
        return 7;
    } else if (Pos < 594) {
        return 8;
    } else if (Pos < 660) {
        return 9;
    } else if (Pos < 726) {
        return 10;
    } else if (Pos < 792) {
        return 11;
    } else if (Pos < 858) {
        return 12;
    } else if (Pos < 924) {
        return 13;
    }

    return 14;
}

/*
================
FindPlayerSquareY

Gives back the row of the tactic, 0 to 17, that a place along the pitch lies in
================
*/
static short FindPlayerSquareY(short Pos)
{
    if (Pos < 83) {
        return 0;
    } else if (Pos < 166) {
        return 1;
    } else if (Pos < 249) {
        return 2;
    } else if (Pos < 332) {
        return 3;
    } else if (Pos < 415) {
        return 4;
    } else if (Pos < 498) {
        return 5;
    } else if (Pos < 581) {
        return 6;
    } else if (Pos < 664) {
        return 7;
    } else if (Pos < 747) {
        return 8;
    } else if (Pos < 830) {
        return 9;
    } else if (Pos < 913) {
        return 10;
    } else if (Pos < 996) {
        return 11;
    } else if (Pos < 1079) {
        return 12;
    } else if (Pos < 1162) {
        return 13;
    } else if (Pos < 1245) {
        return 14;
    } else if (Pos < 1328) {
        return 15;
    } else if (Pos < 1411) {
        return 16;
    }

    return 17;
}

/*
================
FindYRatio

Gives back by how much a player's place along the pitch is multiplied while the ball is in row Y: the average of what YScalePlayer has for his
own block and for the one in front of it or behind it. XResult and YResult are the player's block.
================
*/
static float FindYRatio(short XResult, short YResult, float PlayerYPos, short Y)
{
    float scale1;
    float scale2;
    float scale3;

    scale1 = YScalePlayer[XResult + YResult * 5][Y];
    // guess: the neighbour that he is nearer to is meant. But this is his place on the whole pitch, 0.5 to 1.5, not in rows of blocks, so for the
    // rows 1 to 5 it is always the one behind his own
    PlayerYPos = PlayerYPos / 1500.0f + 0.5;
    if (YResult < PlayerYPos) {
        YResult++;
    } else if (YResult > PlayerYPos) {
        YResult--;
        if (Y == 5 && YResult == 4) {
            YResult = 5;
        }
    }

    if (YResult < 0) {
        YResult = 0;
    } else if (YResult > 5) {
        YResult = 5;
    }

    // guess: the ball's row Y is meant as the second index, as above
    scale2 = YScalePlayer[XResult + YResult * 5][YResult];
    scale3 = scale1 + scale2;
    return scale3 * 0.5f;
}

/*
================
find_tactic_blocks

Chooses the pattern of positions for both teams, from the block of the pitch that the ball is flying to or from the kick that is to be taken. The
longer a team has had the ball, the further forward the block. get_tactic_targets() uses new_block. The neighbouring blocks in new_blockx and
new_blocky and their percentages are worked out as well, but it only looks whether they have changed.
================
*/
void find_tactic_blocks(void)
{
    short new_ypos;
    int tempy;
    int tempx;
    short temp_new_block[2];
    short temp_new_blockx[2];
    short temp_new_blocky[2];
    short temp_new_blockx_percent[2];
    short temp_new_blocky_percent[2];
    static short temp_possession = 0;
    static short poss_timer = 5;

    if (game_status != STATUS_GAME_IN_PROGRESS) {
        poss_timer = 5;
    }

    if (temp_possession != possession) {
        poss_timer++;
        if (poss_timer > 5) {
            temp_possession = possession;
            poss_timer = 0;
        }
    }

    if (corner_timer != 0) {
        return;
    }

    if (game_status == STATUS_ACTIVATE_SPFK || game_status == STATUS_ACTIVATE_SPFK_2) {
        return;
    }

    if (game_status == STATUS_ACTIVATE_CORNER || (game_status == STATUS_ACTIVATE_PENALTY && match_portion < 4)) {
        new_block[possession] = BLOCK_CORNER;
        new_blockx[possession] = BLOCK_CORNER;
        new_blockx_percent[possession] = 100;
        new_blocky[possession] = BLOCK_CORNER;
        new_blocky_percent[possession] = 100;

        // the other team stands as if the ball were in front of its own goal
        new_block[possession ^ 1] = BLOCKS + 2;
        new_blockx[possession ^ 1] = BLOCKS + 2;
        new_blockx_percent[possession ^ 1] = 100;
        new_blocky[possession ^ 1] = BLOCKS + 2;
        new_blocky_percent[possession ^ 1] = 100;
    } else if (game_status == STATUS_WAIT_FOR_GOAL || game_status == STATUS_ACTIVATE_GOAL || game_status == STATUS_WAIT_FOR_KICKOFF ||
            game_status == STATUS_ACTIVATE_HALF || game_status == STATUS_ACTIVATE_HALF_2 || game_status == STATUS_WAITING_FOR_KICKOFF) {
        new_block[kickoff_team] = BLOCK_KICKOFF;
        new_blockx[kickoff_team] = BLOCK_KICKOFF;
        new_blockx_percent[kickoff_team] = 100;
        new_blocky[kickoff_team] = BLOCK_KICKOFF;
        new_blocky_percent[kickoff_team] = 100;

        new_block[kickoff_team ^ 1] = BLOCKS + BLOCK_KICKOFF;
        new_blockx[kickoff_team ^ 1] = BLOCKS + BLOCK_KICKOFF;
        new_blockx_percent[kickoff_team ^ 1] = 100;
        new_blocky[kickoff_team ^ 1] = BLOCKS + BLOCK_KICKOFF;
        new_blocky_percent[kickoff_team ^ 1] = 100;
    } else if (game_status == STATUS_ACTIVATE_GOALKICK || game_status == STATUS_ACTIVATE_KICK_FROM_HANDS ||
            game_status == STATUS_WAIT_FOR_GOALKICK || game_status == STATUS_WAIT_FOR_KICK_FROM_HANDS) {
        new_block[kickoff_team] = BLOCK_GOALKICK;
        new_blockx[kickoff_team] = BLOCK_GOALKICK;
        new_blockx_percent[kickoff_team] = 100;
        new_blocky[kickoff_team] = BLOCK_GOALKICK;
        new_blocky_percent[kickoff_team] = 100;

        new_block[kickoff_team ^ 1] = BLOCKS + BLOCK_GOALKICK;
        new_blockx[kickoff_team ^ 1] = BLOCKS + BLOCK_GOALKICK;
        new_blockx_percent[kickoff_team ^ 1] = 100;
        new_blocky[kickoff_team ^ 1] = BLOCKS + BLOCK_GOALKICK;
        new_blocky_percent[kickoff_team ^ 1] = 100;
    } else {
        tempx = (predicted_xpos - X_SEGMENT1) * 100 / (X_SEGMENT2 - X_SEGMENT1);
        if (predicted_xpos > X_SEGMENT5) {
            tempx -= 400;
            if (tempx > 50) {
                new_block[which_way] = 4;
                new_blockx[which_way] = 4;
                new_blockx_percent[which_way] = 100;

                new_block[which_way ^ 1] = 0;
                new_blockx[which_way ^ 1] = 0;
                new_blockx_percent[which_way ^ 1] = 100;
            } else {
                new_block[which_way] = 4;
                new_blockx[which_way] = 3;
                new_blockx_percent[which_way] = tempx + 50;

                new_block[which_way ^ 1] = 1;
                new_blockx[which_way ^ 1] = 0;
                new_blockx_percent[which_way ^ 1] = tempx + 50;
            }
        } else if (predicted_xpos > X_SEGMENT4) {
            tempx -= 300;
            if (tempx > 50) {
                new_block[which_way] = 4;
                new_blockx[which_way] = 3;
                new_blockx_percent[which_way] = tempx - 50;

                new_block[which_way ^ 1] = 1;
                new_blockx[which_way ^ 1] = 0;
                new_blockx_percent[which_way ^ 1] = tempx - 50;
            } else {
                new_block[which_way] = 3;
                new_blockx[which_way] = 2;
                new_blockx_percent[which_way] = tempx + 50;

                new_block[which_way ^ 1] = 2;
                new_blockx[which_way ^ 1] = 1;
                new_blockx_percent[which_way ^ 1] = tempx + 50;
            }
        } else if (predicted_xpos > X_SEGMENT3) {
            tempx -= 200;
            if (tempx > 50) {
                new_block[which_way] = 3;
                new_blockx[which_way] = 2;
                new_blockx_percent[which_way] = tempx - 50;

                new_block[which_way ^ 1] = 2;
                new_blockx[which_way ^ 1] = 1;
                new_blockx_percent[which_way ^ 1] = tempx - 50;
            } else {
                new_block[which_way] = 2;
                new_blockx[which_way] = 1;
                new_blockx_percent[which_way] = tempx + 50;

                new_block[which_way ^ 1] = 3;
                new_blockx[which_way ^ 1] = 2;
                new_blockx_percent[which_way ^ 1] = tempx + 50;
            }
        } else if (predicted_xpos > X_SEGMENT2) {
            tempx -= 100;
            if (tempx > 50) {
                new_block[which_way] = 2;
                new_blockx[which_way] = 1;
                new_blockx_percent[which_way] = tempx - 50;

                new_block[which_way ^ 1] = 3;
                new_blockx[which_way ^ 1] = 2;
                new_blockx_percent[which_way ^ 1] = tempx - 50;
            } else {
                new_block[which_way] = 1;
                new_blockx[which_way] = 0;
                new_blockx_percent[which_way] = tempx + 50;

                new_block[which_way ^ 1] = 4;
                new_blockx[which_way ^ 1] = 3;
                new_blockx_percent[which_way ^ 1] = tempx + 50;
            }
        } else {
            if (tempx > 50) {
                new_block[which_way] = 1;
                new_blockx[which_way] = 0;
                new_blockx_percent[which_way] = tempx - 50;

                new_block[which_way ^ 1] = 4;
                new_blockx[which_way ^ 1] = 3;
                new_blockx_percent[which_way ^ 1] = tempx - 50;
            } else {
                new_block[which_way] = 0;
                new_blockx[which_way] = 0;
                new_blockx_percent[which_way] = 100;

                new_block[which_way ^ 1] = 4;
                new_blockx[which_way ^ 1] = 4;
                new_blockx_percent[which_way ^ 1] = 100;
            }
        }

        temp_new_block[0] = new_block[0];
        temp_new_block[1] = new_block[1];
        temp_new_blockx[0] = new_blockx[0];
        temp_new_blockx[1] = new_blockx[1];
        temp_new_blocky[0] = new_blocky[0];
        temp_new_blocky[1] = new_blocky[1];
        temp_new_blockx_percent[0] = new_blockx_percent[0];
        temp_new_blockx_percent[1] = new_blockx_percent[1];
        temp_new_blocky_percent[0] = new_blocky_percent[0];
        temp_new_blocky_percent[1] = new_blocky_percent[1];

        new_ypos = predicted_ypos;
        if (game_status == STATUS_GAME_IN_PROGRESS) {
            if (possession == which_way) {
                new_ypos = predicted_ypos + possession_timer[possession];
            } else {
                new_ypos = predicted_ypos - possession_timer[possession];
            }
        }

        tempy = (new_ypos - Y_SEGMENT1) * 100 / (Y_SEGMENT2 - Y_SEGMENT1);
        if (new_ypos > Y_SEGMENT6) {
            tempy -= 500;
            if (tempy > 50) {
                new_block[which_way] += 25;
                new_blockx[which_way] += 25;
                new_blocky[which_way] = new_block[which_way];
                new_blocky_percent[which_way] = 100;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1];
                new_blocky_percent[which_way ^ 1] = 100;
            } else {
                new_blocky[which_way] = new_block[which_way] + 20;
                new_block[which_way] += 25;
                new_blockx[which_way] += 25;
                new_blocky_percent[which_way] = tempy + 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1];
                new_block[which_way ^ 1] += 5;
                new_blockx[which_way ^ 1] += 5;
                new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT5) {
            tempy -= 400;
            if (tempy > 50) {
                new_blocky[which_way] = new_block[which_way] + 20;
                new_block[which_way] += 25;
                new_blockx[which_way] += 25;
                new_blocky_percent[which_way] = tempy - 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1];
                new_block[which_way ^ 1] += 5;
                new_blockx[which_way ^ 1] += 5;
                new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                new_blocky[which_way] = new_block[which_way] + 15;
                new_block[which_way] += 20;
                new_blockx[which_way] += 20;
                new_blocky_percent[which_way] = tempy + 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 5;
                new_block[which_way ^ 1] += 10;
                new_blockx[which_way ^ 1] += 10;
                new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT4) {
            tempy -= 300;
            if (tempy > 50) {
                new_blocky[which_way] = new_block[which_way] + 15;
                new_block[which_way] += 20;
                new_blockx[which_way] += 20;
                new_blocky_percent[which_way] = tempy - 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 5;
                new_block[which_way ^ 1] += 10;
                new_blockx[which_way ^ 1] += 10;
                new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                new_blocky[which_way] = new_block[which_way] + 10;
                new_block[which_way] += 15;
                new_blockx[which_way] += 15;
                new_blocky_percent[which_way] = tempy + 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 10;
                new_block[which_way ^ 1] += 15;
                new_blockx[which_way ^ 1] += 15;
                new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT3) {
            tempy -= 200;
            if (tempy > 50) {
                new_blocky[which_way] = new_block[which_way] + 10;
                new_block[which_way] += 15;
                new_blockx[which_way] += 15;
                new_blocky_percent[which_way] = tempy - 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 10;
                new_block[which_way ^ 1] += 15;
                new_blockx[which_way ^ 1] += 15;
                new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                new_blocky[which_way] = new_block[which_way] + 5;
                new_block[which_way] += 10;
                new_blockx[which_way] += 10;
                new_blocky_percent[which_way] = tempy + 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 15;
                new_block[which_way ^ 1] += 20;
                new_blockx[which_way ^ 1] += 20;
                new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT2) {
            tempy -= 100;
            if (tempy > 50) {
                new_blocky[which_way] = new_block[which_way] + 5;
                new_block[which_way] += 10;
                new_blockx[which_way] += 10;
                new_blocky_percent[which_way] = tempy - 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 15;
                new_block[which_way ^ 1] += 20;
                new_blockx[which_way ^ 1] += 20;
                new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                new_blocky[which_way] = new_block[which_way];
                new_block[which_way] += 5;
                new_blockx[which_way] += 5;
                new_blocky_percent[which_way] = tempy + 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 20;
                new_block[which_way ^ 1] += 25;
                new_blockx[which_way ^ 1] += 25;
                new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else {
            if (tempy > 50) {
                new_blocky[which_way] = new_block[which_way];
                new_block[which_way] += 5;
                new_blockx[which_way] += 5;
                new_blocky_percent[which_way] = tempy - 50;

                new_blocky[which_way ^ 1] = new_block[which_way ^ 1] + 20;
                new_block[which_way ^ 1] += 25;
                new_blockx[which_way ^ 1] += 25;
                new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                new_blocky[which_way] = new_block[which_way];
                new_blocky_percent[which_way] = 100;

                new_block[which_way ^ 1] += 25;
                new_blockx[which_way ^ 1] += 25;
                new_blocky[which_way ^ 1] = new_block[which_way ^ 1];
                new_blocky_percent[which_way ^ 1] = 100;
            }
        }

        new_ypos = predicted_ypos;
        tempy = (new_ypos - Y_SEGMENT1) * 100 / (Y_SEGMENT2 - Y_SEGMENT1);
        if (new_ypos > Y_SEGMENT6) {
            tempy -= 500;
            if (tempy > 50) {
                temp_new_block[which_way] += 25;
                temp_new_blockx[which_way] += 25;
                temp_new_blocky[which_way] = temp_new_block[which_way];
                temp_new_blocky_percent[which_way] = 100;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1];
                temp_new_blocky_percent[which_way ^ 1] = 100;
            } else {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 20;
                temp_new_block[which_way] += 25;
                temp_new_blockx[which_way] += 25;
                temp_new_blocky_percent[which_way] = tempy + 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1];
                temp_new_block[which_way ^ 1] += 5;
                temp_new_blockx[which_way ^ 1] += 5;
                temp_new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT5) {
            tempy -= 400;
            if (tempy > 50) {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 20;
                temp_new_block[which_way] += 25;
                temp_new_blockx[which_way] += 25;
                temp_new_blocky_percent[which_way] = tempy - 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1];
                temp_new_block[which_way ^ 1] += 5;
                temp_new_blockx[which_way ^ 1] += 5;
                temp_new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 15;
                temp_new_block[which_way] += 20;
                temp_new_blockx[which_way] += 20;
                temp_new_blocky_percent[which_way] = tempy + 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 5;
                temp_new_block[which_way ^ 1] += 10;
                temp_new_blockx[which_way ^ 1] += 10;
                temp_new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT4) {
            tempy -= 300;
            if (tempy > 50) {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 15;
                temp_new_block[which_way] += 20;
                temp_new_blockx[which_way] += 20;
                temp_new_blocky_percent[which_way] = tempy - 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 5;
                temp_new_block[which_way ^ 1] += 10;
                temp_new_blockx[which_way ^ 1] += 10;
                temp_new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 10;
                temp_new_block[which_way] += 15;
                temp_new_blockx[which_way] += 15;
                temp_new_blocky_percent[which_way] = tempy + 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 10;
                temp_new_block[which_way ^ 1] += 15;
                temp_new_blockx[which_way ^ 1] += 15;
                temp_new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT3) {
            tempy -= 200;
            if (tempy > 50) {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 10;
                temp_new_block[which_way] += 15;
                temp_new_blockx[which_way] += 15;
                temp_new_blocky_percent[which_way] = tempy - 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 10;
                temp_new_block[which_way ^ 1] += 15;
                temp_new_blockx[which_way ^ 1] += 15;
                temp_new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 5;
                temp_new_block[which_way] += 10;
                temp_new_blockx[which_way] += 10;
                temp_new_blocky_percent[which_way] = tempy + 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 15;
                temp_new_block[which_way ^ 1] += 20;
                temp_new_blockx[which_way ^ 1] += 20;
                temp_new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else if (new_ypos > Y_SEGMENT2) {
            tempy -= 100;
            if (tempy > 50) {
                temp_new_blocky[which_way] = temp_new_block[which_way] + 5;
                temp_new_block[which_way] += 10;
                temp_new_blockx[which_way] += 10;
                temp_new_blocky_percent[which_way] = tempy - 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 15;
                temp_new_block[which_way ^ 1] += 20;
                temp_new_blockx[which_way ^ 1] += 20;
                temp_new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                temp_new_blocky[which_way] = temp_new_block[which_way];
                temp_new_block[which_way] += 5;
                temp_new_blockx[which_way] += 5;
                temp_new_blocky_percent[which_way] = tempy + 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 20;
                temp_new_block[which_way ^ 1] += 25;
                temp_new_blockx[which_way ^ 1] += 25;
                temp_new_blocky_percent[which_way ^ 1] = tempy + 50;
            }
        } else {
            if (tempy > 50) {
                temp_new_blocky[which_way] = temp_new_block[which_way];
                temp_new_block[which_way] += 5;
                temp_new_blockx[which_way] += 5;
                temp_new_blocky_percent[which_way] = tempy - 50;

                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1] + 20;
                temp_new_block[which_way ^ 1] += 25;
                temp_new_blockx[which_way ^ 1] += 25;
                temp_new_blocky_percent[which_way ^ 1] = tempy - 50;
            } else {
                temp_new_blocky[which_way] = temp_new_block[which_way];
                temp_new_blocky_percent[which_way] = 100;

                temp_new_block[which_way ^ 1] += 25;
                temp_new_blockx[which_way ^ 1] += 25;
                temp_new_blocky[which_way ^ 1] = temp_new_block[which_way ^ 1];
                temp_new_blocky_percent[which_way ^ 1] = 100;
            }
        }

        if ((temp_possession ^ 1) == which_way) {
            if (new_ypos > Y_SEGMENT5 && game_status == STATUS_GAME_IN_PROGRESS) {
                new_block[temp_possession ^ 1] = temp_new_block[temp_possession ^ 1];
                new_blockx[temp_possession ^ 1] = temp_new_blockx[temp_possession ^ 1];
                new_blocky[temp_possession ^ 1] = temp_new_blocky[temp_possession ^ 1];
            } else {
                new_block[temp_possession ^ 1] = temp_new_block[temp_possession ^ 1] + BLOCKS;
                new_blockx[temp_possession ^ 1] = temp_new_blockx[temp_possession ^ 1] += BLOCKS;
                new_blocky[temp_possession ^ 1] = temp_new_blocky[temp_possession ^ 1] += BLOCKS;
            }
        } else {
            if (new_ypos < Y_SEGMENT2 && game_status == STATUS_GAME_IN_PROGRESS) {
                new_block[temp_possession ^ 1] = temp_new_block[temp_possession ^ 1];
                new_blockx[temp_possession ^ 1] = temp_new_blockx[temp_possession ^ 1];
                new_blocky[temp_possession ^ 1] = temp_new_blocky[temp_possession ^ 1];
            } else {
                new_block[temp_possession ^ 1] = temp_new_block[temp_possession ^ 1] + BLOCKS;
                new_blockx[temp_possession ^ 1] = temp_new_blockx[temp_possession ^ 1] += BLOCKS;
                new_blocky[temp_possession ^ 1] = temp_new_blocky[temp_possession ^ 1] += BLOCKS;
            }
        }
    }
}

/*
================
get_tactic_targets

Sends each player who is free to the place that he has in the pattern of his team, if find_tactic_blocks() has chosen another one since the last
time; during play it does so only every fifteenth time. The two teams play in opposite directions, so one of them gets it turned round. At a throw-in
everybody stands a little nearer to the side of the ball.
================
*/
void get_tactic_targets(void)
{
    short tempy;
    short tempx;
    short count;
    short actual;
    short teamloop;
    static short timer;

    if (old_blocky_percent[0] == new_blocky_percent[0] && old_blocky[0] == new_blocky[0] && old_blockx_percent[0] == new_blockx_percent[0] &&
            old_blockx[0] == new_blockx[0] && old_block[0] == new_block[0]) {
        return;
    }

    timer++;
    timer %= 15;

    if (game_status == STATUS_GAME_IN_PROGRESS && timer != 0) {
        return;
    }

    for (teamloop = 0; teamloop < 2; teamloop++) {
        for (count = 0; count < 15; count++) {
            actual = position_swap_table[teamloop][count + 1];
            if (sprite[actual].disabled != 0) {
                continue;
            }
            if (ActionData[sprite[actual].action].Active == 0 || sprite[actual].action == ACTION_PLAYER_CORNER_DEFEND ||
                    sprite[actual].offside_timer != 0 || (marker_selected == actual && game_status != STATUS_GAME_IN_PROGRESS) ||
                    (actual == kickoff_taker && (game_status == STATUS_WAITING_FOR_KICKOFF || game_status == STATUS_WAIT_FOR_KICKOFF))) {
                continue;
            }

            sprite[actual].PlayedOutfield = 1;
            if (which_way != teamloop) {
                if (teamloop == 0) {
                    tempx = team_a_tactic_buffer[new_block[teamloop]][count][0];
                } else {
                    tempx = team_b_tactic_buffer[new_block[teamloop]][count][0];
                }

                if (game_status == STATUS_ACTIVATE_THROW_IN) {
                    if (throw_in_x > CENTRELINE_X) {
                        sprite[actual].targetx = TOUCHLINE_RIGHT - tempx * 85 / 100;
                    } else {
                        sprite[actual].targetx = TOUCHLINE_RIGHT - tempx;
                        sprite[actual].targetx -= (sprite[actual].targetx - TOUCHLINE_LEFT) * 15 / 100;
                    }
                } else {
                    sprite[actual].targetx = TOUCHLINE_RIGHT - tempx;
                }
                sprite[actual].tacticx = sprite[actual].targetx;

                if (teamloop == 0) {
                    tempy = team_a_tactic_buffer[new_block[teamloop]][count][1];
                } else {
                    tempy = team_b_tactic_buffer[new_block[teamloop]][count][1];
                }

                sprite[actual].targety = GOALLINE_BOTTOM - tempy;
                sprite[actual].tacticy = GOALLINE_BOTTOM - tempy;
            } else {
                if (teamloop == 0) {
                    tempx = team_a_tactic_buffer[new_block[teamloop]][count][0];
                } else {
                    tempx = team_b_tactic_buffer[new_block[teamloop]][count][0];
                }

                if (game_status == STATUS_ACTIVATE_THROW_IN) {
                    if (throw_in_x < CENTRELINE_X) {
                        sprite[actual].targetx = tempx * 85 / 100 + TOUCHLINE_LEFT;
                    } else {
                        sprite[actual].targetx = tempx + TOUCHLINE_LEFT;
                        sprite[actual].targetx += (TOUCHLINE_RIGHT - sprite[actual].targetx) * 15 / 100;
                    }
                } else {
                    sprite[actual].targetx = tempx + TOUCHLINE_LEFT;
                }
                sprite[actual].tacticx = sprite[actual].targetx;

                if (teamloop == 0) {
                    tempy = team_a_tactic_buffer[new_block[teamloop]][count][1];
                } else {
                    tempy = team_b_tactic_buffer[new_block[teamloop]][count][1];
                }

                sprite[actual].targety = tempy + GOALLINE_TOP;
                sprite[actual].tacticy = tempy + GOALLINE_TOP;
            }
        }

        old_blocky_percent[teamloop] = new_blocky_percent[teamloop];
        old_blocky[teamloop] = new_blocky[teamloop];
        old_blockx_percent[teamloop] = new_blockx_percent[teamloop];
        old_blockx[teamloop] = new_blockx[teamloop];
        old_block[teamloop] = new_block[teamloop];
    }
}

/*
================
TacticShape

Makes the patterns of a team wider or narrower by GeneralTacticCD, and moves them forward or back by GeneralTacticAB. Nothing in the game sets the
two, so they are always 0 and the patterns stay as they are.
================
*/
void TacticShape(void)
{
    short i;
    short j;
    short X;
    short Y;
    short temp;
    short temp2;
    short temp3;
    AllPlayerPosnsT *posns;

    printf("TacticShape()\n");

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 10; i++) {
            for (X = 0; X < 5; X++) {
                for (Y = 0; Y < 6; Y++) {
                    posns = &GameTactic.Possession[j].BallGrid[Y][X];
                    temp = posns->Player[i].x;
                    if (GeneralTacticCD < 0) {
                        if (temp < PITCH_WIDTH / 2) {
                            // guess: PITCH_WIDTH / 2 - temp is meant, as on the other side
                            temp2 = PITCH_WIDTH - temp;
                            temp3 = 4 - abs(GeneralTacticCD);
                            temp2 /= temp3 * 3;
                            temp += temp2;
                        } else {
                            temp2 = temp - PITCH_WIDTH / 2;
                            temp3 = 4 - abs(GeneralTacticCD);
                            temp2 /= temp3 * 3;
                            temp -= temp2;
                        }
                    } else if (GeneralTacticCD > 0) {
                        if (temp < PITCH_WIDTH / 2) {
                            // guess: PITCH_WIDTH / 2 - temp is meant, as on the other side
                            temp2 = PITCH_WIDTH - temp;
                            temp3 = 4 - GeneralTacticCD;
                            temp2 /= temp3 * 3;
                            temp -= temp2;
                            if (temp < YARD_SCALE * 2) {
                                temp = YARD_SCALE * 2;
                            }
                        } else {
                            temp2 = temp - PITCH_WIDTH / 2;
                            temp3 = 4 - GeneralTacticCD;
                            temp2 /= temp3 * 3;
                            temp += temp2;
                            if (temp > PITCH_WIDTH - YARD_SCALE * 2) {
                                temp = PITCH_WIDTH - YARD_SCALE * 2;
                            }
                        }
                    }

                    posns->Player[i].x = temp;

                    temp = posns->Player[i].y;
                    if (GeneralTacticAB > 0) {
                        temp2 = temp;
                        temp3 = 16 - GeneralTacticAB;
                        temp2 /= temp3 * 15;
                        temp += temp2;
                        if (temp > PITCH_LENGTH - YARD_SCALE) {
                            temp = PITCH_LENGTH - YARD_SCALE;
                        }
                    } else if (GeneralTacticAB < 0) {
                        temp2 = PITCH_LENGTH - temp;
                        temp3 = 16 - abs(GeneralTacticAB);
                        temp2 /= temp3 * 15;
                        temp -= temp2;
                        if (temp < YARD_SCALE) {
                            temp = YARD_SCALE;
                        }
                    }

                    posns->Player[i].y = temp;
                }
            }
        }
    }
}
