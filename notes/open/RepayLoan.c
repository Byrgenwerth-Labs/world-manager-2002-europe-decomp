// RepayLoan (funcs.c, 180 bytes): 23 of 45 instructions differ, all but one by the register alone
//
// OPEN: the original has the address of Finance in two registers: in s2 for the test, for LoanMonths and for the two sums at the end, and in s0, a
// copy of it (10AF78), for all between them. This compiler makes such a copy when the block behind the test once began with another branch. With
// `if (Finance.LoanOutstanding != 0) { tot = Finance.LoanTaken / Finance.LoanMonths; } else { tot = 0; }` in place of the line with the division
// one instruction is left (10AF84 loads LoanTaken through s0, ours through s2), whatever stands behind the `else`. The source has room: the test is
// on line 6534, the division on line 6553, and the lines 6529 and 6530 in front of the test have no code. About 230 versions were tried: tests of
// the other members in front of the division and in front of the first test, empty or with the division in both arms, dead assignments of each
// member to tot, a division in two steps, an early return.
/*
================
RepayLoan

Takes the month's part of the loan from the balance of the player's own club, and tells him when it was the last one
================
*/
void RepayLoan(void)
{
    long tot;

    if (Finance.LoanOutstanding) {
        tot = Finance.LoanTaken / Finance.LoanMonths;
        Finance.LoanOutstanding -= tot;
        Finance.RepaymentMonthsLeft--;
        ChangeBalance(PMW_FindHumanTeam(), -tot);
        if (Finance.RepaymentMonthsLeft == 0) {
            DoMessageBox(GetTextAddr(1284), 0);
        }
        Finance.Cum_LoanRepayment += tot;
        Finance.LoanRepayment += tot;
    }
}
