// CreateBufferItem (pmw/play.c, 1884 bytes): 0 of 471 instructions differ, but what stood in front of the line for the stamina can't be seen
//
// OPEN: line 1464 works out the division by 120 twice: the original loads 120 into two registers there (18FD08, 18FD0C) and uses one, as for a value
// that is divided and then dropped. With the second line alone 14 of 471 instructions differ. Which variable got the value can not be seen: fatigue
// and fitness match as well, and so does another product in front of the division.
/*
================
CreateBufferItem

What a player brings into a match, PlayerIndex 0 to 15 of side TeamIndex: his stats, less when he is tired or unfit, and his skills by the state of
his biorhythm, GetBiorythm(). The Real_... members keep the skills as they are. Competition is -1 for a match of the squad against itself, where
the shirts are 1 to 16 and 17 to 32. Venue, Team and Opponents aren't used.
================
*/
void CreateBufferItem(short Player, short TeamIndex, short PlayerIndex, short Competition, short Venue, short Team, short Opponents)
{
    short factors;
    TeamInfoT *Teams;
    PlrStatsT *Plr;
    PlrPhysLookT *PlrLook;
    short fatigue;      // our name
    short fitness;      // our name
    int biorythm;     // our name

    fatigue = GetFatigue(Player);
    fitness = 60 - GetFitness(Player);
    biorythm = GetBiorythm(Player);

    Teams = Enter->TeamInfo;
    Plr = &Teams[TeamIndex].PlayerInfo[PlayerIndex].Stats;

    fatigue = fatigue * fatigue / 10;
    fitness = fitness * fitness / 10;

    Plr->Aggression = GetPersonalityStat(Player, STAT_AGGRESSION) / 2;
    Plr->Greed = GetPersonalityStat(Player, STAT_GREED) / 2;
    Plr->Spirit = GetPersonalityStat(Player, STAT_SPIRIT) / 2;
    Plr->Loyalty = GetPersonalityStat(Player, STAT_LOYALTY) / 2;
    Plr->Intelligence = GetPersonalityStat(Player, STAT_INTELLIGENCE) / 2;
    Plr->Real_Pace = GetPhysicalStat(Player, STAT_PACE);
    Plr->Pace = Plr->Real_Pace * 100 / (100 + fatigue * 2 + fitness);
    Plr->Power = GetPhysicalStat(Player, STAT_POWER) * 90 / (100 + fatigue + fitness);
    Plr->Agility = GetPhysicalStat(Player, STAT_AGILITY) * 100 / (100 + fatigue + fitness);
    Plr->Leadership = GetPhysicalStat(Player, STAT_VISION);
    Plr->Real_Leadership = GetPersonalityStat(Player, STAT_LEADERSHIP) / 2;
    Plr->Outlook = GetPersonalityStat(Player, STAT_OUTLOOK) / 2;
    Plr->Resilience = GetPhysicalStat(Player, STAT_RESILIENCE) * 100 / (100 + fatigue + fitness);
    Plr->Resilience /= 2;
    Plr->Vision = GetPhysicalStat(Player, STAT_VISION) * 100 / (100 + fatigue + fitness);
    Plr->Stamina = GetPhysicalStat(Player, STAT_STAMINA) * 100 / (100 + fatigue + fitness);

    factors = biorythm;
    if (factors < -99) {
        factors = -99;
    }
    Plr->Real_Keeping = GetAbilityStat(Player, STAT_KEEPING);
    Plr->Real_Heading = GetAbilityStat(Player, STAT_HEADING);
    Plr->Real_Tackling = GetAbilityStat(Player, STAT_TACKLING);
    Plr->Real_Passing = GetAbilityStat(Player, STAT_PASSING);
    Plr->Real_Shooting = GetAbilityStat(Player, STAT_SHOOTING) * 90 / 100;
    Plr->Real_Dribbling = GetAbilityStat(Player, STAT_DRIBBLING);
    Plr->Real_Deadball = GetAbilityStat(Player, STAT_DEADBALL);
    Plr->Keeping = Plr->Real_Keeping * 100 / (100 + factors);
    Plr->Heading = Plr->Real_Heading * 100 / (100 + factors);
    Plr->Tackling = Plr->Real_Tackling * 100 / (100 + factors);
    Plr->Passing = Plr->Real_Passing * 100 / (100 + factors);
    Plr->Shooting = Plr->Real_Shooting * 100 / (100 + factors);
    Plr->Dribble = Plr->Real_Dribbling * 100 / (100 + factors);
    Plr->Deadball = Plr->Real_Deadball * 100 / (100 + factors);
    Plr->Keeping = Plr->Keeping * biorythm / 100;
    Plr->Heading = Plr->Heading * biorythm / 100;
    Plr->Tackling = Plr->Tackling * biorythm / 100;
    Plr->Passing = Plr->Passing * biorythm / 100;
    Plr->Shooting = Plr->Shooting * biorythm / 100;
    Plr->Dribble = Plr->Dribble * biorythm / 100;
    Plr->Deadball = Plr->Deadball * biorythm / 100;
    factors = Plr->Stamina * biorythm / 120;
    Plr->Stamina = Plr->Stamina * biorythm / 120;
    biorythm = 100;
    Plr->Real_Composure = GetPhysicalStat(Player, STAT_COMPOSURE);
    Plr->Composure = Plr->Real_Composure * biorythm / 100;
    Plr->Control = GetAbilityStat(Player, STAT_CONTROL) * biorythm / 100;
    Plr->Position = GetRealPosition(Player);
    Plr->Shirt = GetShirt(Player);
    if (Competition < 0) {
        Plr->Shirt = PlayerIndex + 1;
        if (TeamIndex) {
            Plr->Shirt = PlayerIndex + 17;
        }
    }
    Plr->Left = GetLeft(Player);
    Plr->Right = GetRight(Player);
    Plr->Centre = GetCentre(Player);

    Plr->Aggression = StatCheck(Plr->Aggression);
    Plr->Greed = StatCheck(Plr->Greed);
    Plr->Spirit = StatCheck(Plr->Spirit);
    Plr->Loyalty = StatCheck(Plr->Loyalty);
    Plr->Intelligence = StatCheck(Plr->Intelligence);
    Plr->Leadership = StatCheck(Plr->Leadership);
    Plr->Outlook = StatCheck(Plr->Outlook);
    Plr->Pace = StatCheck(Plr->Pace);
    Plr->Agility = StatCheck(Plr->Agility);
    Plr->Power = StatCheck(Plr->Power);
    Plr->Resilience = StatCheck(Plr->Resilience);
    Plr->Vision = StatCheck(Plr->Vision);
    Plr->Stamina = StatCheck(Plr->Stamina);
    Plr->Composure = StatCheck(Plr->Composure);
    Plr->Keeping = StatCheck(Plr->Keeping);
    Plr->Heading = StatCheck(Plr->Heading);
    Plr->Tackling = StatCheck(Plr->Tackling);
    Plr->Passing = StatCheck(Plr->Passing);
    Plr->Shooting = StatCheck(Plr->Shooting);
    Plr->Dribble = StatCheck(Plr->Dribble);
    Plr->Deadball = StatCheck(Plr->Deadball);
    Plr->Control = StatCheck(Plr->Control);
    Plr->Experience = GetExperience(Player);
    Plr->RealNo = Player;

    PlrLook = &Teams[TeamIndex].PlayerInfo[PlayerIndex].PhysLook;
    PlrLook->SkinColour = PMW_GetSkinColour(Player);
    PlrLook->HairColour = PMW_GetHairColour(Player);
    PlrLook->HairStyle = PMW_GetHairStyle(Player);
    StatBuffer[TeamIndex][PlayerIndex].PlayerNo = Player;
}
