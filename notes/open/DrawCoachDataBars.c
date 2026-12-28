// DrawCoachDataBars (menus/j_mn21.c, 1512 bytes): 59 of 378 instructions differ
//
// OPEN: two things. The limit of 10 for the first three bars: the original copies bar_w into another register, limits it there and takes the colour
// from the copy (151D54 to 151D7C), here the colour comes from bar_w itself. 108 combinations of `if`, `?:`, the limit in front of the colour, behind
// it and within the call were tried. And in front of the ground of the two bars (lines 1485 and 1513) the original keeps the test for a division by 0
// and two more numbers 100, so three divisions by 100 stood there whose results nothing uses. One of them is here, as it stands below with the bar's
// own value; with two more of the same kind 52 differ. A colour given in per cent, which menus/menups2.c has, leaves the same test (0, 25 and 71 per
// cent of 255 are 0xB53F00), but then the compiler keeps the colour in a register for both places and 156 differ. Nothing shows the table that
// the function is meant for: no menu calls it.
/*
================
DrawCoachDataBars

Two bars from red to green: for a coach of the club his popularity and efficiency, for any other his loyalty, and how many of the players understand
him
================
*/
static void DrawCoachDataBars(short x, short y, short w, short h, short tabrow)
{
    ColourValueT bar_colour[7] = {
        { 204, 0, 0 }, { 255, 80, 0 }, { 255, 128, 0 }, { 184, 156, 46 }, { 255, 192, 0 }, { 160, 255, 0 }, { 0, 255, 0 }
    };
    ColourValueT shade_colour[7] = {
        { 104, 0, 0 }, { 255, 159, 113 }, { 255, 174, 94 }, { 84, 56, 46 }, { 176, 133, 0 }, { 94, 149, 0 }, { 0, 149, 0 }
    };
    short colour_index;
    short bar_w;
    short understanding;
    short num_plrs;
    short lingo_plrs;
    short plr;
    short human_club;

    if (ViewCoach) {
        human_club = PMW_FindHumanTeam();

        if (GetCoachStatus(ViewCoach) >= COACH_EMPLOYED) {
            w = 100;
            colour_index = w * 7 / 100;
            DoColour(2, 0xB53F00);
            DoFill(220, 188, w, 10);

            bar_w = GetCoachPopularity(ViewCoach);
            w = bar_w;
            if (w < 10) {
                w = 10;
            }
            colour_index = bar_w * 7 / 100;
            if (colour_index > 6) {
                colour_index = 6;
            }
            DoShadedFill(220, 188, w, 10, bar_colour[colour_index].r, bar_colour[colour_index].g, bar_colour[colour_index].b,
                         shade_colour[colour_index].r, shade_colour[colour_index].g, shade_colour[colour_index].b, bar_colour[colour_index].r,
                         bar_colour[colour_index].g, bar_colour[colour_index].b, shade_colour[colour_index].r, shade_colour[colour_index].g,
                         shade_colour[colour_index].b);

            w = 100;
            colour_index = w * 7 / 100;
            DoColour(2, 0xB53F00);
            DoFill(220, 208, w, 10);

            bar_w = GetCoachEfficiency(ViewCoach);
            w = bar_w;
            if (w < 10) {
                w = 10;
            }
            colour_index = bar_w * 7 / 100;
            if (colour_index > 6) {
                colour_index = 6;
            }
            DoShadedFill(220, 208, w, 10, bar_colour[colour_index].r, bar_colour[colour_index].g, bar_colour[colour_index].b,
                         shade_colour[colour_index].r, shade_colour[colour_index].g, shade_colour[colour_index].b, bar_colour[colour_index].r,
                         bar_colour[colour_index].g, bar_colour[colour_index].b, shade_colour[colour_index].r, shade_colour[colour_index].g,
                         shade_colour[colour_index].b);
        } else {
            bar_w = (GetCoachLoyalty(ViewCoach) + 50) * 2 / 3;
            w = bar_w;
            if (w < 10) {
                w = 10;
            }
            colour_index = bar_w * 7 / 100;
            if (colour_index > 6) {
                colour_index = 6;
            }
            DoShadedFill(220, 188, w, 10, bar_colour[colour_index].r, bar_colour[colour_index].g, bar_colour[colour_index].b,
                         shade_colour[colour_index].r, shade_colour[colour_index].g, shade_colour[colour_index].b, bar_colour[colour_index].r,
                         bar_colour[colour_index].g, bar_colour[colour_index].b, shade_colour[colour_index].r, shade_colour[colour_index].g,
                         shade_colour[colour_index].b);

            GetCoachNationality(ViewCoach);
            num_plrs = 0;
            lingo_plrs = 0;
            PMW_GetSquad(human_club);
            for (plr = 0; plr < 32; plr++) {
                if (Squad[plr] >= 0) {
                    num_plrs++;
                    if (DoesCoachSpeakaDaSameLingo(ViewCoach, PMW_GetNationality(Squad[plr]))) {
                        lingo_plrs++;
                    }
                }
            }

            if (num_plrs > 0) {
                understanding = lingo_plrs * 100 / num_plrs;
            } else {
                understanding = 1;
            }
            bar_w = understanding;
            w = bar_w;
            if (w < 1) {
                w = 1;
            }
            colour_index = bar_w * 7 / 100;
            if (colour_index > 6) {
                colour_index = 6;
            }
            DoShadedFill(220, 208, w, 10, bar_colour[colour_index].r, bar_colour[colour_index].g, bar_colour[colour_index].b,
                         shade_colour[colour_index].r, shade_colour[colour_index].g, shade_colour[colour_index].b, bar_colour[colour_index].r,
                         bar_colour[colour_index].g, bar_colour[colour_index].b, shade_colour[colour_index].r, shade_colour[colour_index].g,
                         shade_colour[colour_index].b);
        }
    }
}
