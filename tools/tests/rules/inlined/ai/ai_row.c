// ai_row.c -- examples for tools/rules.c: inline functions of a .c file that the debug info doesn't name. inlines.csv and header_lines.csv next to this folder
// stand for the tables of config/: which lines of the original they are on, and how much of those lines C can't give. At the end: calls whose result nothing reads

#include "common.h"

/*
================
RowShown

Allowed: a name of ours, and the original has such instructions on its lines
================
*/
static inline void RowShown(float *pRow, float *pSize)    // our name
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18
}

/*
================
RowInvented

Not in the table: the original has no such function
================
*/
static inline void RowInvented(float *pRow, float *pSize)    // our name    //! R7
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18 match
}

/*
================
RowNotNoted

In the table, but it doesn't say whose name it is
================
*/
static inline void RowNotNoted(float *pRow, float *pSize)
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18 match
}

/*
================
RowPlain

In the table, but C gives everything on its lines
================
*/
static inline void RowPlain(float *pRow, float *pSize)    // our name
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18 match
}

/*
================
RowOrdinary

The original has such instructions, but this one is another that C can give
================
*/
static inline void RowOrdinary(int *pRow)    // our name
{
    __asm__ __volatile__("addiu %0, %0, 1" : "=r"(*pRow) : "0"(*pRow));    //! R18 match
}

/*
================
RowNotInline

In the table, but not an inline function: the debug info would name it
================
*/
static void RowNotInline(float *pRow, float *pSize)    // our name    //! R7
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18 match
}

/*
================
RowGlobal

The same without static
================
*/
inline void RowGlobal(float *pRow, float *pSize)    // our name    //! R7
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18 match
}

/*
================
RowElsewhere

The table has it in another file
================
*/
static inline void RowElsewhere(float *pRow, float *pSize)    // our name    //! R7
{
    __asm__ __volatile__("lqc2 vf1, 0(%0)\n sqc2 vf1, 0(%1)" : : "r"(pRow), "r"(pSize));    //! R18 match
}

/*
================
RowLength

Only works something out: a call whose result nothing reads leaves no code
================
*/
static inline float RowLength(float *pRow)    // our name    //! R7
{
    float sum = pRow[0] * pRow[0];
    int i;

    for (i = 1; i < 3; i++) {
        sum += pRow[i] * pRow[i];
    }
    return sqrtf(sum);
}

/*
================
RowLonger

The same through another one
================
*/
static inline int RowLonger(float *pRow, float *pOther)    // our name    //! R7
{
    return RowLength(pRow) > (float) (RowLength(pOther));
}

/*
================
RowGrow

Changes what it is given
================
*/
static inline float RowGrow(float *pRow)    // our name    //! R7
{
    pRow[0] += 1.0f;
    return pRow[0];
}

/*
================
RowUse
================
*/
static void RowUse(float *pRow, float *pOther)    //! R7
{
    RowLength(pRow);    //! R17 match
    RowLonger(pRow, pOther + 3);    //! R17 match
    RowLength(&pRow[(int) RowGrow(pOther)]);
    RowGrow(pRow);
    pRow[0] = RowLength(pOther);
}
