// names.h -- names of ours for numbers that the source uses in more than one file. The debug info has names for the values of its enums (types.h) only

#ifndef HH_NAMES_H
#define HH_NAMES_H

// MENU_ITEM.MI_Type: what an item in a menu's table is. ActOnType() draws the items one after the other, and GetVarsFromMI() fetches their data. The names
// are ours; only
// M_SPECIAL comes from the game's own error texts, and the endings from the names of EXM_MENUTYPES:
//   _IMM        MI_Data is the number itself: a picture (GraphicNums), a background (BackGroundNums), the number of a text, ...
//   _SPTR       MI_Data points to the number, a short; the others to a char (_BPTR), an unsigned char (_UBPTR), an unsigned short (_USPTR) or a long (_LPTR)
//   _CPTR       MI_Data is the text
//   _PTR_CPTR   MI_Data points to the address of the text
#define M_ICON_IMM 3                                       // a picture
#define M_ICON_SPTR 4
#define M_BACKGROUND_IMM 11                                // the picture behind everything, only when the menu is new
#define M_BACKGROUND_SPTR 12
#define M_FONT_IMM 13                                      // the font of the texts behind it
#define M_FONT_SPTR 14
#define M_TEXT_IMM 15
#define M_TEXT_SPTR 16
#define M_TEXT_CPTR 17
#define M_TEXT_PTR_CPTR 18
#define M_NUMBER_IMM 19                                    // a number. The _BPTR, _UBPTR, _SPTR and _USPTR ones show nothing for the last value of their type
#define M_NUMBER_BPTR 20
#define M_NUMBER_UBPTR 21
#define M_NUMBER_SPTR 22
#define M_NUMBER_USPTR 23
#define M_NUMBER_LPTR 24
#define M_LINE 25
#define M_LINE_SPTR 26                                     // MI_Data points to a struct MI_BOX, its place and size
#define M_BOX 27
#define M_BOX_SPTR 28
#define M_FILL 29
#define M_FILL_SPTR 30
#define M_HOTSPOT 31                                       // a rectangle that can be chosen, without a picture
#define M_HOTSPOT_SPTR 32
#define M_TABLE 33                                         // MI_Data is the table of one line's items, which is drawn for each line
#define M_TABLE_PTR 34                                     // MI_Data points to the address of that table
#define M_SPECIAL 36                                       // MI_Data is a function that draws it
#define M_FONTCOLOUR_IMM 48                                // the colour of the texts behind it (FontColNumbers): DoColour(1, ...)
#define M_FONTCOLOUR_SPTR 49
#define M_DRAWCOLOUR_IMM 50                                // the colour of the lines and areas behind it: DoColour(2, ...)
#define M_DRAWCOLOUR_SPTR 51
#define M_NUMBERTYPE_IMM 52                                // how the numbers behind it are written: DoColour(3, ...)
#define M_NUMBERTYPE_SPTR 53
#define M_INIT 54                                          // MI_Data is a function that is called when the menu starts
#define M_END 55                                           // the last item. MI_Data becomes the menu's MCI_DestroyFnPtr, and MI_FnPtr its MCI_EscFnPtr
#define M_COMPLETE 56                                      // everything in front of it stays as it is and is drawn once only
#define M_HTABLE 61                                        // like M_TABLE, but for columns
#define M_HTABLE_PTR 62
#define M_HOTSPOT_FOLLOWS 63                               // like M_HOTSPOT, but HS_FOLLOWS
#define M_SLIDER_X 64                                      // a scroll bar: MI_Data points to a struct MI_SCROLLBAR
#define M_SLIDER_Y 65
#define M_ANIMATION 66                                     // MI_Data is a SPECIAL_ANIMATION, a function that is called again and again
#define M_HOTSPOT_NUMBER_SPTR 67                           // like M_HOTSPOT, with the short that MI_Data points to for HS_DataPtr, one for each line
#define M_TABNUM 70                                        // the number of the next table
#define M_RECTTEXT_SPTR 71                                 // a text that is broken into lines within a rectangle
#define M_RECTTEXT_CPTR 72
#define M_RECTALIGN_IMM 73                                 // how these texts are aligned
#define M_BUTTONTYPE_IMM 76                                // how the buttons behind it look: DoColour(4, ...)
#define M_BUTTONTYPE_SPTR 77
#define M_TEAMPANEL_IMM 78                                 // the panel of a team
#define M_TEAMPANEL_SPTR 79
#define M_PANELTYPE_IMM 80                                 // the kind of the panels behind it: DoColour(6, ...)
#define M_PANELTYPE_SPTR 81
#define M_PANELTYPE7_IMM 82                                // ... DoColour(7, ...), which does the same
#define M_PANELTYPE7_SPTR 83
#define M_PANELTYPE8_IMM 84                                // ... DoColour(8, ...), which does the same
#define M_PANELTYPE8_SPTR 85
#define M_NOPANELTYPE_IMM 86                               // ... DoColour(9, ...), which sets it to -1, whatever MI_Data is
#define M_NOPANELTYPE_SPTR 87
#define M_RECTTEXT_PTR_CPTR 88
#define M_RECTTEXT_IMM 89

// MenuOption: which menu DoMainMenu() starts next. The names are ours: Menu_A_MN13 is the table of MENU_A_MN13. -1 ends the program
#define MENU_M_MN0 1
#define MENU_A_MN1 3
#define MENU_M_MN4 4
#define MENU_M_MN5 5
#define MENU_W_MN1 6
#define MENU_M_MN7 7
#define MENU_M_MN10 8
#define MENU_M_MN11 9
#define MENU_M_MN9 10
#define MENU_M_MN12 11
#define MENU_M_MN13 12
#define MENU_M_MN20 13
#define MENU_M_MN16 15
#define MENU_M_MN19 16
#define MENU_M_MN22 17
#define MENU_M_MN30 18
#define MENU_M_MN30_2 19
#define MENU_M_MN30_3 20
#define MENU_C_MN22 21
#define MENU_J_MN7 23
#define MENU_M_MN23 24
#define MENU_J_MN2 26
#define MENU_M_MN36 27
#define MENU_M_MN37 30
#define MENU_M_MN37_2 31
#define MENU_M_MN24 32
#define MENU_M_MN25 36
#define MENU_M_MN41 37
#define MENU_M_MN42 38
#define MENU_M_MN48 40
#define MENU_S_MN13 41
#define MENU_S_MN13_2 42
#define MENU_S_MN13_3 43
#define MENU_M_MN17 45
#define MENU_DEBUGMENU5 46
#define MENU_M_MN14 47
#define MENU_M_MN14_2 48
#define MENU_C_MN17 49
#define MENU_M_MN15 50
#define MENU_W_MN1_2 51
#define MENU_M_MN37_3 52
#define MENU_M_MN31 53
#define MENU_S_MN7 55
#define MENU_G_MN6 56
#define MENU_M_MN28 60
#define MENU_G_MN0 63
#define MENU_G_MN1 64
#define MENU_G_MN2 65
#define MENU_S_MN0 66
#define MENU_S_MN18 68
#define MENU_J_MN6 69
#define MENU_J_MN7_2 70
#define MENU_J_MN4 71
#define MENU_J_MN21 72
#define MENU_J_MN28 73
#define MENU_S_MN20 77
#define MENU_M_MN37_4 78
#define MENU_G_MN3 79
#define MENU_A_MN2 80

// CompetitionFlag: what is played. The names are ours
#define COMPETITION_NONE 0                                 // a friendly match
#define COMPETITION_LEAGUE 2
#define COMPETITION_CUP 3
#define COMPETITION_WORLDCUP 4
#define COMPETITION_QUALIFIER 5
#define COMPETITION_PRACTICE 6

// What the functions of menu items and buttons return. The names are ours, from Func_NoExit(), Func_Redraw() and Func_Exit(), which do nothing else
#define MENU_NOEXIT 1                                      // go on as before
#define MENU_REDRAW 2
#define MENU_EXIT 6                                        // leave the menu; MenuOption says what comes next
// What the functions of a drop-down or pop-up menu's lines (DROP_MENU_ITEM) can return besides, from ActOnDDMInternal(). The names are ours
#define MENU_DDM_REDRAW 7                                  // MENU_REDRAW, which closes that menu
#define MENU_DDM_STAY 8                                    // that menu stays open and is drawn again
#define MENU_DDM_CLOSE 9

// Where the point that an item is given lies in its picture or text: AlignItem(). The names are ours
#define ALIGN_TOPLEFT 5
#define ALIGN_TOP 6                                        // in the middle of the upper edge
#define ALIGN_TOPRIGHT 7
#define ALIGN_LEFT 9
#define ALIGN_CENTRE 10
#define ALIGN_RIGHT 11
#define ALIGN_BOTTOMLEFT 13
#define ALIGN_BOTTOM 14
#define ALIGN_BOTTOMRIGHT 15

// HOTSPOT_ITEM.HS_Type: what happens with an item that can be chosen. The names are ours, from TestAllHotspots()
#define HS_CHOOSE 0                                        // its function is called when a button is pressed on it
#define HS_FOLLOWS 1                                       // ... when the pointer comes onto it (HS_Status is 1) and when it leaves it (2)
#define HS_SLIDER_Y 2                                      // a scroll bar, which a held button moves
#define HS_SLIDER_X 3

// ANIMATE_ITEM.A_Type: how a picture changes. The names are ours, from AnimateAnIcon()
#define ANIM_ENDLESS 0                                     // begins again behind its last picture
#define ANIM_ONCE 1                                        // runs through once when it is chosen, before its function is called
#define ANIM_POINTER 2                                     // runs while the pointer is on it
#define ANIM_TOGGLE 3                                      // goes to its last picture and back again as ToggleAnimation() says
#define ANIM_TOGGLE2 4                                     // the same
#define ANIM_PATH 5                                        // runs along a path: a place stands in front of each picture's number
#define ANIM_SPECIAL 6                                     // a SPECIAL_ANIMATION, which draws itself

// ANIMATE_ITEM.A_FrameDir: where it is, or which way it goes. The names are ours
#define ANIM_ATSTART 0
#define ANIM_ATEND 1
#define ANIM_FORWARDS 2
#define ANIM_BACKWARDS 3

// The number of a team, an index into TeamNameTable[]. The names are ours. Below 204 are the national teams with a flag
#define TEAM_DESIGNER 230                                  // the first of the teams that the player has made, which are in DesignerTeamTable[number - TEAM_DESIGNER]
#define TEAM_NONE 255                                      // no team

// The buttons of a pad as DoAllMouseButtons() and EmployButton() have them, a bit for each. The names are ours, the bits are those that GetMouseStuff()
// (menus/menups2.c)
// sets for the pad's own. The buttons that GetHotspotButtons() gives are others: EXINP_...
#define BUTTON_TRIANGLE 1
#define BUTTON_CIRCLE 2
#define BUTTON_CROSS 4
#define BUTTON_SQUARE 8
#define BUTTON_START 16
#define BUTTON_SELECT 32
#define BUTTON_L1 64
#define BUTTON_L2 128
#define BUTTON_R2 256
#define BUTTON_UP 512
#define BUTTON_DOWN 1024
#define BUTTON_LEFT 2048
#define BUTTON_RIGHT 4096
#define BUTTON_R1 8192

// PS2CardDirectoryT.Status. The names are ours, from ReadCardDirectory() (disk.c)
#define CARD_NONE 0                                        // no memory card of a PlayStation 2 in the slot, or it couldn't be read
#define CARD_UNFORMATTED 1
#define CARD_READY 2

// The numbers of the three groups below are indexes into tables of functions, which the debug info records. Each has the name of its function there, so
// the names are
// ours but not made up. A function that stands twice in its table has a _2 behind its name the second time. Entries without a use (unused) have no name.

// game_status, the course of the match: status_table[] (gamecode/game_log.c), called by game_actions()
#define STATUS_GAME_IN_PROGRESS 0
#define STATUS_WAIT_FOR_FOUL 1
#define STATUS_WAIT_FOR_OFFSIDE 2
#define STATUS_WAIT_FOR_THROW 3
#define STATUS_WAIT_FOR_GOALKICK 4
#define STATUS_WAIT_FOR_CORNER 5
#define STATUS_ACTIVATE_THROW_IN 6
#define STATUS_ACTIVATE_GOALKICK 7
#define STATUS_ACTIVATE_CORNER 8
#define STATUS_WAIT_FOR_GOAL 9
#define STATUS_ACTIVATE_GOAL 10
#define STATUS_WAIT_FOR_KICKOFF 11
#define STATUS_WAIT_FOR_KICK_FROM_HANDS 12
#define STATUS_ACTIVATE_KICK_FROM_HANDS 13
#define STATUS_ALL_LEAVE_PITCH 14
#define STATUS_ACTIVATE_SUBSTITUTION 15
#define STATUS_NOSTATUS 16
#define STATUS_ACTIVATE_FREEKICK 17
#define STATUS_ACTIVATE_SPFK 18
#define STATUS_ACTIVATE_PENALTY 19
#define STATUS_ACTIVATE_SHOOTOUT 20
#define STATUS_ACTIVATE_SPFK_2 21
#define STATUS_ACTIVATE_REFEREE 22
#define STATUS_WAIT_FOR_BACKPASS 23
#define STATUS_ACTIVATE_BACKPASS 24
#define STATUS_ACTIVATE_HALF 25
#define STATUS_NOSTATUS_2 26
#define STATUS_ACTIVATE_HALF_2 27
#define STATUS_AFTER_GOAL 28
#define STATUS_WAITING_FOR_KICKOFF 29

// spinfo.action of the players, sprite[0] to sprite[31]: action_table[] (gamecode/players.c), called by player_actions(). human_table[], for the player
// that a person
// plays, has the same order
#define ACTION_PLAYER_STANDING 0
#define ACTION_PLAYER_TACTICAL 1
#define ACTION_PLAYER_ALERT_DEFEND 2
#define ACTION_UNUSED 3
#define ACTION_PLAYER_RUNNING_TO_BALL 4
#define ACTION_PLAYER_FOOT_ON_BALL 5
#define ACTION_PLAYER_RUN_FOOT_ON_BALL 6
#define ACTION_PLAYER_DRIBBLE_TURN1R 7
#define ACTION_PLAYER_DRIBBLE_TURN2R 8
#define ACTION_PLAYER_DRIBBLE_TURN3R 9
#define ACTION_PLAYER_DRIBBLE_TURN4 10
#define ACTION_PLAYER_DRIBBLE_TURN1L 11
#define ACTION_PLAYER_DRIBBLE_TURN2L 12
#define ACTION_PLAYER_DRIBBLE_TURN3L 13
#define ACTION_PLAYER_INTERCEPT 14
#define ACTION_PLAYER_DRIBBLED 15
#define ACTION_PLAYER_DOUBLE_DRIBBLE 16
#define ACTION_PLAYER_RECEIVING 17
#define ACTION_PLAYER_CROSSED_LEFT 18
#define ACTION_PLAYER_THROWING 19
#define ACTION_PLAYER_CORNERKICKING 20
#define ACTION_PLAYER_COLLECTING_THROW 21
#define ACTION_PLAYER_COLLECTING_CORNER 22
#define ACTION_PLAYER_COLLECTING_GOAL 23
#define ACTION_PLAYER_COLLECTING_KICKOFF 24
#define ACTION_PLAYER_KICKOFF_WAIT 25
#define ACTION_PLAYER_KICKOFF_RECEIVE 26
#define ACTION_PLAYER_KICKOFF_PASS 27
#define ACTION_PLAYER_HOOK_TACKLE 28
#define ACTION_PLAYER_PASSED 29
#define ACTION_PLAYER_LEAVING 30
#define ACTION_PLAYER_NEEDS_BATH 31
#define ACTION_PLAYER_CLEAN_TACKLE 32
#define ACTION_PLAYER_FALLEN_BACKWARDS 33
#define ACTION_PLAYER_BACKHEELED 34
#define ACTION_THROWING 35
#define ACTION_CORNER_TAKING 36
#define ACTION_PLAYER_SKIPPING 37
#define ACTION_PLAYER_SUBBED_OFF 38
#define ACTION_PLAYER_SUBBED_ON 39
#define ACTION_PLAYER_SUB_RESET 40
#define ACTION_THROW_WALK_BACK 41
#define ACTION_THROWING_SHORT 42
#define ACTION_SPFK_WALK_BACK 43
#define ACTION_FK_WALK_BACK 44
#define ACTION_CORNER_WALK_BACK 45
#define ACTION_PLAYER_DEFENSIVE_HEADING 46
#define ACTION_PLAYER_POWER_HEADING 47
#define ACTION_PLAYER_DOWNWARD_HEADING 48
#define ACTION_PLAYER_CHESTING 49
#define ACTION_PLAYER_OVERHEAD_KICKING 50
#define ACTION_PLAYER_DIVE_HEADING 51
#define ACTION_PLAYER_KICKED 52
#define ACTION_PLAYER_COLLECTING_BALL 53
#define ACTION_PLAYER_AWAITING_FREEKICK 54
#define ACTION_PLAYER_TAKING_FREEKICK 55
#define ACTION_PLAYER_SLIDE_TACKLE 56
#define ACTION_PLAYER_WAITING_FOR_TOUCH 57
#define ACTION_PLAYER_SPFK_WALL 58
#define ACTION_PLAYER_TAKING_SPFK 59
#define ACTION_PLAYER_TAKING_PENALTY 60
#define ACTION_PLAYER_AWAITING_PENALTY 61
#define ACTION_PLAYER_AWAITING_CORNER 62
#define ACTION_PLAYER_MILLING 63
#define ACTION_PLAYER_PICKING_UP_BALL 64
#define ACTION_PLAYER_DROPPING_BALL 65
#define ACTION_PLAYER_RUN_BACKHEEL 66
#define ACTION_CORNER_SIGNALLING 67
#define ACTION_CORNER_RUNUP 68
#define ACTION_PLAYER_CELEBRATION 69
#define ACTION_PLAYER_RUN_TO_SCORER 70
#define ACTION_SPFK_TAKING 71
#define ACTION_PLAYER_TAKES_DIVE 72
#define ACTION_PLAYER_FALLEN_FORWARDS 73
#define ACTION_PLAYER_FLICK_HEEL 74
#define ACTION_PLAYER_CROSSED_RIGHT 75
#define ACTION_PLAYER_THROW_RECEIVER 76
#define ACTION_PLAYER_RUNNING_PASS 77
#define ACTION_PLAYER_RUNNING_SHOT 78
#define ACTION_PLAYER_JUMPING_CHEST 79
#define ACTION_PLAYER_VOLLEYING 80
#define ACTION_PLAYER_DRIBBLE_SHOT 81
#define ACTION_PLAYER_DIRECTIONAL_HEADING 82
#define ACTION_PLAYER_RUN_VOLLEY 83
#define ACTION_PLAYER_SPRINT_VOLLEY 84
#define ACTION_PLAYER_PREPARING_PENALTY 85
#define ACTION_PLAYER_CUSHION_HEADING 86
#define ACTION_PLAYER_BACK_HEADING 87
#define ACTION_PLAYER_LAYOFF 88
#define ACTION_PLAYER_HOOK_TACKLE_2 89
#define ACTION_PLAYER_HOOKED_BALL 90
#define ACTION_PLAYER_PULL_SHIRT 91
#define ACTION_UNUSED_2 92
#define ACTION_PLAYER_STUMBLE 93
#define ACTION_FK_TAKING 94
#define ACTION_PEN_TAKING 95
#define ACTION_PLAYER_CORNER_DEFEND 96
#define ACTION_PLAYER_CURL_SHOT 97
#define ACTION_PLAYER_RUN_CURL_SHOT 98
#define ACTION_PLAYER_HANDBALL 99
#define ACTION_PLAYER_CALLING 100
#define ACTION_PLAYER_LIMBER1 101
#define ACTION_PLAYER_KEEPER_COLLISION 102
#define ACTION_PLAYER_RUN_SHORT 103
#define ACTION_PLAYER_DISAPOINTED1 104
#define ACTION_PLAYER_SLIDE_SHOT 105
#define ACTION_PLAYER_SIDE_FOOT_SHOT 106
#define ACTION_PLAYER_RUN_SIDE_FOOT_SHOT 107
#define ACTION_PLAYER_THROW_BACK_SHORT 108
#define ACTION_PLAYER_DRIBBLE_PASS 109
#define ACTION_PLAYER_DRIBBLE_BACKHEEL 110
#define ACTION_STOP_BALL_PUSH 111
#define ACTION_PLAYER_BALL_STOP_TURN_LEFT 112
#define ACTION_PLAYER_BALL_STOP_TURN_RIGHT 113
#define ACTION_PLAYER_REACT_LEFT 114
#define ACTION_PLAYER_REACT_RIGHT 115
#define ACTION_PLAYER_DIRTY_TACKLE 116
#define ACTION_UNUSED_3 117
#define ACTION_UNUSED_4 118
#define ACTION_UNUSED_5 119
#define ACTION_UNUSED_6 120
#define ACTION_UNUSED_7 121
#define ACTION_UNUSED_8 122
#define ACTION_PLAYER_PASS_RIGHT 123
#define ACTION_PLAYER_PASS_LEFT 124
#define ACTION_PLAYER_DRIBBLE_PASS_RIGHT 125
#define ACTION_PLAYER_DRIBBLE_PASS_LEFT 126
#define ACTION_PLAYER_RUN_PASS_RIGHT 127
#define ACTION_PLAYER_RUN_PASS_LEFT 128
#define ACTION_PLAYER_DRIBBLE_KICK_RIGHT 129
#define ACTION_PLAYER_DRIBBLE_KICK_LEFT 130
#define ACTION_PLAYER_RUN_KICK_RIGHT 131
#define ACTION_PLAYER_RUN_KICK_LEFT 132
#define ACTION_PLAYER_LOLLYPOP1_RIGHT 133
#define ACTION_PLAYER_LOLLYPOP1_LEFT 134
#define ACTION_UNUSED_9 135
#define ACTION_UNUSED_10 136
#define ACTION_UNUSED_11 137
#define ACTION_UNUSED_12 138
#define ACTION_UNUSED_13 139
#define ACTION_UNUSED_14 140
#define ACTION_UNUSED_15 141
#define ACTION_UNUSED_16 142
#define ACTION_UNUSED_17 143
#define ACTION_UNUSED_18 144
#define ACTION_UNUSED_19 145
#define ACTION_UNUSED_20 146
#define ACTION_UNUSED_21 147
#define ACTION_UNUSED_22 148
#define ACTION_UNUSED_23 149
#define ACTION_KEEPER_SAVE_RECOVERY 150
#define ACTION_UNUSED_24 151
#define ACTION_KEEPER_WATCHING_GAME 152
#define ACTION_KEEPER_KICK_FROM_HANDS 153
#define ACTION_WAIT_FOR_HANDSKICKER 154
#define ACTION_KEEPER_JUMP 155
#define ACTION_KEEPER_DIVE 156
#define ACTION_KEEPER_DIVE_LO_CLOSE 157
#define ACTION_KEEPER_CAUGHT 158
#define ACTION_KEEPER_SAVE 159
#define ACTION_KEEPER_DIVE_CLOSE 160
#define ACTION_DROPKICKING 161
#define ACTION_GOALKICKING 162
#define ACTION_CLEARING 163
#define ACTION_PUNCHING 164
#define ACTION_TIPPING 165
#define ACTION_KEEPER_DIVE_LO 166
#define ACTION_KEEPER_SAVE_LO 167
#define ACTION_KEEPER_PICK_UP 168
#define ACTION_KEEPER_DROP 169
#define ACTION_KEEPER_STOOPING 170
#define ACTION_KEEPER_DIVE_HI_CLOSE 171
#define ACTION_KEEPER_CAUGHT_BACKPASS_HI 172
#define ACTION_CLUTCHING 173
#define ACTION_UNUSED_25 174
#define ACTION_SMOTHERING 175
#define ACTION_KEEPER_ROLLING 176
#define ACTION_KEEPER_ANGRY 177
#define ACTION_KEEPER_DISMAY 178
#define ACTION_KEEPER_CAUGHT_MID 179
#define ACTION_KEEPER_CAUGHT_LOW 180
#define ACTION_SMOTHER_CLAIM 181
#define ACTION_KEEPER_DIVE_HI 182
#define ACTION_KEEPER_SAVE_HI 183
#define ACTION_KEEPER_LEG_BLOCK_RIGHT 184
#define ACTION_KEEPER_LEG_BLOCK_LEFT 185
#define ACTION_KEEPER_GOALKICKING 186
#define ACTION_KEEPER_COLLECTING_GOALKICK 187
#define ACTION_GOALKICK_WALK_BACK 188
#define ACTION_KEEPERBOWLING 189
#define ACTION_KEEPER_WAVING_ARMS1 190
#define ACTION_KEEPER_WAVING_ARMS2 191
#define ACTION_KEEPER_CAUGHT_BACKPASS_MID 192
#define ACTION_KEEPER_CAUGHT_BACKPASS_LOW 193
#define ACTION_UNUSED_26 194
#define ACTION_KEEPER_PUSH_LO 195
#define ACTION_KEEPER_PUSH 196
#define ACTION_KEEPER_PUSH_HI 197
#define ACTION_KEEPER_PUSH_LO_CLOSE 198
#define ACTION_KEEPER_PUSH_CLOSE 199
#define ACTION_KEEPER_PUSH_HI_CLOSE 200
#define ACTION_KEEPER_SAVE_LO_CLOSE 201
#define ACTION_KEEPER_SAVE_CLOSE 202
#define ACTION_KEEPER_SAVE_HI_CLOSE 203

// spinfo.action of the referee and the linesmen, sprite[32] and up: extra_table[] (gamecode/extras.c), called by extra_actions()
#define EXTRA_NO_EXTRA 0
#define EXTRA_REFEREE_ON_PATROL 1
#define EXTRA_LINESMAN1_ON_PATROL 2
#define EXTRA_LINESMAN2_ON_PATROL 3
#define EXTRA_REFEREE_LEAVING 4
#define EXTRA_LINESMAN_LEAVING 5
#define EXTRA_REFEREE_IS_WHISTLING 6
#define EXTRA_REFEREE_IS_TICK_OFF 7
#define EXTRA_REFEREE_IS_YELLOW 8
#define EXTRA_REFEREE_IS_RED 9
#define EXTRA_LINESMAN1_IS_FLAGGING 10
#define EXTRA_LINESMAN2_IS_FLAGGING 11
#define EXTRA_LINESMAN1_IS_FLAG_THROW 12
#define EXTRA_LINESMAN2_IS_FLAG_THROW 13
#define EXTRA_UNUSED 14
#define EXTRA_OFFICIAL_NEEDS_BATH 15

// From the height of a sprite or of the ball to the distances of the picture: ko/ps2cam.c and ko/ps2ware.c. The name is the game's own, from a message of
// WobbleNet(), "zvball*STEVE_Z_SCALE = %d"
#define STEVE_Z_SCALE 0.28f

// What a block of the game's memory is: AllocateMemory() and MemoryHeaderT.Type. The names follow the texts that Type2Str() (gfxlib/memory.c) has for them:
// "End", "Free", "ManualFree", "AutoFree" and "ManualNoMove". The numbers are odd ones, so that a damaged header is noticed
#define MEMORY_END 0x70615243                              // no block: the header behind the last one
#define MEMORY_FREE 0x6F2E4CFB                             // not in use
#define MEMORY_MANUAL_FREE 0x13246579                      // in use until FreeMemory(); it may be moved
#define MEMORY_AUTO_FREE 0x9ABCDEF0                        // as well, but it is freed by itself when memory runs short, the oldest first
#define MEMORY_MANUAL_NO_MOVE 0xBEAC093F                   // in use until FreeMemory(), and always at the same place

// FixturesT.Competition: which competition a match belongs to, or what the day is for when nothing is played. The names are ours, from the functions
// of pmw/fixture.c that enter the fixtures (SetupDefaultFixtures(), DecidePlayOffs(), CreateFinalGames(), KnockoutProgress() and the three behind it)
// and from the menus that ask for them. 0 to 114 are the divisions and cups of club football, which this game has no more
#define FIXTURE_PICK_SQUAD 115                             // the day to pick the 32 players for the next match: IsItTimeToPick()
#define FIXTURE_PICK_FINALS_SQUAD 116                      // the day to pick the 23 players for the World Cup
#define FIXTURE_TRAINING 117                               // two days before a match: the squad may play against itself, SetupTrainingGame()
#define FIXTURE_FRIENDLY 118
#define FIXTURE_QUALIFIER 119                              // a match in the group of a World Cup qualification
#define FIXTURE_WORLDCUP_GROUP 120                         // the first round of the World Cup, in eight groups
#define FIXTURE_PLAYOFF_LEG1 121                           // the play-offs of the qualification
#define FIXTURE_PLAYOFF_LEG2 122
#define FIXTURE_WORLDCUP_ROUND2 123
#define FIXTURE_WORLDCUP_QUARTER 124
#define FIXTURE_WORLDCUP_SEMI 125
#define FIXTURE_WORLDCUP_FINAL 126

#define MAX_FIXTURES 3450                                  // the entries of FixtureInfo[]. They stand in the order of their dates. The name is ours
// What an entry of FixtureInfo[] has while there is nothing to say. The names are ours, from ClearFixtures() and StoreFixture() (pmw/fixture.c)
#define SCORE_NONE 15                                      // HomeScore and AwayScore: the match hasn't been played yet
#define DATE_NONE 1023                                     // FixtureDate: the entry is free. All free ones stand behind the others
#define MAX_TEAMS 1200                                     // the entries of ClubData[], TeamNameLookUp[], MiscBollocks[] and KitTable[]. The name is ours

// The number of a national team, an index into TeamInfo[] and CountryNameLookUp[], which has the names that these are taken from. The player's own team
// is Base (PMW_FindHumanTeam(), PMW_GetNationBase()), and Main_Lang has the same numbers. These nine have tables of their own
#define NATION_ENGLAND 0
#define NATION_SCOTLAND 1
#define NATION_ITALY 2
#define NATION_GERMANY 3
#define NATION_SPAIN 4
#define NATION_NETHERLANDS 5
#define NATION_FRANCE 6
#define NATION_PORTUGAL 7
#define NATION_BELGIUM 8

// What a player can do and what he is like: the StatType of GetAbilityStat() (0 to 7), GetPhysicalStat() (8 to 14), GetPersonalityStat() (15 to 21)
// and PMW_GetStat() (all of them). The names follow the members of AbilityT, PhysicalT and PersonalityT that these functions read
#define STAT_KEEPING 0
#define STAT_HEADING 1
#define STAT_TACKLING 2
#define STAT_PASSING 3
#define STAT_SHOOTING 4
#define STAT_DRIBBLING 5
#define STAT_CONTROL 6
#define STAT_DEADBALL 7
#define STAT_PACE 8
#define STAT_AGILITY 9
#define STAT_POWER 10
#define STAT_STAMINA 11
#define STAT_RESILIENCE 12
#define STAT_VISION 13
#define STAT_COMPOSURE 14
#define STAT_AGGRESSION 15
#define STAT_GREED 16
#define STAT_LOYALTY 17
#define STAT_SPIRIT 18
#define STAT_INTELLIGENCE 19
#define STAT_LEADERSHIP 20
#define STAT_OUTLOOK 21
#define STAT_CONSISTENCY 22    // only GetTrainedStat() and SetTrainedStat() know it

// MatchEventT.Event: what has happened in one of the day's other matches. The names are ours, from QPredict2_GoalScored() and QPredict2_CheckCardStatus()
#define MATCH_EVENT_GOAL 1
#define MATCH_EVENT_PENALTY 2                              // a goal from a penalty
#define MATCH_EVENT_OWN_GOAL 3
#define MATCH_EVENT_SENT_OFF 4

// What lists of players are sorted by: SetAllSortListPSX(), SortByList[]. The names follow the functions of SortFuncTable[] in menus/sort.c, whose index
// this is
#define SORT_NUMBER 0
#define SORT_VALUE 1
#define SORT_AGE 2
#define SORT_PRICE_QUICK 3
#define SORT_PRICE 4
#define SORT_POSITION 5
#define SORT_KEEPING 6
#define SORT_HEADING 7
#define SORT_TACKLING 8
#define SORT_PASSING 9
#define SORT_SHOOTING 10
#define SORT_DRIBBLING 11
#define SORT_CONTROL 12
#define SORT_DEADBALL 13
#define SORT_PACE 14
#define SORT_AGILITY 15
#define SORT_POWER 16
#define SORT_STAMINA 17
#define SORT_RESILIENCE 18
#define SORT_VISION 19
#define SORT_COMPOSURE 20
#define SORT_AGGRESSION 21
#define SORT_INTELLIGENCE 22
#define SORT_LEADERSHIP 23
#define SORT_SPIRIT 24
#define SORT_SHIRT 25
#define SORT_CLUB 26
#define SORT_WAGE 27
#define SORT_CONTRACT 28
#define SORT_AVGPERFORM 29
#define SORT_APPERANCE 30
#define SORT_GOALS 31
#define SORT_MORALE 32
#define SORT_FIT 33
#define SORT_FAT 34
#define SORT_DISPOINTS 35
#define SORT_EXPERIENCE 36
#define SORT_LASTPER 37
#define SORT_NOTHING 38
#define SORT_NONE 42                                       // a free place in SortByList[]

// Where a player plays: PlayersPermT.Position, GetPosition() and GetRealPosition() (pmw/access.c). The names are ours. 1 to 4 are defenders, 5 to 9
// midfielders and 10 to 12 forwards, as PMW_GetPositionType() (funcs.c) sorts them; what sets them apart isn't recorded
#define POSITION_KEEPER 0
#define POSITION_MANAGER 13                                // he manages a club: GetPosition() says so of everybody whom GetManager() names

// The menus in the pause of a match have a system of their own: pmenu.c and pmenusys.c, with tables of PM_MenuItemT. All these names are ours

// PM_MenuItemT.ItemType: what an item is, from DisplayPMMap()
#define PMI_END 0
#define PMI_TEXT 1
#define PMI_NUMBER 2                                       // nothing for -32768
#define PMI_GRAPHIC 3
#define PMI_TITLE 4
#define PMI_HOTSPOT 5                                      // a rectangle that can be chosen, without a picture
#define PMI_HOTSPOTID 6                                    // the ID of the items behind it that can be chosen
#define PMI_ALIGN 7                                        // how the items behind it are aligned: PM_LEFT | PM_TOP and so on
#define PMI_SPECIAL 9                                      // Data is a function that draws it
#define PMI_FONTCOLOUR 10
#define PMI_BUTTONSTYLE 11                                 // the button under each item behind it: PM_BTN_...
#define PMI_BUTTON 12
#define PMI_PLAYERPANEL 13                                 // the colours of a player's position, on a button
#define PMI_PLAYERPANEL_LTOR 14                            // the same without the button, fading to the right
#define PMI_PLAYERPANEL_RTOL 15                            // ... and to the left
#define PMI_LCR 16                                         // how well a player plays on the left, in the centre and on the right
#define PMI_BACKGROUND 17
#define PMI_FLAGS 18                                       // for the items behind it: 1 they can't be chosen, 2 they aren't drawn

// PM_MenuItemT.DataType: what its Data is
#define PMD_NONE 0
#define PMD_IMM 1                                          // the number itself
#define PMD_SPTR 2                                         // points to the number, a short
#define PMD_TEXT_IMM 3                                     // the number of a text
#define PMD_TEXT_SPTR 4                                    // points to the number of a text
#define PMD_TEXT_CPTR 5                                    // the text
#define PMD_TEXT_PTR_CPTR 6                                // points to the address of the text
#define PMD_FUNCTION 7

// PM_MenuItemT.ActionFlags: when an item is drawn. In the tables 15 is always
#define PMA_STATIC 1                                       // once, with the background
#define PMA_DRAW 2                                         // each time

// PMAlignT: where the point that an item is given lies in it, one of each group
#define PM_LEFT 4
#define PM_CENTRE 5
#define PM_RIGHT 6
#define PM_TOP 0x40
#define PM_MIDDLE 0x50
#define PM_BOTTOM 0x60

// PM_HotspotInfoT.Status: why the function of an item is called
#define PMHS_ENTER 200                                     // the pointer comes onto it
#define PMHS_LEAVE 201
#define PMHS_PRESS 202                                     // a button is pressed on it
#define PMHS_RELEASE 203                                   // ... and released: this is where most of them act
#define PMHS_ASK 204                                       // can it be chosen just now? PMR_NOHOTSPOT if not

// What these functions return
#define PMR_NOHOTSPOT 300
#define PMR_NOEXIT 301                                     // go on as before
#define PMR_REDRAW 302                                     // PM_MenuLoop() returns 0: the menu is built anew
#define PMR_EXIT 303                                       // PM_MenuLoop() returns 1

#endif
