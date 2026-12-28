// textmess.c -- messages about players, teams, coaches and money, whose texts have gaps

#include "common.h"

int PlayersMessage[2];
short TeamsMessage[2];
int MoneyMessage;
short GeneralMessage[2];
int NumberMessage[2];
short CoachMessage;
char temp_str[2048];

/*
================
SetMessage

Says who and what the next message is about, before Make_Msg() is called. -1 stands for nothing.
================
*/
void SetMessage(short teama, short teamb, long pl1, long pl2, short coach, long money1, short general1, short general2,
        long number1, long number2)
{
    short i;

    for (i = 0; i < 2; i++) {
        TeamsMessage[i] = -1;
        PlayersMessage[i] = -1;
        GeneralMessage[i] = -1;
        NumberMessage[i] = -1;
    }
    MoneyMessage = -1;
    CoachMessage = -1;

    if (teama != -1) {
        TeamsMessage[0] = teama;
    }
    if (teamb != -1) {
        TeamsMessage[1] = teamb;
    }
    if (teama == TEAM_NONE) {
        TeamsMessage[0] = -1;
    }
    if (teamb == TEAM_NONE) {
        TeamsMessage[1] = -1;
    }

    if (pl1 != -1) {
        PlayersMessage[0] = pl1;
    }
    if (pl2 != -1) {
        PlayersMessage[1] = pl2;
    }

    if (coach != -1) {
        CoachMessage = coach;
    }

    if (money1 != -1) {
        MoneyMessage = money1;
    }

    if (general1 != -1) {
        GeneralMessage[0] = general1;
    }
    if (general2 != -1) {
        GeneralMessage[1] = general2;
    }

    if (number1 != -1) {
        NumberMessage[0] = number1;
    }
    if (number2 != -1) {
        NumberMessage[1] = number2;
    }
}

/*
================
BuildMessage

Fills the gaps of a text with what SetMessage() has set. A gap is a $, a digit and a letter: c a coach, g a text, m a sum of money, n a number,
p a player, t a team. The digit says which of the two it is, and $$ is a $. NULL if a team of the message isn't a real one.
================
*/
char *BuildMessage(char *message)
{
    char *in;
    char *out;
    short index;
    char *temp;
    char str_temp[50];
    CoachInfoT *coach;

    if (TeamsMessage[0] >= 252 || TeamsMessage[1] >= 252) {
        return NULL;
    }

    in = message;
    out = temp_str;

    while (*in != '\0') {
        if (*in == '$') {
            in++;

            if (*in == '$') {
                *out = '$';
                out++;
            } else {
                index = *in - '0';
                if (index < 0 || index > 9) {
                    ExitPrintf("invalid index in message string");
                }
                in++;

                switch (*in) {
                case 'p':
                    temp = PlayerPermanent[PlayersMessage[index]].Surname;
                    strcpy(out, temp);
                    out += strlen(temp);
                    break;
                case 't':
                    temp = PMW_GetTeamNameStr(PMW_GetTeamNo(TeamsMessage[index]));
                    strcpy(out, temp);
                    out += strlen(temp);
                    break;
                case 'm':
                    temp = Price2Str(MoneyMessage);
                    strcpy(out, temp);
                    out += strlen(temp);
                    break;
                case 'g':
                    temp = GetTextAddr(GeneralMessage[index]);
                    strcpy(out, temp);
                    out += strlen(temp);
                    break;
                case 'n':
                    sprintf(str_temp, "%d", NumberMessage[index]);
                    strcpy(out, str_temp);
                    out += strlen(str_temp);
                    break;
                case 'c':
                    coach = GetCoachAddr(CoachMessage);
                    sprintf(str_temp, "%c.%s", GetCoachInitial(coach), GetCoachSurname(coach));
                    strcpy(out, str_temp);
                    out += strlen(str_temp);
                    break;
                default:
                    ExitPrintf("unknown string type in message string");
                    break;
                }
                in++;
            }
        } else {
            *out = *in;
            in++;
            out++;
        }
    }
    *out = '\0';

    return temp_str;
}

/*
================
Make_Msg

One of the texts for a kind of message, picked at random, with its gaps filled. NULL if there is none.
================
*/
char *Make_Msg(short message_type)
{
    short *msg_list;
    short count;

    msg_list = Messages[message_type];

    count = 0;
    while (msg_list[count] != 0) {
        count++;
    }

    if (count == 0) {
        return NULL;
    }
    count = rand() % count;
    return BuildMessage(GetTextAddr(msg_list[count]));
}

/*
================
DoWaynesMessageBox

Shows nothing: it only looks whether a message about one or two teams concerns the player. Level 2 is for his own team, level 3 for all of his
division. guess: the message was to be shown then.
================
*/
void DoWaynesMessageBox(char *message, long timeout, short level, short team, short team2)
{
    short manager;
    short found = 0;    // our name. guess: that it was counted, for nothing reads it

    if (message) {
        if (team >= 250 && team != 252) {
            return;
        }
        if (team2 >= 250 && team2 != 252) {
            return;
        }

        if (team != -1 && team < 250) {
            for (manager = 0; manager < 1; manager++) {
                if (PMW_FindHumanTeam() != -1) {
                    if (level == 2) {
                        if (team == PMW_FindHumanTeam()) {
                            found++;
                        }
                    } else if (level == 3) {
                        if (GetRealLeagueDiv(team) == GetRealLeagueDiv(PMW_FindHumanTeam())) {
                            found++;
                        }
                    }
                }
            }
        }

        if (team2 != -1 && team2 < 250) {
            for (manager = 0; manager < 1; manager++) {
                if (PMW_FindHumanTeam() != -1) {
                    if (level == 2) {
                        if (team2 == PMW_FindHumanTeam()) {
                            found++;
                        }
                    } else if (level == 3) {
                        if (GetRealLeagueDiv(team2) == GetRealLeagueDiv(PMW_FindHumanTeam())) {
                            found++;
                        }
                    }
                }
            }
        }
    }
}

/*
================
BufferMessage

Shows a message in the middle of the screen; the day isn't used. Always 1.
================
*/
short BufferMessage(char *message, short message_day, long timeout)
{
    DoMessageBox(message, timeout);
    return 1;
}
