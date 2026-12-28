// managers.c -- what a manager works out: his team and its captain, what players are worth, bids, loans and contracts
// Much of it is left from a game with clubs and does nothing here: see pmw/access.c for what is always 0.

#include "common.h"

short FindBestPlayer(short Type, short Side, short Club, short Sub, short Nation, short Friendly, short Comp);

extern short DayNo;
short DivisionalWageTable[9][4] = {
    { 800, 380, 190, 70 },
    { 800, 380, 190, 70 },
    { 800, 380, 190, 190 },
    { 800, 380, 190, 190 },
    { 800, 380, 190, 70 },
    { 800, 380, 190, 70 },
    { 800, 380, 190, 70 },
    { 800, 380, 190, 70 },
    { 800, 380, 190, 70 }
};
short ContractLengthTable[18] = { 2, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 3, 2 };
short BasicPositions[13] = { 0, 4, 4, 4, 4, 5, 5, 5, 5, 5, 11, 11, 11 };
long CashInjection[4][10] = {
    { 10000000, 9000000, 8000000, 7000000, 6000000, 5000000, 4000000, 3000000, 2000000, 1000000 },
    { 5000000, 4500000, 4000000, 3500000, 3000000, 2500000, 2000000, 1500000, 1000000, 5000000 },
    { 2000000, 1750000, 1500000, 1250000, 1000000, 800000, 650000, 500000, 350000, 200000 },
    { 750000, 700000, 650000, 600000, 520000, 480000, 360000, 240000, 120000, 50000 }
};
PickTheoryT PickingTheories[13] = {
    { 55, 0, 0, 0, 10, 0, 55, 5, 0, 0, 5 },
    { 0, 65, 10, 0, 0, 0, 5, 0, 30, 5, 5 },
    { 0, 65, 5, 0, 25, 0, 0, 0, 5, 15, 5 },
    { 0, 40, 15, 0, 0, 10, 10, 0, 25, 0, 10 },
    { 0, 60, 25, 0, 15, 0, 0, 0, 0, 10, 10 },
    { 0, 35, 50, 10, 0, 0, 0, 5, 0, 15, 10 },
    { 0, 35, 35, 0, 0, 0, 0, 0, 0, 45, 5 },
    { 0, 0, 70, 10, 0, 0, 0, 20, 0, 5, 15 },
    { 0, 0, 40, 30, 0, 20, 0, 0, 10, 10, 10 },
    { 0, 0, 25, 10, 0, 35, 10, 0, 30, 0, 10 },
    { 0, 0, 15, 50, 15, 0, 0, 0, 5, 25, 10 },
    { 0, 0, 0, 60, 10, 0, 0, 0, 20, 20, 10 },
    { 0, 0, 0, 65, 0, 0, 10, 0, 20, 10, 15 }
};
PickTheoryPlusT PickingTheoriesPlus[13] = {
    { 60, 0, 0, 0, 0, 0, 60, 0, 0, 10, 0, 10, 10 },
    { 0, 65, 25, 0, 0, 0, 10, 0, 25, 10, 15, 10, 0 },
    { 0, 65, 5, 0, 25, 0, 10, 0, 5, 20, 0, 10, 10 },
    { 0, 50, 25, 0, 0, 15, 10, 0, 30, 0, 10, 10, 0 },
    { 0, 65, 25, 0, 15, 0, 0, 0, 5, 10, 10, 10, 10 },
    { 0, 35, 50, 10, 0, 0, 0, 10, 0, 25, 10, 5, 5 },
    { 0, 40, 45, 0, 0, 0, 0, 0, 0, 55, 10, 0, 0 },
    { 0, 10, 80, 10, 0, 0, 0, 20, 0, 0, 20, 0, 10 },
    { 0, 0, 45, 35, 0, 20, 0, 0, 15, 20, 5, 10, 0 },
    { 0, 0, 35, 20, 0, 25, 10, 0, 40, 0, 10, 10, 0 },
    { 0, 0, 25, 55, 15, 0, 0, 0, 5, 25, 5, 10, 10 },
    { 0, 0, 0, 55, 25, 0, 10, 0, 20, 20, 10, 10, 0 },
    { 0, 0, 0, 65, 0, 0, 15, 0, 15, 15, 20, 10, 10 }
};
PickImportanceT PickImportance[6] = {
    { { 5, 10, 6, 4, 2, 3, 7, 11, 8, 9 } },
    { { 4, 10, 6, 5, 8, 2, 3, 7, 11, 9 } },
    { { 4, 8, 10, 5, 6, 2, 3, 9, 7, 11 } },
    { { 6, 10, 5, 9, 2, 3, 7, 11, 4, 8 } },
    { { 4, 9, 10, 8, 5, 6, 2, 3, 7, 11 } },
    { { 10, 5, 6, 4, 2, 3, 7, 11, 8, 9 } }
};
TacticStyleT TacticStyle[6] = {
    {
        {
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 6, 0 },
                    { 10, 0 },
                    { 11, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 6, 0 },
                    { 10, 0 },
                    { 12, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 7, 0 },
                    { 10, 0 },
                    { 11, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 7, 0 },
                    { 10, 0 },
                    { 12, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 7, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 7, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 7, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 6, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 5, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 7, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 9, 2 }
                }
            }
        }
    },
    {
        {
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 6, 0 },
                    { 10, 0 },
                    { 11, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 6, 0 },
                    { 10, 0 },
                    { 12, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 7, 0 },
                    { 10, 0 },
                    { 11, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 7, 0 },
                    { 10, 0 },
                    { 12, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 7, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 7, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 3, 2 },
                    { 3, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 8, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 3, 2 },
                    { 3, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 8, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 5, 0 }
                }
            },
            {
                {
                    { 3, 2 },
                    { 3, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 7, 0 },
                    { 8, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 7, 0 }
                }
            },
            {
                {
                    { 3, 2 },
                    { 3, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 7, 0 },
                    { 8, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 7, 0 }
                }
            }
        }
    },
    {
        {
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 3, 1 },
                    { 6, 0 },
                    { 10, 0 },
                    { 11, 0 },
                    { 3, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 3, 1 },
                    { 6, 0 },
                    { 10, 0 },
                    { 12, 0 },
                    { 3, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 4, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 3, 1 },
                    { 7, 0 },
                    { 10, 0 },
                    { 11, 0 },
                    { 3, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 4, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 3, 1 },
                    { 7, 0 },
                    { 10, 0 },
                    { 12, 0 },
                    { 3, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 4, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 3, 1 },
                    { 6, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 3, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 4, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 9, 1 },
                    { 6, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 4, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 9, 1 },
                    { 7, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 4, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 9, 1 },
                    { 7, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 6, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 9, 1 },
                    { 8, 0 },
                    { 11, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 2, 0 },
                    { 2, 0 },
                    { 6, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 9, 1 },
                    { 8, 0 },
                    { 11, 0 },
                    { 12, 0 },
                    { 9, 2 }
                }
            }
        }
    },
    {
        {
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 6, 0 },
                    { 6, 0 },
                    { 8, 1 },
                    { 10, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 6, 0 },
                    { 6, 0 },
                    { 8, 1 },
                    { 11, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 6, 0 },
                    { 6, 0 },
                    { 9, 1 },
                    { 10, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 6, 0 },
                    { 6, 0 },
                    { 9, 1 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 1 },
                    { 10, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 1 },
                    { 11, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 1 },
                    { 12, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 5, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 1 },
                    { 12, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 7, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 1 },
                    { 12, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 7, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 1 },
                    { 12, 0 },
                    { 11, 2 }
                }
            }
        }
    },
    {
        {
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 10, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 11, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 10, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 2, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 11, 1 },
                    { 6, 0 },
                    { 5, 0 },
                    { 10, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 11, 1 },
                    { 6, 0 },
                    { 5, 0 },
                    { 11, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 11, 1 },
                    { 6, 0 },
                    { 7, 0 },
                    { 11, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 11, 1 },
                    { 6, 0 },
                    { 7, 0 },
                    { 12, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 11, 1 },
                    { 5, 0 },
                    { 7, 0 },
                    { 11, 0 },
                    { 11, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 11, 1 },
                    { 5, 0 },
                    { 7, 0 },
                    { 12, 0 },
                    { 11, 2 }
                }
            }
        }
    },
    {
        {
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 10, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 5, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 11, 0 },
                    { 5, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 10, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 4, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 6, 0 },
                    { 6, 0 },
                    { 11, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 5, 0 },
                    { 5, 0 },
                    { 10, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 8, 1 },
                    { 5, 0 },
                    { 5, 0 },
                    { 11, 0 },
                    { 8, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 5, 0 },
                    { 7, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 6, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 5, 0 },
                    { 7, 0 },
                    { 12, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 7, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 5, 0 },
                    { 7, 0 },
                    { 11, 0 },
                    { 9, 2 }
                }
            },
            {
                {
                    { 1, 2 },
                    { 1, 1 },
                    { 7, 0 },
                    { 2, 0 },
                    { 2, 0 },
                    { 9, 1 },
                    { 5, 0 },
                    { 7, 0 },
                    { 12, 0 },
                    { 9, 2 }
                }
            }
        }
    }
};
short AgeValuationAdjuster[13][24] = {
    {
        100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 90, 70,
        45, 15
    },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 98, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 98, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 98, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 98, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 90, 80, 65, 50, 35, 25, 15, 10, 5 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 98, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 95, 90, 85, 80, 75, 50, 30, 10 },
    { 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 98, 95, 90, 85, 80, 75, 50, 30, 10 }
};
short PositionValuationAdjuster[13] = { 70, 90, 110, 95, 90, 110, 100, 120, 100, 100, 90, 110, 120 };
long IdealSquadTable[10] =
        { 500000, 1000000, 2000000, 3500000, 5000000, 7500000, 10000000, 15000000, 20000000, 25000000 };
short DivisionalPricing[9][4] = {
    { 100, 85, 50, 25 },
    { 100, 85, 50, 25 },
    { 100, 85, 50, 50 },
    { 100, 85, 50, 50 },
    { 100, 85, 50, 25 },
    { 100, 85, 50, 25 },
    { 100, 85, 50, 25 },
    { 100, 85, 50, 25 },
    { 100, 85, 50, 25 }
};
long DivisionalScaling[9][4] = {
    { 50000, 25000, 10000, 5000 },
    { 50000, 25000, 10000, 5000 },
    { 50000, 25000, 10000, 10000 },
    { 50000, 25000, 10000, 10000 },
    { 50000, 25000, 10000, 5000 },
    { 50000, 25000, 10000, 5000 },
    { 50000, 25000, 10000, 5000 },
    { 50000, 25000, 10000, 5000 },
    { 50000, 25000, 10000, 5000 }
};
FPlayersT PlayerFixed[1000];
short ManagerDecisionOrder[250];
short SquadSize;
short IdealSquadSize;
long AvgSquadStrength;
long AvgTeamStrength;
short ManagerNo;
short WorstPlayer;
short RequestPlayer;
short AvailableSquadSize;
short NoKeepers;
short NoDefenders;
short NoMidfielders;
short NoForwards;
short BidPosition;
short BidSide;
static short ContractResult;
short BidUrgent;

/*
================
AddToSquad

Does nothing
================
*/
void AddToSquad(short Player)
{
}

/*
================
PickSide

Picks a team from Squad[]: the best goalkeeper, then the ten players in the order in which the tactic needs them most, a captain, and five
substitutes, who wear 12 to 16. PickMode is 2 for a friendly; NoSubs isn't used.
================
*/
void PickSide(short Club, short NoSubs, short PickMode, short Comp)
{
    short tactic;
    short player;
    short friendly;
    short found;    // our name
    short shirt;    // our name
    short style;    // our name
    short side;     // our name

    style = 6;
    if (PickMode == 2) {
        friendly = 1;
    } else {
        friendly = 0;
    }
    tactic = GetTactic(Club);
    ResetShirts(Club);

    found = FindBestPlayer(POSITION_KEEPER, 3, Club, 0, 0, friendly, Comp);
    SetShirt(found, 1);
    for (player = 0; player < 10; player++) {
        shirt = PickImportance[tactic].Shirt[player] - 2;
        side = TacticStyle[tactic].Tactic[style].Layout[shirt].PlayerSide;
        found = FindBestPlayer(TacticStyle[tactic].Tactic[style].Layout[shirt].PlayerType, side, Club, 0, 0, friendly, Comp);
        SetShirt(found, shirt + 2);
    }
    NewCaptain(Club);

    found = FindBestPlayer(4, 3, Club, 1, 0, friendly, Comp);
    SetShirt(found, 12);
    found = FindBestPlayer(5, 3, Club, 1, 0, friendly, Comp);
    SetShirt(found, 13);
    found = FindBestPlayer(11, 3, Club, 1, 0, friendly, Comp);
    SetShirt(found, 14);
    found = FindBestPlayer(8, 3, Club, 1, 0, friendly, Comp);
    SetShirt(found, 15);
    found = FindBestPlayer(POSITION_KEEPER, 3, Club, 1, 0, friendly, Comp);
    SetShirt(found, 16);
}

/*
================
FindManager

The manager of a team: always player 1
================
*/
short FindManager(short Team)
{
    return 1;
}

/*
================
GetSquad

Fills Squad[] with the players who are called up for a national team, and counts them in SquadSize
================
*/
void GetSquad(short Team)
{
    short player;
    short position;

    SquadSize = 0;
    NoKeepers = 0;
    NoDefenders = 0;
    NoMidfielders = 0;
    NoForwards = 0;

    for (player = 0; player < 32; player++) {
        Squad[player] = -1;
    }
    GetNation(Team);

    for (player = 0; player < ALL_PLAYERS_TOTAL; player++) {
        position = GetPosition(player);
        if (GetPManager(player)) {
            position = GetRealPosition(player);
        }
        if (GetNationality(player) == Team && position != POSITION_MANAGER && GetIntSquad(player)) {
            Squad[SquadSize] = player;
            SquadSize++;
        }
    }
}

/*
================
ResetShirts

Takes the shirts from the players in Squad[] who belong to a national team
================
*/
void ResetShirts(short Club)
{
    short player;

    for (player = 0; player < SquadSize; player++) {
        if (Squad[player] != -1 && GetNationality(Squad[player]) == Club) {
            SetShirt(Squad[player], 0);
        }
    }
}

/*
================
CheckShirts

Tests whether somebody in Squad[] wears each of the shirts 1 to NoShirts: 0 if so, -1 if one is missing
================
*/
short CheckShirts(short Team, short NoShirts)
{
    short player;
    short shirt;
    short found;

    for (shirt = 1; shirt < NoShirts + 1; shirt++) {
        found = 0;
        for (player = 0; player < SquadSize; player++) {
            if (GetNationality(Squad[player]) == Team) {
                if (GetShirt(Squad[player]) == shirt) {
                    found = 1;
                    break;
                }
            }
        }
        if (found == 0) {
            return -1;
        }
    }
    return 0;
}

/*
================
FindBestPlayer

The best player in Squad[] for a position (Type, 0 to 12) who has no shirt yet and is neither suspended nor injured; -1 if there is none. His skills
count as PickingTheoriesPlus[] weighs them for the position, then his morale, fitness and fatigue, and whether he plays in that part of the pitch
otherwise. Side is 1 or 2 for the two wings, 0 for the middle, 3 for everywhere; Club, Sub, Nation, Friendly and Comp aren't used.
================
*/
short FindBestPlayer(short Type, short Side, short Club, short Sub, short Nation, short Friendly, short Comp)
{
    short player;
    short found = -1;
    long quality;
    short top_quality;
    short player_side;    // BUG: nothing sets it, so a player's side is left to chance

    top_quality = 0;
    for (player = 0; player < SquadSize; player++) {
        quality = 0;
        if (GetShirt(Squad[player]) == 0) {
            if (IsHeSuspended(Squad[player]) == 0) {
                if (GetInjuryFlag(Squad[player]) == 0) {
                    if (PickingTheoriesPlus[Type].Keeping) {
                        quality = GetAbilityStat(Squad[player], STAT_KEEPING) * PickingTheoriesPlus[Type].Keeping;
                    }
                    if (PickingTheoriesPlus[Type].Tackling) {
                        quality += GetAbilityStat(Squad[player], STAT_TACKLING) * PickingTheoriesPlus[Type].Tackling;
                    }
                    if (PickingTheoriesPlus[Type].Passing) {
                        quality += GetAbilityStat(Squad[player], STAT_PASSING) * PickingTheoriesPlus[Type].Passing;
                    }
                    if (PickingTheoriesPlus[Type].Shooting) {
                        quality += GetAbilityStat(Squad[player], STAT_SHOOTING) * PickingTheoriesPlus[Type].Shooting;
                    }
                    if (PickingTheoriesPlus[Type].Heading) {
                        quality += GetAbilityStat(Squad[player], STAT_HEADING) * PickingTheoriesPlus[Type].Heading;
                    }
                    if (PickingTheoriesPlus[Type].Dribbling) {
                        quality += GetAbilityStat(Squad[player], STAT_DRIBBLING) * PickingTheoriesPlus[Type].Dribbling;
                    }
                    if (PickingTheoriesPlus[Type].Agility) {
                        quality += GetPhysicalStat(Squad[player], STAT_AGILITY) * PickingTheoriesPlus[Type].Agility;
                    }
                    if (PickingTheoriesPlus[Type].Vision) {
                        quality += GetPhysicalStat(Squad[player], STAT_VISION) * PickingTheoriesPlus[Type].Vision;
                    }
                    if (PickingTheoriesPlus[Type].Pace) {
                        quality += GetPhysicalStat(Squad[player], STAT_PACE) * PickingTheoriesPlus[Type].Pace;
                    }
                    if (PickingTheoriesPlus[Type].Power) {
                        quality += GetPhysicalStat(Squad[player], STAT_POWER) * PickingTheoriesPlus[Type].Power;
                    }
                    if (PickingTheoriesPlus[Type].Control) {
                        quality += GetAbilityStat(Squad[player], STAT_CONTROL) * PickingTheoriesPlus[Type].Control;
                    }
                    if (PickingTheoriesPlus[Type].Composure) {
                        quality += GetPhysicalStat(Squad[player], STAT_COMPOSURE) * PickingTheoriesPlus[Type].Composure;
                    }
                    if (PickingTheoriesPlus[Type].Intelligence) {
                        quality += GetPersonalityStat(Squad[player], STAT_INTELLIGENCE) * PickingTheoriesPlus[Type].Intelligence;
                    }
                    quality += GetPhysicalStat(Squad[player], STAT_STAMINA) * 20;

                    if (GetMorale(Squad[player]) < 30) {
                        quality = quality / 70 * (GetMorale(Squad[player]) + 10);
                    }
                    quality = quality / 70 * (GetFitness(Squad[player]) + 10);
                    quality = quality / 25 * (25 - GetFatigue(Squad[player]));
                    if (BasicPositions[GetRealPosition(Squad[player])] != BasicPositions[Type]) {
                        quality = quality / 100 * 60;
                    }

                    if (Type != POSITION_KEEPER) {
                        if (Side == 1) {
                            if (player_side != 1 && player_side != 3) {
                                quality /= 2;
                            }
                        } else if (Side == 2) {
                            if (player_side != 2 && player_side != 3) {
                                quality /= 2;
                            }
                        } else if (Side == 0) {
                            if (player_side == 1 || player_side == 2) {
                                quality = quality * 80 / 100;
                            }
                        }
                    }

                    if (quality == 0) {
                        quality++;
                    }
                    if (quality > top_quality) {
                        top_quality = quality;
                        found = Squad[player];
                    }
                }
            }
        }
    }
    return found;
}

/*
================
AssessSquad

What the manager has to know about Squad[]: how good the players with a shirt and all of them are on average (AvgTeamStrength, AvgSquadStrength), how
many can play (AvailableSquadSize), who wants to leave (RequestPlayer) and who is the worst in a part of the team that has more players than the
tactic needs (WorstPlayer). GetSquad() doesn't count the parts of the team, so nobody is ever found there. Club isn't used.
================
*/
void AssessSquad(short Club)
{
    short position;
    short player;
    short true_quality;
    short quality;
    short team = 0;
    short worst = 10000;
    short keepers;
    short defenders;
    short midfielders;
    short attackers;
    short ideal_keepers;
    short ideal_defenders = 0;
    short ideal_midfielders = 0;
    short ideal_attackers = 0;
    short tactic;
    short style;

    AvgTeamStrength = 0;
    AvgSquadStrength = 0;
    AvailableSquadSize = SquadSize;
    IdealSquadSize = 16;

    tactic = GetTactic(ManagerNo);
    style = GetPersonalityStat(ManagerNo, STAT_OUTLOOK) / 20;
    ideal_keepers = 2;
    for (player = 0; player < 10; player++) {
        if (TacticStyle[tactic].Tactic[style].Layout[player].PlayerType < 5) {
            ideal_defenders++;
        } else if (TacticStyle[tactic].Tactic[style].Layout[player].PlayerType < 10) {
            ideal_midfielders++;
        } else if (TacticStyle[tactic].Tactic[style].Layout[player].PlayerType < 13) {
            ideal_attackers++;
        }
    }
    keepers = NoKeepers * 100 / ideal_keepers;
    defenders = NoDefenders * 100 / ideal_defenders;
    midfielders = NoMidfielders * 100 / ideal_midfielders;
    attackers = NoForwards * 100 / ideal_attackers;

    RequestPlayer = -1;
    WorstPlayer = -1;
    for (player = 0; player < SquadSize; player++) {
        if (GetTxReq(Squad[player]) && GetTxList(Squad[player]) == 0) {
            RequestPlayer = Squad[player];
        }
        position = GetRealPosition(Squad[player]);
        quality = RatePlayer(Squad[player], position);
        if (GetShirt(Squad[player])) {
            AvgTeamStrength += quality;
            team++;
        }
        AvgSquadStrength += quality;
        if (GetOnLoan(Squad[player]) == 0 && Squad[player] >= ACTIVE_PLAYERS && GetTxList(Squad[player]) == 0) {
            if (GetAge(Squad[player]) < 3) {
                continue;
            }
            true_quality = RatePlayer(Squad[player], position);
            if (true_quality < worst) {
                if (position != 0 || NoKeepers > 2) {
                    if ((position == 0 && keepers > 100) || (position > 0 && position < 5 && defenders > 100) ||
                            (position > 4 && position < 10 && midfielders > 100) || (position > 9 && position < 13 && attackers > 100)) {
                        worst = true_quality;
                        WorstPlayer = Squad[player];
                    }
                }
            }
        } else {
            AvailableSquadSize--;
        }
        if (GetInjuryFlag(Squad[player]) || IsHeSuspended(Squad[player]) || GetTxReq(Squad[player])) {
            AvailableSquadSize--;
        }
    }

    if (team) {
        AvgTeamStrength /= team;
    }
    if (SquadSize) {
        AvgSquadStrength /= SquadSize;
    }
}

/*
================
RatePlayer

How good a player is in a position (Type, 0 to 12): his skills as PickingTheories[] weighs them, and his stamina. In goal somebody who isn't a
goalkeeper has a quarter of his value.
================
*/
short RatePlayer(short Player, short Type)
{
    short quality = 0;

    if (PickingTheories[Type].Keeping) {
        quality = PickingTheories[Type].Keeping * GetAbilityStat(Player, STAT_KEEPING);
    }
    if (Type == POSITION_KEEPER && GetRealPosition(Player) != POSITION_KEEPER) {
        quality /= 4;
    }

    if (PickingTheories[Type].Tackling) {
        quality += PickingTheories[Type].Tackling * GetAbilityStat(Player, STAT_TACKLING);
    }
    if (PickingTheories[Type].Passing) {
        quality += PickingTheories[Type].Passing * GetAbilityStat(Player, STAT_PASSING);
    }
    if (PickingTheories[Type].Shooting) {
        quality += PickingTheories[Type].Shooting * GetAbilityStat(Player, STAT_SHOOTING);
    }
    if (PickingTheories[Type].Heading) {
        quality += PickingTheories[Type].Heading * GetAbilityStat(Player, STAT_HEADING);
    }
    if (PickingTheories[Type].Dribbling) {
        quality += PickingTheories[Type].Dribbling * GetAbilityStat(Player, STAT_DRIBBLING);
    }
    if (PickingTheories[Type].Agility) {
        quality += PickingTheories[Type].Agility * GetPhysicalStat(Player, STAT_AGILITY);
    }
    if (PickingTheories[Type].Pace) {
        quality += PickingTheories[Type].Pace * GetPhysicalStat(Player, STAT_PACE);
    }
    quality += GetPhysicalStat(Player, STAT_STAMINA) * 20;
    if (PickingTheories[Type].Vision) {
        quality += PickingTheories[Type].Vision * GetPhysicalStat(Player, STAT_VISION);
    }
    if (PickingTheories[Type].Power) {
        quality += PickingTheories[Type].Power * GetPhysicalStat(Player, STAT_POWER);
    }
    if (PickingTheories[Type].Intelligence) {
        quality += PickingTheories[Type].Intelligence * GetPersonalityStat(Player, STAT_INTELLIGENCE);
    }
    return quality;
}

/*
================
RatePlayerPotential

The same as RatePlayer() for what a player can become: his skills at 24, or a year from now when he is 23 or older
================
*/
short RatePlayerPotential(short Player, short Type)
{
    short quality = 0;
    short intelligence;
    short age;    // our name

    age = GetAge(Player);
    if (age < 7) {
        intelligence = 8 - age;
    } else {
        intelligence = 1;
    }

    if (PickingTheories[Type].Keeping) {
        quality = PickingTheories[Type].Keeping * GetAbilityStatPotential(Player, STAT_KEEPING, intelligence);
    }
    if (Type == POSITION_KEEPER && GetRealPosition(Player) != POSITION_KEEPER) {
        quality /= 4;
    }

    if (PickingTheories[Type].Tackling) {
        quality += PickingTheories[Type].Tackling * GetAbilityStatPotential(Player, STAT_TACKLING, intelligence);
    }
    if (PickingTheories[Type].Passing) {
        quality += PickingTheories[Type].Passing * GetAbilityStatPotential(Player, STAT_PASSING, intelligence);
    }
    if (PickingTheories[Type].Shooting) {
        quality += PickingTheories[Type].Shooting * GetAbilityStatPotential(Player, STAT_SHOOTING, intelligence);
    }
    if (PickingTheories[Type].Heading) {
        quality += PickingTheories[Type].Heading * GetAbilityStatPotential(Player, STAT_HEADING, intelligence);
    }
    if (PickingTheories[Type].Dribbling) {
        quality += PickingTheories[Type].Dribbling * GetAbilityStatPotential(Player, STAT_DRIBBLING, intelligence);
    }
    if (PickingTheories[Type].Agility) {
        quality += PickingTheories[Type].Agility * GetPhysicalStatPotential(Player, STAT_AGILITY, intelligence);
    }
    if (PickingTheories[Type].Pace) {
        quality += PickingTheories[Type].Pace * GetPhysicalStatPotential(Player, STAT_PACE, intelligence);
    }
    quality += GetPhysicalStatPotential(Player, STAT_STAMINA, intelligence) * 20;
    if (PickingTheories[Type].Vision) {
        quality += PickingTheories[Type].Vision * GetPhysicalStatPotential(Player, STAT_VISION, intelligence);
    }
    if (PickingTheories[Type].Power) {
        quality += PickingTheories[Type].Power * GetPhysicalStatPotential(Player, STAT_POWER, intelligence);
    }
    if (PickingTheories[Type].Intelligence) {
        quality += PickingTheories[Type].Intelligence * GetPersonalityStat(Player, STAT_INTELLIGENCE);
    }
    return quality;
}

/*
================
FindBoardValuation

The price that the board of a player's club sees in him: from the skills that count in his position (for those under 23 the skills they will have
then), his age, his contract, his morale and the division of the club. PriceRounding() rounds it.
================
*/
long FindBoardValuation(short Player)
{
    double quality = 0;
    short age;
    long pricevalue;
    short Type;
    short contract;
    short club;
    short manager;    // our name

    contract = GetContract(Player);
    club = GetClub(Player);
    age = GetAge(Player);
    if (club < 250) {
        manager = FindManager(club);
        if (contract > 12) {
            contract = (contract - 12) * GetPersonalityStat(manager, STAT_GREED) / 200 + 12;
        }
        if (contract > 24) {
            contract = 24;
        }
    } else if (club == 252) {
        contract = 24;
    } else {
        contract = 0;
    }

    Type = GetRealPosition(Player);
    if (age < 7) {
        if (PickingTheories[Type].Keeping) {
            pricevalue = GetAbilityStatPotential(Player, STAT_KEEPING, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Keeping;
        }
        if (PickingTheories[Type].Tackling) {
            pricevalue = GetAbilityStatPotential(Player, STAT_TACKLING, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Tackling;
        }
        if (PickingTheories[Type].Passing) {
            pricevalue = GetAbilityStatPotential(Player, STAT_PASSING, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Passing;
        }
        if (PickingTheories[Type].Shooting) {
            pricevalue = GetAbilityStatPotential(Player, STAT_SHOOTING, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Shooting;
        }
        if (PickingTheories[Type].Heading) {
            pricevalue = GetAbilityStatPotential(Player, STAT_HEADING, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Heading;
        }
        if (PickingTheories[Type].Dribbling) {
            pricevalue = GetAbilityStatPotential(Player, STAT_DRIBBLING, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Dribbling;
        }
        if (PickingTheories[Type].Agility) {
            pricevalue = GetPhysicalStatPotential(Player, STAT_AGILITY, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Agility;
        }
        if (PickingTheories[Type].Power) {
            pricevalue = GetPhysicalStatPotential(Player, STAT_POWER, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Power;
        }
        if (PickingTheories[Type].Pace) {
            pricevalue = GetPhysicalStatPotential(Player, STAT_PACE, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Pace;
        }
        pricevalue = GetPhysicalStatPotential(Player, STAT_STAMINA, 7 - age);
        pricevalue *= pricevalue;
        quality += pricevalue * 20;
        if (PickingTheories[Type].Vision) {
            pricevalue = GetPhysicalStatPotential(Player, STAT_VISION, 7 - age);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Vision;
        }
        age = 7;
    } else {
        if (PickingTheories[Type].Keeping) {
            pricevalue = GetAbilityStat(Player, STAT_KEEPING);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Keeping;
        }
        if (PickingTheories[Type].Tackling) {
            pricevalue = GetAbilityStat(Player, STAT_TACKLING);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Tackling;
        }
        if (PickingTheories[Type].Passing) {
            pricevalue = GetAbilityStat(Player, STAT_PASSING);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Passing;
        }
        if (PickingTheories[Type].Shooting) {
            pricevalue = GetAbilityStat(Player, STAT_SHOOTING);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Shooting;
        }
        if (PickingTheories[Type].Heading) {
            pricevalue = GetAbilityStat(Player, STAT_HEADING);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Heading;
        }
        if (PickingTheories[Type].Dribbling) {
            pricevalue = GetAbilityStat(Player, STAT_DRIBBLING);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Dribbling;
        }
        if (PickingTheories[Type].Agility) {
            pricevalue = GetPhysicalStat(Player, STAT_AGILITY);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Agility;
        }
        if (PickingTheories[Type].Power) {
            pricevalue = GetPhysicalStat(Player, STAT_POWER);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Power;
        }
        if (PickingTheories[Type].Pace) {
            pricevalue = GetPhysicalStat(Player, STAT_PACE);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Pace;
        }
        pricevalue = GetPhysicalStat(Player, STAT_STAMINA);
        pricevalue *= pricevalue;
        quality += pricevalue * 20;
        if (PickingTheories[Type].Vision) {
            pricevalue = GetPhysicalStat(Player, STAT_VISION);
            pricevalue *= pricevalue;
            quality += pricevalue * PickingTheories[Type].Vision;
        }
    }

    quality /= 200;
    quality *= quality;
    quality /= 9000;
    quality *= quality;
    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    if (age > 23) {
        age = 23;
    }
    if (GetClub(Player) < 250) {
        if (GetIntCaps(Player) == 0) {
            quality = quality * DivisionalPricing[Base][GetDivision(GetClub(Player))] / 100;
        }
    }

    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    quality *= GetBidCount(Player) * 10 + 4000;
    quality /= 4000;
    if (GetTxList(Player) == 0) {
        quality *= contract;
        quality /= 12;
        if (GetSaleStatus(Player)) {
            quality *= 2;
        } else if (club < 250 && GetNation(club) != Base) {
            quality = quality * GetClubReputation(club) / 20;
        }
    }
    quality = quality * PositionValuationAdjuster[Type] / 100;
    if (GetClub(Player) < 250 && GetNation(GetClub(Player) == Base)) {    // BUG: the bracket is in the wrong place
        if (GetShirt(Player) == 0 || GetShirt(Player) > 11) {
            quality = quality * 60 / 100;
        }
    }
    quality = quality * (GetMorale(Player) + 60) / 120;
    if (GetClub(Player) < 250) {
        if (quality < DivisionalScaling[Base][GetDivision(GetClub(Player))]) {
            quality = 0;
        }
    }
    if (club < 250) {
        GetNation(club);
    }
    if (GetManagersPrice(Player) != -1) {
        quality = GetManagersPrice(Player);
    }
    quality = PriceRounding(quality);
    return quality;
}

/*
================
FindRealValuation

What a player is worth: the price that is stored for an active player, for the others it is worked out
================
*/
long FindRealValuation(short Player)
{
    if (Player < ACTIVE_PLAYERS) {
        return Price[Player];
    } else {
        return FindRealValuationByCalculation(Player);
    }
}

/*
================
FindRealValuationByCalculation

What a player is worth on the market: from the skills that count in his position, his age, his morale and the division of his club. PriceRounding()
rounds it. A player without a club is worth nothing.
================
*/
long FindRealValuationByCalculation(short Player)
{
    double quality;
    short age;
    long pricevalue;
    short Type;

    quality = 0;
    Type = GetRealPosition(Player);
    if (PickingTheories[Type].Keeping) {
        pricevalue = GetAbilityStat(Player, STAT_KEEPING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Keeping;
    }
    if (PickingTheories[Type].Tackling) {
        pricevalue = GetAbilityStat(Player, STAT_TACKLING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Tackling;
    }
    if (PickingTheories[Type].Passing) {
        pricevalue = GetAbilityStat(Player, STAT_PASSING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Passing;
    }
    if (PickingTheories[Type].Shooting) {
        pricevalue = GetAbilityStat(Player, STAT_SHOOTING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Shooting;
    }
    if (PickingTheories[Type].Heading) {
        pricevalue = GetAbilityStat(Player, STAT_HEADING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Heading;
    }
    if (PickingTheories[Type].Dribbling) {
        pricevalue = GetAbilityStat(Player, STAT_DRIBBLING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Dribbling;
    }
    if (PickingTheories[Type].Agility) {
        pricevalue = GetPhysicalStat(Player, STAT_AGILITY);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Agility;
    }
    if (PickingTheories[Type].Power) {
        pricevalue = GetPhysicalStat(Player, STAT_POWER);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Power;
    }
    if (PickingTheories[Type].Pace) {
        pricevalue = GetPhysicalStat(Player, STAT_PACE);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Pace;
    }
    pricevalue = GetPhysicalStat(Player, STAT_STAMINA);
    pricevalue *= pricevalue;
    quality += pricevalue * 20;
    if (PickingTheories[Type].Vision) {
        pricevalue = GetPhysicalStat(Player, STAT_VISION);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Vision;
    }

    quality /= 200;
    quality *= quality;
    quality /= 9000;
    quality *= quality;
    age = GetAge(Player);
    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    if (age > 23) {
        age = 23;
    }
    if (GetClub(Player) < 250) {
        if (GetIntCaps(Player) == 0) {
            quality = quality * DivisionalPricing[Base][GetDivision(GetClub(Player))] / 100;
        }
    }

    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    quality *= GetBidCount(Player) * 10 + 4000;
    quality /= 4000;
    quality = quality * PositionValuationAdjuster[Type] / 100;
    quality = quality * (GetMorale(Player) + 60) / 120;
    if (GetClub(Player) < 250) {
        if (quality < DivisionalScaling[Base][GetDivision(GetClub(Player))]) {
            quality = 0;
        }
    }
    if (GetClub(Player) < 250 && GetNation(GetClub(Player)) == Base) {
        if (GetTraining(Player) < 50) {
            quality = quality * GetTraining(Player) / 50;
        }
    }
    quality = PriceRounding(quality);
    if (GetClub(Player) >= 250 && GetClub(Player) != 252) {
        quality = 0;
    }
    if (GetManagersPrice(Player) != -1) {
        quality = GetManagersPrice(Player);
    }
    return quality;
}

/*
================
FindCheckRealValuation

The same as FindRealValuationByCalculation(), but players without a club have a price as well
================
*/
long FindCheckRealValuation(short Player)
{
    double quality;
    short age;
    long pricevalue;
    short Type;

    quality = 0;
    Type = GetRealPosition(Player);
    if (PickingTheories[Type].Keeping) {
        pricevalue = GetAbilityStat(Player, STAT_KEEPING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Keeping;
    }
    if (PickingTheories[Type].Tackling) {
        pricevalue = GetAbilityStat(Player, STAT_TACKLING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Tackling;
    }
    if (PickingTheories[Type].Passing) {
        pricevalue = GetAbilityStat(Player, STAT_PASSING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Passing;
    }
    if (PickingTheories[Type].Shooting) {
        pricevalue = GetAbilityStat(Player, STAT_SHOOTING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Shooting;
    }
    if (PickingTheories[Type].Heading) {
        pricevalue = GetAbilityStat(Player, STAT_HEADING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Heading;
    }
    if (PickingTheories[Type].Dribbling) {
        pricevalue = GetAbilityStat(Player, STAT_DRIBBLING);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Dribbling;
    }
    if (PickingTheories[Type].Agility) {
        pricevalue = GetPhysicalStat(Player, STAT_AGILITY);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Agility;
    }
    if (PickingTheories[Type].Power) {
        pricevalue = GetPhysicalStat(Player, STAT_POWER);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Power;
    }
    if (PickingTheories[Type].Pace) {
        pricevalue = GetPhysicalStat(Player, STAT_PACE);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Pace;
    }
    pricevalue = GetPhysicalStat(Player, STAT_STAMINA);
    pricevalue *= pricevalue;
    quality += pricevalue * 20;
    if (PickingTheories[Type].Vision) {
        pricevalue = GetPhysicalStat(Player, STAT_VISION);
        pricevalue *= pricevalue;
        quality += pricevalue * PickingTheories[Type].Vision;
    }

    quality /= 200;
    quality *= quality;
    quality /= 9000;
    quality *= quality;
    age = GetAge(Player);
    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    if (age > 23) {
        age = 23;
    }
    if (GetClub(Player) < 250) {
        if (GetIntCaps(Player) == 0) {
            quality = quality * DivisionalPricing[Base][GetDivision(GetClub(Player))] / 100;
        }
    }

    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    quality = quality * AgeValuationAdjuster[Type][age] / 100;
    quality *= GetBidCount(Player) * 10 + 4000;
    quality /= 4000;
    quality = quality * PositionValuationAdjuster[Type] / 100;
    quality = quality * (GetMorale(Player) + 60) / 120;
    if (GetClub(Player) < 250) {
        if (quality < DivisionalScaling[Base][GetDivision(GetClub(Player))]) {
            quality = 0;
        }
    }
    if (GetClub(Player) < 250 && GetNation(GetClub(Player)) == Base) {
        if (GetTraining(Player) < 50) {
            quality = quality * GetTraining(Player) / 50;
        }
    }
    quality = PriceRounding(quality);
    return quality;
}

/*
================
FindClubWageBudget

What a club can spend on a new player's wage: ten times the average wage in Squad[], or a tenth of what is left of a third of its money when that is
more, and 50,000 at most. For a club of another country it is always 50,000.
================
*/
long FindClubWageBudget(short Club)
{
    long wage = 0;
    long budget;
    short player;
    short nos;
    long avgwage;

    nos = 0;
    for (player = 0; player < SquadSize; player++) {
        if (Squad[player] >= 0) {
            if (GetPosition(Squad[player]) != POSITION_MANAGER) {
                nos++;
                wage += GetWage(Squad[player]) * 25;
            }
        }
    }
    if (nos == 0) {
        return 0;
    }

    avgwage = wage / nos;
    avgwage *= 10;
    budget = GetBalance(Club) / 3;
    if (budget <= avgwage) {
        budget = avgwage;
    } else {
        budget = (budget - wage) / 10;
    }
    if (budget < avgwage) {
        budget = avgwage;
    }
    if (GetNation(Club) != Base) {
        return 50000;
    }
    if (budget > 50000) {
        budget = 50000;
    }
    return budget;
}

/*
================
FindClubBudget

What a club can spend on new players: three quarters of its money after the wages of Squad[]. For a club of another country it comes from the club's
reputation.
================
*/
long FindClubBudget(short Club)
{
    long budget;
    short player = 0;

    if (GetNation(Club) != Base) {
        return GetClubReputation(Club) * 750000 + 100000;
    }
    budget = GetBalance(Club);
    for (; player < SquadSize; player++) {
        if (GetClub(Squad[player]) == Club && GetOnLoan(Squad[player]) == 0) {
            budget -= GetWage(Squad[player]) * 100;
        }
    }
    if (budget < 0) {
        budget = 0;
    }
    budget = budget / 100 * 75;
    return budget;
}

/*
================
FindAverageWage

The average wage of a club's players who have a shirt, 50,000 if there are none
================
*/
long FindAverageWage(short Club)
{
    short player;
    long wage = 0;
    short payees;

    payees = 0;
    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        if (GetClub(player) == Club && GetShirt(player) && GetPosition(player) != POSITION_MANAGER && GetOnLoan(player) == 0) {
            wage += GetWage(player) * 25;
            payees++;
        }
    }
    if (payees == 0) {
        return 50000;
    }
    return wage / payees;
}

/*
================
PriceRounding

Rounds a price down to one or two digits and zeros; less than 1,000 is nothing
================
*/
long PriceRounding(long Value)
{
    if (Value < 1000) {
        Value = 0;
    } else if (Value < 10000) {
        Value -= Value % 100;
    } else if (Value < 100000) {
        Value -= Value % 1000;
    } else if (Value < 1000000) {
        Value -= Value % 10000;
    } else if (Value < 10000000) {
        Value -= Value % 100000;
    } else {
        Value -= Value % 1000000;
    }
    return Value;
}

/*
================
PriceRounding100
================
*/
long PriceRounding100(long Value)
{
    Value /= 100;
    Value *= 100;
    return Value;
}

/*
================
PriceRounding10000
================
*/
long PriceRounding10000(long Value)
{
    Value /= 10000;
    Value *= 10000;
    return Value;
}

/*
================
CheckForDuplicateBid

Bid is a player that a club wants to bid for: -1 comes back when it does so already, otherwise Bid
================
*/
short CheckForDuplicateBid(short Club, short Bid)
{
    short loop;

    for (loop = 0; loop < 4; loop++) {
        if (GetBidPlayer(Club, loop) == Bid) {
            return -1;
        }
    }
    return Bid;
}

/*
================
CheckForMaxBids

How many bids there are for a player from all other clubs. The original asks the club itself over and over, not the others.
================
*/
short CheckForMaxBids(short Club, short Bid)
{
    short no_bids = 0;
    short team;
    short loop;

    for (team = 0; team < 250; team++) {
        if (Club != team) {
            for (loop = 0; loop < 4; loop++) {
                if (GetBidPlayer(Club, loop) == Bid) {    // BUG: the bids of the club itself, not those of team
                    no_bids++;
                }
            }
        }
    }
    return no_bids;
}

/*
================
ClearBids

Forgets a club's bids
================
*/
void ClearBids(short Club)
{
    short loop;

    for (loop = 0; loop < 4; loop++) {
        SetBidPlayer(Club, loop, -1, 0, 0);
    }
}

/*
================
ClearPlayerBid

Forgets a club's bids for one player
================
*/
void ClearPlayerBid(short Club, short Player)
{
    short loop;

    for (loop = 0; loop < 4; loop++) {
        if (GetBidPlayer(Club, loop) == Player) {
            SetBidPlayer(Club, loop, -1, 0, 0);
        }
    }
}

/*
================
FindBidInfoSlot

The first free one of the 400 entries for bids that are being talked about, -1 if there is none
================
*/
short FindBidInfoSlot(void)
{
    short bidno;

    for (bidno = 0; bidno < 400; bidno++) {
        if (GetBidInfoPlayer(bidno) == -1) {
            return bidno;
        }
    }
    return -1;
}

/*
================
FindBidInfo

The entry of a player whom somebody bids for, -1 if there is none
================
*/
short FindBidInfo(short Player)
{
    short bidno;

    for (bidno = 0; bidno < 400; bidno++) {
        if (GetBidInfoPlayer(bidno) == Player) {
            return bidno;
        }
    }
    return -1;
}

/*
================
SetBidInfo

Enters a player whom somebody bids for, and when he decides: after Time days, or when Time is 0 after some days more the more intelligent and the
happier he is. A decision that would fall into certain times of the year was to come on their first day.
================
*/
void SetBidInfo(short Player, short BidNo, short Time)
{
    short days;
    short start;     // BUG: nothing sets start and finish
    short finish;

    rand();
    days = GetPersonalityStat(Player, STAT_INTELLIGENCE) / 20;
    days += 2;
    days = days * GetMorale(Player) / 60;
    if (days < 1) {
        days = 1;
    }
    if (Time > 0) {
        days = Time;
    }
    SetBidInfoPlayer(BidNo, Player);

    if (start < finish) {
        if (DayNo + days >= start && DayNo + days <= finish) {
            days = start - DayNo;
        }
    } else {
        if (DayNo + days >= start || DayNo + days <= finish) {
            days = start - DayNo;
        }
    }
    if (start < finish) {
        if (DayNo + days >= start && DayNo + days <= finish) {
            days = start - DayNo;
        }
    } else {
        if (DayNo + days >= start || DayNo + days <= finish) {
            days = start - DayNo;
        }
    }
    if (start < finish) {
        if (DayNo + days >= start && DayNo + days <= finish) {
            days = start - DayNo;
        }
    } else {
        if (DayNo + days >= start || DayNo + days <= finish) {
            days = start - DayNo;
        }
    }
    SetBidInfoDays(BidNo, days);
}

/*
================
ClearAllBidInfo
================
*/
void ClearAllBidInfo(void)
{
    short bidno;

    for (bidno = 0; bidno < 400; bidno++) {
        ClearBidInfo(bidno);
    }
}

/*
================
ClearBidInfo

Frees an entry that SetBidInfo() has filled
================
*/
void ClearBidInfo(short BidNo)
{
    SetBidInfoPlayer(BidNo, -1);
    SetBidInfoDays(BidNo, 0);
}

/*
================
ClearLoanInfo

Ends a player's loan. When the player of the game had lent him to another club, his training record is deleted.
================
*/
void ClearLoanInfo(short Player)
{
    short loan;
    short clubfrom;    // our name
    short clubto;      // our name

    for (loan = 0; loan < 200; loan++) {
        if (GetLoanPlayer(loan) == Player) {
            clubfrom = GetLoanClub(loan);
            clubto = GetClub(Player);
            if (clubfrom == PMW_FindHumanTeam() && clubfrom != clubto) {
                DeleteTrainingRecord(Player);
            }
            SetLoanPlayer(loan, -1);
            SetLoanClub(loan, 255);
            SetLoanWeeks(loan, 0);
            return;
        }
    }
    printf("Trying To Clear Loan Info Player has loan flag set but no loan club: '%d'\n", Player);
}

/*
================
SetLoanInfo

Lends a player of ClubFrom to ClubTo for 13 weeks. Nothing happens when all 200 entries are taken.
================
*/
void SetLoanInfo(short Player, short ClubFrom, short ClubTo)
{
    short loan;

    for (loan = 0; loan < 200; loan++) {
        if (GetLoanPlayer(loan) == -1) {
            SetLoanPlayer(loan, Player);
            SetLoanClub(loan, ClubFrom);
            SetLoanWeeks(loan, 13);
            SetOnLoan(Player, 1);
            SetLoanList(Player, 0);
            SetClub(Player, ClubTo);
            return;
        }
    }
}

/*
================
HowManyManagers

How many of the active players manage a club, player-managers included and caretakers not
================
*/
short HowManyManagers(void)
{
    short managers;
    short player;

    managers = 0;
    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        if (GetPosition(player) == POSITION_MANAGER || (GetPManager(player) && GetCaretaker(player) == 0)) {
            managers++;
        }
    }
    return managers;
}

/*
================
ContractRenewals

Offers new contracts to the players in Squad[] whose contract ends within a year, if they are under 35, worth something, or in the team and under 37.
In a club of another country everybody just gets a year more.
================
*/
void ContractRenewals(short Club)
{
    short player;
    short offer;
    short length;      // BUG: nothing sets the terms of the contract
    short brclause;
    short rrclause;
    long wage;

    for (player = 0; player < SquadSize; player++) {
        if (Club == 1) {
            wage = 0;
        }
        offer = 0;
        if (GetWage(Squad[player]) == 0 && Squad[player] < ACTIVE_PLAYERS) {
            continue;
        }
        if (Squad[player] >= ACTIVE_PLAYERS) {
            continue;
        }
        if (GetTxList(Squad[player])) {
            continue;
        }
        if (GetNation(Club) != Base) {
            SetContract(Squad[player], 12);
            continue;
        }
        if (GetContract(Squad[player]) < 12) {
            if (GetAge(Squad[player]) < 19) {
                offer = 1;
            } else if (FindRealValuation(Squad[player]) == 0) {
                if (GetShirt(Squad[player])) {
                    offer = GetAge(Squad[player]) < 21;
                }
            } else {
                offer = 1;
            }
        }
        if (offer) {
            OfferContract(Squad[player], Club, length, brclause, rrclause, wage, &ContractResult);
        }
    }
}

/*
================
OfferContract

Offers a player a contract. When he signs, it is stored and its length in months comes back, with 0 in Agreeability; otherwise 0 comes back, and
Agreeability says how much was missing. A player of the same club looks at his morale, his loyalty and that of the manager, one of another club at
the reputation of both clubs, his age and his training. BRClause and RRClause are the clauses that let him go.
================
*/
short OfferContract(short Player, short Club, short Length, short BRClause, short RRClause, long Wage, short *Agreeability)
{
    short contract = 0;
    long reject = 0;
    long accept = 0;
    short pos;                // BUG: nothing sets pos, teams, clubtostatus and clubfromstatus before they are used
    short ability;
    long percent;
    short acceptance_value;
    short teams;
    short clubtostatus;
    short clubfromstatus;

    acceptance_value = 100 - GetPersonalityStat(Player, STAT_SPIRIT);
    if (GetMorale(Player) < 30 && GetClub(Player) != Club) {
        acceptance_value += GetMorale(Player) - 30;
    }
    if ((GetNation(Club) != GetNation(GetClub(Player)) || GetPersonalityStat(ManagerNo, STAT_LOYALTY) > GetPersonalityStat(Player, STAT_LOYALTY)) &&
            GetClub(Player) == Club) {
        contract = GetContract(Player);
        if (Length + contract > 47) {
            percent = 200 - GetPersonalityStat(Player, STAT_LOYALTY);
            reject = percent / 2;
        }
    }

    if (Club == GetClub(Player)) {
        if (GetMorale(Player) * 100 / 60 < 40) {
            percent = 70 - GetMorale(Player) * 100 / 60;
            percent = percent * 100 / 60;
            reject += percent;
        } else if (GetMorale(Player) * 100 / 60 > 70) {
            percent = GetMorale(Player) * 100 / 60 - 40;
            percent = percent * 100 / 60;
            accept = percent / 2;
        }
        if (GetPersonalityStat(ManagerNo, STAT_LOYALTY) > GetPersonalityStat(Player, STAT_LOYALTY)) {
            if (RRClause == 0 && Length > 12) {
                percent = GetPersonalityStat(ManagerNo, STAT_LOYALTY) - GetPersonalityStat(Player, STAT_LOYALTY);
                percent /= 2;
                reject += percent;
            }
        }
        ability = GetPlayerRating(Player) * 200 / 250;
        if (pos < ability) {
            if (BRClause == 0) {
                percent = ability - pos;
                reject += percent * 2;
            }
        } else {
            percent = pos - ability;
            accept += percent;
        }
        if (accept < reject) {
            if (accept < reject + acceptance_value) {
                if (GetClubControl(Club)) {
                    *Agreeability = reject + acceptance_value - accept;
                    return 0;
                }
            }
        }
    } else {
        if (GetNation(Club) != Base) {
            clubtostatus = 50 - GetClubReputation(Club) * 2;
        }
        if (GetClub(Player) < 250) {
            if (GetNation(GetClub(Player)) != Base) {
                clubfromstatus = 70 - GetClubReputation(GetClub(Player)) * 2;
            }
        } else {
            clubfromstatus = clubtostatus;
            acceptance_value = -200;
        }
        if (clubtostatus < clubfromstatus) {
            acceptance_value -= (clubfromstatus - clubtostatus) * 4;
        } else {
            acceptance_value -= 50;
            if (GetAge(Player) + 16 > 30) {
                acceptance_value -= (GetAge(Player) + 16 - 30) * 100;
            } else if (GetTraining(Player) == 0) {
                acceptance_value -= 200;
            }
        }
        reject /= 4;

        if (GetPersonalityStat(FindManager(Club), STAT_LOYALTY) > GetPersonalityStat(Player, STAT_LOYALTY)) {
            if (RRClause == 0 && Length > 12) {
                percent = GetPersonalityStat(ManagerNo, STAT_LOYALTY) - GetPersonalityStat(Player, STAT_LOYALTY);
                percent /= 2;
                reject += percent / 2;
            }
        }
        pos = 100 - pos * 100 / teams;
        ability = GetPlayerRating(Player) * 200 / 250;
        if (pos < ability) {
            if (BRClause == 0) {
                percent = ability - pos;
                reject += percent / 2;
            }
        } else {
            accept = pos - ability;
        }
        if (accept < reject) {
            if (GetTxList(Player)) {
                accept += 1000;
            }
            if (accept < reject + acceptance_value) {
                if (GetMorale(Player) > 10) {
                    *Agreeability = reject + acceptance_value - accept;
                    return 0;
                }
            }
        }
    }

    if (Club == GetClub(Player)) {
        contract = GetContract(Player);
        if (GetContractClause(Club) == 0 && contract) {
            SetMessage(Club, -1, Player, -1, -1, -1, -1, -1, Length, -1);
            DoWaynesMessageBox(Make_Msg(141), 0, 2, -1, -1);
        } else if (GetContractClause(Club) == 0 && contract == 0) {
            SetMessage(Club, -1, Player, -1, -1, -1, -1, -1, Length, -1);
            DoWaynesMessageBox(Make_Msg(142), 0, 2, -1, -1);
        }
    }
    SetContract(Player, contract + Length);
    SetWage(Player, Wage / 25);
    SetBRClause(Player, BRClause);
    SetRRClause(Player, RRClause);
    *Agreeability = 0;
    return contract + Length;
}

/*
================
DummyOfferContract

What OfferContract() would answer. Nothing is stored and no message comes.
================
*/
short DummyOfferContract(short Player, short Club, short Length, short BRClause, short RRClause, long Wage, short *Agreeability)
{
    short contract;
    long reject = 0;
    long accept = 0;
    short pos;                // BUG: nothing sets pos, teams, clubtostatus and clubfromstatus before they are used
    short ability;
    long percent;
    short acceptance_value;
    short teams;
    short clubtostatus;
    short clubfromstatus;

    acceptance_value = 100 - GetPersonalityStat(Player, STAT_SPIRIT);
    if (GetMorale(Player) < 30 && GetClub(Player) != Club) {
        acceptance_value += GetMorale(Player) - 30;
    }
    if ((GetNation(Club) != GetNation(GetClub(Player)) || GetPersonalityStat(ManagerNo, STAT_LOYALTY) > GetPersonalityStat(Player, STAT_LOYALTY)) &&
            GetClub(Player) == Club) {
        contract = GetContract(Player);
        if (Length + contract > 47) {
            percent = 200 - GetPersonalityStat(Player, STAT_LOYALTY);
            reject = percent / 2;
        }
    }

    if (Club == GetClub(Player)) {
        if (GetMorale(Player) * 100 / 60 < 40) {
            percent = 70 - GetMorale(Player) * 100 / 60;
            percent = percent * 100 / 60;
            reject += percent;
        } else if (GetMorale(Player) * 100 / 60 > 70) {
            percent = GetMorale(Player) * 100 / 60 - 40;
            percent = percent * 100 / 60;
            accept = percent / 2;
        }
        if (GetPersonalityStat(ManagerNo, STAT_LOYALTY) > GetPersonalityStat(Player, STAT_LOYALTY)) {
            if (RRClause == 0 && Length > 12) {
                percent = GetPersonalityStat(ManagerNo, STAT_LOYALTY) - GetPersonalityStat(Player, STAT_LOYALTY);
                percent /= 2;
                reject += percent;
            }
        }
        pos = 100 - pos * 100 / teams;
        ability = GetPlayerRating(Player) * 200 / 250;
        if (pos < ability) {
            if (BRClause == 0) {
                percent = ability - pos;
                reject += percent * 2;
            }
        } else {
            percent = pos - ability;
            accept += percent;
        }
        if (accept < reject) {
            if (accept < reject + acceptance_value) {
                *Agreeability = reject + acceptance_value - accept;
                return 0;
            }
        }
    } else {
        if (GetNation(Club) != Base) {
            clubtostatus = 50 - GetClubReputation(Club) * 2;
        }
        if (GetClub(Player) < 250) {
            if (GetNation(GetClub(Player)) != Base) {
                clubfromstatus = 70 - GetClubReputation(GetClub(Player)) * 2;
            }
        } else {
            clubfromstatus = clubtostatus;
            acceptance_value = -200;
        }
        if (clubtostatus < clubfromstatus) {
            acceptance_value -= (clubfromstatus - clubtostatus) * 4;
        } else {
            acceptance_value -= 50;
        }
        reject /= 4;

        if (GetPersonalityStat(FindManager(Club), STAT_LOYALTY) > GetPersonalityStat(Player, STAT_LOYALTY)) {
            if (RRClause == 0 && Length > 12) {
                percent = GetPersonalityStat(ManagerNo, STAT_LOYALTY) - GetPersonalityStat(Player, STAT_LOYALTY);
                percent /= 2;
                reject += percent;
            }
        }
        pos = 100 - pos * 100 / teams;
        ability = GetPlayerRating(Player) * 200 / 250;
        if (pos < ability) {
            if (BRClause == 0) {
                percent = ability - pos;
                reject += percent * 2;
            }
        } else {
            accept = pos - ability;
        }
        if (accept < reject) {
            if (accept < reject + acceptance_value) {
                *Agreeability = reject + acceptance_value - accept;
                return 0;
            }
        }
    }

    if (Club == GetClub(Player)) {
        contract = GetContract(Player);
    } else {
        contract = 0;
    }
    *Agreeability = 0;
    contract += Length;
    return contract;
}

/*
================
DecisionOrder

Clears ManagerDecisionOrder[], the order in which the managers were to make their decisions
================
*/
void DecisionOrder(void)
{
    short club;
    short index;

    club = 0;
    while (club < 250) {
        index = 0;
        club++;
    }
    for (; index < 250; index++) {
        ManagerDecisionOrder[index] = -1;
    }
}

/*
================
NewCaptain

Makes somebody in the team, shirts 1 to 11, its captain: the one with the most experience and leadership
================
*/
void NewCaptain(short Club)
{
    short player;
    short rate = -1;
    short captain = -1;
    short value;    // our name

    for (player = 0; player < SquadSize; player++) {
        if (Squad[player] < ACTIVE_PLAYERS) {
            SetCaptain(Squad[player], 0);
            if (GetShirt(Squad[player]) && GetShirt(Squad[player]) < 12) {
                value = GetExperience(Squad[player]) * GetPersonalityStat(Squad[player], STAT_LEADERSHIP);
                if (value > rate) {
                    rate = value;
                    captain = Squad[player];
                }
            }
        }
    }
    if (captain == -1) {
        return;
    }
    SetCaptain(captain, 1);
}

/*
================
FindCaptain

The captain of a national team, -1 if it has none
================
*/
short FindCaptain(short Club)
{
    short player;

    for (player = 0; player < ACTIVE_PLAYERS; player++) {
        if (GetNationality(player) == Club && GetCaptain(player)) {
            return player;
        }
    }
    return -1;
}

/*
================
GetTactic

The tactic that a manager plays, 0 to 5
================
*/
short GetTactic(short managerno)
{
    return GetPlayerTactic(managerno);
}

/*
================
GetManagerStyle

How boldly a manager lets his team play, 0 to 10
================
*/
short GetManagerStyle(short managerno)
{
    return GetPersonalityStat(managerno, STAT_OUTLOOK) / 20;
}

/*
================
ClearCaptains

Takes the captain's armband from everybody in a national squad, and leaves that squad in Squad[]
================
*/
void ClearCaptains(short Club)
{
    short player;

    GetSquad(Club);
    for (player = 0; player < SquadSize; player++) {
        if (Squad[player] != -1) {
            SetCaptain(Squad[player], 0);
        }
    }
}
