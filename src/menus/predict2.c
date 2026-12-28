// predict2.c -- the matches that are worked out: teams, players, substitutions and spirit

#include "common.h"

extern short Stats[6][6];
static short FindBestSub(short team, short plr_off, short player_type);
static void SubstitutePlayer(short team, short player_off, short sub, short minute);
static short GetPlayerMatchIndexFromShirtNo(short team, short shirt);

int8 SizeOfMatchSquad = 16;
PredictFlagsT flag;
Player_MatchStatsT Player_MatchStats[2][16];
Team_MatchInfoT Team_MatchInfo[2];
PlayerTacticsT PlayerMatchTactics[2][11];
int8 MinuteCount;
short MatchEventNo;
int8 MonitoredMatches;
int8 GoalScorer;
int8 CompetitionType;
short IncidentNo;
LastPlayerInPossessionT LastPlayerInPossession;
PlayerTakenOffInfoT PlayerTakenOff;

/*
================
GetPlayingPosition

The place on the pitch as a PlayingPositionT: the number stays as it is
================
*/
short GetPlayingPosition(short y)
{
    short position;

    switch (y) {
    case 0:
        position = DEFENDER_BACK;
        break;

    case 1:
        position = DEFENDER_UP;
        break;

    case 2:
        position = MIDFIELDER_BACK;
        break;

    case 3:
        position = MIDFIELDER_UP;
        break;

    case 4:
        position = FORWARD_BACK;
        break;

    case 5:
        position = FORWARD_UP;
        break;
    }

    return position;
}

/*
================
SetupTeamMatchInfo

Fills Team_MatchInfo[] for a match that is worked out: names, takers of set pieces and skills from what the match gets, and all counts at 0. How many
players can be badly hurt depends on the size of the squad.
================
*/
void SetupTeamMatchInfo(short home_team, short away_team)
{
    short i;
    short team;
    short team_no[2];
    EnterGameInfoT *Enter;
    TeamInfoT *Teams;

    Enter = GetEnterInfo();
    team_no[0] = home_team;
    team_no[1] = away_team;

    for (team = 0; team < 2; team++) {
        Teams = &Enter->TeamInfo[team];
        SizeOfMatchSquad = Enter->PlayOptions.NumAvailableSubs + 11;
        Team_MatchInfo[team].TeamNo = team_no[team];

        if (CompetitionType == FIXTURE_FRIENDLY) {
            sprintf(Team_MatchInfo[team].Name, "%s", GetTextAddr(team_no[team] + 304));
        } else {
            sprintf(Team_MatchInfo[team].Name, "%s", PMW_GetTeamNameStr(team_no[team]));
        }
        Team_MatchInfo[team].PenGoals = 0;
        Team_MatchInfo[team].OldGoals = Teams->OldGoals;

        Team_MatchInfo[team].Captain = Teams->Captain;
        Team_MatchInfo[team].PenaltyTaker = Teams->PenaltyTaker;
        Team_MatchInfo[team].DirectFreeKickTaker = Teams->FreeKickTaker;
        Team_MatchInfo[team].FreeKickTaker = Teams->FreeKickTaker;
        Team_MatchInfo[team].CornerTaker = Teams->CornerTaker;
        Team_MatchInfo[team].Human = FALSE;
        Team_MatchInfo[team].PenaltySkills = Teams->PenaltySkills;
        Team_MatchInfo[team].FreeKickSkills = Teams->FreeKickSkills;
        Team_MatchInfo[team].CornerSkills = Teams->CornerSkills;
        Team_MatchInfo[team].TeamWork = Teams->TeamWork;

        PM2000_CheckMultitaskPredictStatus();
    }

    for (team = 0; team < 2; team++) {
        Team_MatchInfo[team].Goalkeeper = 0;
        Team_MatchInfo[team].Goals = 0;
        Team_MatchInfo[team].MenOnPitch = 11;
        Team_MatchInfo[team].SubsUsed = 0;
        Team_MatchInfo[team].Shots = 0;
        Team_MatchInfo[team].ShotsOnTarget = 0;
        Team_MatchInfo[team].FreeKicks = 0;
        Team_MatchInfo[team].Corners = 0;
        Team_MatchInfo[team].Touches = 0;
        Team_MatchInfo[team].HitWoodwork = 0;
        Team_MatchInfo[team].CrossesFromLeft = 0;
        Team_MatchInfo[team].CrossesFromRight = 0;
        Team_MatchInfo[team].FoulsMade = 0;
        Team_MatchInfo[team].PensGiven = 0;
        Team_MatchInfo[team].MissedPens = 0;
        Team_MatchInfo[team].YellowCards = 0;
        Team_MatchInfo[team].RedCards = 0;
        Team_MatchInfo[team].BadInjuries = 0;

        Team_MatchInfo[team].MaxBadInjuries = TempTeamSize[team_no[team]] - 18;
        if (Team_MatchInfo[team].MaxBadInjuries < 0) {
            Team_MatchInfo[team].MaxBadInjuries = 0;
        } else if (Team_MatchInfo[team].MaxBadInjuries > 2) {
            Team_MatchInfo[team].MaxBadInjuries = 2;
        }

        for (i = 0; i < 20; i++) {
            Team_MatchInfo[team].GoalInfo[i].Scorer = -1;
        }
        for (i = 0; i < 4; i++) {
            Team_MatchInfo[team].SentOff[i].PlayerNo = -1;
        }
        for (i = 0; i < 2; i++) {
            Team_MatchInfo[team].MissedPen[i].PlayerNo = -1;
        }

        PM2000_CheckMultitaskPredictStatus();
    }
}

/*
================
SetupTempPlayerStats

Fills Player_MatchStats[] for a match that is worked out: the abilities of the 16 players of each team, with some of them halved or limited to 90, and all
counts at 0. Who has no proper shirt number gets a free one. Last come the captain and the takers: whose shirt isn't one from 2 to 11 is replaced.
================
*/
void SetupTempPlayerStats(void)
{
    short team;
    short player;
    short i;
    short buff_idx;
    short shirt;
    short found;
    EnterGameInfoT *Enter;
    TeamInfoT *Teams;
    PlrStatsT *Plr;

    Enter = GetEnterInfo();

    for (team = 0; team < 2; team++) {
        PM2000_CheckMultitaskPredictStatus();
        Teams = &Enter->TeamInfo[team];

        for (player = 0; player < 16; player++) {
            buff_idx = player;
            Plr = &Teams->PlayerInfo[buff_idx].Stats;

            if (player < SizeOfMatchSquad) {
                Player_MatchStats[team][player].Report.PlayerNo = StatBuffer[team][buff_idx].PlayerNo;
                Player_MatchStats[team][player].Surname = PMW_GetPlayerSurnameStr(StatBuffer[team][buff_idx].PlayerNo);
            } else {
                Player_MatchStats[team][player].Report.PlayerNo = -1;
                Player_MatchStats[team][player].Surname = NULL;
                Player_MatchStats[team][player].Initial = 0;
            }

            Player_MatchStats[team][player].Type = Teams->PlayerInfo[buff_idx].PlayerType;
            Player_MatchStats[team][player].Shirt = Plr->Shirt;
            Player_MatchStats[team][player].Control = Plr->Control;
            Player_MatchStats[team][player].Dribbling = Plr->Dribble;
            Player_MatchStats[team][player].Greed = Plr->Greed / 2;
            if (Player_MatchStats[team][player].Greed > 90) {
                Player_MatchStats[team][player].Greed = 90;
            }
            Player_MatchStats[team][player].Vision = Plr->Vision;
            Player_MatchStats[team][player].Passing = Plr->Passing;
            Player_MatchStats[team][player].Pace = Plr->Pace;
            Player_MatchStats[team][player].Agility = Plr->Agility;
            Player_MatchStats[team][player].Composure = Plr->Composure;
            Player_MatchStats[team][player].Power = Plr->Power;
            Player_MatchStats[team][player].Shooting = Plr->Shooting;
            Player_MatchStats[team][player].Heading = Plr->Heading;
            Player_MatchStats[team][player].Deadball = Plr->Deadball;
            Player_MatchStats[team][player].Keeping = Plr->Keeping;
            Player_MatchStats[team][player].Tackling = Plr->Tackling;
            Player_MatchStats[team][player].Aggression = Plr->Aggression / 2;
            Player_MatchStats[team][player].Intelligence = Plr->Intelligence / 2;
            Player_MatchStats[team][player].Stamina = Plr->Stamina;
            if (Player_MatchStats[team][player].Stamina > 90) {
                Player_MatchStats[team][player].Stamina = 90;
            }
            Player_MatchStats[team][player].Leadership = Plr->Leadership / 2;
            Player_MatchStats[team][player].RecurringInjury = Plr->RecInjury;
            Player_MatchStats[team][player].Experience = Plr->Experience * 10 / 6;
            Player_MatchStats[team][player].Resilience = Plr->Resilience / 2 + 45;
            Player_MatchStats[team][player].SpiritInAdversity = Plr->Spirit / 2;
            Player_MatchStats[team][player].Spirit = 50;
            Player_MatchStats[team][player].Outlook = Plr->Outlook;
            Player_MatchStats[team][player].Report.Fatigue = 0;
            Player_MatchStats[team][player].Report.Performance = 85;
            Player_MatchStats[team][player].Report.GroundCovered = 1;
            Player_MatchStats[team][player].Report.Touches = 1;
            Player_MatchStats[team][player].Report.WorkRate = 1;
            Player_MatchStats[team][player].Report.Involvement = 1;
            Player_MatchStats[team][player].Report.Assists = 0;
            Player_MatchStats[team][player].Report.KeptPossession = 0;
            Player_MatchStats[team][player].Report.GotTackled = 0;
            Player_MatchStats[team][player].Report.PassesReceived = 0;
            Player_MatchStats[team][player].Report.CrossesReceivedOpenPlay = 0;
            Player_MatchStats[team][player].Report.CrossesReceivedSetPiece = 0;
            Player_MatchStats[team][player].Report.ControlledBall = 0;
            Player_MatchStats[team][player].Report.FailedToControl = 0;
            Player_MatchStats[team][player].Report.Hesitated = 0;
            Player_MatchStats[team][player].Report.ShotsOnTarget = 0;
            Player_MatchStats[team][player].Report.ShotsOffTarget = 0;
            Player_MatchStats[team][player].Report.Goals = 0;
            Player_MatchStats[team][player].Report.OwnGoals = 0;
            Player_MatchStats[team][player].Report.MissedSitters = 0;
            Player_MatchStats[team][player].Report.MissedPens = 0;
            Player_MatchStats[team][player].Report.SoloGoals = 0;
            Player_MatchStats[team][player].Report.CompletedPasses = 0;
            Player_MatchStats[team][player].Report.PoorPasses = 0;
            Player_MatchStats[team][player].Report.Interceptions = 0;
            Player_MatchStats[team][player].Report.RunsMade = 0;
            Player_MatchStats[team][player].Report.ChallengesAvoided = 0;
            Player_MatchStats[team][player].Report.CrossingOpportunities = 0;
            Player_MatchStats[team][player].Report.UsefulCrosses = 0;
            Player_MatchStats[team][player].Report.PoorCrosses = 0;
            Player_MatchStats[team][player].Report.ChallengesMade = 0;
            Player_MatchStats[team][player].Report.TacklesWon = 0;
            Player_MatchStats[team][player].Report.MinorFouls = 0;
            Player_MatchStats[team][player].Report.GeneralFouls = 0;
            Player_MatchStats[team][player].Report.DirtyFouls = 0;
            Player_MatchStats[team][player].Report.CynicalFouls = 0;
            Player_MatchStats[team][player].Report.ShotsHeld = 0;
            Player_MatchStats[team][player].Report.ShotsParried = 0;
            Player_MatchStats[team][player].Report.ShotsTipped = 0;
            Player_MatchStats[team][player].Report.ShotsFumbled = 0;
            Player_MatchStats[team][player].Report.PensFaced = 0;
            Player_MatchStats[team][player].Report.PensSaved = 0;
            Player_MatchStats[team][player].Report.GoalsConceded = 0;
            Player_MatchStats[team][player].Report.CrossesTaken = 0;
            Player_MatchStats[team][player].Report.CrossesCleared = 0;
            Player_MatchStats[team][player].Report.Clearances = 0;
            Player_MatchStats[team][player].Report.CrossesFumbled = 0;
            Player_MatchStats[team][player].Report.Mistakes = 0;
            Player_MatchStats[team][player].Report.KnocksTaken = 0;
            Player_MatchStats[team][player].Report.KickedToFuck = 0;
            Player_MatchStats[team][player].Report.ShootoutPen = 0;
            Player_MatchStats[team][player].Report.TimeOn = 0;
            Player_MatchStats[team][player].Report.TimeOff = 0;
            Player_MatchStats[team][player].Report.TimeBooked = -1;
            PM2000_CheckMultitaskPredictStatus();

            for (i = 0; i < 6; i++) {
                Player_MatchStats[team][player].Report.KeyActions[i] = 0;
            }

            if (Plr->Left == 1) {
                if (Plr->Right == 1) {
                    Player_MatchStats[team][player].PreferredSide = 0;
                } else {
                    Player_MatchStats[team][player].PreferredSide = 1;
                }
            } else {
                Player_MatchStats[team][player].PreferredSide = 2;
            }

            if (player < 11) {
                Player_MatchStats[team][player].TacticIndex = player;
                Player_MatchStats[team][player].Report.OnPitch = ON_PITCH;

                if (player == 0) {
                    Player_MatchStats[team][player].Report.PlayedInGoal = TRUE;
                    Player_MatchStats[team][player].Report.PlayedOutfield = FALSE;
                } else {
                    Player_MatchStats[team][player].Report.PlayedInGoal = FALSE;
                    Player_MatchStats[team][player].Report.PlayedOutfield = TRUE;
                }
            } else {
                Player_MatchStats[team][player].TacticIndex = -1;
                Player_MatchStats[team][player].Report.OnPitch = ON_BENCH;
                Player_MatchStats[team][player].Report.PlayedInGoal = FALSE;
                Player_MatchStats[team][player].Report.PlayedOutfield = FALSE;
            }

            Player_MatchStats[team][player].Report.Cards = 0;
            Player_MatchStats[team][player].Report.Injured = 0;
            Player_MatchStats[team][player].Report.Injury = -1;
            Player_MatchStats[team][player].Disregard = FALSE;
            Player_MatchStats[team][player].Report.Condition = 100;
            Player_MatchStats[team][player].PosPlayed = -1;
        }

        for (player = 0; player < SizeOfMatchSquad; player++) {
            if (Player_MatchStats[team][player].Shirt <= 0 || Player_MatchStats[team][player].Shirt > SizeOfMatchSquad) {
                for (shirt = 1; shirt <= SizeOfMatchSquad; shirt++) {
                    found = FALSE;

                    for (i = 0; i < SizeOfMatchSquad; i++) {
                        if (Player_MatchStats[team][i].Shirt == shirt) {
                            found = TRUE;
                            break;
                        }
                    }

                    if (!found) {
                        Player_MatchStats[team][player].Shirt = shirt;
                        break;
                    }
                }
            }
        }

        PM2000_CheckMultitaskPredictStatus();

        if (Team_MatchInfo[team].Captain < 2 || Team_MatchInfo[team].Captain > 11) {
            Team_MatchInfo[team].Captain = Predict_SelectSuitableCaptain(team);
        } else {
            Team_MatchInfo[team].Captain = GetPlayerMatchIndexFromShirtNo(team, Team_MatchInfo[team].Captain);
        }

        if (Team_MatchInfo[team].PenaltyTaker < 2 || Team_MatchInfo[team].PenaltyTaker > 11) {
            Team_MatchInfo[team].PenaltyTaker = Predict_SelectSuitablePenaltyTaker(team, FALSE);
        } else {
            Team_MatchInfo[team].PenaltyTaker = GetPlayerMatchIndexFromShirtNo(team, Team_MatchInfo[team].PenaltyTaker);
        }

        if (Team_MatchInfo[team].FreeKickTaker < 2 || Team_MatchInfo[team].FreeKickTaker > 11) {
            Team_MatchInfo[team].FreeKickTaker = Predict_SelectSuitableKickTaker(team);
        } else {
            Team_MatchInfo[team].FreeKickTaker = GetPlayerMatchIndexFromShirtNo(team, Team_MatchInfo[team].FreeKickTaker);
        }

        if (Team_MatchInfo[team].DirectFreeKickTaker < 2 || Team_MatchInfo[team].DirectFreeKickTaker > 11) {
            Team_MatchInfo[team].DirectFreeKickTaker = Predict_SelectSuitableDirectFreeKickTaker(team);
        } else {
            Team_MatchInfo[team].DirectFreeKickTaker = GetPlayerMatchIndexFromShirtNo(team, Team_MatchInfo[team].DirectFreeKickTaker);
        }

        if (Team_MatchInfo[team].CornerTaker < 2 || Team_MatchInfo[team].CornerTaker > 11) {
            Team_MatchInfo[team].CornerTaker = Predict_SelectSuitableKickTaker(team);
        } else {
            Team_MatchInfo[team].CornerTaker = GetPlayerMatchIndexFromShirtNo(team, Team_MatchInfo[team].CornerTaker);
        }
    }
}

/*
================
SetupRefereeStats
================
*/
void SetupRefereeStats(void)
{
    EnterGameInfoT *enter_info;

    enter_info = GetEnterInfo();

    RefStats.Vision = enter_info->PlayOptions.RefereeStats.Vision;
    RefStats.Aggression = enter_info->PlayOptions.RefereeStats.Aggression;
    RefStats.Bias = enter_info->PlayOptions.RefereeStats.Bias;
}

/*
================
TakePlayerOffPitch

Takes a player off the pitch and keeps his place in PlayerTakenOff for a substitute. If he was the captain, another one is chosen.
================
*/
void TakePlayerOffPitch(short team, short player, OnPitchStatusT why, short minute)
{
    PlayerTakenOff.Team = team;
    PlayerTakenOff.Player = player;
    PlayerTakenOff.TacticIndex = Player_MatchStats[team][player].TacticIndex;
    Player_MatchStats[team][player].Report.OnPitch = why;
    Player_MatchStats[team][player].Report.TimeOff = minute;
    Player_MatchStats[team][player].PosPlayed = PlayerMatchTactics[team][Player_MatchStats[team][player].TacticIndex].Position;

    Player_MatchStats[team][player].TacticIndex = -1;
    if (player == Team_MatchInfo[team].Captain) {
        Team_MatchInfo[team].Captain = Predict_SelectSuitableCaptain(team);
    }
}

/*
================
DoComputerTeamSubs

Sends on a substitute for a player who has left the pitch, of the same kind if he was hurt, or as the tactic wants: 1 a forward, 2 a defender. Then it
notes who has played in goal and outfield, and counts the players on the pitch.
================
*/
void DoComputerTeamSubs(short team, short plr_off, short minute, short tactic)
{
    short sub;
    short i;
    short player_idx;

    if (Player_MatchStats[team][plr_off].Report.Injury >= 0) {
        sub = FindBestSub(team, plr_off, Player_MatchStats[team][plr_off].Type);
    } else {
        switch (tactic) {
        case 1:
            sub = FindBestSub(team, plr_off, PTYPE_FWD);
            break;

        case 2:
            sub = FindBestSub(team, plr_off, PTYPE_DEF);
            break;

        default:
            sub = FindBestSub(team, plr_off, Player_MatchStats[team][plr_off].Type);
        }
    }

    if (sub != -1) {
        SubstitutePlayer(team, plr_off, sub, minute);
    }

    player_idx = GetPlayerMatchIndexFromPosInSquad(team, 0);
    Team_MatchInfo[team].Goalkeeper = player_idx;
    Player_MatchStats[team][player_idx].Report.PlayedInGoal = TRUE;
    Team_MatchInfo[team].MenOnPitch = 1;

    for (i = 1; i < 11; i++) {
        player_idx = GetPlayerMatchIndexFromPosInSquad(team, i);
        Player_MatchStats[team][player_idx].Report.PlayedOutfield = TRUE;

        if (Player_MatchStats[team][player_idx].Report.OnPitch == ON_PITCH) {
            Team_MatchInfo[team].MenOnPitch++;
        }
    }
}

/*
================
CheckForKickTakerAssignment

Chooses other takers for the set pieces that a player had who has left the pitch
================
*/
void CheckForKickTakerAssignment(short team, short player)
{
    ResetDisregardPlayerFlag();

    if (player == Team_MatchInfo[team].PenaltyTaker) {
        Team_MatchInfo[team].PenaltyTaker = Predict_SelectSuitablePenaltyTaker(team, FALSE);
    }
    if (player == Team_MatchInfo[team].DirectFreeKickTaker) {
        Team_MatchInfo[team].DirectFreeKickTaker = Predict_SelectSuitableDirectFreeKickTaker(team);
    }
    if (player == Team_MatchInfo[team].FreeKickTaker) {
        Team_MatchInfo[team].FreeKickTaker = Predict_SelectSuitableKickTaker(team);
    }
    if (player == Team_MatchInfo[team].CornerTaker) {
        Team_MatchInfo[team].CornerTaker = Predict_SelectSuitableKickTaker(team);
    }
}

/*
================
CheckAwayGoals

Whether extra time and penalties are needed at the end of a second match: not when the goals of both matches differ, nor when one team has scored more
of them away, if the rules count that.
================
*/
void CheckAwayGoals(void)
{
    if (Team_MatchInfo[0].Goals + Team_MatchInfo[0].OldGoals == Team_MatchInfo[1].Goals + Team_MatchInfo[1].OldGoals) {
        if (flag.AwayGoalsCountAfter90mins && !flag.InExtraTime) {
            if (Team_MatchInfo[1].Goals < Team_MatchInfo[0].OldGoals) {
                flag.ExtraTimeNeeded = FALSE;
                flag.PenaltiesNeeded = FALSE;
            } else if (Team_MatchInfo[1].Goals > Team_MatchInfo[0].OldGoals) {
                flag.ExtraTimeNeeded = FALSE;
                flag.PenaltiesNeeded = FALSE;
            }
        } else if (flag.InExtraTime) {
            if (Team_MatchInfo[1].Goals < Team_MatchInfo[0].OldGoals) {
                flag.PenaltiesNeeded = FALSE;
            } else if (Team_MatchInfo[1].Goals > Team_MatchInfo[0].OldGoals) {
                flag.PenaltiesNeeded = FALSE;
            }
        }
    } else if (Team_MatchInfo[0].Goals + Team_MatchInfo[0].OldGoals > Team_MatchInfo[1].Goals + Team_MatchInfo[1].OldGoals) {
        flag.ExtraTimeNeeded = FALSE;
        flag.PenaltiesNeeded = FALSE;
    } else {
        flag.ExtraTimeNeeded = FALSE;
        flag.PenaltiesNeeded = FALSE;
    }
}

/*
================
ConvertTacticPosToCoords

Turns a place of the tactics, a column and a row, into one on the pitch of the matches that are worked out, 50 wide and 60 long
================
*/
void ConvertTacticPosToCoords(short column, short row, short *x_coord, short *y_coord)
{
    *x_coord = column * 10 / 3;
    *y_coord = row * 50 / 17 + 5;
}

/*
================
Get_X_Zone

Which strip of the pitch a place lies in, from 0 to 5, or -1 beside it
================
*/
short Get_X_Zone(short x_pos)
{
    if (x_pos < 0 || x_pos > 50) {
        return -1;
    }
    return x_pos / 10;
}

/*
================
Get_Y_Zone

Which part of the length of the pitch a place lies in, from 0 to 6, or -1 behind it
================
*/
short Get_Y_Zone(short y_pos)
{
    if (y_pos < 0 || y_pos > 60) {
        return -1;
    }
    return y_pos / 10;
}

/*
================
SetupTeamFormation

Counts the defenders, midfielders and forwards of both teams
================
*/
void SetupTeamFormation(void)
{
    short i;
    short j;

    for (i = 0; i < 2; i++) {
        Team_MatchInfo[i].Formation[0] = 0;
        Team_MatchInfo[i].Formation[1] = 0;
        Team_MatchInfo[i].Formation[2] = 0;

        for (j = 0; j < 11; j++) {
            switch (PlayerMatchTactics[i][j].Position) {
            case DEFENDER_BACK:
            case DEFENDER_UP:
                Team_MatchInfo[i].Formation[0]++;
                break;

            case MIDFIELDER_BACK:
            case MIDFIELDER_UP:
                Team_MatchInfo[i].Formation[1]++;
                break;

            case FORWARD_BACK:
            case FORWARD_UP:
                Team_MatchInfo[i].Formation[2]++;
                break;
            }
        }
    }
}

/*
================
Predict_GetCurrent11

Fills the list with the players in the eleven places of the line-up, or -1, and gives the number of those on the pitch
================
*/
short Predict_GetCurrent11(short team, int8 *player_list)
{
    short pos;
    short on_pitch;

    on_pitch = 0;

    for (pos = 0; pos < 11; pos++) {
        player_list[pos] = GetPlayerMatchIndexFromPosInSquad(team, pos);

        if (player_list[pos] != -1) {
            if (Player_MatchStats[team][player_list[pos]].Report.OnPitch == ON_PITCH) {
                on_pitch++;
            }
        }
    }

    return on_pitch;
}

/*
================
GiveCard

Shows a player a card, 1 yellow or 3 red. A second yellow one only counts: 2.
================
*/
void GiveCard(short team, short player, short which_card)
{
    if (which_card == 1) {
        Player_MatchStats[team][player].Report.Cards++;
        if (Player_MatchStats[team][player].Report.Cards == 1) {
            Player_MatchStats[team][player].Report.TimeBooked = MinuteCount;
        }
    } else if (which_card == 3) {
        Player_MatchStats[team][player].Report.Cards = 3;
    }
}

/*
================
SwapPositionsInSquad

Lets two players change places in the squad and on the pitch
================
*/
void SwapPositionsInSquad(short team, short player1, short player2)
{
    short temp;    // our name

    temp = Player_MatchStats[team][player1].PosInSquad;
    Player_MatchStats[team][player1].PosInSquad = Player_MatchStats[team][player2].PosInSquad;
    Player_MatchStats[team][player2].PosInSquad = temp;

    temp = Player_MatchStats[team][player1].Xpos;
    Player_MatchStats[team][player1].Xpos = Player_MatchStats[team][player2].Xpos;
    Player_MatchStats[team][player2].Xpos = temp;

    temp = Player_MatchStats[team][player1].Ypos;
    Player_MatchStats[team][player1].Ypos = Player_MatchStats[team][player2].Ypos;
    Player_MatchStats[team][player2].Ypos = temp;

    temp = Player_MatchStats[team][player1].KickOffX;
    Player_MatchStats[team][player1].KickOffX = Player_MatchStats[team][player2].KickOffX;
    Player_MatchStats[team][player2].KickOffX = temp;

    temp = Player_MatchStats[team][player1].KickOffY;
    Player_MatchStats[team][player1].KickOffY = Player_MatchStats[team][player2].KickOffY;
    Player_MatchStats[team][player2].KickOffY = temp;

    temp = Player_MatchStats[team][player1].TacticIndex;
    Player_MatchStats[team][player1].TacticIndex = Player_MatchStats[team][player2].TacticIndex;
    Player_MatchStats[team][player2].TacticIndex = temp;
}

/*
================
Predict_GetCompetitionInfo

Takes the number of a competition apart: for a cup which one, its round and whether the match is a replay, for a league the division. What doesn't
apply stays as it is.
================
*/
void Predict_GetCompetitionInfo(short comp, short home_team, short *div_no, short *cup_no, short *round, short *replay)
{
    short round_no;    // our name

    if (comp >= 5 && comp <= 116) {
        *round = (comp - 5) % 8;
        *cup_no = (comp - 5) / 16;
        if ((comp - 5) % 16 >= 8) {
            // BUG: this is the round only in the first cup
            round_no = comp - 13;
            if (CupSetup[Base][*cup_no][round_no].resultgame1 != 2) {
                *replay = TRUE;
            }
        }
    } else if (comp >= 0 && comp < 4) {
        *div_no = PMW_GetDivision(home_team);
    }
}

/*
================
FindBestSub

The best player on the bench for the place of a kind of player, by the abilities that count for it. Half as good are who prefers the other side of the
pitch, a goalkeeper as outfield player and the other way round. -1 after three substitutions.
================
*/
static short FindBestSub(short team, short plr_off, short player_type)
{
    short sub;
    short quality;
    short top_quality;
    short best_sub;
    // BUG: PickTheoryT has eleven members and these lines ten or nine numbers (each adds up to 100): from the second kind on the weights go to other abilities
    PickTheoryT picking_theories[4] = {
        75, 0, 0, 0, 10, 0, 15, 0, 0, 0,
        45, 35, 0, 10, 0, 0, 10, 0, 0,
        35, 55, 0, 0, 0, 0, 10, 0, 0,
        0, 0, 60, 20, 0, 0, 0, 20, 0
    };

    top_quality = 0;
    if (Team_MatchInfo[team].SubsUsed >= 3) {
        return -1;
    }

    for (sub = 0; sub < SizeOfMatchSquad; sub++) {
        if (Player_MatchStats[team][sub].Report.OnPitch == ON_BENCH) {
            quality = 0;
            if (picking_theories[player_type].Keeping) {
                quality += Player_MatchStats[team][sub].Keeping * picking_theories[player_type].Keeping;
            }
            if (picking_theories[player_type].Tackling) {
                quality += Player_MatchStats[team][sub].Tackling * picking_theories[player_type].Tackling;
            }
            if (picking_theories[player_type].Passing) {
                quality += Player_MatchStats[team][sub].Passing * picking_theories[player_type].Passing;
            }
            if (picking_theories[player_type].Shooting) {
                quality += Player_MatchStats[team][sub].Shooting * picking_theories[player_type].Shooting;
            }
            if (picking_theories[player_type].Heading) {
                quality += Player_MatchStats[team][sub].Heading * picking_theories[player_type].Heading;
            }
            if (picking_theories[player_type].Dribbling) {
                quality += Player_MatchStats[team][sub].Dribbling * picking_theories[player_type].Dribbling;
            }
            if (picking_theories[player_type].Agility) {
                quality += Player_MatchStats[team][sub].Agility * picking_theories[player_type].Agility;
            }
            if (picking_theories[player_type].Vision) {
                quality += Player_MatchStats[team][sub].Vision * picking_theories[player_type].Vision;
            }
            if (picking_theories[player_type].Pace) {
                quality += Player_MatchStats[team][sub].Pace * picking_theories[player_type].Pace;
            }
            quality += Player_MatchStats[team][sub].Stamina * 20;

            switch (PlayerMatchTactics[team][Player_MatchStats[team][plr_off].TacticIndex].Side) {
            case PLAYING_CL:
            case PLAYING_L:
                if (Player_MatchStats[team][sub].PreferredSide == 2) {
                    quality /= 2;
                }
                break;

            case PLAYING_R:
            case PLAYING_CR:
                if (Player_MatchStats[team][sub].PreferredSide == 1) {
                    quality /= 2;
                }
                break;
            }

            if ((Player_MatchStats[team][sub].Type == PTYPE_KPR && player_type != PTYPE_KPR) ||
                    (Player_MatchStats[team][sub].Type != PTYPE_KPR && player_type == PTYPE_KPR)) {
                quality /= 2;
            }

            if (quality > top_quality) {
                top_quality = quality;
                best_sub = sub;
            }
        }
    }

    return best_sub;
}

/*
================
SubstitutePlayer

Lets a player from the bench take the place of one who is taken off
================
*/
static void SubstitutePlayer(short team, short player_off, short sub, short minute)
{
    SwapPositionsInSquad(team, sub, player_off);
    Player_MatchStats[team][sub].Report.OnPitch = ON_PITCH;
    Player_MatchStats[team][sub].TacticIndex = PlayerTakenOff.TacticIndex;
    Player_MatchStats[team][sub].Report.TimeOn = minute;
    Player_MatchStats[team][player_off].Report.OnPitch = BEEN_SUBBED;
    Player_MatchStats[team][player_off].TacticIndex = -1;
    Player_MatchStats[team][player_off].Report.TimeOff = minute;
    Team_MatchInfo[team].SubsUsed++;
}

/*
================
ResetDisregardPlayerFlag
================
*/
void ResetDisregardPlayerFlag(void)
{
    short player;

    for (player = 0; player < SizeOfMatchSquad; player++) {
        Player_MatchStats[0][player].Disregard = FALSE;
        Player_MatchStats[1][player].Disregard = FALSE;
    }
}

/*
================
Predict_SelectSuitableKeeper

Finds a new goalkeeper: the first one on the bench, as long as there are substitutions left. For him goes the worst forward on the pitch, or without one
the worst midfielder, in the first half hour by his abilities, then by how he has played. Without a goalkeeper on the bench it is the player on the pitch who
keeps best.
================
*/
short Predict_SelectSuitableKeeper(short team, short *player_to_sacrifice, short minute)
{
    short i;
    short best;
    short best_keeper;
    unsigned short worst;
    short sub_keeper;
    short quality;
    // BUG: PickTheoryT has eleven members and these lines ten or nine numbers (each adds up to 100): from the second kind on the weights go to other abilities
    PickTheoryT picking_theories[4] = {
        75, 0, 0, 0, 10, 0, 15, 0, 0, 0,
        45, 35, 0, 10, 0, 0, 10, 0, 0,
        35, 55, 0, 0, 0, 0, 10, 0, 0,
        0, 0, 60, 20, 0, 0, 0, 20, 0
    };

    sub_keeper = -1;
    if (Team_MatchInfo[team].SubsUsed < 3) {
        for (i = 0; i < SizeOfMatchSquad; i++) {
            if (Player_MatchStats[team][i].Report.OnPitch == ON_BENCH && Player_MatchStats[team][i].Type == PTYPE_KPR) {
                sub_keeper = i;
                break;
            }
        }
    }

    if (sub_keeper != -1) {
        worst = 65000;
        *player_to_sacrifice = -1;
        for (i = 0; i < SizeOfMatchSquad; i++) {
            if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH && Player_MatchStats[team][i].Type == PTYPE_FWD) {
                if (MinuteCount >= 30) {
                    if (Player_MatchStats[team][i].Report.Performance < worst) {
                        worst = Player_MatchStats[team][i].Report.Performance;
                        *player_to_sacrifice = i;
                    }
                } else {
                    quality = 0;
                    if (picking_theories[3].Shooting) {
                        quality += Player_MatchStats[team][i].Shooting * picking_theories[3].Shooting;
                    }
                    if (picking_theories[3].Heading) {
                        quality += Player_MatchStats[team][i].Heading * picking_theories[3].Heading;
                    }
                    if (picking_theories[3].Pace) {
                        quality += Player_MatchStats[team][i].Pace * picking_theories[3].Pace;
                    }
                    quality += Player_MatchStats[team][i].Stamina * 20;

                    if (quality < worst) {
                        worst = quality;
                        *player_to_sacrifice = i;
                    }
                }
            }
        }

        if (*player_to_sacrifice == -1) {
            worst = 65000;
            for (i = 0; i < SizeOfMatchSquad; i++) {
                if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH && Player_MatchStats[team][i].Type == PTYPE_MID) {
                    if (MinuteCount >= 30) {
                        if (Player_MatchStats[team][i].Report.Performance < worst) {
                            worst = Player_MatchStats[team][i].Report.Performance;
                            *player_to_sacrifice = i;
                        }
                    } else {
                        quality = 0;
                        if (picking_theories[2].Tackling) {
                            quality += Player_MatchStats[team][i].Tackling * picking_theories[2].Tackling;
                        }
                        if (picking_theories[2].Passing) {
                            quality += Player_MatchStats[team][i].Passing * picking_theories[2].Passing;
                        }
                        if (picking_theories[2].Shooting) {
                            quality += Player_MatchStats[team][i].Shooting * picking_theories[2].Shooting;
                        }
                        if (picking_theories[2].Dribbling) {
                            quality += Player_MatchStats[team][i].Dribbling * picking_theories[2].Dribbling;
                        }
                        if (picking_theories[2].Vision) {
                            quality += Player_MatchStats[team][i].Vision * picking_theories[2].Vision;
                        }
                        if (picking_theories[2].Pace) {
                            quality += Player_MatchStats[team][i].Pace * picking_theories[2].Pace;
                        }
                        quality += Player_MatchStats[team][i].Stamina * 20;

                        if (quality < worst) {
                            worst = quality;
                            *player_to_sacrifice = i;
                        }
                    }
                }
            }
        }

        SubstitutePlayer(team, *player_to_sacrifice, sub_keeper, minute);
        best_keeper = sub_keeper;
    } else {
        for (i = 0, best = 0; i < SizeOfMatchSquad; i++) {
            if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH && Player_MatchStats[team][i].Keeping > best) {
                best = Player_MatchStats[team][i].Keeping;
                best_keeper = i;
            }
        }
    }

    return best_keeper;
}

/*
================
Predict_SelectSuitableCaptain

The player on the pitch with the most leadership
================
*/
short Predict_SelectSuitableCaptain(short team)
{
    short i;
    short best;
    short best_leader;

    for (i = 0, best = 0; i < SizeOfMatchSquad; i++) {
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH && Player_MatchStats[team][i].Leadership > best) {
            best = Player_MatchStats[team][i].Leadership;
            best_leader = i;
        }
    }

    return best_leader;
}

/*
================
Predict_SelectSuitablePenaltyTaker

The best shot on the pitch who isn't hurt, -1 without one. The goalkeeper only takes part in a penalty shootout, and there who has had his turn, with the
flag Disregard, is left out.
================
*/
short Predict_SelectSuitablePenaltyTaker(short team, short pen_shootout)
{
    short i;
    short best;
    short best_shot;

    best_shot = -1;
    for (i = 0, best = 0; i < SizeOfMatchSquad; i++) {
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH && Player_MatchStats[team][i].Report.Injured != 1 &&
                Player_MatchStats[team][i].Shooting > best && !Player_MatchStats[team][i].Disregard) {
            if (i != Team_MatchInfo[team].Goalkeeper || pen_shootout) {
                best = Player_MatchStats[team][i].Shooting;
                best_shot = i;
            }
        }
    }

    return best_shot;
}

/*
================
Predict_SelectSuitableDirectFreeKickTaker

The best outfield player with a dead ball who isn't hurt
================
*/
short Predict_SelectSuitableDirectFreeKickTaker(short team)
{
    short i;
    short best;
    short best_deadball;

    for (i = 0, best = 0; i < SizeOfMatchSquad; i++) {
        if (Player_MatchStats[team][i].Report.OnPitch == ON_PITCH && i != Team_MatchInfo[team].Goalkeeper &&
                Player_MatchStats[team][i].Report.Injured != 1 && Player_MatchStats[team][i].Deadball > best) {
            best = Player_MatchStats[team][i].Deadball;
            best_deadball = i;
        }
    }

    return best_deadball;
}

/*
================
Predict_SelectSuitableKickTaker

The best outfield player for corners and for free kicks that are passed, by passing and dead ball together, both less when he is tired. Who is hurt only
counts 1.
================
*/
short Predict_SelectSuitableKickTaker(short team)
{
    short player;
    short best;
    short best_player;
    short ball_playing;
    BallPlayingFactorsT emphasis;

    GetStatEmphasisForBallPlaying(&emphasis, 4);

    for (player = 0, best = 0; player < SizeOfMatchSquad; player++) {
        if (Player_MatchStats[team][player].Report.OnPitch == ON_PITCH) {
            if (player != Team_MatchInfo[team].Goalkeeper) {
                ball_playing = GetBallPlayingAbility(team, player,
                        ModifyStatAccordingToFactor(Player_MatchStats[team][player].Passing, Player_MatchStats[team][player].Report.Fatigue, 0, -20),
                        ModifyStatAccordingToFactor(Player_MatchStats[team][player].Deadball, Player_MatchStats[team][player].Report.Fatigue, 0, -20),
                        &emphasis);
                if (Player_MatchStats[team][player].Report.Injured == 1) {
                    ball_playing = 1;
                }

                if (ball_playing > best) {
                    best = ball_playing;
                    best_player = player;
                }
            }
        }
    }

    return best_player;
}

/*
================
Predict_AssignCaptain
================
*/
void Predict_AssignCaptain(short team, short player)
{
    Team_MatchInfo[team].Captain = player;
}

/*
================
Predict_AssignPenaltyTaker
================
*/
void Predict_AssignPenaltyTaker(short team, short player)
{
    Team_MatchInfo[team].PenaltyTaker = player;
}

/*
================
Predict_AssignDirectFreeKickTaker
================
*/
void Predict_AssignDirectFreeKickTaker(short team, short player)
{
    Team_MatchInfo[team].DirectFreeKickTaker = player;
}

/*
================
Predict_AssignFreeKickTaker
================
*/
void Predict_AssignFreeKickTaker(short team, short player)
{
    Team_MatchInfo[team].FreeKickTaker = player;
}

/*
================
Predict_AssignCornerTaker
================
*/
void Predict_AssignCornerTaker(short team, short player)
{
    Team_MatchInfo[team].CornerTaker = player;
}

/*
================
GetStatEmphasisForBallPlaying

How much passing and dead ball count for a pass: the latter only when it comes from a corner or a free kick, 4 and 5
================
*/
void GetStatEmphasisForBallPlaying(BallPlayingFactorsT *emphasis, short ball_from)
{
    switch (ball_from) {
    case 4:
    case 5:
        emphasis->passing = 1;
        emphasis->deadball = 1;
        break;

    default:
        emphasis->deadball = 0;
        emphasis->passing = 1;
        break;
    }
}

/*
================
ModifyStatAccordingToFactor

An ability, changed by up to max_effect percent as another number, from 0 to 100, wants, or by min_effect percent when that is 0. The result lies between
1 and 100.
================
*/
short ModifyStatAccordingToFactor(short stat, short factor_stat, short min_effect, short max_effect)
{
    if (factor_stat == 0) {
        stat += stat * min_effect / 100;
    } else {
        stat += stat * factor_stat * max_effect / 10000;
    }

    if (stat > 100) {
        stat = 100;
    } else if (stat <= 0) {
        stat = 1;
    }

    return stat;
}

/*
================
ReduceStatAccordingToExperience

An ability, changed the more the less experience the player has
================
*/
short ReduceStatAccordingToExperience(short team, short player, short stat, short min_effect, short max_effect)
{
    return ModifyStatAccordingToFactor(stat, 100 - Player_MatchStats[team][player].Experience, min_effect, max_effect);
}

/*
================
ModifyStatAccordingToSpirit

An ability, changed by the spirit of the player
================
*/
short ModifyStatAccordingToSpirit(short team, short player, short stat, short max_effect)
{
    return ModifyStatAccordingToFactor(stat, Player_MatchStats[team][player].Spirit - 100, 0, max_effect);
}

/*
================
GetPlayerMatchIndexFromPosInSquad

The player at a place in the squad. -1 for a place that there can't be, and SizeOfMatchSquad if nobody has it
================
*/
short GetPlayerMatchIndexFromPosInSquad(short team, short position)
{
    short index;

    index = -1;
    if (position >= 0 && position < SizeOfMatchSquad) {
        for (index = 0; index < SizeOfMatchSquad; index++) {
            if (Player_MatchStats[team][index].PosInSquad == position) {
                break;
            }
        }
    }

    return index;
}

/*
================
GetPlayerMatchIndexFromShirtNo

The player with a number on his shirt, or -1
================
*/
static short GetPlayerMatchIndexFromShirtNo(short team, short shirt)
{
    short i;

    for (i = 0; i < SizeOfMatchSquad; i++) {
        if (Player_MatchStats[team][i].Shirt == shirt) {
            return i;
        }
    }

    return -1;
}

/*
================
GetBallPlayingAbility

Passing and dead ball as one number, each as important as emphasis says
================
*/
short GetBallPlayingAbility(short team, short player, short passing, short deadball, BallPlayingFactorsT *emphasis)
{
    short factors;
    short ability;

    passing *= emphasis->passing;
    deadball *= emphasis->deadball;

    if ((factors = emphasis->passing + emphasis->deadball) > 0) {
        ability = (passing + deadball) / factors;
    } else {
        ability = 0;
    }

    return ability;
}

/*
================
GoalAffectsSpirit

Changes the spirit of both teams after a goal. A captain who scores himself lifts his team, the more the further back he plays. Who has drawn level or
leads is back at 50; who is behind depends on SpiritInAdversity.
================
*/
void GoalAffectsSpirit(short scoring_team, short scorer, short how_scored)
{
    short plr;
    short boost;

    if (how_scored != OWN_GOAL) {
        if (scorer == Team_MatchInfo[scoring_team].Captain) {
            if (Player_MatchStats[scoring_team][scorer].Type == PTYPE_FWD) {
                boost = 1;
            } else if (Player_MatchStats[scoring_team][scorer].Type == PTYPE_MID) {
                boost = 2;
            } else {
                boost = 3;
            }
            CaptainAffectsSpirit(scoring_team, boost);
        }
    }

    if (Team_MatchInfo[scoring_team].Goals >= Team_MatchInfo[scoring_team ^ 1].Goals) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            Player_MatchStats[scoring_team][plr].Spirit = 50;
        }
    } else if (Team_MatchInfo[scoring_team].Goals - Team_MatchInfo[scoring_team ^ 1].Goals == -2) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            if (Player_MatchStats[scoring_team][plr].SpiritInAdversity > 100) {
                Player_MatchStats[scoring_team][plr].Spirit = Player_MatchStats[scoring_team][plr].SpiritInAdversity / 2;
            } else if (Team_MatchInfo[scoring_team].Goals - Team_MatchInfo[scoring_team ^ 1].Goals == -1) {
                // BUG: this belongs to the test for two goals, so it is never reached: a team that is one goal behind keeps its spirit
                for (plr = 0; plr < SizeOfMatchSquad; plr++) {
                    if (Player_MatchStats[scoring_team][plr].Spirit < 50) {
                        Player_MatchStats[scoring_team][plr].Spirit /= 2;
                    }
                }
            }
        }
    }

    if (Team_MatchInfo[scoring_team ^ 1].Goals - Team_MatchInfo[scoring_team].Goals >= 0) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            Player_MatchStats[scoring_team ^ 1][plr].Spirit = 50;
        }
    } else if (Team_MatchInfo[scoring_team ^ 1].Goals - Team_MatchInfo[scoring_team].Goals == -1) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            Player_MatchStats[scoring_team ^ 1][plr].Spirit = (Player_MatchStats[scoring_team ^ 1][plr].SpiritInAdversity / 2 - 50) / 2 + 50;
        }
    } else if (Team_MatchInfo[scoring_team ^ 1].Goals - Team_MatchInfo[scoring_team].Goals == -2) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            Player_MatchStats[scoring_team ^ 1][plr].Spirit = Player_MatchStats[scoring_team ^ 1][plr].SpiritInAdversity / 2;
        }
    } else if (Team_MatchInfo[scoring_team ^ 1].Goals - Team_MatchInfo[scoring_team].Goals == -3) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            if (Player_MatchStats[scoring_team ^ 1][plr].SpiritInAdversity > 100) {
                Player_MatchStats[scoring_team ^ 1][plr].Spirit = 50;
            }
        }
    }
}

/*
================
CaptainAffectsSpirit

Lifts or lowers the spirit of the whole team through its captain, more when he is the goalkeeper
================
*/
void CaptainAffectsSpirit(short team, short effect)
{
    short plr;
    short spirit_factor;

    if (Team_MatchInfo[team].Captain == Team_MatchInfo[team].Goalkeeper) {
        spirit_factor = effect * 7;
    } else {
        spirit_factor = effect * 5;
    }

    for (plr = 0; plr < SizeOfMatchSquad; plr++) {
        AffectSpirit(team, plr, spirit_factor);
    }
}

/*
================
AffectSpirit

Changes a player's SpiritInAdversity, unless it would leave the range from 0 to 100
================
*/
void AffectSpirit(short team, short player, short spirit_factor)
{
    if (Player_MatchStats[team][player].SpiritInAdversity + spirit_factor >= 0 &&
            Player_MatchStats[team][player].SpiritInAdversity + spirit_factor <= 100) {
        Player_MatchStats[team][player].SpiritInAdversity += spirit_factor;
    }
}

/*
================
FindWorstPlayer

The outfield player on the pitch who has played worst, among equals the most tired one
================
*/
short FindWorstPlayer(short team)
{
    short worst_plr;
    short worst_perf;
    short fatigue;
    short plr;

    worst_plr = -1;
    worst_perf = 100;
    fatigue = 0;

    if (team >= 0 && team < 2) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            if (Player_MatchStats[team][plr].Report.OnPitch == ON_PITCH && plr != Team_MatchInfo[team].Goalkeeper) {
                if (Player_MatchStats[team][plr].Report.Performance < worst_perf ||
                        (Player_MatchStats[team][plr].Report.Performance == worst_perf && Player_MatchStats[team][plr].Report.Fatigue > fatigue)) {
                    worst_plr = plr;
                    worst_perf = Player_MatchStats[team][plr].Report.Performance;
                    fatigue = Player_MatchStats[team][plr].Report.Fatigue;
                }
            }
        }
    }

    return worst_plr;
}

/*
================
FindMostFatiguedPlr

The most tired outfield player on the pitch, among equals the one who has been kicked most
================
*/
short FindMostFatiguedPlr(short team)
{
    short tired_plr;
    short most_fatigue;
    short fucked;
    short plr;

    tired_plr = -1;
    most_fatigue = 0;
    fucked = 0;

    if (team >= 0 && team < 2) {
        for (plr = 0; plr < SizeOfMatchSquad; plr++) {
            if (Player_MatchStats[team][plr].Report.OnPitch == ON_PITCH && plr != Team_MatchInfo[team].Goalkeeper) {
                if (Player_MatchStats[team][plr].Report.Fatigue > most_fatigue ||
                        (Player_MatchStats[team][plr].Report.Fatigue == most_fatigue && Player_MatchStats[team][plr].Report.KickedToFuck > fucked)) {
                    tired_plr = plr;
                    most_fatigue = Player_MatchStats[team][plr].Report.Fatigue;
                    fucked = Player_MatchStats[team][plr].Report.KickedToFuck;
                }
            }
        }
    }

    return tired_plr;
}

/*
================
DoTacticalSubs

Now and then, once in four calls, looks whether a team should change players: first the most tired one if he is tired enough, otherwise the worst one if he
has played badly
================
*/
void DoTacticalSubs(short team, short minute, short match_duration)
{
    short pants_plr;
    short found;
    short tactic;
    short tired_plr;    // our name

    found = FALSE;
    if (team >= 0 && team < 2) {
        if (rand() % 4 == 0) {
            if (Team_MatchInfo[team].SubsUsed < 3) {
                tactic = TacticalDecision(team, match_duration - minute);
                pants_plr = FindWorstPlayer(team);
                tired_plr = FindMostFatiguedPlr(team);

                if (tired_plr != -1) {
                    if (Player_MatchStats[team][tired_plr].Report.Fatigue > 5) {
                        TakePlayerOffPitch(team, tired_plr, BEEN_SUBBED, minute);
                        DoComputerTeamSubs(team, tired_plr, minute, tactic);
                        found = TRUE;
                    }
                }

                if (pants_plr != -1 && !found) {
                    if (Player_MatchStats[team][pants_plr].Report.Performance < 50) {
                        TakePlayerOffPitch(team, pants_plr, BEEN_SUBBED, minute);
                        DoComputerTeamSubs(team, pants_plr, minute, tactic);
                        found = TRUE;    // nothing reads it
                    }
                }
            }
        }
    }
}

/*
================
TacticalDecision

What a team should do in the time that is left: 1 attack, 2 defend, 0 go on. It only decides for the home team; the visitors always go on.
================
*/
short TacticalDecision(short team, short time_left)
{
    short tactic;
    short goal_diff;
    short urgency;

    tactic = 0;
    urgency = 90;

    if (team == 0) {
        goal_diff = (Team_MatchInfo[team].Goals + Team_MatchInfo[team].OldGoals) - (Team_MatchInfo[team ^ 1].Goals + Team_MatchInfo[team ^ 1].OldGoals);

        if (flag.SecondLeg) {
            if (Team_MatchInfo[team ^ 1].Goals > Team_MatchInfo[team].OldGoals) {
                goal_diff--;
            } else if (Team_MatchInfo[team ^ 1].Goals < Team_MatchInfo[team].OldGoals) {
                goal_diff++;
            }
        }

        if (goal_diff != 0) {
            urgency = time_left / abs(goal_diff);
        }

        if (urgency <= 30) {
            if (goal_diff < 0) {
                tactic = 1;
            } else if (goal_diff > 0) {
                tactic = 2;
            }
        }
    }

    return tactic;
}
