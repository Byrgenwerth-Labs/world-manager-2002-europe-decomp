// Func_StatDown (menus/m_mn30.c, 204 bytes): 0 of 51 instructions differ
//
// OPEN: what the statement on line 2650 was. The original loads a 1 there (16A100), in front of the call on line 2653, and uses it only behind the
// call, for ForceRedraw on line 2654. So a statement stood there that needed a 1, was still there when the compiler shared its numbers, and left
// nothing else. `if (ShowMinimumStats == TRUE) { Rating = ...; }`, as it stands below, `if (Rating == 1) { Rating = 0; }` and `if (Rating < 100) {
// Rating = TRUE; }` all match, with the same records. Without it, and with an empty test, 5 of 51 instructions differ. `Rating = 1;` alone matches,
// too, but the records contradict it: they have no local with a register. That there was a local that vanished they do show, by an empty block, and
// Func_MoveBar has it as `short Rating`.
/*
================
Func_StatDown

Sets the bar of an ability to 0
================
*/
static short Func_StatDown(HOTSPOT_ITEM *HS_Ptr)
{
    short Rating;    // our name

    if (ShowMinimumStats == TRUE) {
        Rating = GetMinStatValue(HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria]);
    } else {
        Rating = GetPriStatValue(HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria]);
    }
    if (ShowMinimumStats == TRUE) {
        Rating = 0;    // guess
    }
    SetStatValue(0, HS_Ptr->HS_TabRowNum, &QuickSearchCriteria[WhichCriteria], ShowMinimumStats);
    ForceRedraw = TRUE;
    return MENU_REDRAW;
}
