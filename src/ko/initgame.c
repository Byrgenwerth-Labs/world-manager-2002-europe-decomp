// initgame.c -- what is set up before a match and before each part of it: the pitch, the players and their orders

#include "common.h"

/*
================
init_game

Works out the places on the pitch. When only a replay is to be seen (ReplayStyle 3), it starts at once.
================
*/
short init_game(void)
{
    if (ReplayStyle == 3) {
        StartReplay = 1;
    }

    initialise_pitchcoords();

    return 1;
}

/*
================
uninit_game

Gives back what the match has taken, when it is over or given up
================
*/
void uninit_game(void)
{
    LastDestroyGameEnvironment();
}

/*
================
init_half

Prepares the next part of the match. Before the first half it also starts what draws the match and plays its sounds.
================
*/
short init_half(void)
{
    if (ReplayStyle != 3) {
        ResetReplay();
    }

    initialise_game();

    if (match_portion == 0) {
        FirstInitGameEnvironment();
    }

    return 1;
}

/*
================
uninit_half

Does nothing
================
*/
void uninit_half(void)
{
}

/*
================
play_a_half

Plays one part of the match: a half, one of extra time, or the penalties. match_portion says which.
================
*/
void play_a_half(void)
{
    if (init_half() != 0) {
        start_game();

        uninit_half();
    }
}

/*
================
initialise_pitchcoords

Works out where the pitch lines, goals, boards, tunnels and tactical grid segments lie, at 16 units to a yard
================
*/
void initialise_pitchcoords(void)
{
    YARD_SCALE = 16;

    GOALLINE_TOP = 122;
    TOUCHLINE_LEFT = 156;

    PITCH_LENGTH = YARD_SCALE * 120;
    PITCH_WIDTH = YARD_SCALE * 80;

    GOALLINE_BOTTOM = GOALLINE_TOP + PITCH_LENGTH;
    TOUCHLINE_RIGHT = TOUCHLINE_LEFT + PITCH_WIDTH;
    CENTRELINE_X = TOUCHLINE_LEFT + PITCH_WIDTH / 2;
    CENTRELINE_Y = GOALLINE_TOP + PITCH_LENGTH / 2;

    STADIUM_LEFT = TOUCHLINE_LEFT - YARD_SCALE * 4;
    STADIUM_RIGHT = TOUCHLINE_RIGHT + YARD_SCALE * 4;
    STADIUM_TOP = GOALLINE_TOP - YARD_SCALE * 4;
    STADIUM_BOTTOM = GOALLINE_BOTTOM + YARD_SCALE * 4;

    BOARD_LEFT = TOUCHLINE_LEFT - YARD_SCALE * 4;
    BOARD_RIGHT = TOUCHLINE_RIGHT + YARD_SCALE * 4;
    BOARD_TOP = GOALLINE_TOP - YARD_SCALE * 4;
    BOARD_BOTTOM = GOALLINE_BOTTOM + YARD_SCALE * 4;

    TUNNELY = CENTRELINE_Y;
    TUNNELX = TOUCHLINE_LEFT - YARD_SCALE * 10;
    BOTTOM_TUNNELX = TOUCHLINE_LEFT - YARD_SCALE * 20;

    KICKOFF_DISTANCE = YARD_SCALE * 5;
    SIX_YARD_BOX_TOP = GOALLINE_TOP + YARD_SCALE * 6;
    SIX_YARD_BOX_BOTTOM = GOALLINE_BOTTOM - YARD_SCALE * 6;
    SIX_YARD_BOX_LEFT = CENTRELINE_X - YARD_SCALE * 10;
    SIX_YARD_BOX_RIGHT = CENTRELINE_X + YARD_SCALE * 10;

    PENALTY_SPOT_TOP = GOALLINE_TOP + YARD_SCALE * 12;
    PENALTY_SPOT_BOTTOM = GOALLINE_BOTTOM - YARD_SCALE * 12;
    PENALTY_AREA_TOP = GOALLINE_TOP + YARD_SCALE * 18;
    PENALTY_AREA_BOTTOM = GOALLINE_BOTTOM - YARD_SCALE * 18;
    PENALTY_AREA_LEFT = TOUCHLINE_LEFT + YARD_SCALE * 20;
    PENALTY_AREA_RIGHT = TOUCHLINE_RIGHT - YARD_SCALE * 20;
    OFF_SCREEN = GOALLINE_BOTTOM + 1000;

    GOALPOST_LEFT = CENTRELINE_X - 66;
    GOALPOST_RIGHT = CENTRELINE_X + 66;

    // where each of the six rows and five columns begins that the pitch is divided into
    Y_SEGMENT1 = GOALLINE_TOP;
    Y_SEGMENT2 = GOALLINE_TOP + PITCH_LENGTH / 6;
    Y_SEGMENT3 = GOALLINE_TOP + PITCH_LENGTH / 6 * 2;
    Y_SEGMENT4 = GOALLINE_TOP + PITCH_LENGTH / 6 * 3;
    Y_SEGMENT5 = GOALLINE_TOP + PITCH_LENGTH / 6 * 4;
    Y_SEGMENT6 = GOALLINE_TOP + PITCH_LENGTH / 6 * 5;

    X_SEGMENT1 = TOUCHLINE_LEFT;
    X_SEGMENT2 = TOUCHLINE_LEFT + PITCH_WIDTH / 5;
    X_SEGMENT3 = TOUCHLINE_LEFT + PITCH_WIDTH / 5 * 2;
    X_SEGMENT4 = TOUCHLINE_LEFT + PITCH_WIDTH / 5 * 3;
    X_SEGMENT5 = TOUCHLINE_LEFT + PITCH_WIDTH / 5 * 4;
}

/*
================
initialise_game

Places the players, officials and ball for the start of a half, extra time or penalty shootout. Before the first half it also copies both
teams' squads, skills, set-piece takers and weather conditions from the match setup.
================
*/
void initialise_game(void)
{
    short count;
    short teamno;
    short temp_seconds;
    short i;
    EnterGameInfoT *Info;
    TeamInfoT *Teams;
    PlrStatsT *Plr;
    short wind_dir;    // our name
    short game_speed_percent;    // our name

    Info = GetEnterInfo();
    Teams = Info->TeamInfo;

    for (teamno = 0; teamno < 2; teamno++) {
        for (count = 0; count < 16; count++) {
            if (count == 0) {
                sprite[count + teamno * 16].xpos = TUNNELX - 10;
            } else {
                sprite[count + teamno * 16].xpos = TUNNELX - 350 - count * 15;
            }

            sprite[count + teamno * 16].ypos = TUNNELY;
            sprite[count + teamno * 16].xpos_long = sprite[count + teamno * 16].xpos << 16;
            sprite[count + teamno * 16].ypos_long = sprite[count + teamno * 16].ypos << 16;

            sprite[count + teamno * 16].action = ACTION_PLAYER_STANDING;
            sprite[count + teamno * 16].frame = -1;
            sprite[count + teamno * 16].offside = 0;
            sprite[count + teamno * 16].poss = 0;
            sprite[count + teamno * 16].kicked = 0;
            sprite[count + teamno * 16].ktimer = 0;
            sprite[count + teamno * 16].timer = 0;
            sprite[count + teamno * 16].offside_timer = 0;
        }
    }

    if (match_portion == 0) {
        player_off[0][0] = -1;
        player_off[0][1] = -1;
        player_off[0][2] = -1;
        player_off[0][3] = -1;
        player_off[0][4] = -1;
        player_off[1][0] = -1;
        player_off[1][1] = -1;
        player_off[1][2] = -1;
        player_off[1][3] = -1;
        player_off[1][4] = -1;

        players_lost[0] = 0;
        players_lost[1] = 0;

        shot_frame = -1;
        linesman_sight = rand() % 80 + 20;

        no_subs[0] = 0;
        no_subs[1] = 0;

        initstats();

        possession_team[0] = 0;
        possession_team[1] = 0;
        defence_possession_team[0] = 0;
        defence_possession_team[1] = 0;
        midfield_possession_team[0] = 0;
        midfield_possession_team[1] = 0;
        attack_possession_team[0] = 0;
        attack_possession_team[1] = 0;
        GoodShots[0] = 0;
        GoodShots[1] = 0;
        shots_team[0] = 0;
        shots_team[1] = 0;
        team_crosses[0] = 0;
        team_crosses[1] = 0;
        corners_team[0] = 0;
        corners_team[1] = 0;
        offsides_team[0] = 0;
        offsides_team[1] = 0;
        fouls_team[0] = 0;
        fouls_team[1] = 0;
        in_play_clock = 0;

        Football_AwaitingSubstitution[0] = 0;
        Football_AwaitingSubstitution[1] = 0;

        pitch_type = Info->PlayOptions.PitchCondition;
        Info->PlayOptions.NumAvailableSubs = 5;
        avail_subs = Info->PlayOptions.NumSubstitutionsAllowed = 3;

        wind_dir = Info->PlayOptions.WindDirection / 16;
        AngleToCoords(wind_dir, Info->PlayOptions.WindCondition * 25, 256);
        wind_x = MoveX;
        wind_y = MoveY;

        game_speed_percent = 100;
        air_friction = 1000 - (8 * game_speed_percent) / 100;
        ball_acceleration = 40000;

        ground_friction_times_1000 = 940;
        ground_elasticity_times_1000 = 520;

        ground_friction_times_1000 += Info->PlayOptions.RainCondition / 5;
        ground_elasticity_times_1000 -= Info->PlayOptions.RainCondition * 2;

        for (count = 15; count >= 0; count--) {
            nearest_order[0][count] = count;
            nearest_order[1][count] = count + 16;
        }

        taker_of_penalties[0] = Teams[0].PenaltyTaker - 1;
        taker_of_penalties[1] = Teams[1].PenaltyTaker + 15;

        if (taker_of_penalties[0] == 0) {
            taker_of_penalties[0]++;
        }
        if (taker_of_penalties[1] == 16) {
            taker_of_penalties[1]++;
        }

        taker_of_spfk[0] = Teams[0].FreeKickTaker - 1;
        taker_of_spfk[1] = Teams[1].FreeKickTaker + 15;
        taker_of_corners[0] = Teams[0].CornerTaker - 1;
        taker_of_corners[1] = Teams[1].CornerTaker + 15;
        captain[0] = Teams[0].Captain - 1;
        captain[1] = Teams[1].Captain + 15;
        PenSkills[0] = Teams[0].PenaltySkills;
        PenSkills[1] = Teams[1].PenaltySkills;
        CornerSkills[0] = Teams[0].CornerSkills;
        CornerSkills[1] = Teams[1].CornerSkills;
        FreeKickSkills[0] = Teams[0].FreeKickSkills;
        FreeKickSkills[1] = Teams[1].FreeKickSkills;
        TeamWork[0] = Teams[0].TeamWork;
        TeamWork[1] = Teams[1].TeamWork;
        OnTopSide[0] = 0;
        OnTopSide[1] = 0;

        Teams = Info->TeamInfo;
        for (teamno = 0; teamno < 2; teamno++) {
            for (count = 0; count < 16; count++) {
                sprite[count + teamno * 16].yellow_card_flag = 0;
                sprite[count + teamno * 16].red_card_flag = 0;
                sprite[count + teamno * 16].Injured = 0;
                sprite[count + teamno * 16].warnings = 0;
                sprite[count + teamno * 16].Substituted = 0;
                sprite[count + teamno * 16].swapped = 0;
                sprite[count + teamno * 16].sub = 0;

                if (count < 11) {
                    sprite[count + teamno * 16].Substitute = 0;
                    sprite[count + teamno * 16].disabled = 0;
                    sprite[count + teamno * 16].Performance = 50;
                } else if (count < 16) {
                    sprite[count + teamno * 16].Substitute = 1;
                    sprite[count + teamno * 16].disabled = 1;
                    sprite[count + teamno * 16].Performance = 0;
                } else {    // never reached: a team has 16 players here
                    sprite[count + teamno * 16].Substitute = 1;
                    sprite[count + teamno * 16].disabled = 1;
                    sprite[count + teamno * 16].Performance = -1;
                }

                Plr = &Teams[teamno].PlayerInfo[count].Stats;

                strcpy(sprite[count + teamno * 16].Surname, Teams[teamno].PlayerInfo[count].Name);
                sprite[count + teamno * 16].Condition = Plr->Condition;
                sprite[count + teamno * 16].Keeping = Plr->Keeping;
                sprite[count + teamno * 16].Shooting = Plr->Shooting;
                sprite[count + teamno * 16].Tackling = Plr->Tackling;
                sprite[count + teamno * 16].Passing = Plr->Passing;
                sprite[count + teamno * 16].Heading = Plr->Heading;
                sprite[count + teamno * 16].Dribble = Plr->Dribble;
                sprite[count + teamno * 16].Deadball = StatBoost(Plr->Deadball);
                sprite[count + teamno * 16].Control = StatBoost(Plr->Control);

                sprite[count + teamno * 16].Aggression = Plr->Aggression;
                sprite[count + teamno * 16].Greed = Plr->Greed;
                sprite[count + teamno * 16].Loyalty = Plr->Loyalty;
                sprite[count + teamno * 16].Spirit = Plr->Spirit;
                sprite[count + teamno * 16].Intelligence = Plr->Intelligence;
                sprite[count + teamno * 16].Leadership = Plr->Leadership;
                sprite[count + teamno * 16].Outlook = Plr->Outlook;

                sprite[count + teamno * 16].Pace = StatBoost(Plr->Pace);
                sprite[count + teamno * 16].Stamina = Plr->Stamina;
                sprite[count + teamno * 16].Power = StatBoost(Plr->Power);
                sprite[count + teamno * 16].Agility = Plr->Agility;
                sprite[count + teamno * 16].Resilience = Plr->Resilience;
                sprite[count + teamno * 16].Vision = StatBoost(Plr->Vision);
                sprite[count + teamno * 16].Composure = Plr->Composure;

                sprite[count + teamno * 16].Position = Plr->Position;
                sprite[count + teamno * 16].Shirt = Plr->Shirt;
                sprite[count + teamno * 16].Left = Plr->Left;
                sprite[count + teamno * 16].Centre = Plr->Centre;
                sprite[count + teamno * 16].Right = Plr->Right;
                sprite[count + teamno * 16].RecInjury = Plr->RecInjury;
                sprite[count + teamno * 16].RealNo = Plr->RealNo;

                sprite[count + teamno * 16].Fatigue = 0;
                sprite[count + teamno * 16].GroundCovered = 0;
                sprite[count + teamno * 16].WorkRate = 0;
                sprite[count + teamno * 16].Involvement = 0;
                sprite[count + teamno * 16].Touches = 0;
                sprite[count + teamno * 16].Assists = 0;
                sprite[count + teamno * 16].KeptPossession = 0;
                sprite[count + teamno * 16].GotTackled = 0;
                sprite[count + teamno * 16].PassesReceived = 0;
                sprite[count + teamno * 16].CrossesReceivedSetPiece = 0;
                sprite[count + teamno * 16].CrossesReceivedOpenPlay = 0;
                sprite[count + teamno * 16].ControlledBall = 0;
                sprite[count + teamno * 16].FailedToControl = 0;
                sprite[count + teamno * 16].Hesitated = 0;
                sprite[count + teamno * 16].ShotsOnTarget = 0;
                sprite[count + teamno * 16].Shots = 0;
                sprite[count + teamno * 16].MissedSitters = 0;
                sprite[count + teamno * 16].MissedPens = 0;
                sprite[count + teamno * 16].GoalsScored = 0;
                sprite[count + teamno * 16].SoloGoalsScored = 0;
                sprite[count + teamno * 16].OwnGoalsScored = 0;
                sprite[count + teamno * 16].CompletedPasses = 0;
                sprite[count + teamno * 16].Passes = 0;
                sprite[count + teamno * 16].Interceptions = 0;
                sprite[count + teamno * 16].RunsMade = 0;
                sprite[count + teamno * 16].ChallengesAvoided = 0;
                sprite[count + teamno * 16].CrossingOpportunities = 0;
                sprite[count + teamno * 16].UsefulCrosses = 0;
                sprite[count + teamno * 16].PoorCrosses = 0;
                sprite[count + teamno * 16].ChallengesMade = 0;
                sprite[count + teamno * 16].TacklesWon = 0;
                sprite[count + teamno * 16].GeneralFouls = 0;
                sprite[count + teamno * 16].MinorFouls = 0;
                sprite[count + teamno * 16].DirtyFouls = 0;
                sprite[count + teamno * 16].CynicalFouls = 0;
                sprite[count + teamno * 16].Handballs = 0;
                sprite[count + teamno * 16].ShotsHeld = 0;
                sprite[count + teamno * 16].ShotsParried = 0;
                sprite[count + teamno * 16].ShotsTipped = 0;
                sprite[count + teamno * 16].ShotsFumbled = 0;
                sprite[count + teamno * 16].PensFaced = 0;
                sprite[count + teamno * 16].PensSaved = 0;
                sprite[count + teamno * 16].GoalsConceded = 0;
                sprite[count + teamno * 16].CrossesTaken = 0;
                sprite[count + teamno * 16].CrossesCleared = 0;
                sprite[count + teamno * 16].Clearances = 0;
                sprite[count + teamno * 16].CrossesFumbled = 0;
                sprite[count + teamno * 16].Mistakes = 0;
                sprite[count + teamno * 16].KnocksTaken = 0;
                sprite[count + teamno * 16].KickedToFuck = 0;
                sprite[count + teamno * 16].TimeOn = 0;
                sprite[count + teamno * 16].TimeOff = 0;
                sprite[count + teamno * 16].PlayedInGoal = 0;
                sprite[count + teamno * 16].PlayedOutfield = 0;
                sprite[count + teamno * 16].KeyActions[0] = 0;
                sprite[count + teamno * 16].KeyActions[1] = 0;
                sprite[count + teamno * 16].KeyActions[2] = 0;
                sprite[count + teamno * 16].KeyActions[3] = 0;
                sprite[count + teamno * 16].KeyActions[4] = 0;
                sprite[count + teamno * 16].KeyActions[5] = 0;

                sprite[count + teamno * 16].DefensiveHeadersWon = 0;
                sprite[count + teamno * 16].AttackingHeadersWon = 0;
                sprite[count + teamno * 16].Offsides = 0;
                sprite[count + teamno * 16].PensTaken = 0;
                sprite[count + teamno * 16].PensScored = 0;
                sprite[count + teamno * 16].FKTaken = 0;
                sprite[count + teamno * 16].FKScored = 0;
                sprite[count + teamno * 16].CornerTaken = 0;
                sprite[count + teamno * 16].CornerScored = 0;
                sprite[count + teamno * 16].LostPossession = 0;

                for (i = 0; i < 16; i++) {
                    sprite[count + teamno * 16].PassesTo[i] = 0;
                    sprite[count + teamno * 16].PassesToComplete[i] = 0;
                }

                sprite[count + teamno * 16].PassesToSpace = 0;
                sprite[count + teamno * 16].PassesToSpaceComplete = 0;
            }
        }
    }

    scroll_target = 35;
    offside = 1;

    controlled_player[0] = 255;
    controlled_player[1] = 255;

    last_team[0] = position_swap_table[0][0];
    last_team[1] = position_swap_table[1][0];

    shooting_marker[0] = -1;
    shooting_marker[1] = -1;

    pass_style = 0;

    player_that_deadball = -1;
    player_that_passed = -1;
    player_that_crossed = -1;
    PreviousTouch = -1;
    LastGoal = -1;

    sprite[35].frame = 0;
    init_ball();

    possession_timer[0] = 0;
    possession_timer[1] = 0;
    team_impetus[0] = 0;
    team_impetus[1] = 0;

    team_toggle = 0;
    marker_selected = 0;
    game_timer = 0;
    all_in_position = -1;
    player_that_shot = -1;
    player_that_passed = -1;
    bar_timer = 0;
    net_timer = 0;
    ball_kicked = 0;
    powermax = -1;
    powerval = -1;

    temp_seconds = Info->PlayOptions.DurationMinutes;
    if (match_portion < 2) {
        temp_seconds *= 60;
    } else {
        temp_seconds *= 20;
    }
    reset_clock(temp_seconds);

    ball_with_keeper = 0;
    ball_with_player = 0;
    player_last_kick = 0;
    ball_status = 0;

    team_control[0] = 0;
    team_control[1] = 0;

    sprite[32].Pace = 80;
    sprite[33].Pace = 60;
    sprite[34].Pace = 60;

    if (match_portion != 4) {
        team = kickoff_team;
        FindNearestToPoint(CENTRELINE_X, CENTRELINE_Y, -1);
        sprite[36].ypos = OFF_SCREEN;
        old_block[0] = 1;
        old_block[1] = 1;
        new_block[0] = 0;
        new_block[1] = 0;
        possession = 0;

        NewAction(position_swap_table[0][0], ACTION_KEEPER_WATCHING_GAME);
        NewAction(position_swap_table[1][0], ACTION_KEEPER_WATCHING_GAME);
        sprite[32].action = EXTRA_REFEREE_ON_PATROL;
        sprite[33].action = EXTRA_LINESMAN1_ON_PATROL;
        sprite[34].action = EXTRA_LINESMAN2_ON_PATROL;
        game_status = STATUS_ACTIVATE_HALF;
        game_timer = 200;
        sprite[35].xpos_long = CENTRELINE_X << 16;
        sprite[35].xpos = CENTRELINE_X;
        sprite[35].ypos_long = CENTRELINE_Y << 16;
        sprite[35].ypos = CENTRELINE_Y;
    } else {
        NewAction(position_swap_table[0][0], ACTION_KEEPER_WATCHING_GAME);
        NewAction(position_swap_table[1][0], ACTION_KEEPER_WATCHING_GAME);
        team = kickoff_team;
        game_status = STATUS_ACTIVATE_SHOOTOUT;
        penalties_taken = 0;
    }

    celebrating = 0;
    sub[0] = 0;
    sub[1] = 0;
    exit_game = 0;
}

/*
================
initstats

Prepares both teams' tactics, player orders and position mapping for the match
================
*/
void initstats(void)
{
    short temp;
    EnterGameInfoT *Enter;

    Enter = GetEnterInfo();

    for (temp = 0; temp < 16; temp++) {
        position_swap_table[0][temp] = temp;
        position_swap_table[1][temp] = temp + 16;
    }

    if (Enter->TeamInfo[0].HumanManaged == OFF) {
        Football_ReSetupTacticData(0);
    } else {
        Football_SetupTacticData(0);
    }

    memcpy(OrigTact, InGameTactics[0], sizeof(OrigTact));
    SetUpPlayerFlags(0);
    ConvertTacticFromManagerToKickoff(0);

    if (Enter->TeamInfo[1].HumanManaged == OFF) {
        Football_ReSetupTacticData(1);
    } else {
        Football_SetupTacticData(1);
    }

    memcpy(OrigTact, InGameTactics[1], sizeof(OrigTact));
    SetUpPlayerFlags(1);
    ConvertTacticFromManagerToKickoff(1);
}

/*
================
SetUpPlayerFlags

Gives the players of a team the orders of its tactic: when to shoot, to play long balls and to cross, whom to pass to, and whom to mark
================
*/
void SetUpPlayerFlags(short Team)
{
    short temp;

    for (temp = 0; temp < 16; temp++) {    // BUG: InGameTactics has 11 players for each team. The others get what stands behind them.
        if (InGameTactics[Team][temp].ShootOnSight) {
            sprite[position_swap_table[Team][temp]].ShootOnSight = InGameTactics[Team][temp].ShootOnSight;
        } else {
            sprite[position_swap_table[Team][temp]].ShootOnSight = 0;
        }

        if (InGameTactics[Team][temp].LongBall) {
            sprite[position_swap_table[Team][temp]].LongBall = 1;
        } else {
            sprite[position_swap_table[Team][temp]].LongBall = 0;
        }

        if (InGameTactics[Team][temp].Cross) {
            sprite[position_swap_table[Team][temp]].EarlyCross = InGameTactics[Team][temp].Cross;
        } else {
            sprite[position_swap_table[Team][temp]].EarlyCross = 0;
        }

        if (InGameTactics[Team][temp].PlayerToFeed > 0) {
            sprite[position_swap_table[Team][temp]].Feed = position_swap_table[Team][InGameTactics[Team][temp].PlayerToFeed];
        } else {
            sprite[position_swap_table[Team][temp]].Feed = 0;
        }

        if (sprite[position_swap_table[Team][temp]].Feed > 16) {
            sprite[position_swap_table[Team][temp]].Feed -= 16;
        }

        sprite[position_swap_table[Team][temp]].FeedAreaX = InGameTactics[Team][temp].FeedAreaX;
        sprite[position_swap_table[Team][temp]].FeedAreaY = InGameTactics[Team][temp].FeedAreaY;

        sprite[position_swap_table[Team][temp]].ManToMan = -1;

        if (InGameTactics[Team][temp].ManToMan) {
            sprite[position_swap_table[Team][temp]].ManToMan = InGameTactics[Team][temp].ManToMan;
        } else {
            sprite[position_swap_table[Team][temp]].ManToMan = -1;
        }
    }
}

/*
================
StatBoost

Scales a player skill into the 50 to 100 range used during a match
================
*/
short StatBoost(short Stat)
{
    Stat /= 2;
    Stat += 50;
    if (Stat > 100) {
        Stat = 100;
    }

    return Stat;
}
