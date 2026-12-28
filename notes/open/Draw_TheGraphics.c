// Draw_TheGraphics (menus/m_mn29.c, 1168 bytes): 0 of 292 instructions differ, but the content of three statements can't be seen
//
// OPEN: what stood in the place of the statement "Length2 = A * ShotsA / 10;" and its likes for the other two comparisons (lines 239, 268 and 296).
// All that the original has left of it is a second 10 in a register, so it divided something by 10, and nothing uses the result. What was divided
// can't be seen: `Length2 = A / 10;` gives the same code, and nothing around the three places shows it. The arm for no shots at all has only `A =
// 50;`, and the possession above goes straight on to Length. Without the three statements 12 differ, with `A = A * ShotsH; A = A / 10;` 58.
/*
================
Draw_TheGraphics

The dark box with the four bars that compare possession, all shots, shots on target and corners: the home team in red from the left, the visitors in
blue from the right
================
*/
void Draw_TheGraphics(short x, short y, short w, short h, short tabrows)
{
    short Temp;
    short Length;
    short Length2;
    short A;

    DoColour(2, 0);
    DoTransFill(140, 160, 360, 262, 50);
    DoBox(140, 160, 360, 262);

    Temp = 24;

    Length = Temp * PossesionH / 10;
    Length2 = 240 - Length;
    DoShadedFill(200, 182, Length, 20, 100, 0, 0, 100, 50, 50, 50, 0, 0, 50, 50, 50);
    DoShadedFill(200 + Length, 182, Length2, 20, 50, 50, 50, 0, 0, 50, 50, 50, 100, 0, 0, 100);

    if (ShotsH + ShotsA != 0) {
        A = 1000 / (ShotsH + ShotsA);
        A = A * ShotsH / 10;
        Length2 = A * ShotsA / 10;
    } else {
        A = 50;
    }
    Length = Temp * A / 10;
    Length2 = 240 - Length;
    DoShadedFill(200, 226, Length, 20, 100, 0, 0, 100, 50, 50, 50, 0, 0, 50, 50, 50);
    DoShadedFill(200 + Length, 226, Length2, 20, 50, 50, 50, 0, 0, 50, 50, 50, 100, 0, 0, 100);

    if (ShotsOnH + ShotsOnA != 0) {
        A = 1000 / (ShotsOnH + ShotsOnA);
        A = A * ShotsOnH / 10;
        Length2 = A * ShotsOnA / 10;
    } else {
        A = 50;
    }
    Length = Temp * A / 10;
    Length2 = 240 - Length;
    DoShadedFill(200, 270, Length, 20, 100, 0, 0, 100, 50, 50, 50, 0, 0, 50, 50, 50);
    DoShadedFill(200 + Length, 270, Length2, 20, 50, 50, 50, 0, 0, 50, 50, 50, 100, 0, 0, 100);

    if (CornersH + CornersA != 0) {
        A = 1000 / (CornersH + CornersA);
        A = A * CornersH / 10;
        Length2 = A * CornersA / 10;
    } else {
        A = 50;
    }
    Length = Temp * A / 10;
    Length2 = 240 - Length;
    DoShadedFill(200, 314, Length, 20, 100, 0, 0, 100, 50, 50, 50, 0, 0, 50, 50, 50);
    DoShadedFill(200 + Length, 314, Length2, 20, 50, 50, 50, 0, 0, 50, 50, 50, 100, 0, 0, 100);
}
