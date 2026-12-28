// messages.c -- the messages of the manager game: the numbers of the texts for each kind, of which Make_Msg() picks one

#include "common.h"

short Job_Please_Dont_Join_Messages[] = { 2030, 0 };
short Job_Noway_Messages[] = { 2031, 0 };
short Job_Yes_Messages[] = { 2032, 0 };
short Bidding_Free_Messages[] = { 2033, 2034, 0 };
short Signing_Messages[] = { 2035, 2036, 2037, 0 };
short Bidding_Messages[] = { 2038, 2039, 0 };
short Bidding_Loan_Messages[] = { 2040, 2041, 0 };
short Loan_Signing_Messages[] = { 2042, 2043, 0 };
short Free_Signing_Messages[] = { 2044, 2045, 0 };
short TxReqGranted_Messages[] = { 2046, 2047, 0 };
short GrudginglyTxReqGranted_Messages[] = { 2048, 2049, 0 };
short Managerout_Crisis_Club_Messages[] = { 2050, 2051, 0 };
short Board_Inject_Cash_Messages[] = { 2052, 2053, 0 };
short Match_Postponed_Messages[] = { 2054, 2055, 0 };
short Record_Crowd_Messages[] = { 2056, 2057, 0 };
short Record_Win_Messages[] = { 2058, 2059, 0 };
short Record_Defeat_Messages[] = { 2060, 2061, 0 };
short Withdraw_Request_Messages[] = { 2062, 2063, 0 };
short Player_Request_Messages[] = { 2064, 2065, 0 };
short Player_Awol_Messages[] = { 2066, 2067, 0 };
short Player_Fight_Messages[] = { 2068, 2069, 0 };
short Player_Brawl_Messages[] = { 2070, 2071, 0 };
short Player_Bustup_Messages[] = { 2072, 2073, 0 };
short Player_Arguement_Messages[] = { 2074, 2075, 0 };
short Bad_Career_Move_Messages[] = { 2076, 2077, 0 };
short Bad_Career_Move_Free_Messages[] = { 2078, 2079, 0 };
short Bad_Career_Move_Loan_Messages[] = { 2080, 2081, 0 };
short No_Move_Messages[] = { 2082, 2083, 0 };
short No_Move_Free_Messages[] = { 2084, 2085, 0 };
short No_Move_Loan_Messages[] = { 2086, 2087, 0 };
short Move_Fell_Through_Messages[] = { 2088, 2089, 0 };
short Record_Sale_Messages[] = { 2090, 2091, 0 };
short Record_Buy_Messages[] = { 2092, 2093, 0 };
short Hang_Up_Boots_Messages[] = { 2094, 2095, 0 };
short Retire_Player_Messages[] = { 2096, 2097, 0 };
short Retire_Manager_Messages[] = { 2098, 2099, 0 };
short Transfer_Deadline_In_Week_Messages[] = { 2100, 2101, 0 };
short Transfer_Deadline_Today_Messages[] = { 2102, 2103, 0 };
short Transfer_Deadline_Passed_Messages[] = { 2104, 0 };
short League_Success_Money_Messages[] = { 2105, 2106, 0 };
short Congratulations_On_Champions_Messages[] = { 2107, 0 };
short Congratulations_On_League_Win_Messages[] = { 2108, 0 };
short Congratulations_On_Promotion_Messages[] = { 2109, 0 };
short Congratulations_Playoff_Win_Messages[] = { 2110, 0 };
short Congratulations_Making_Playoffs_Messages[] = { 2111, 0 };
short Relegation_Messages[] = { 2112, 0 };
short Injury_Messages[] = { 2113, 2114, 0 };
short Sickness_Messages[] = { 2115, 0 };
short Sickness_Spreading_Messages[] = { 2116, 0 };
short International_Call_Up_Messages[] = { 2117, 0 };
short International_Captain_Messages[] = { 2118, 0 };
short New_Manager_Messages[] = { 2119, 2120, 0 };
short Resigned_Manager_Messages[] = { 2121, 2122, 0 };
short Sacked_Manager_Messages[] = { 2123, 2124, 0 };
short Resigned_Underfire_Manager_Messages[] = { 2125, 2126, 0 };
short Underfire_Manager_Messages[] = { 2127, 2128, 0 };
short Player_Manager_Messages[] = { 2129, 2130, 0 };
short Caretaker_Manager_Messages[] = { 2131, 2132, 0 };
short Stole_Manager_Messages[] = { 2133, 2134, 0 };
short AWOL_Return_Messages[] = { 2135, 0 };
short Injury_Return_Messages[] = { 2136, 2137, 0 };
short Sickness_Return_Messages[] = { 2138, 2139, 0 };
short Withdraw_Bid_Messages[] = { 2140, 0 };
short Bypassed_Bid_Messages[] = { 2141, 0 };
short Cup1_Winner_Messages[] = { 2142, 0 };
short Cup2_Winner_Messages[] = { 2143, 0 };
short Cup3_Winner_Messages[] = { 2144, 0 };
short Cup4_Winner_Messages[] = { 2145, 0 };
short Cup5_Winner_Messages[] = { 2146, 0 };
short Cup6_Winner_Messages[] = { 2147, 0 };
short Cup7_Winner_Messages[] = { 2148, 0 };
short Shield_Winner_Messages[] = { 2149, 0 };
short Manager_Year_Messages[] = { 2150, 0 };
short Player_Year_Messages[] = { 2151, 0 };
short Young_Player_Year_Messages[] = { 2152, 0 };
short Golden_Boot_Messages[] = { 2153, 0 };
short Loan_Called_Off_Messages[] = { 2154, 0 };
short Ban_Start_Messages[] = { 2155, 2156, 0 };
short Ban_End_Messages[] = { 2157, 2158, 0 };
short Disenchanted_Messages[] = { 2159, 2160, 0 };
short Left_Out_Messages[] = { 2161, 2162, 0 };
short Relishing_Messages[] = { 2163, 2164, 0 };
short Manager_Gelling_Messages[] = { 2165, 2166, 0 };
short Captain_Gelling_Messages[] = { 2167, 2168, 0 };
short Player_Gelling_Messages[] = { 2169, 2170, 0 };
short Lonely_Messages[] = { 2171, 2172, 0 };
short Settling_Messages[] = { 2173, 2174, 0 };
short Manager_Dislikes_Messages[] = { 2175, 2176, 0 };
short Captain_Dislikes_Messages[] = { 2177, 2178, 0 };
short Player_Dislikes_Messages[] = { 2179, 2180, 0 };
short Cumulative_Ban_Messages[] = { 2181, 2182, 0 };
short Two_Yellow_Ban_Messages[] = { 2183, 2184, 0 };
short Red_Card_Ban_Messages[] = { 2185, 2186, 0 };
short Refuse_Req_Messages[] = { 2187, 2188, 0 };
short Tx_Listed_Messages[] = { 2189, 2190, 0 };
short Relegation_Release_Messages[] = { 2191, 2192, 0 };
short New_Youth_Messages[] = { 2193, 2194, 2195, 0 };
short Loan_Return_Messages[] = { 2196, 0 };
short League_Debut_Messages[] = { 2197, 2198, 0 };
short Sponsorship_Messages[] = { 2199, 2200, 2201, 0 };
short Manager_Month_Messages[] = { 2202, 2203, 0 };
short VeryBadForm_NoRespect_Messages[] = { 2204, 2205, 0 };
short BadForm_NoRespect_Messages[] = { 2206, 2207, 0 };
short PoorForm_NoRespect_Messages[] = { 2208, 2209, 0 };
short GoodForm_NoRespect_Messages[] = { 2210, 2211, 0 };
short WonderfulForm_NoRespect_Messages[] = { 2212, 2213, 0 };
short IncredibleForm_NoRespect_Messages[] = { 2214, 2215, 0 };
short VeryBadForm_OkRespect_Messages[] = { 2216, 2217, 0 };
short BadForm_OkRespect_Messages[] = { 2218, 2219, 0 };
short PoorForm_OkRespect_Messages[] = { 2220, 2221, 0 };
short GoodForm_OkRespect_Messages[] = { 2222, 2223, 0 };
short WonderfulForm_OkRespect_Messages[] = { 2224, 2225, 0 };
short IncredibleForm_OkRespect_Messages[] = { 2226, 2227, 0 };
short VeryBadForm_MuchRespect_Messages[] = { 2228, 2229, 0 };
short BadForm_MuchRespect_Messages[] = { 2230, 2231, 0 };
short PoorForm_MuchRespect_Messages[] = { 2232, 2233, 0 };
short GoodForm_MuchRespect_Messages[] = { 2234, 2235, 0 };
short WonderfulForm_MuchRespect_Messages[] = { 2236, 2237, 0 };
short IncredibleForm_MuchRespect_Messages[] = { 2238, 2239, 0 };
short TeamSpirit_Messages[] = { 2240, 2241, 0 };
short DrawFinal_Messages[] = { 2242, 0 };
short HomeDraw_Messages[] = { 2243, 0 };
short AwayDraw_Messages[] = { 2244, 0 };
short HeavyHomeDefeat_Messages[] = { 2245, 2246, 0 };
short DisappointingHomeDefeat_Messages[] = { 2247, 2248, 0 };
short BigHomeWin_Messages[] = { 2249, 2250, 0 };
short GoodHomeWin_Messages[] = { 2251, 2252, 0 };
short GoodHomeForm_Messages[] = { 2253, 2254, 2255, 0 };
short BadHomeForm_Messages[] = { 2256, 2257, 0 };
short HeavyAwayDefeat_Messages[] = { 2258, 2259, 0 };
short DisappointingAwayDefeat_Messages[] = { 2260, 2261, 0 };
short BigAwayWin_Messages[] = { 2262, 2263, 0 };
short GoodAwayWin_Messages[] = { 2264, 2265, 0 };
short GoodAwayForm_Messages[] = { 2266, 2267, 0 };
short BadAwayForm_Messages[] = { 2268, 2269, 0 };
short LocalGame_Messages[] = { 2270, 2271, 2272, 0 };
short CupWin_Messages[] = { 2273, 2274, 2275, 2276, 0 };
short CriticalFinance_Messages[] = { 2277, 2278, 0 };
short BurntOutPlayer_Messages[] = { 2279, 2280, 0 };
short EmployeeLeft_Messages[] = { 2281, 0 };
short RaveReport_Messages[] = { 2282, 2283, 0 };
short ContractRenewed_Messages[] = { 2284, 2285, 0 };
short ContractNew_Messages[] = { 2286, 2287, 0 };
short ContractExpired_Messages[] = { 2288, 0 };
short ContractFailed_Messages[] = { 2289, 2290, 0 };
short TransferListTrouble_Messages[] = { 2291, 2292, 0 };
short Reschedule_Messages[] = { 2293, 0 };
short TrainingImprovement_Messages[] = { 2294, 2295, 2296, 0 };
short TrainingInjury_Messages[] = { 2297, 2298, 0 };
short StoleHuman_Messages[] = { 2299, 2300, 0 };
short Extended_Player_Offer_Contract_Messages[] = { 2301, 0 };
short Extended_Player_Accept_Contract_Messages[] = { 2302, 0 };
short Unsettled_By_Transfer_Speculation_Messages[] = { 2303, 2304, 0 };
short European_Ban_Messages[] = { 2305, 0 };
short Not_For_Sale_Messages[] = { 2306, 2307, 0 };
short Sell_On_Clause_Messages[] = { 2308, 0 };
short Board_Withdraw_Cash_Messages[] = { 2309, 0 };
short Bidding_As_Well_Messages[] = { 1268, 0 };
short Bosman_Left_Messages[] = { 1269, 0 };
short Seats_Added_Messages[] = { 1270, 0 };
short New_East_Stand_Messages[] = { 1271, 0 };
short New_Wast_Stand_Messages[] = { 1272, 0 };
short New_Nast_Stand_Messages[] = { 1273, 0 };
short New_Sast_Stand_Messages[] = { 1274, 0 };
short Retraining_Complete_Messages[] = { 1275, 0 };
short Gauranteed_Place_Messages[] = { 1276, 0 };
short Not_Picked_Messages[] = { 1277, 0 };
short Not_Starting_Messages[] = { 1278, 0 };
short Highest_Earner_Messages[] = { 1279, 0 };
short Forced_Sale_Messages[] = { 1280, 0 };
short Passed_Fitness_Test_Messages[] = { 1281, 0 };
short Failed_Fitness_Test_Messages[] = { 1282, 0 };
short First_Warning_Messages[] = { 1144, 0 };
short Second_Warning_Messages[] = { 1156, 0 };
short Third_Warning_Messages[] = { 1157, 0 };
short Agent_Found_Messages[] = { 1159, 0 };
short Agent_LR_Messages[] = { 1234, 1235, 0 };
short Agent_L_Messages[] = { 1232, 1233, 0 };
short Agent_R_Messages[] = { 1236, 1237, 0 };
short Agent_C_Messages[] = { 1212, 1231, 0 };
short Not_Responding_To_Training_Messages[] = { 1577, 0 };
short Getting_Bored_With_Trng_Messages[] = { 1576, 0 };
short Gone_To_Assault_Course_Messages[] = { 1243, 0 };
short Gone_On_Leisure_Break_Messages[] = { 1241, 0 };
short AWOL_From_Assault_Course_Messages[] = { 1230, 0 };
short Returned_From_Assault_Course_Messages[] = { 1244, 0 };
short Returned_From_Leisure_Break_Messages[] = { 1242, 0 };
short Leisure_Break_1plr_Incident_Messages[] = { 1238, 0 };
short Leisure_Break_2plr_Incident_Messages[] = { 1239, 0 };
short Leisure_Break_Major_Incident_Messages[] = { 1240, 0 };
short AWOL_From_Fans_Forum_Messages[] = { 1231, 0 };
short No_Plr_At_Fans_Forum_Messages[] = { 1232, 0 };
short Request_For_Fans_Forum_Messages[] = { 2318, 0 };
short Replacement_For_Fans_Forum_Messages[] = { 1233, 0 };
short Coach_Contract_Expires_Soon_Messages[] = { 1578, 0 };
short Coach_Has_Left_Messages[] = { 1579, 0 };
short Leisure_Break_Cancelled_Messages[] = { 1236, 0 };
short Assault_Course_Cancelled_Messages[] = { 1237, 0 };
short Not_Happy_Coaching_Kids_Messages[] = { 1235, 0 };
short Coach_Has_Retired_Messages[] = { 1581, 0 };
short Psycho_Improved_Attitude_Messages[] = { 2337, 2338, 0 };
short Young_Support_Growing_Messages[] = { 2339, 2340, 0 };
short Coach_Upgraded_Messages[] = { 1583, 0 };
short Concern_About_Players_Attitude_Message[] = { 1584, 1453, 1454, 0 };
short Withdrawn_From_Yoga_Message[] = { 2368, 0 };
short Withdrawn_From_Coaching_Kids_Message[] = { 2369, 0 };
short TeamTrng_Players_Fatigued_Message[] = { 1617, 0 };
short TeamTrng_Low_Fitness_Message[] = { 1731, 0 };
short TeamTrng_Poor_Tactics_Message[] = { 1859, 0 };
short TeamTrng_Poor_Corners_Message[] = { 2418, 0 };
short TeamTrng_Poor_Freekicks_Message[] = { 2460, 0 };
short TeamTrng_Poor_Teamwork_Message[] = { 2461, 0 };
short TeamTrng_Too_Much_Skills_Trng_Message[] = { 2462, 0 };
short TeamTrng_Well_Balanced_Message[] = { 2463, 0 };
short TeamTrng_Slightly_Overworked_Message[] = { 2464, 0 };
short TeamTrng_Very_Overworked_Message[] = { 2465, 0 };
short TeamTrng_Too_Little_Training_Message[] = { 2466, 0 };
short Scouting_EndedScouting[] = { 649, 0 };
short *Messages[] = {
    Signing_Messages, Bidding_Messages, Bidding_Free_Messages, Bidding_Loan_Messages, Loan_Signing_Messages,
    Free_Signing_Messages, TxReqGranted_Messages, GrudginglyTxReqGranted_Messages, Managerout_Crisis_Club_Messages,
    Board_Inject_Cash_Messages, Match_Postponed_Messages, Record_Crowd_Messages, Record_Win_Messages,
    Record_Defeat_Messages, Withdraw_Request_Messages, Player_Request_Messages, Player_Awol_Messages,
    Player_Fight_Messages, Player_Brawl_Messages, Player_Bustup_Messages, Player_Arguement_Messages,
    Bad_Career_Move_Messages, Bad_Career_Move_Free_Messages, No_Move_Messages, No_Move_Free_Messages,
    Move_Fell_Through_Messages, Record_Sale_Messages, Record_Buy_Messages, Hang_Up_Boots_Messages,
    Retire_Player_Messages, Retire_Manager_Messages, Injury_Messages, Sickness_Messages,
    Sickness_Spreading_Messages, No_Move_Loan_Messages, Bad_Career_Move_Loan_Messages,
    Transfer_Deadline_In_Week_Messages, Transfer_Deadline_Today_Messages, Transfer_Deadline_Passed_Messages,
    League_Success_Money_Messages, Congratulations_On_Champions_Messages, Congratulations_On_League_Win_Messages,
    Congratulations_On_Promotion_Messages, Congratulations_Playoff_Win_Messages,
    Congratulations_Making_Playoffs_Messages, Relegation_Messages, International_Call_Up_Messages,
    International_Captain_Messages, New_Manager_Messages, Resigned_Manager_Messages, Sacked_Manager_Messages,
    Resigned_Underfire_Manager_Messages, Underfire_Manager_Messages, Player_Manager_Messages,
    Caretaker_Manager_Messages, Stole_Manager_Messages, AWOL_Return_Messages, Injury_Return_Messages,
    Sickness_Return_Messages, Withdraw_Bid_Messages, Bypassed_Bid_Messages, Cup1_Winner_Messages,
    Cup2_Winner_Messages, Cup3_Winner_Messages, Cup4_Winner_Messages, Cup5_Winner_Messages, Cup6_Winner_Messages,
    Cup7_Winner_Messages, Shield_Winner_Messages, Manager_Year_Messages, Player_Year_Messages,
    Young_Player_Year_Messages, Golden_Boot_Messages, Job_Noway_Messages, Job_Yes_Messages,
    Job_Please_Dont_Join_Messages, Loan_Called_Off_Messages, Ban_Start_Messages, Ban_End_Messages,
    Disenchanted_Messages, Left_Out_Messages, Relishing_Messages, Manager_Gelling_Messages,
    Captain_Gelling_Messages, Player_Gelling_Messages, Lonely_Messages, Settling_Messages,
    Manager_Dislikes_Messages, Captain_Dislikes_Messages, Player_Dislikes_Messages, Cumulative_Ban_Messages,
    Two_Yellow_Ban_Messages, Red_Card_Ban_Messages, Refuse_Req_Messages, Tx_Listed_Messages,
    Relegation_Release_Messages, New_Youth_Messages, Loan_Return_Messages, League_Debut_Messages,
    Manager_Month_Messages, Sponsorship_Messages, VeryBadForm_NoRespect_Messages, VeryBadForm_OkRespect_Messages,
    VeryBadForm_MuchRespect_Messages, BadForm_NoRespect_Messages, BadForm_OkRespect_Messages,
    BadForm_MuchRespect_Messages, PoorForm_NoRespect_Messages, PoorForm_OkRespect_Messages,
    PoorForm_MuchRespect_Messages, GoodForm_NoRespect_Messages, GoodForm_OkRespect_Messages,
    GoodForm_MuchRespect_Messages, WonderfulForm_NoRespect_Messages, WonderfulForm_OkRespect_Messages,
    WonderfulForm_MuchRespect_Messages, IncredibleForm_NoRespect_Messages, IncredibleForm_OkRespect_Messages,
    IncredibleForm_MuchRespect_Messages, TeamSpirit_Messages, DrawFinal_Messages, HomeDraw_Messages,
    AwayDraw_Messages, HeavyHomeDefeat_Messages, DisappointingHomeDefeat_Messages, BigHomeWin_Messages,
    GoodHomeWin_Messages, GoodHomeForm_Messages, BadHomeForm_Messages, HeavyAwayDefeat_Messages,
    DisappointingAwayDefeat_Messages, BigAwayWin_Messages, GoodAwayWin_Messages, GoodAwayForm_Messages,
    BadAwayForm_Messages, LocalGame_Messages, CupWin_Messages, CriticalFinance_Messages, BurntOutPlayer_Messages,
    EmployeeLeft_Messages, RaveReport_Messages, ContractRenewed_Messages, ContractNew_Messages,
    ContractExpired_Messages, ContractFailed_Messages, TransferListTrouble_Messages, Reschedule_Messages,
    TrainingImprovement_Messages, TrainingInjury_Messages, StoleHuman_Messages,
    Extended_Player_Offer_Contract_Messages, Extended_Player_Accept_Contract_Messages,
    Unsettled_By_Transfer_Speculation_Messages, European_Ban_Messages, Not_For_Sale_Messages,
    Sell_On_Clause_Messages, Bidding_As_Well_Messages, Bosman_Left_Messages, Seats_Added_Messages,
    New_East_Stand_Messages, New_Wast_Stand_Messages, New_Nast_Stand_Messages, New_Sast_Stand_Messages,
    Retraining_Complete_Messages, Gauranteed_Place_Messages, Not_Picked_Messages, Not_Starting_Messages,
    Highest_Earner_Messages, Forced_Sale_Messages, Passed_Fitness_Test_Messages, Failed_Fitness_Test_Messages,
    Board_Withdraw_Cash_Messages, First_Warning_Messages, Second_Warning_Messages, Third_Warning_Messages,
    Agent_Found_Messages, Agent_LR_Messages, Agent_L_Messages, Agent_R_Messages, Agent_C_Messages,
    Not_Responding_To_Training_Messages, Getting_Bored_With_Trng_Messages, Gone_To_Assault_Course_Messages,
    Gone_On_Leisure_Break_Messages, AWOL_From_Assault_Course_Messages, Returned_From_Assault_Course_Messages,
    Returned_From_Leisure_Break_Messages, Leisure_Break_1plr_Incident_Messages,
    Leisure_Break_2plr_Incident_Messages, Leisure_Break_Major_Incident_Messages, AWOL_From_Fans_Forum_Messages,
    No_Plr_At_Fans_Forum_Messages, Request_For_Fans_Forum_Messages, Replacement_For_Fans_Forum_Messages,
    Coach_Contract_Expires_Soon_Messages, Coach_Has_Left_Messages, Leisure_Break_Cancelled_Messages,
    Assault_Course_Cancelled_Messages, Not_Happy_Coaching_Kids_Messages, Coach_Has_Retired_Messages,
    Psycho_Improved_Attitude_Messages, Young_Support_Growing_Messages, Coach_Upgraded_Messages,
    Concern_About_Players_Attitude_Message, Withdrawn_From_Yoga_Message, Withdrawn_From_Coaching_Kids_Message,
    TeamTrng_Players_Fatigued_Message, TeamTrng_Low_Fitness_Message, TeamTrng_Poor_Tactics_Message,
    TeamTrng_Poor_Corners_Message, TeamTrng_Poor_Freekicks_Message, TeamTrng_Poor_Teamwork_Message,
    TeamTrng_Too_Much_Skills_Trng_Message, TeamTrng_Well_Balanced_Message, TeamTrng_Slightly_Overworked_Message,
    TeamTrng_Very_Overworked_Message, TeamTrng_Too_Little_Training_Message, Scouting_EndedScouting
};
