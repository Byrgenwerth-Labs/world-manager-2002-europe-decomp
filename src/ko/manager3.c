// manager3.c -- what the managers do during a match: marking, substitutions, and new tactics for the teams that the computer manages

#include "common.h"

short RunPositions[2][6];
short RunZones[2][6][5];
short Positions[2][6];
short Zones[2][6][5];
short TeamSize[2];

/*
================
find_player_with_ball

Sets player_with_ball to the player who has the ball, or to -1 if nobody has it
================
*/
void find_player_with_ball(void)
{
    short temp;

    player_with_ball = -1;
    for (temp = 0; temp < 32; temp++) {
        if (sprite[temp].poss != 0) {
            player_with_ball = temp;
            break;
        }
    }
}

/*
================
update_defence_tactics

Sends free defenders to the opponents in their half, each one to a place between his man and the goal. The other team counts as defending only
some steps after it has lost the ball.
================
*/
void update_defence_tactics(void)
{
    static int defensive_jobs[32];
    short from_us;
    short to_us;
    short i;
    short i2;
    short i3;
    short temp;
    short distance;
    short tempy;
    short holdx;
    short holdy;
    short range;
    short who;
    short safety;
    short nme;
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

    if (game_status != STATUS_GAME_IN_PROGRESS && game_status != STATUS_ACTIVATE_THROW_IN &&
            game_status != STATUS_ACTIVATE_SPFK_2 && game_status != STATUS_ACTIVATE_FREEKICK &&
            game_status != STATUS_ACTIVATE_SPFK && game_status != STATUS_ACTIVATE_CORNER) {
        return;
    }

    if (temp_possession != 0) {
        from_us = 0;
        to_us = 16;
    } else {
        from_us = 16;
        to_us = 32;
    }

    for (i3 = from_us; i3 < to_us; i3++) {
        defensive_jobs[i3] = 0;
    }

    for (i = 0; i < 16; i++) {
        temp = nearest_order[temp_possession][i];
        nme = temp;
        if (temp == position_swap_table[temp_possession][0]) {
            continue;
        }
        if (sprite[temp].disabled != 0) {
            continue;
        }
        if (sprite[temp].action == ACTION_PLAYER_RUN_SHORT) {
            continue;
        }
        if (temp == controlled_player[temp_possession] && game_status != STATUS_GAME_IN_PROGRESS) {
            continue;
        }
        if (sprite[temp].action >= ACTION_PLAYER_DOUBLE_DRIBBLE && game_status != STATUS_GAME_IN_PROGRESS) {
            continue;
        }
        if ((sprite[temp].realdist < YARD_SCALE * 10 &&
                (game_status == STATUS_ACTIVATE_CORNER || game_status == STATUS_ACTIVATE_FREEKICK ||
                game_status == STATUS_ACTIVATE_SPFK_2 || game_status == STATUS_ACTIVATE_SPFK)) ||
                (sprite[temp].realdist < YARD_SCALE * 16 && game_status == STATUS_ACTIVATE_GOALKICK)) {
            continue;
        }

        who = 0;
        sprite_xpos = sprite[temp].xpos;
        sprite_ypos = sprite[temp].ypos;
        if (temp_possession == which_way) {
            tempy = GOALLINE_BOTTOM;
            safety = (tempy - sprite_ypos) / (YARD_SCALE * 2) + 24;
        } else {
            tempy = GOALLINE_TOP;
            safety = (sprite_ypos - tempy) / (YARD_SCALE * 2) + 24;
        }

        safety = (safety * sprite[temp].Tackling) / 100;
        temp = FindDirection256(sprite_xpos, sprite_ypos, CENTRELINE_X, tempy);
        AngleToCoords(temp, safety, 256);

        holdx = MoveX;
        holdy = -MoveY;
        distance = 10000;

        if (game_status != STATUS_GAME_IN_PROGRESS) {
            temp = 600;
        } else {
            temp = 200;
        }

        if (temp_possession == which_way) {
            if (sprite_ypos < CENTRELINE_Y) {
                continue;
            }
            if (sprite[35].ypos - sprite_ypos > temp) {
                who = 1;
            }
        } else {
            if (sprite_ypos > CENTRELINE_Y) {
                continue;
            }
            if (sprite_ypos - sprite[35].ypos > temp) {
                who = 1;
            }
        }

        if (who != 0) {
            continue;
        }

        for (i2 = from_us; i2 < to_us; i2++) {
            sprite[i2].offside_timer = 0;
            if (sprite[i2].disabled != 0) {
                continue;
            }
            if (defensive_jobs[i2] != 0 || sprite[i2].action == ACTION_PLAYER_RUNNING_TO_BALL ||
                    sprite[i2].action == ACTION_PLAYER_SPFK_WALL ||
                    sprite[i2].action == ACTION_PLAYER_CORNER_DEFEND) {
                continue;
            }
            if (sprite[i2].ManToMan >= 0) {
                if (sprite[position_swap_table[temp_possession][sprite[i2].ManToMan]].disabled == 0) {
                    continue;
                }
            }

            range = FindDistance(sprite[i2].tacticx, sprite[i2].tacticy, sprite_xpos + holdx, sprite_ypos + holdy);
            if (range < distance && (range < sprite[i2].Tackling * 2 + 200 || game_status != STATUS_GAME_IN_PROGRESS)) {
                distance = range;
                who = i2;
            }
        }

        if (who != 0) {
            sprite[who].targetx = sprite_xpos + holdx;
            if (nme == controlled_player[nme / 16] || game_status != STATUS_GAME_IN_PROGRESS) {
                sprite[who].targety = sprite_ypos + holdy;
            } else {
                temp = abs((sprite_ypos + holdy) - last_defender[who / 16]);
                if (who / 16 == which_way) {
                    if (temp <= 400 && sprite_ypos + holdy > last_defender[who / 16]) {
                        sprite[who].targety = last_defender[who / 16];
                    } else {
                        sprite[who].targety = sprite_ypos + holdy;
                    }
                } else if (temp <= 400 && sprite_ypos + holdy < last_defender[who / 16]) {
                    sprite[who].targety = last_defender[who / 16];
                } else {
                    sprite[who].targety = sprite_ypos + holdy;
                }
            }
            defensive_jobs[who] = 1;
        }
    }
}

/*
================
update_attack_tactics

Calls attackers back who stand beyond the last defender. The more intelligent a player is, the sooner he turns round.
================
*/
void update_attack_tactics(void)
{
    short i;
    short player;

    if (game_status == STATUS_GAME_IN_PROGRESS) {
        for (i = 1; i < 11; i++) {
            player = position_swap_table[possession][i];
            if (sprite[player].offside_timer != 0) {
                sprite[player].offside_timer--;
            }

            if (possession == which_way) {
                if (sprite[player].offside_timer == 0) {
                    if (sprite[player].ypos > last_defender[possession ^ 1]) {
                        sprite[player].offside_timer = (100 - GetStatMutate(player, sprite[player].Intelligence)) / 8 + 1;
                    }
                }
            } else {
                if (sprite[player].offside_timer == 0) {
                    if (sprite[player].ypos < last_defender[possession ^ 1]) {
                        sprite[player].offside_timer = (100 - GetStatMutate(player, sprite[player].Intelligence)) / 8 + 1;
                    }
                }
            }

            if (sprite[player].offside_timer == 1) {
                if (possession == which_way) {
                    if (sprite[player].ypos > last_defender[possession ^ 1]) {
                        sprite[player].targety = last_defender[possession ^ 1] - 16;
                        sprite[player].offside_timer = 2;
                    }
                } else if (sprite[player].ypos < last_defender[possession ^ 1]) {
                    sprite[player].targety = last_defender[possession ^ 1] + 16;
                    sprite[player].offside_timer = 2;
                }
            }
        }
    }
}

/*
================
any_changes

Looks for a player whom a computer team takes off, and asks for the substitution: one who is hurt, one who is tired, or by chance the worst one.
player_off[team][0] gets him, or -1 if everybody stays.
================
*/
void any_changes(short team)
{
    short found_injured;
    short found_tired;
    short found_donkey;
    short item;
    short player;
    short damage;
    short knackered;
    short donkey;

    player_off[team][0] = -1;
    if (no_subs[team] < avail_subs && sub[team] == 0) {
        found_injured = 0;
        found_tired = 0;
        found_donkey = 0;
        damage = 0;
        knackered = 0;
        donkey = 100;

        for (item = 1; item < 11; item++) {
            player = position_swap_table[team][item];
            sprite[player].Performance = CalcGamePerformance(0, player);
            if (sprite[player].Injured != 0 && sprite[player].disabled == 0) {
                found_injured = player;
                damage = 100;
            }
        }

        for (item = 1; item < 11; item++) {
            player = position_swap_table[team][item];
            if (sprite[player].Fatigue > knackered && sprite[player].disabled == 0) {
                found_tired = player;
                knackered = sprite[player].Fatigue;
            }
        }

        for (item = 1; item < 11; item++) {
            player = position_swap_table[team][item];
            if (sprite[player].Performance < donkey && sprite[player].disabled == 0 && sprite[player].sub == 0) {
                found_donkey = player;
                donkey = sprite[player].Performance;
            }
        }

        if (sprite[position_swap_table[team][0]].Position != 0) {
            for (item = 0; item < 16; item++) {
                // BUG: player is never updated from item, so this checks the last player from the loop above
                if (sprite[player].Position == 0 && sprite[player].disabled != 0 &&
                        sprite[player].Substitute != 0 && sprite[player].Performance == 0) {
                    break;
                }
            }
            if (item < 16) {
                Football_AwaitingSubstitution[team] = 1;
                player_off[team][0] = found_tired;
                return;
            }
        }

        if ((damage > 60 && match_portion == 0) || (match_portion != 0 && damage > 50)) {
            Football_AwaitingSubstitution[team] = 1;
            player_off[team][0] = found_injured;
        } else if (found_donkey != 0 && match_portion != 0 && rand() % 50 == found_donkey && no_subs[team] < avail_subs - 1) {
            Football_AwaitingSubstitution[team] = 1;
            player_off[team][0] = found_donkey;
        } else if (knackered > 40 && match_portion != 0) {
            Football_AwaitingSubstitution[team] = 1;
            player_off[team][0] = found_tired;
        }
    }
}

/*
================
find_keeper_from_within

Puts the outfield player with the most Keeping and Agility into the goal, when the goalkeeper has to leave
================
*/
void find_keeper_from_within(short victims)
{
    short found;
    short count;
    short most_able;
    short player;    // our name
    short ability;    // our name

    found = -1;
    most_able = -1;
    for (count = 1; count < 11; count++) {
        player = position_swap_table[victims][count];
        if (sprite[player].disabled == 0) {
            ability = sprite[player].Keeping;
            ability += sprite[player].Agility;
            if (ability >= most_able) {
                found = count;
                most_able = ability;
            }
        }
    }

    Football_SwapPlayerPositions(victims, sprite[position_swap_table[victims][found]].Shirt - 1, sprite[position_swap_table[victims][0]].Shirt - 1);
}

/*
================
computer_manager_replacement

The best substitute for a player who goes off, by his abilities and by how well his position suits; -1 if there is none
================
*/
short computer_manager_replacement(short subbers, short victim)
{
    short found;
    short count;
    short most_able;
    short type;
    short ability;    // our name

    found = -1;
    most_able = -1;
    type = sprite[victim].Position;
    for (count = subbers * 16; count < subbers * 16 + 16; count++) {
        if (sprite[count].Performance == 0 && sprite[count].disabled != 0 && sprite[count].Substitute == 1) {
            ability = sprite[count].Pace;
            ability += sprite[count].Shooting;
            ability += sprite[count].Passing;
            ability += sprite[count].Tackling;
            ability *= position_points[type][sprite[count].Position];
            if (ability >= most_able) {
                found = count;
                most_able = ability;
            }
        }
    }

    return found;
}

/*
================
ManToManMarking

Does nothing
================
*/
void ManToManMarking(void)
{
}

/*
================
ManagerTactics

Adapts the tactics of the teams that the computer manages to the score, with the goals of the first leg: careful with a lead of one goal,
attacking when they are behind
================
*/
void ManagerTactics(void)
{
    short teamloop;
    TeamInfoT *Teams;
    EnterGameInfoT *Info;    // our name

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;
    for (teamloop = 0; teamloop < 2; teamloop++) {
        if (Teams[teamloop].HumanManaged == OFF) {
            if ((GameOldGoals[teamloop] + gamegoals[teamloop])
                    - (GameOldGoals[teamloop ^ 1] + gamegoals[teamloop ^ 1]) == 1) {
                TighteningTactics(teamloop);
            } else if ((GameOldGoals[teamloop] + gamegoals[teamloop])
                    - (GameOldGoals[teamloop ^ 1] + gamegoals[teamloop ^ 1]) < 0) {
                AttackingTactics(teamloop);
            } else {
                ImproveTactics(teamloop);
            }

            memcpy(OrigTact, InGameTactics[teamloop], sizeof(OrigTact));
            SetUpPlayerFlags(teamloop);
            ConvertTacticFromManagerToKickoff(teamloop);
        }
    }
}

/*
================
TighteningTactics

Plays safe with a lead of one goal: the players stay deeper, the more so the later it is, and lose some of their orders to attack
================
*/
void TighteningTactics(short Team)
{
    short depth;
    short temp;
    short desperation;
    short replace;    // our name

    if (match_portion > 2) {
        desperation = 100;
    } else {
        desperation = GetTimeSeconds() / 60 + 10;
    }

    AssessTactic(Team);
    Football_ReSetupTacticData(Team);

    if (TeamSize[Team] < 11) {
        for (depth = 0; depth < 10; depth++) {
            replace = FindPositionToReplace(Team);
            if (replace >= 0) {
                ReShuffle(Team, replace);
            } else {
                break;
            }
        }
        Symetry(Team);
    }

    for (depth = 1; depth < 11; depth++) {
        temp = InGameTactics[Team][depth].HoldY;
        if (InGameTactics[Team][depth].RunToY > temp) {
            InGameTactics[Team][depth].RunToY = InGameTactics[Team][depth].HoldY;
            InGameTactics[Team][depth].RunToX = InGameTactics[Team][depth].HoldX;
        }
        temp /= 4;
        temp--;
        if (temp < 0) {
            temp = 0;
        }
        temp = (temp * desperation) / 100;
        InGameTactics[Team][depth].HoldY -= temp;
        InGameTactics[Team][depth].RunToY -= temp;
        InGameTactics[Team][depth].DefRunToY -= temp;
    }

    for (depth = 1; depth < 11; depth++) {
        temp = InGameTactics[Team][depth].HoldY;
        if (InGameTactics[Team][depth].DefRunToY == temp) {
            temp = FindSpaceBehind(Team, depth);
            temp = (temp * desperation) / 100;
            if (temp != 0) {
                InGameTactics[Team][depth].DefRunToY -= temp;
            }
        }
        if (InGameTactics[Team][depth].Cross != 0) {
            InGameTactics[Team][depth].Cross = 1;
        }
        if (InGameTactics[Team][depth].ShootOnSight != 0) {
            InGameTactics[Team][depth].ShootOnSight = 0;
        }
        if (InGameTactics[Team][depth].FeedAreaY >= 0) {
            InGameTactics[Team][depth].FeedAreaY = -1;
            InGameTactics[Team][depth].FeedAreaX = -1;
        }
    }
}

/*
================
ImproveTactics

Closes the gaps in a team that has fewer than eleven players
================
*/
void ImproveTactics(short Team)
{
    short depth;
    short replace;    // our name

    Football_ReSetupTacticData(Team);
    AssessTactic(Team);

    if (TeamSize[Team] < 11) {
        for (depth = 0; depth < 10; depth++) {
            replace = FindPositionToReplace(Team);
            if (replace >= 0) {
                ReShuffle(Team, replace);
            } else {
                break;
            }
        }
        Symetry(Team);
    }
}

/*
================
AttackingTactics

Sends a team that is behind forward, the more so the later it is: longer runs, long balls and crosses, and nobody marks a man
================
*/
void AttackingTactics(short Team)
{
    short depth;
    short temp;
    short desperation;
    short replace;    // our name

    if (match_portion > 2) {
        desperation = 100;
    } else {
        desperation = GetTimeSeconds() / 60 + 10;
    }

    AssessTactic(Team);
    Football_ReSetupTacticData(Team);

    if (TeamSize[Team] < 11) {
        for (depth = 0; depth < 10; depth++) {
            replace = FindPositionToReplace(Team);
            if (replace >= 0) {
                ReShuffle(Team, replace);
            } else {
                break;
            }
        }
        Symetry(Team);
    }

    for (depth = 1; depth < 11; depth++) {
        temp = InGameTactics[Team][depth].HoldY;
        if (InGameTactics[Team][depth].DefRunToY < temp) {
            InGameTactics[Team][depth].DefRunToY = InGameTactics[Team][depth].HoldY;
            InGameTactics[Team][depth].DefRunToX = InGameTactics[Team][depth].HoldX;
        }
    }

    for (depth = 1; depth < 11; depth++) {
        temp = InGameTactics[Team][depth].HoldY;
        if (InGameTactics[Team][depth].RunToY == temp) {
            temp = FindSpaceAhead(Team, depth);
            temp = (temp * desperation) / 100;
            if (temp != 0) {
                InGameTactics[Team][depth].RunToY += temp;
            }
        }
    }

    for (depth = 1; depth < 11; depth++) {
        if (InGameTactics[Team][depth].ManToMan != 0) {
            InGameTactics[Team][depth].ManToMan = -1;
        }
        if (InGameTactics[Team][depth].HoldY < 7) {
            InGameTactics[Team][depth].LongBall = 1;
        }
        if (InGameTactics[Team][depth].Cross != 0) {
            InGameTactics[Team][depth].Cross = 2;
        }
    }
}

/*
================
FindSpaceAhead

How much room a player has in front of him: the empty zones, which count more for one who stands deep
================
*/
short FindSpaceAhead(short Team, short Player)
{
    short space;
    short area;
    short width;
    short found;    // our name

    space = 0;
    area = InGameTactics[Team][Player].HoldY / 3;
    width = InGameTactics[Team][Player].HoldX / 3;
    while (area < 5) {
        area++;
        found = FindZonePlayer(Team, area, width);
        if (found < 0) {
            space++;
        } else {
            area = 5;
        }
    }

    area = 4 - InGameTactics[Team][Player].HoldY / 6;
    return space * area;
}

/*
================
FindSpaceBehind

How much room a player has behind him: the empty zones, which count more for one who stands far forward
================
*/
short FindSpaceBehind(short Team, short Player)
{
    short space;
    short area;
    short width;
    short found;    // our name

    space = 0;
    area = InGameTactics[Team][Player].HoldY / 3;
    width = InGameTactics[Team][Player].HoldX / 3;
    while (area != 0) {
        area--;
        found = FindZonePlayer(Team, area, width);
        if (found < 0) {
            space++;
        } else {
            area = 0;
        }
    }

    area = InGameTactics[Team][Player].HoldY / 6 + 1;
    return space * area;
}

/*
================
FindPositionToReplace

The deepest place in a team's tactics whose player is off the pitch; -1 if there is none
================
*/
short FindPositionToReplace(short Team)
{
    short Replace = -1;
    short Y = 100;
    short player;

    for (player = 1; player < 11; player++) {
        if (sprite[position_swap_table[Team][player]].disabled != 0 ||
                sprite[position_swap_table[Team][player]].red_card_flag != 0 ||
                sprite[position_swap_table[Team][player]].yellow_card_flag >= 2) {
            if (InGameTactics[Team][player].HoldY < Y) {
                Replace = player;
                Y = InGameTactics[Team][player].HoldY;
            }
        }
    }

    return Replace;
}

/*
================
AssessTactic

Counts a team's players, and how many of them stand in and run to each zone. Places at the very back are moved up a little first.
================
*/
void AssessTactic(short Team)
{
    short player;
    short zones;
    short width;

    for (zones = 0; zones < 6; zones++) {
        Positions[Team][zones] = 0;
        RunPositions[Team][zones] = 0;
        for (width = 0; width < 5; width++) {
            Zones[Team][zones][width] = 0;
            RunZones[Team][zones][width] = 0;
        }
    }

    TeamSize[Team] = 1;
    for (player = 1; player < 11; player++) {
        if (sprite[position_swap_table[Team][player]].disabled == 0 &&
                sprite[position_swap_table[Team][player]].red_card_flag == 0 &&
                sprite[position_swap_table[Team][player]].yellow_card_flag < 2) {
            TeamSize[Team]++;
            if (InGameTactics[Team][player].RunToY < 3) {
                InGameTactics[Team][player].RunToY = 4;
            }
            RunPositions[Team][InGameTactics[Team][player].RunToY / 3]++;
            RunZones[Team][InGameTactics[Team][player].RunToY / 3][InGameTactics[Team][player].RunToX / 3]++;
            if (InGameTactics[Team][player].HoldY < 3) {
                InGameTactics[Team][player].HoldY = 4;
            }
            Positions[Team][InGameTactics[Team][player].HoldY / 3]++;
            Zones[Team][InGameTactics[Team][player].HoldY / 3][InGameTactics[Team][player].HoldX / 3]++;
        }
    }
}

/*
================
ReShuffle

Fills the place Replace with a player who stands further forward
================
*/
void ReShuffle(short Team, short Replace)
{
    short Area;    // our name
    short Width;    // our name

    AssessTactic(Team);
    Area = InGameTactics[Team][Replace].HoldY / 3;
    Width = InGameTactics[Team][Replace].HoldX / 3;
    FindTacticalReplacement(Team, Area, Width, Replace);
}

/*
================
FindTacticalReplacement

Moves a player from further forward into a zone, one from the same side if possible. He gets the place Replace, or the middle of the zone if
Replace is negative.
================
*/
void FindTacticalReplacement(short Team, short Area, short Width, short Replace)
{
    short loop;
    short player;

    player = -1;
    for (loop = Area + 1; loop < 6; loop++) {
        if ((Positions[Team][loop] == 1 && Positions[Team][loop - 1] == 0 && (loop & 1) != 0) ||
                (Positions[Team][loop] == 1 && Positions[Team][loop + 1] == 0 && (loop & 1) == 0)) {
            continue;
        }

        if (Width < 2) {
            if (Zones[Team][loop][0] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 0);
            }
            if (Zones[Team][loop][1] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 1);
            }
        } else if (Width > 2) {
            if (Zones[Team][loop][4] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 4);
            }
            if (Zones[Team][loop][3] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 3);
            }
        } else {
            if (Zones[Team][loop][2] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 2);
            }
            if (Zones[Team][loop][3] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 3);
            }
            if (Zones[Team][loop][1] != 0 && player < 0) {
                player = FindZonePlayer(Team, loop, 1);
            }
        }
    }

    if (player < 0) {
        for (loop = Area + 1; loop < 6; loop++) {
            if ((Positions[Team][loop] == 1 && Positions[Team][loop - 1] == 0 && (loop & 1) != 0) ||
                    (Positions[Team][loop] == 1 && Positions[Team][loop + 1] == 0 && (loop & 1) == 0)) {
                continue;
            }

            if (Width < 2) {
                if (Zones[Team][loop][0] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 0);
                }
                if (Zones[Team][loop][1] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 1);
                }
                if (Zones[Team][loop][2] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 2);
                }
                if (Zones[Team][loop][3] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 3);
                }
                if (Zones[Team][loop][4] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 4);
                }
            } else {
                if (Zones[Team][loop][4] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 4);
                }
                if (Zones[Team][loop][3] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 3);
                }
                if (Zones[Team][loop][2] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 2);
                }
                if (Zones[Team][loop][1] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 1);
                }
                if (Zones[Team][loop][0] != 0 && player < 0) {
                    player = FindZonePlayer(Team, loop, 0);
                }
            }
        }
    }

    if (player >= 0) {
        if (Replace >= 0) {
            ExactZone(Team, player, Replace);
        } else {
            NewZone(Team, player, Area * 3 + 1, Width * 3 + 1);
        }
    }

    AssessTactic(Team);
}

/*
================
FindZonePlayer

The first player of a team who stands in a zone; -1 if there is nobody
================
*/
short FindZonePlayer(short Team, short Area, short Width)
{
    short player;

    for (player = 1; player < 11; player++) {
        if (sprite[position_swap_table[Team][player]].disabled == 0 &&
                sprite[position_swap_table[Team][player]].red_card_flag == 0 &&
                sprite[position_swap_table[Team][player]].yellow_card_flag < 2) {
            if (InGameTactics[Team][player].HoldY / 3 == Area &&
                    InGameTactics[Team][player].HoldX / 3 == Width) {
                return player;
            }
        }
    }

    return -1;
}

/*
================
Symetry

Evens out each row of a team's tactics from left to right
================
*/
void Symetry(short Team)
{
    short loop;

    for (loop = 0; loop < 6; loop++) {
        if (Zones[Team][loop][0] < Zones[Team][loop][4]) {
            TacticSymetry(Team, loop, 0, 4);
        }
        if (Zones[Team][loop][1] < Zones[Team][loop][3]) {
            TacticSymetry(Team, loop, 1, 3);
        }
        if (Zones[Team][loop][3] < Zones[Team][loop][1]) {
            TacticSymetry(Team, loop, 3, 1);
        }
        if (Zones[Team][loop][4] < Zones[Team][loop][0]) {
            TacticSymetry(Team, loop, 4, 0);
        }
        if (Zones[Team][loop][2] == 1) {
            TacticSymetry(Team, loop, 2, 2);
        }
    }
}

/*
================
TacticSymetry

Spreads the players of one row evenly over the width of the pitch, up to four of them. When both widths are the same, the player there goes to
the middle of his zone.
================
*/
void TacticSymetry(short Team, short Area, short Width1, short Width2)
{
    short player;
    short player2 = -1;
    short player3 = -1;
    short player4 = -1;
    short temp;

    if (Width1 == Width2) {
        player = FindZonePlayer(Team, Area, Width2);
        if (player < 0) {
            return;
        }

        temp = InGameTactics[Team][player].HoldX;
        if (temp == 7) {
            return;
        }

        NewZone(Team, player, Area * 3 + 1, Width2 * 3 + 1);
    } else {
        player = FindZonePlayer(Team, Area, Width2);
        if (Positions[Team][Area] == 1) {
            NewZone(Team, player, Area * 3 + 1, 7);
        } else if (Positions[Team][Area] == 2) {
            for (temp = 0; temp < 5; temp++) {
                player = FindZonePlayer(Team, Area, temp);
                if (player >= 0) {
                    NewZone(Team, player, Area * 3 + 1, 5);
                    break;
                }
            }

            for (temp = 0; temp < 5; temp++) {
                player2 = FindZonePlayer(Team, Area, temp);
                if (player2 >= 0 && player2 != player) {
                    NewZone(Team, player2, Area * 3 + 1, 9);
                    break;
                }
            }
        } else if (Positions[Team][Area] == 3) {
            for (temp = 0; temp < 5; temp++) {
                player = FindZonePlayer(Team, Area, temp);
                if (player >= 0) {
                    NewZone(Team, player, Area * 3 + 1, 4);
                    break;
                }
            }

            for (temp = 0; temp < 5; temp++) {
                player2 = FindZonePlayer(Team, Area, temp);
                if (player2 >= 0 && player2 != player) {
                    NewZone(Team, player2, Area * 3 + 1, 7);
                    break;
                }
            }

            for (temp = 0; temp < 5; temp++) {
                player3 = FindZonePlayer(Team, Area, temp);
                if (player3 >= 0 && player3 != player2 && player3 != player) {
                    NewZone(Team, player3, Area * 3 + 1, 10);
                    break;
                }
            }
        } else if (Positions[Team][Area] == 4) {
            for (temp = 0; temp < 5; temp++) {
                player = FindZonePlayer(Team, Area, temp);
                if (player >= 0) {
                    NewZone(Team, player, Area * 3 + 1, 2);
                    break;
                }
            }

            for (temp = 0; temp < 5; temp++) {
                player2 = FindZonePlayer(Team, Area, temp);
                if (player2 >= 0 && player2 != player) {
                    NewZone(Team, player2, Area * 3 + 1, 5);
                    break;
                }
            }

            for (temp = 0; temp < 5; temp++) {
                player3 = FindZonePlayer(Team, Area, temp);
                if (player3 >= 0 && player3 != player2 && player3 != player) {
                    NewZone(Team, player3, Area * 3 + 1, 9);
                    break;
                }
            }

            for (temp = 0; temp < 5; temp++) {
                player4 = FindZonePlayer(Team, Area, temp);
                if (player4 >= 0 && player4 != player3 && player4 != player2 && player4 != player) {
                    NewZone(Team, player4, Area * 3 + 1, 12);
                    break;
                }
            }
        }
    }
}

/*
================
NewZone

Gives a player one new place for standing, attacking and defending, and takes back his special orders
================
*/
void NewZone(short Team, short Player, short Area, short Width)
{
    InGameTactics[Team][Player].HoldY = Area;
    InGameTactics[Team][Player].RunToY = Area;
    InGameTactics[Team][Player].DefRunToY = Area;
    InGameTactics[Team][Player].HoldX = Width;
    InGameTactics[Team][Player].RunToX = Width;
    InGameTactics[Team][Player].DefRunToX = Width;
    InGameTactics[Team][Player].ShootOnSight = 0;
    InGameTactics[Team][Player].ManToMan = -1;
    InGameTactics[Team][Player].LongBall = 0;
    InGameTactics[Team][Player].Cross = 0;
    InGameTactics[Team][Player].PlayerToFeed = -1;
    InGameTactics[Team][Player].FeedAreaX = -1;
    InGameTactics[Team][Player].FeedAreaY = -1;
}

/*
================
ExactZone

Exchanges the places of two players, and takes back the special orders of the first one
================
*/
void ExactZone(short Team, short Player, short Replace)
{
    short temp;    // our name

    temp = InGameTactics[Team][Replace].HoldY;
    InGameTactics[Team][Replace].HoldY = InGameTactics[Team][Player].HoldY;
    InGameTactics[Team][Player].HoldY = temp;

    temp = InGameTactics[Team][Replace].HoldX;
    InGameTactics[Team][Replace].HoldX = InGameTactics[Team][Player].HoldX;
    InGameTactics[Team][Player].HoldX = temp;

    temp = InGameTactics[Team][Replace].RunToY;
    InGameTactics[Team][Replace].RunToY = InGameTactics[Team][Player].RunToY;
    InGameTactics[Team][Player].RunToY = temp;

    temp = InGameTactics[Team][Replace].RunToX;
    InGameTactics[Team][Replace].RunToX = InGameTactics[Team][Player].RunToX;
    InGameTactics[Team][Player].RunToX = temp;

    temp = InGameTactics[Team][Replace].DefRunToY;
    InGameTactics[Team][Replace].DefRunToY = InGameTactics[Team][Player].DefRunToY;
    InGameTactics[Team][Player].DefRunToY = temp;

    temp = InGameTactics[Team][Replace].DefRunToX;
    InGameTactics[Team][Replace].DefRunToX = InGameTactics[Team][Player].DefRunToX;
    InGameTactics[Team][Player].DefRunToX = temp;

    InGameTactics[Team][Player].ShootOnSight = 0;
    InGameTactics[Team][Player].ManToMan = -1;
    InGameTactics[Team][Player].LongBall = 0;
    InGameTactics[Team][Player].Cross = 0;
    InGameTactics[Team][Player].PlayerToFeed = -1;
    InGameTactics[Team][Player].FeedAreaX = -1;
    InGameTactics[Team][Player].FeedAreaY = -1;
}
