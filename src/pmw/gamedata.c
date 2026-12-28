// gamedata.c -- the data of a running game: players, teams, fixtures and what else is saved

#include "common.h"

HumanJobApplyT HumanJobApply[1] = { { 0, 0, 0 } };
CompetitionsT HonourInfo[40] = { { 0 } };
FixturesT FixtureInfo[3450] = { { 0 } };
PlayersT PlayerInfo[7000] = { { 0 } };
InjurysT InjuryInfo[400] = { { 0 } };
LoanT LoanInfo[200] = { { 0 } };
BidT BidInfo[400] = { { 0 } };
ReserveT ReserveList[150] = { { 0 } };
OtherBidT TeamInfoSmall[250] = { { { 0 } } };
TeamsT TeamInfo[114] = { { 0 } };
