// fixtdata.c -- what the seasons are worked out with: the calendar, the rules of the cups, the groups and rounds of the World Cup, the two teams
// of a match

#include "common.h"

short HumanAgentPlayerAvailable = -1;
AllocedFixtureListT *FixtureList = NULL;
short PlayMonth = 0;
DateT StartingDates = { 0 };
short ExitManager = 0;
short pengoals[2] = { 0 };
short Division = 0;
short LeagueSize = 0;
CupRulesT CupSetup[9][7][8] = { { { { 0 } } } };
short LeagueMovement[250] = { 0 };
char TempSquadSize[250] = "";
char TempTeamSize[250] = "";
ValueT SquadValue[250] = { { 0 } };
TeamBuffT TeamBuffer[2] = { { 0 } };
short TempApps = 0;
short TempGoals = 0;
short TempCareerApps = 0;
short TempCareerGoals = 0;
short TempDisPoints = 0;
short TempTraining = 0;
short TempPerformance = 0;
short WhichDutieIsEmpty = 0;
bool IveJustLoadedANewGame = 0;
short PlayOffQualifiers[10] = { 0 };
GroupT GroupInfo[6] = { { 0 } };
short WorldCupGroup[8][4] = { { 0 } };
short Qualifiers[14] = { 0 };
short FinalistsWinners[8] = { 0 };
short FinalistsRunners[8] = { 0 };
short QuarterFinalists[8] = { 0 };
short SemiFinalists[4] = { 0 };
short Finalists[2] = { 0 };
