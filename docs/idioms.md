# What GCC makes of C, and how to read it back

For writing and repairing functions: which C gives which instructions.

**The first section comes from World Challenge, the sister game with the same compiler, options and source tree;** its examples are functions of that game, and many of them are in this one, too. The second one has what this game added. The others come from other games: they tell how to read the code, not what may stand in `src/`. AGENTS.md has this game's rules.

## From World Challenge, the sister game (SN's 2.9-991111b, -O2 -G0)

Each with a function that shows it.

### Conditions and results

- **`if (bad) { ...; return a; } return b;` against `if (good) { return b; } ...; return a;`:** the same code but for one instruction. When the original loads the upper half of an address twice, once behind a
  jump and once again in front of the code that needs it, the test for the bad case came first (GetTextAddr).
- **`if (x == 0) { return 0; }` gives `return x`:** the compiler returns the register that it has just tested. `return Btns & 8;` behind `if ((Btns & 8) == 0)` is `return 0;` (Func_GroupCSelectedTeam).
- **`x == 0 ? 0 : f(x)` in a `return`** and two `return` statements differ in where the first value is loaded.

- **`c = a < b ? p : q;`** stores once behind the two arms, `if` and `else` store twice (ActOnDDMInternal).
- **`x = x + 20 < 0 ? 0 : x + 20 > 100 ? 100 : x + 20;`** compares again and again, and `x` is set once: a macro around an expression with the variable itself (DoButton, LIMIT_PERCENT).
- **The comparisons of a `switch`** come from its groups of labels. Two groups with the same body, each with its own `break`, aren't one group (GetVarsFromMI, `case 66:`).

- **The same statements in both arms of an `if`,** which the compiler has put together: two different values go into one test, or an address is kept over the place where the two ways meet. Written once behind the `if`, or with a flag, other
  registers come out (ProcessFixtureList_WC, 23 of 157 instructions).
- **`if (x) { ... } else { break; }` at the top of a loop** isn't `if (!x) { break; }` with the rest behind it: with the second the compiler puts a copy of the test in front of the loop (CreateCupFixtures, 71 of 97).
- **`if (f(x) > y)` and `if (y < f(x))`** differ in where the address of `y` is worked out: behind the call when the call stands first (ProcessFixtureList_WCQ, 87 of 167).
- **`if (found) { ...; break; }`** and a flag that is tested behind the loop differ in what is kept around the calls (SetupFixtureList, 183 of 283).

- **`else if (a) { x = 1; } else if (b) { x = 1; }`** and `else if (a || b)` can exchange two saved registers in the whole function (Init_M_MN27).
- **`j function` at the end, or `jal function` and the end of the function behind it:** the compiler jumps only when nothing else of the function follows. An early `return;` for the opposite condition gives `jal`, one `if` around the last statements gives `j` (clearing, OM9CheckCards).

### Loops

- **A search loop that begins with what is known already:** `for (j = 0; j < 12; j++) { x = Table[11 - j]; if (x != NONE) { break; } }` behind `x = Table[11]; if (x == NONE)`. The compiler leaves out the first round, which only repeats what it knows, and
  the count stands in front of the load. It isn't `do { } while` (Init_G_MN1, Init_M_MN27, Init_A_MN0).
- **A counter that is raised on a line of its own:** a `for` without its third part, or a second counter (WCQ_CreateFixtureListEuro, Init_A_MN0).
- **A jump from behind a message back to the call that failed,** and no address of the later texts in a register: a label and `goto`. Every kind of loop keeps those addresses (FirstInitMachine, 52 of 82).
- **A loop that counts down with `addiu -1` and `bgez`** though its counter is a `short`: `for (i = 0; i < N; i++)` that the compiler has turned round (VR_Init, 59 of 270).
- **A loop that is entered by a jump to its test, with the test worked out again on each way there:** its condition has a part in front that is always false, such as `while (isPaused || (...))` with a local
  that nothing sets (readMpeg, 38 of 153).
- **`p = &Table[i];` inside a loop** though `i` never changes: the address stands on the loop's own line (FindClosestToGrid, 52 of 89 with it in front).

### Variables and addresses

- **A global that is copied to a local** has its address on the source line of the copy, and the value is used from the local later. The records don't have such locals (FakeBallMove, 63 of 349).
- **An address that is worked out on a line of its own and used only much later:** a statement read it there, and nobody uses the result (NearestOrdering).
- **A constant in a register, multiplied with `mult`,** where the compiler would shift: a local with a start value that never changes. No register was free for it, so it has no record and each use loads the number (PredictMatch, `Chances`, 37 of 250).
- **Two values loaded one behind the other in front of two stores** went into locals first (UpdateCup, 39 of 354).
- **Only places on the stack differ:** the original has statements more that leave no code. The ordinary form is a counter that is set and raised where the listing shows numbers: `Teams[Counter][0] = 171; ...; Counter++;` (SetUpTheWorldCupFromQualifiers,
  44 of 488). The gaps in the line numbers show where they stood.
- **`Pot[PotIndex][i]` inside `if (PotIndex == 4)`** reads as `Pot[4][i]` in the listing. With the number itself the compiler makes a second address (WCQ_SortTeamsEuro, 78 of 265).
- **`static T *const xU = UNCACHED(&x);`** puts the pointer into the constants, and each use is the address itself (DoDot).
- **The address of a table in front of its index,** and a block without a variable around the whole function: `extern long Table[][4];` as the first line of the function, without the first length
  (ReturnSecondShirtColourOrFirstShortColourDependingUponShirtDesign, 6 of 19).
- **A waiting loop that loads its variable on every pass,** with the upper half of the address outside: the variable is `volatile` (DoMessageBox, Abort).
- **A second `x = 0;` that is still there** although `x` is 0 already: another variable was set to 0 in front of the first. The compiler takes the 0 from the register that had it first, so for `x` the
  second one is news (ascii2sjis, 4 of 72).
- **A parameter that gets a saved register and is never loaded:** it was tested in statements that left no code, and the compiler saw that only after it had given out the registers. Conditions with a known
  result and a calculation behind them do that; an empty `if` or an unread local goes too early (CrowdEffect, 16 of 32).
- **Only the order or the registers of static variables' addresses differ:** the compiler's table of addresses is sorted by name, and a static variable of a function is called `name.N`. N rises by 3 with
  each function in front of it, inline ones of the headers included. Compare the numbers with the original's first (SaveDataToCard, 21 of 762).
- **Sums with a constant** stand as in the source: `h - 2 + x` and `x + h - 2` give different code (DrawDDMElement).

- **Only the places of addresses on the stack differ,** or a vector is copied word by word where the original has `lq` and `sq`: Sony's vectors and matrices are aligned to 16 bytes by their types, not by an attribute at each variable (DisplayFlares, 195 of 427).
- **Such places are given out in the order of a table whose size depends on the number of statements,** those that leave no code included. If a few assignments more that nobody reads change the order, statements are missing (PreDisplayPlayer).
- **The address of a global is ready in front of the call whose result it gets:** a conversion stands between the two, such as `volatile sceDmaChan *p = f();` with a function that returns `sceDmaChan *` (InitChannels, 17 of 24).
- **`x[i + 1]` through a pointer,** with `i + 1` worked out once for both the address and the next round: `p = x[0] + (i + 1) * 4;` (InitPolymanDrawing, 3 of 378 with `p = x[i + 1];`).
- **A value tested straight from its table and copied to a local only behind the test** (GetMotionFrames, 103 of 348 with the local set first).

### Numbers

- **`abs(x)`** is `bltzl x,+1; negu x,x`: always the C library's name, never `x < 0 ? -x : x` (FindDistance, bar_top).
- **A `short` that is counted or worked out** is cut with `sll 16; sra 16` where its value is used. `x * 65536 - 0x10000 < 0` in a machine reading is a test of the `short` that was just counted down:
  `Scroll--; if (Scroll < 0)` (Func_ScrollSelectedUp). A loop with a `short` counter counts in steps of 65,536.
- **`x / 2` of a `short`:** `srl` by 31 of the value moved up by 16, an addition, `sra` by 1 (FindDistance).
- **`x / 2` and `x >> 1` of an unsigned number** give the same instructions for the value, but can change the ones around it (LoadSoundDataFileIntoSRAM, 27 of 179).
- **64 bits:** `long` is 64 bits wide. `ld`/`sd` on a global mean `long` (xvball); a `lw` from a `long` is one that was cut to an `int`, for `abs()` for example (bar_top).
- **`x == 3` known from an `if`:** `Table[x][i]` keeps the offset in the load, `Table[3][i]` makes an address of its own.
- **`x = a * b; x += 100;`** gives `sll 16; lui; addu`, `x = a * b + 100;` gives `addiu; sll 16` (NewGenerate).
- **`fptodp`, `dpmul`, `dpadd`, `dptofp`** are the compiler's own functions for `double`: a constant without an `f` in the source (`x * 0.7`). `__muldi3` is the product of two `long`.
- **`x + 0x20000000`** with a constant address is the UNCACHED() macro of include/library.h; `| 0x20000000` on a pointer is written out.

### Calls

- **A constant that is loaded again behind an `if`,** though a register still has it: a label with two jumps to it stood in between, so the condition had two parts, and one of them was certain (player_running_to_help, 13 of 203).
- **A call without a declaration** returns an `int`: its register stays in use behind the call, so the next values go one register further, and a `short` argument isn't cut (Func_Return, SelectWorldControls, activate_corner). An empty block in the records goes with it.
- **Two calls that end two arms,** `if (x) { return f(a, 1); } else { return f(-1, 1); }`, become one call with the argument chosen before (Func_HotspotFunction).
- **`jal exit` with nothing behind it,** not even the end of the function: statements follow the call in the source, and the compiler has dropped them. `exit(0);` as the last statement, or with a `return;`
  behind it, is a jump (`j exit`). Texts that no code reads can show what the statements were (BlockRemoteCalls, 4 of 9).

### What the records tell

- **An empty block** where ours has none has two common reasons. When a call and the test of its result have different source lines, it was a local that lives only in the call's register, so the records lost it:
  `Btns = GetHotspotButtons();` and then `if (Btns & 1)` (Func_TeamAKeeper; the type counts, `short` or `int` instead of `long` changes the code). When everything is on one line, the original mostly called a
  function without a prototype: the compiler then declares it in the block of the call (Init_M_MN0, Init_A_MN13, main). The code is the same with one, so the source has the prototype and not the block.
- **`match -l NAME` after a match:** `structure:` lines say where the recorded lines suggest another form: an early `return` or `continue`, a value that is set before the condition, `else { if`. They are nearly
  always right.
- **Tables behind the functions:** the menus' tables stand at the end of their files. Texts stand in the order in which the file uses them, so a table in the wrong place moves the others.

## From this game

- **The last call is a jump (`j bar`) although the function can end earlier:** every condition down to that call is an early `return;`, the last one too. With `if (zball >= 157) { bar(...); }` at the end and a `return;` further up it is a `jal` (post_checking, 13 of 618).
- **`if (b > a)` and `if (a < b)`** load the two values in another order and can give them other registers (activate_shootout, 3 of 280).
- **A loop with two ways out** that isn't turned round: `for (n = 0; n < 10; n++) { x = f(); if (x >= 0) { ... } else { break; } }`. With `if (x < 0) { break; }` the compiler puts a copy of the test in front of it (ImproveTactics, 14 of 47).
- **The last test of a `while` has the line of its closing brace,** so a line behind the last statement doesn't mean `do { } while` (Display2DScannerTraceLines).
- **A variable with a register in the records that ours lacks** had a start value that nobody reads (TacticSymetry, `player4 = -1`).
- **A constant that is checked as a divisor** (`li v1,100; beql v1,zero; break 7`) with a result that is known already came from a local that had this value: `percent = 100; x = 1000 - (8 * percent) / 100;` (initialise_game, 74 of 726).
- **`a - (b - 9)` and `a + 9 - b`** have the same instructions and other registers in a large function (ball_deflection).
- **`li v,1; movn v,zero,x`** is `won = 0; if (a == 5) { won = 1; }`. The opposite, `won = 1; if (a != 5) { won = 0; }`, is an `sltiu` in one function and gives the variable another place in all three (player_hook_tackle, 60 of 421; player_slide_tackle, 76 of 387; player_dirty_tackle, 130 of 379).
- **`(x & 3) == 0` and `x % 4 == 0`** are the same for a local, but a global `short` is loaded again for `% 4` when the test stands behind an `||` (player_slide_tackle, 129 of 387).
- **Half of a `char` member, used in a test and again in the statement under it,** is cut to a `char` a second time when the result goes to a `short`; a `short` local for the half avoids it (player_jumping_chest, 15 of 227). With an `int` local the code is the same, but then our records list a variable that the original's don't have: a local that only holds a value that the compiler has already leaves no record.
- **A plain number moves to the other operand:** `MoveX * 1000 * (Pace + 500) / 600` works out `(Pace + 500) * 1000` first, and `x > YARD_SCALE * 18 + (100 - y)` works out `YARD_SCALE * 18 + 100` in front of the loop, which `... + 100 - y` doesn't (Movement; CheckForCross, 89 of 329).
- **`li v,1; movn` or `sll; sra` of a register that holds 1** is a flag that is counted up, `found++`, not `found = 1` (CheckForPass, 105 of 299; CheckForShot).
- **A loop whose steady values are loaded in every round, with other code at its start,** has a test of the flag that ends it, with statements under it, as its last statement: `while (done == 0) { ...; if (done) { x = a; } }`. With the statements behind the loop the compiler moves the loads out (PredictBounce, 209 of 247).
- **The address of one element stays in a register through all branches,** and some lines work it out anew: a pointer that the records have lost, and those lines used the array (DribbleToPoint, `item`, 770 of 1,626).
- **One local for two purposes** is common here. When a register pair is exchanged in a whole function, look for a value in the wrong recorded local (DribbleToPoint, `def_dribble = 3 - dribble_type`, 63 of 1,550; HeadingDecisions, the other way round: the team mate isn't `loop`, 126 of 666).
- **Two values stay in the registers of their parameters, and two `return`s aren't made into one conditional move:** the parameter is named once more behind the last test, in a statement that leaves no code (check_proximity, 24 of 37).
- **`x * 2` where the neighbours have `x * 50 / 33`:** it was `x * 50 / 25`, which the compiler shortens (keeper_jump).
- **A message that no code uses:** the compiler has dropped it with its test, whose result it knew. Look for a value that is known at that place: `billions = temp; temp -= billions; ... if (temp > 0) { printf(...); }` (Price2Str). The lines without code show how many statements it were.
- **A result that is cut to a `short` behind the call** though the function returns one: no declaration was in sight (GetStatMutate).
- **The last call is a `jal` although nothing follows it:** a statement stood behind it whose value nobody reads. Look for a finished function with the same message: SetInjuryFlag has `Value = 1;` there, and so had SetClause3 (9 of 26).
- **A parameter is kept over a call and nothing uses it,** or two registers are exchanged as if a variable had one use more: a test stood there with another test under it, and nothing came of either. One test alone goes too early and changes nothing (SetConfidence, 8 of 12; StoreFixture, 11 of 71).
- **`sll 16; sra 16` of a value that is cut already, on a line of its own:** an addition whose second number is a local that never changes and is 0 (GetPersonalityStat, 4 of 118). `+= 0`, `* 1` and casts leave nothing.
- **`li v1,3; beqz v1`,** a test whether a number is 0: the bound of a loop is `size - 1`, and `size` is a local that never changes (SetUpFinalists, 195 of 348 with the number itself).
- **A number behind a call goes into the second register** (`li v1,11` where the neighbours have `li v0,12`): the function called before had no declaration (StartFixtures, 4 of 63).
- **`Age * 52 * Time` and `Age * (Time * 52)`,** `x + x` or `x << 1` and `x * 2`, `a + 1 + b` and `a + (b + 1)`: the same instructions with other registers or in another order (CalculatePhysicalCurve, 24 of 38; GetPhysicalStatPotential; PlayerSickness).
- **`(a - 1) * b` and `a * b - b`:** the second has a multiplication with three registers, the first `mult; mflo` (AdvanceDays, 4 of 321).
- **`x = rand() % n` in a `short` and used as an index** isn't cut again, for the compiler knows that the remainder is small (DecidePlayOffs); with `% 8` it is (DecideFinals).
- **A variable that is 0 by its last statement is tested all the same:** it was set in a loop in front, `for (club = 0; club < 250; club++) { index = 0; }`. Set in front of that loop, the compiler knows the value (DecisionOrder, 5 of 26).
- **`x = 0; if (a < b) { x = 1; }` in a loop without a condition,** `while (1) { ...; if (x == 0 || n > 249) { break; } }`, keeps `x` as a value of its own. With `x = a >= b ? 0 : 1` or a test at the end of the loop the compiler shortens it (SetupPersonalityStats, 13 to 47 of 46).
- **`sll 16; sra 16` behind a division by a constant** though the number was a `short`: three statements, `temp = x; temp *= 63; temp /= 100;`. With `temp = x * 63; temp /= 100;` the compiler knows that the result fits (BuildPlayerStructures, 4 of 374).
- **The same last tests in both arms of an `if`,** once in the code: written once behind the arms, two variables change places, one in a register and one on the stack (DummyOfferContract, 65 of 361).
- **`table[a][6][i]` whose 6 is added to the index,** not to the address: a local with the value 6 (PickSide, 6 of 145).
- **`litodp` or `__floatdidf`:** an `int` or a `long` that becomes a `double`. A number worked out in an expression of `short` and `int` must not go through a `long` first (FindRealValuationByCalculation).
- **`li v,-6; mult`:** the weight is negative in the source, `sum += x * -6;` and also `sum += x * -1;`. With `sum -= x * 6;` 237 of 280 instructions differ (CalcGamePerformance).
- **A comparison whose result nothing uses, though its first value is kept over the next call:** a counter stood under it, `found++;`, that nobody reads. With `found = 1;` or an empty `if` the comparison goes too early (DoWaynesMessageBox, 40 of 106).
- **A local that has `$v0` in the records and none in ours:** the order of the tests. `if (x > 0) { if (x < 8) ... }` loses it, `if (x <= 0) { return a; } if (x < 8) { return a; } return a;` keeps it (PMW_GetMenuPlayerTextColour).
- **`mult zero,a,b; mflo` in front of `__divdi3`** is a product of two `int` that becomes a `long` afterwards: `(long) (x * 95) / y` for a `short` x. `(long) x * 95` is made of shifts (Football_GetPlayerQuickMatchRecord, 9 of 49).
- **A place that moves on without being cut to a `short`,** `addiu s1,s1,10` behind a jump over it: `x + n * 10` with `n++;` in that branch, not `x += 10;` (PM_DrawLCR_Special, 58 of 92).
- **`if (a && b) { return TRUE; } return FALSE;` and `return a && b;`** use other registers for the 0 (Football_IsPlayerOnBench, 9 of 19).
- **`*out = '$';` behind `if (*in == '$')`** stores the value that was compared, `*out = *in;` loads it again (BuildMessage, 7 of 166).
- **`lh` of a parameter on the stack that the records call an `int`:** it is a `short` in the source (PM_DoShadedFill; `PARAMETER_TYPES` in tools/extract.py).
- **A number that a call hands over without cutting it to the function's `short`:** the records tell which declaration was in sight. With an empty block more than the locals need there was none; without it there was one with empty parentheses, or with an `int` (GetTextAddr, 4 of 66).
- **A counter that isn't cut to a `short`, next to an `i` that stays in its register:** a second counter, `a[i + j] = b[j]` with `short j`, whose name the records have lost (AddSetOfHotspotsToList; with `i` alone 57 of 70 differ).
- **A local on a line of its own that the records don't have:** a value that is handed over at once, `text = *(char **) p; f(text);`. A pointer to it, `text_ptr = p; f(*text_ptr);`, gives the same instructions and stays in the records (DoNonMenuSysButtonText).
- **`T[i][0]` and `T[i][1]` with an address each,** one index first and one table first, although the compiler could use the first again: `extern short T[][2];` inside the function (Func_GoTo, 20 of 135).
- **A bound of a loop in a register, `slt` instead of `slti`,** with a plain number in it: a product of a variable and a number, `i < seconds * 50`. `i < 250` and a variable that is 250 give `slti` (PsychoticCowsUnderABloodRedSky, 23 of 130).
- **An address in a loop that starts from the register of an inner struct,** `s2 = s5 + 944` where the member is reached from the outer pointer everywhere else (`s4 + 3256`): the source had a pointer to the inner struct, set in front of the loop. The records don't have it when the compiler could replace it by an address that it had already (PlayMatch, 47 of 428).
- **`li` of a constant in front of each use, in different registers,** where one would do: variables that got their number in the declaration and never another one, `short subs = 5; short subs_allowed = 5;`. No register was left for them (SetupMatch, 20 of 395). An index that is 0 and is multiplied all the same is the same case.
- **`move a0,zero; movn s0,v1,a0`:** `if (flag) { x = 1000; }` with a flag that is never anything but 0 (PlayDay, 13 of 459).
- **A parameter in a register and the loop counter on the stack** or the other way round, all else equal: the loop uses one of them once more or less than ours. A test whose two arms are the same leaves nothing else behind (AssessPostMatch, 261 of 891). To find out which, hand the variable to any call in the loop and look whether the rest falls into place.
- **`srl v0,s0,31` behind `sra s0,v1,16`** where ours has `srl v0,v1,31`: the two statements are in different blocks, so a label stood between them.
- **Two `li` of the same divisor on one line, one of them unused:** the division stood there twice (CreateBufferItem, 14 of 471).
- **`(temp + temp) * x`, not `temp * 2 * x`,** when the number is doubled first: the compiler turns the latter into `temp * (2 * x)` (AssessPostMatch, 7 of 891). In the same way `100 + a + b` adds the 100 to b first, `a + b + 100` last.
- **`li a,0xffffffff; slt v,zero,x; movn a,x,v`:** the number stays unless a test sends it away, `if (t <= 0) { t = -1; } data1 = t;`. `data1 = t > 0 ? t : -1;` compares with 1 (SortPlayerByLastPer, 8 of 63).
- **`lhu; addiu 1; sll 16; addu 0xffff0000; sra 16`** in front of a jump table: the number was raised in a `short` local and the cases begin with 1, `line = p->ItemID + 1; switch (line) { case 1: ...` (Func_FilterPopUpClick, 9 of 256).
- **Constants in front of a loop in another order,** all else equal: `x > -1 && x < N` and `x >= 0 && x < N` make the same tests and load N at different times (FilterPlayers, 2 of 325).
- **A division whose divisor is tested, and nothing else of it:** nothing uses its result. The dividend can't be seen, unless it loads something (QPredict2_CalcTeamPerformances).
- **`if ((x = table[i].member) > 0)` keeps `x` in the records,** the assignment on a line of its own loses it. The listing has the load and the jump on one source line then (QPredict2_FindOwnGoalScorer).
- **`slt v,zero,x; movz` with the plain register zero,** where ours shares a 0 with the test of the division in front of it: the comparison went through a local, `enough = x >= 1; if (!enough) { x = 1; }` (QPredict2_CalcPerformance, 62 of 552).
- **`x <= 0` and `x == 0` for a number that is never negative** give the same test and other registers all through a long function. Try both at every `if (x == 0) { x = 1; }` (PredictMatchControl, 124 of 1158).
- **`p * (m << 2)`, not `p * (m * 4)`,** when m is loaded first and multiplied by four alone: the compiler moves a factor of 4 to p, a shift stays where it is (PredictMatchControl, 22 of 1158).
- **A constant that is worked out twice moves the registers of all others:** `time = a - b; n = time / 15; more = time / 15 + 1;` divides once and counts 15 as used twice as often as `more = n + 1;` (QPredict2_CalcFatigue, 33 of 119).
- **The addresses of a long loop's arrays are worked out in front of the loop before it:** the loop is `do { ... } while (!done);`. With `while (!done)` they stand right in front of it (PredictMatchControl).
- **Only one local differs in the records, and only in its register:** a loop near by counts with another variable than ours. `sw` of the counter in every round belongs to a counter that lives on the stack, a loop without it to another one, or to the same one whose last value nobody needs (PredictMatchControl).
- **`(50 - a * 100 / (a + b)) * 2`** is a `long` local on a line of its own when the shift stands apart from the division behind it; as part of one expression the compiler divides by 5 instead of 10 (QPredict2_CalcTeamPerformances).
- **A member that is raised twice beside one that is never raised** can be a mistake of the original: look at the offset before you write what would make sense (QPredict2_ScoringChance: a miss counts as a shot on target).
- **`mtc1; nop`** in front of an instruction that reads the register, or the other one of its pair, is the assembler's: NOTES.md, "The compiler".

- **`x = 0;` in front of a chain of ifs, not in its last `else`:** the first arm that sets a number goes into the delay slot of the last test, and `x = 1` under `if (y <= 10)` becomes one `slti` (TerminateEmployment). With the 0 in the last `else`, or with `x = y <= 10`, four to eight instructions stand differently.
- **`a + 1 + b * 3`, not `a + b * 3 + 1`,** when the 1 is added to the result of a call before the product (PlrTraining_UpdateStats). Written out like that, no local is needed for the parts.
- **`effort += strain - 4;`, not `effort = effort + strain - 4;`,** when `strain` stays in its register and the 4 is taken off first: with the longer form three locals change their registers (CalcTrainingFatigue).
- **A member of a few bits that is tested and assigned, and loaded for each of the two:** the assignment has a cast to `int` (RecommendTrngForPlr). Without it the compiler takes the value of the test.
- **`resting = TRUE;` twice, once in the arm of a test and once in the outer `else`:** a test that joins calls and assignments with commas is two ifs, each with its own `else` (DoIndividualTraining).
- **A recorded local in `$v0` that yours doesn't have** was filled a second time further down, in front of the last test: `flag = GetFlag(player_id); if (flag == 0)` (AssessClubFitness).
- **An empty loop that counts down with `nop`s** is a loop whose contents were taken out, such as a table that the game lost (DoISpeakaYourLingo). Write it empty and say so. If a local that it must have set has no fixed value behind it, the function doesn't match with the empty loop (CreateRandomCoach).

### Menu screens

How the files of the manager game's screens are built, from `menus/j_mn7.c`:

- **Init_X** is called when the screen comes up. It sets `ViewSquad`, empties the 32 lines of Var1[] to Var28[] (-32768: no number, -1: no text, 0: no picture) and of PCVar1[] and so on (`GetTextAddr(-1)`), does what is needed for the first time only under `if (IsItNewMenu())` (the option in question, the scroll position, the buttons that scroll), and then fills one entry of these arrays for each line of the table.
- **The tables** (`MENU_ITEM`) refer to those arrays: `M_..._SPTR` with the array and, as the last number, the step in bytes from one line to the next: 2 for Var..[], 4 for PCVar..[]. The table's first lines are M_INIT with Init_X and M_END, whose function is called when the menu is left.
- **DrawX(short x, short y, short w, short h, short tabrow)** belongs to an M_SPECIAL line and paints one background, bar or picture; `tabrow` is the line of the table. One that stands in front of an M_TABLE line only calls SetMenuTableRows() with the number of lines.
- **Func_X(HOTSPOT_ITEM *HS_Ptr)** is what a press does: `HS_Ptr->HS_TabRowNum + ScrollStart` is the player or line, and the result is MENU_NOEXIT, MENU_REDRAW, or MENU_EXIT with the next menu in MenuOption.
- **Menus that open over a line** have a table of DROP_MENU_ITEM (`DDMI_...`), a function that fills it, which finds the line of the table as `((HOTSPOT_ITEM *) DMHPtr->VoidPtr)->CsMPtr`, and one for the press, where `DMHPtr->ItemID` is the line that was chosen, counted from 0. An EXMTP_ADDCSMTOHOTSPOT line hangs it on a hotspot.

### Order and registers in long functions

- **The order of the places on the stack** where addresses are kept comes from a hash table of the pass GCSE, and its size is half the number of instructions at that point. When only these places are exchanged, the original had a few instructions more or fewer there, which left no code later (IG_P_PauseMenu).
- **Loop constants kept in registers in another choice than ours:** an address stood twice in the loop. Look for a line that sets a variable nothing reads (OverlayYourTacticsOnPitch: 22 of 84 instructions).
- **`x = 1;` behind a call, then a conditional move** (`slt v0,zero,v0; li v1,1; movn v1,zero,v0`): the condition is the other way round, `flag = FALSE; ... else if (Info(i) <= 0) { flag = TRUE; }`. With `> 0` and the arms exchanged the compiler makes one comparison of it (`slti v0,v0,1`; Init_M_MN37).
- **Six numbers of type `short` in one sum** are added in pairs: `a + b + c + d + e + f` gives (a+c), (d+f), (e+b). From the pairs in the original follows the order of the source (IGGameActionMenu: `TotalPos`).
- **`100 - a - b`** stored in a `short` subtracts b first (IGGameActionMenu).
- **Two pairs of variables instead of one pair used twice** when the registers of two loops differ (S_MN6PlacePlayersOnPitch: 74 to 39 of 372), and a variable of its own for the first step of a sum (`MirrorCol = 14 - col; IconX = MirrorCol * 13 + 231;`: to 0).
- **The same value stored once more** leaves no code, but the compiler starts anew behind it: `Var20[i] = 0; if (...) { Var20[i] = 210; } else { Var20[i] = 0; }` loads and works out again what stands behind the `if`; without the second 0 it keeps the values (Init_C_MN22: 47 of 731 instructions). So look for a repeated line before you call a place a lost statement.
- **An index in a sum:** `List[i - 1 + Scroll]`, `List[i + Scroll - 1]` and `List[i + (Scroll - 1)]` give different code (Init_M_MN41: 0, 11 and 180 of 405).
- **`String2[i + 4]` whose index is worked out by itself,** `(i + 4) * 50` with `mult`, and kept over the calls: the 4 was in a variable, `Index = 4;` in front of the loop and `String2[Index + i]` in it. With the number in the source the compiler writes `i * 50 + 200` (Init_M_MN13, 148 of 638 instructions).
- **The two arms of an `if` that become one at an address in the middle of the last call** (`lui a1` twice, the second time behind the point where the arms meet): each arm has one statement more behind that call, the same in both. The line numbers have room for the braces (Init_M_MN13: `PCVar2[Index + i] = String2[Index + i];` in both arms, 78 of 638).
- **A value read from an array once and kept over the calls, with no variable for it in the records:** it is taken into a variable behind the test, `if (Slot[i] != -1) { k = Slot[i]; ... }`. The compiler puts the value of the test in the place of `k`, which keeps the register of its other uses in the records. With `k = Slot[i];` in front of the test the variable stays (Init_J_MN24).
- **A recorded variable that ours loses:** it is set a second time or the early `return` stands in front. `if (!Flag) { return a; } ... return b;` keeps `human_team` in Func_GoGame, `if (Flag) { ... return b; } return a;` loses it, and the branch behind it is `bnel` instead of `bnez`.
- **`bnel` or `bnez` in front of the same instruction:** the two arms of the `if` are the other way round (Init_J_MN24: `Venue`), or a variable lives on (Func_GoGame).
- **A loop counter and an index that go up together:** when the original goes through the tables with pointers of its own and counts a global variable besides, the index was a local one (`Var14[j] = ...; j++; RowBidsAgreed++;`).
- **`if (...) { ... } else { break; }`** at the end of a loop lets the compiler work on the loop (addresses that go up, constants in front). With `if (!...) { break; }` in the middle it gives up, and the other way round.
- **The same few lines at the end of each arm** (`DoMessageBox(...); MenuOption = ...; ViewSquad = ...;`) become one copy, and the arms jump into it. With the lines behind the `if` instead, the call stays in both arms or the text's number becomes a `movn` (Func_GoGame).
- **A position that is counted up in a register of its own beside the loop counter,** `sra s2,s3,16; addu s3,s3,s6`, where `i * 18 + 244` gives a multiplication: the loop has two counters that go up together, `for (i = 0, j = 0; ...; i++, j++)`, and the position comes from the second one, though the records may have lost it (DoMatchdayMenuTeamSheets, 35 of 57 instructions; DoShadedBackground of `menus/j_mn17.c`, 6 of 64).
- **`move a0,a1; slt a1,a1,v1; movz a0,v1,a1`,** a limit whose result lands in another register than the value: two variables, `if (x > MAX) { y = MAX; } else { y = x; }`. A conditional expression and `if (x > MAX) { x = MAX; }` stay in one register (Init_G_MN1, 11 of 835).
- **`sll 16; sra 16` of a member that was just stored in a `short` array,** in front of a test: the test reads the array, `Var3[i] = p->Contract; if (Var3[i] == 1)`. Asked again, the member is loaded a second time (Init_J_MN4, 74 of 645).
- **One arm's sum in the delay slot of the test, the other arm's behind it, and the call only once:** the call stands in both arms, `f(x + 1550)` and `f(x + 1687)`. When the number is changed first and the call follows behind the arms, the compiler forgets what it had in registers (Init_J_MN13_AND_M_MN50, 75 of 467).
- **`move a0,s6` in front of `slt v0,v1,a0`,** where a0 is the argument of a call in one arm: the test reads the global variable that was just set, `AmountOfRows = i; if (AmountOfRows > MaxNumberOfRows)`, and the arm hands it over. With `i` in the test there is no copy (Init_M_MN30).
- **`MenuCameFrom = MENU_M_MN30_3;` under `if (MenuOption == MENU_M_MN30_3)`** stores the register that the test has read. `= MenuOption` reads the variable again (Func_Back, 13 of 27).
- **A case of a `switch` that shares its last store with the case behind it,** although the `switch` is followed by a jump and nothing else: behind it stood the function's last lines once more, with a `return`. The compiler joins them with the others only after it has joined the cases, and the jump has the line number of the copy (Func_TypePopUpClick, 75 of 381).
- **An empty block in the records** is a function without a prototype, or a local that vanished, in the braces where it stands. In braces with a local that has a register it doesn't show. A local declared in the inner braces that use it gives the original's blocks (`comp` and `injurytime` in Init_M_MN4, `Temp` in Init_M_MN48).
- **A value that goes to `$v1` behind a call whose result nobody uses,** with `$v0` free: the call had no prototype, so it returns an `int` (Init_M_MN30: ClearMinimumBarsCriteria).
- **`lui` of a variable's address in front of the call whose result goes into it:** the result has to be converted first, so the function was called without a declaration and returned an `int`, `ViewSquad = PMW_FindHumanTeam();` (Func_HotspotFunction of `menus/s_mn13.c`, 11 of 227 instructions).
- **`blez x; slti x,12`,** two tests of one range where the compiler makes one of them: the value was set in the first test, `if ((shirt = PMW_GetShirtNo(p)) > 0 && shirt < 12)` (Func_Player_Shirt, 65 of 106).
- **One ending that two arms jump into, with source lines missing in the first arm:** both arms had it in full, and the compiler kept the second (Func_OfferTerms, 37 of 107).
- **The same member read again at the top of a loop** (`lh v0,0(s0)` twice in a row) though nothing has changed it, and a pointer that goes on by the size of the structure: the source had an index, `list[i].Type`
  with `short i`, and the compiler made the pointer of it afterwards. With `list++` in the source it finds the second reading and saves it (DoMatchdayMenuButtons, 10 of 36). The records have a block without a variable for `i`.
- **The 0x10000 of a `short` counter is loaded in front of a long loop:** two counters use it. With one counter the compiler moves the number out of the loop only when the loop is short: with a call in it, 56
  instructions of its own count are short enough and 69 aren't. So a second `short` was raised by 1 in every round, even if nothing reads it (DetermineMoodOfStaff, 5 of 156).
- **Two numbers for one test,** `x >= a && x <= 0xFFFF - a` with a local each for x and y: when both locals are written as numbers, the registers around the loop change; one of them is enough to keep them (DisplayFlares, 5 of 418).
- **`(&x[i])->y` and `x[i].y`** aren't the same to this compiler. A pointer that is set to `&x[i]` can't always be replaced by the element itself (QPredict2_ReturnMatchStats, 15 of 279).

## From another game of 2002 (SN's 2.9-991111b, -O2 -ffast-math: the same compiler)

Each with a function of that game that shows it.

### What the records tell

- **A local without a record:** the result of a call that is used at once stays in the call's own value, so the name is gone (`safe` in Mem_NewHeap, `mode` in Snd_StreamGetMode). A pointer that a loop turns into a counter of addresses is gone as well (`pHeap` in Mem_Term). Both are real locals: declare them, with `// our name`.
- **An extra block in our records** means that such a local was declared too far inside: in Mem_Term and Mem_LogHeap it belongs to the top of the function.
- **An inline function of a header** is a block with its parameters, and its lines have the header's name. `float` in the records is `float` in the source, not `f32`.

### Statements and their order

- **`Vec3_Scale(&v, -1.0f); v.y = 0.0f;`** and the two the other way round differ: a component that is overwritten later leaves its multiplication away (Anim_MoveToOrigin).
- **A constant that is worked into others:** `u32 maxBlk = 5000;` at the declaration, then `gMemStart += maxBlk * sizeof(...)`. With the assignment further down, 31 of 88 instructions have other registers (Mem_NewHeap).
- **`if (lp != count) { return lp; }` first,** instead of `if (lp == count) { ... }` around the rest: the returned value is in its register before the jump (Mem_NewLogItem).
- **`(n - 1) - (lp + 1)`** isn't the same as `n - (lp + 2)`: the first adds 2 to lp and subtracts once, the second subtracts twice (Mem_DefragHeap).

### Loops and jumps

- **The code for "found" stands behind the `return` for "not found":** a `goto` out of the loop (Mem_Malloc). With `break` and a second test 39 of 78 instructions differ.
- **A jump back without a loop:** an expression with the loop's variable is worked out in front of the label, but one that depends on that isn't. With `do { } while` it is moved out, too (Mem_DefragHeap).
- **`*(m44->f + *p_ct++)`** adds the index to the address, `m44->f[*p_ct++]` the other way round (GetCofactorDeterminant).

### Calls

- **A float in an ordinary register, as a double** (`ori a0,zero,0xffc0; dsll32 a0,a0,14` is 1.0): the file had seen no prototype of the function (LightEffect). NOTES.md lists the functions.
- **A `j` at the end of a function** is a call as its last statement.

### Constants

- `0.06355562f` is `1000.0f / 15734.25f` and `0.064f` is `1000.0f / 15625.0f`: the thousandths of a second that a line of the picture takes, NTSC and PAL (Timer_Init).
- `9.5873799242852573e-05` is 2 pi / 65536, `10430.378350470453` is 65536 / 2 pi (Trig_Init).
- `-ffast-math` turns a division by a constant into a multiplication.

## Found in XGIII (SN's 2.9-991111b, -O2 -ffast-math: the same compiler)

A function that shows the point is named in brackets.

### What the records tell

- **What isn't recorded:** a local that got no register, because it was folded into an expression, has no record at all (XGRA's compiler lists it with "-"). `match` still finds it: `checksum = ResCalcChecksum(...); if (checksum != ...)` has one
  line record more than the call inside the `if`, and the note says "a statement of its own inside this condition" (ResFixupRBF). A u8 local for a u8 member leaves none, a u32 local does (RiderStatsRandomiseBikes).
- **A pointer to a global structure at the top of a function, without a record,** `sFrontEndClass *pFEVar = &gFrontEndVar;`, is the commonest one. It decides registers in the whole function: FERender (1,203 instructions) had 63 that differed with `gFrontEndVar.x`,
  and none with the pointer. Its signs: `lui; addiu` of the address again and again in front of its uses (direct accesses are `lui; lw %lo(gX+12)`), all saved registers taken, a member loaded at the end of several arms (FontRender, WorldRender, LoadSaveAutoLoadGameConfig).
- A local that copies a global which the function has loaded already has no record, though it has a register: `s32 numDynamic = gNumExtents;` behind a line with the same global (OC_MergeSortStaticObjectsWithDynamics). Its line stays free in the records.
- A pointer to a part of a structure that is set just in front of the loop that uses it leaves no record either; set further up it has one (SkeletonCreate, FETaskRaceResultTop: `addiu s3,s2,16` in front of the first loop).
- **A function can begin with the line of the brace that ends the one before it.** That is the compiler's doing, not a statement; `match` leaves it out.
- **The line of an inline function's `{`** is where its parameters are loaded. A single line of a header in front of a function is that, not a function of its own.
- **An empty block `{ }`** is an inline function without parameters or with constant ones (XTimeBarStart), or a local that vanished. All blocks of a stretch without a jump are gathered at its start, and only the first keep their lines: count the blocks,
  not the lines (GameLoop has 32 such calls). A block around part of a function is recorded when it declares something, even without a register.
- **An empty inline function without a parameter** leaves an operation in the compiler that changes registers; with a constant argument it leaves none (XTimeBarStart takes a number).
- Line numbers in brackets in a listing (`|10500 [10497]`) belong to statements whose instructions carry another line. They give the order of the statements (FEProcessEntryPointsOnceBuilt).
- **A line without code between two others** is a statement whose code is gone. Before you invent one, look for a recorded local without a second use: `o` in VfxScreenFX was used once more in the fog, and 79 differing instructions became 0.
- An inline function's parameter of type `short` that gets the result of another inline function is recorded twice (NowLoadingStart). One that is declared as `u8` or `u16` and called with it isn't inlined at all: a copy of the function
  stands at the end of each file that calls it (CycleApplyVibration).

### Inline functions, loops and jumps

- **`static inline` on a prototype changes nothing at `-O2` except that the function is inlined.** A static function that stands at its own place in the file and is called was not `inline` (MemFragBlockCreate).
- **Loops built with goto.** A loop that tries again after an error, with the way out in its middle, is `tryAgain: ... goto loaded; retry: ... goto tryAgain; loaded:` when the code behind the loop stands after the retry code and the counters are in the
  frame. `for (;;)` with `break` moves the retry code to the front (ResLoadBlock). A search that starts over with a backward `goto` is right twice more: `while (true)` with `continue` differs in 93 of 179 and 43 of 112 instructions (FEProcessMenuLink, FEProcessMenuPress).
- **`move v0,a2; beqz v0; addiu a2,-1`** is `while (i--)`. `retries = 3; while (retries-- && !found)` works out its first test at compile time: `li s2,2` in front of the loop (LoadSaveCheckFreeSpaceOnCards).
- `while (p) { ...; p = next; }` that ends with `bnez next; move p,next` is `do { ... } while ((p = next) != NULL);` inside `if (p)` (VfxLvlTerm).
- **A counter set in its declaration and again in the `for`** (`s32 i = 0; ... for (i = 0; ...)`) moves registers, addresses and places on the stack; many functions have it (Trigger_LoadTriggers, WeaponAI_CalcGlobals, OC_Bike_Bike_Collide2, CycleKill).
- **An expression loaded once in front of a loop and again at its end, while the way in jumps over the second load:** a statement in front of the loop has the same expression (WorldRender), even one whose value is never read. Its load can stand in the slot of the jump into the loop (PlayerWepControl).
- **A comparison worked out ahead in a loop, where the original doesn't:** the compiler only does that while every way leads to the test. A condition in front of it stops it, even one that never holds and leaves no code (readMpeg).
- **The whole test of a loop in front of it, though the counter is 0** (`move a2,a0; slt v0,a2,a3`): the 0 comes from another local that gets a second value later, such as the result: `s32 ival = 0; ... ival = lapTime; return ival;` (ScriptFnBikeTotalTime).
- **A counter that the original keeps beside an offset, and ours turns into the offset:** a test of the counter stood in the loop (AINodeDetect).
- **Equal ends of arms are one:** several `Free(); goto retry;` become one copy at the last place, and the others jump there. Write each of them out. The line numbers show how many statements each arm has (VfxRenderer_Lightning).
- **`return false;` once at the end, against one in the arm,** decides how a branch far away is written (OC_Trigger_Box_Camera_Collide). Which of several equal ones survives depends on `if (x != y) { return false; }` against the other way round (FMReadDirectConcurrent).
- **A void function whose last call is a `jal` and not a jump `j`:** a statement without code follows it, or the function has a `return;` further up: `if (!f()) { return; }` (WeaponAI_Controller, UpdateInputs, FEProcessSpecialsOnceBuilt),
  or the result was looked at: a `switch` over it whose cases left nothing (CardInit; `case 0:` alone isn't enough).
- **Two cases with the same code:** `case A: x = 1; break; case B: x = 1; break;` compares A and B one by one, `case A: case B:` makes a range of them (CardGetStatus). `a == 0 || a == 1` becomes a range test, two `if`s don't (GetCameraNum).
- **Empty cases show:** `case 2: break;` gives `beq 1; slti 2; bnez 0` (OC_WorldDetectObj), an empty last case makes the table longer (FETaskMemCard), and `case 2: case 3: case 4: default:` leaves its labels in the line numbers (AINodeDetect).
- **A switch around switches:** the outer value is tested first, each inner one has its own jump table, and equal texts are shared between them (ResInit).
- `if (cond) { f = 1; } else { f = 0; }` gives `li v0,1; movn v0,zero,v1`; `f = !cond` gives `sltiu`, the arms the other way round `xori` (WorldRender, WeaponAffectPods). `(x & 2) != 0` is `sra; andi 1`, the `if` with 1 and 0 `andi 2; sltu` (GfxP2_TexExt).
- A constant that is loaded again although an earlier comparison has it: a label stands between, because the arms are the other way round (LoadSaveProcess).
- **A value that is tested and used again after a `return`** is a local: `link = p->links[i]; if (link != 255) { f(q[link]); return true; }` (FEProcessMenuLink).

### Values and registers

- **MAX(a, b) isn't MAX(b, a).** `sltu v0,A,B; movz B,A,v0` is `A >= B ? A : B`, so `MAX(A, B)` (ResLoadBlock). For a u8 only `MAX(0, x)` keeps its branch (FETaskShop). `f = x; if (f < 0.0f) { f = 0.0f; }` keeps its jump, `MAX(f, 0.0f)` is `max.s` (VfxUpdate).
  A maximum with `__a` and `__b` in the records is MAXF, one without them MAX.
- **`== 1` and `& 1`:** `xori v0,v0,1; movz` compares the whole word, `andi v0,v0,1; movn` tests the bit (ResLoadBlock).
- **The order of a sum with a constant shows in the source and decides registers:** `a * 2 + 9 + b` gives `a*2 + (b + 9)`, `a * 2 + b + 9` gives `(a*2 + b) + 9` (FontCountPrimsExact); `-128 - shadow + player * 128` against `player * 128 - 128 - shadow` changed 88 of 189
  instructions (FECheatProcess); `length - 1 - time` is `addiu time,1; subu` (SkelAnimGetPlaybackTime). `a + i * 16` against `i * 16 + a`: the order of `addu`'s operands (setLoadImageTagsGeneral).
- **Which part of a sum is worked out in front of a call** shows where the source splits it: `t = timer + n / 2; timer = t + rand() % n;` (XGSfxTriggerPlay). `-(F() + 100)` against `-F() - 100`: the order of `addiu` and `negu`.
- **Floats:** `x.a = d.a * (speed * 1.6f)` is multiplied as `(d.a * 1.6f) * speed`. Where the original does the bracket first, it was a value of its own (WeaponWobbleBike). `-f * ((n - 1.0f) * 0.5f)` and the same without the inner bracket differ (CycleShadowRender);
  `speed * speed * a * b * c` depends on the order of the factors (UpdateVelocity). `x += cond ? a : b;` adds in the slot of a likely branch, `if`/`else` doesn't (FrontEndProcess). `a < b` against `b > a` with a load on each side decides registers far away (XGSfxEnginePlay).
- **A division whose only trace is a line record and a load one step late** stands twice in the source: each keeps its check for a divisor of 0 until late (SfxBatchPreProcess).
- **A constant that the original loads twice where ours shares it:** a local set in front of the loop, which gets no register and no record (`dwADSR = 36;` in SfxBatchPreProcess). A constant whose line is earlier than its use: a local such as
  `size = regs + 2` that folds (XRenderStateSetupForPipeline).
- **A variable that is set to a constant first loses priority for its register,** but only if that is its first assignment in the text, and not when a comparison with it follows before the next jump. `if (j >= numDynamic)` right behind `j = 0` and `if (numDynamic <= 0)` are both a
  `bgtz`, but 37 of 109 instructions differ, by registers (OC_MergeSortStaticObjectsWithDynamics). An operand that is used once more, even without code, gains some.
- **`n += 1024;` between two uses against `n + 1024`** (VfxLockonRender), `n += 2` against `n = i + 2` on a global (OC_AddObjectExtentsToOverlapList): which copies the compiler keeps.
- **`if (p == 0) { v = a; } else { v = b; }`** stops the compiler from using values again that `v = b; if (v == 0) { v = a; }` lets it use (FMProcessQueue, SetDolbyVolume). `if (n != 1 || c != 0) { if (n != 1 || c != 1) {` as two nested ifs is no range check (FMBuildFileCacheList).
- **`w / 64` against `w >> 6`** for a u16: only the first lets a value that a switch had loaded be used again (STXConstructDaemon).
- **`0x6C000000 | (x | 0x8000)`** keeps x's register, `x | 0x6C008000` loads x again behind it (DMAAdd). An argument that is a constant through an inline function orders a chain of ORs differently than the plain number (`TexLog2(128)` against 7 in VfxLvlInit).
- Colours: `(a << 24) | (r << 16) | (g << 8) | b` is `or`, with `+` `addu`; the menus have both. `(s32) ((c >> 16) & 0xFF)` loads bytes for the middle parts and shifts the word for the outer ones (FontRenderChar). `(p->rgba[i] >> 8) & 0xFF` in a loop is `lbu 1(ptr)`
  with a pointer of its own (DMAPolySend).
- `f32 diff = a - b; return *(int *) &diff;` is `sub.s; mfc1` as an int (OC_CompareExtents). `lw v0` of a float as a result is `return *(s32 *) &p->fov;` (the functions for scripts).
- **int to float** is `mtc1; nop; cvt.s.w`: the nop is the assembler's. `fptodp` twice and `dpcmp; dpsub` with 0 is `sqrt(...)` and `fabs(...)` of a float (CameraForceLookAtWithHandShakeAngles).

### Memory and addresses

- **An address in a loop** is worked out again in the loop when no register is left (`lui a0,gFMVar; addiu a0,a0,gFMVar` in FMRead): that isn't a second statement.
- **`lui; addiu %lo(gX); lw 16(reg)` where ours has `lui; lw %lo(gX+16)`:** the compiler folds the address only if it is used once, so there is a second use of gX, maybe one that vanished (FESetFont). A second register for the same address (`move s1,s0`) inside one
  stretch without a jump: a test with two arms stood there (FEProcessEntryPointsOnceBuilt).
- **`&gHudVar.bEnabled` as a condition** (`lui; addiu; beqz`) is `if (gHudVar.bEnabled)` with an array: always true, a mistake of the original (WeaponControlHeatseeker).
- **Several stores of one value in an odd order are a chain:** `a[0] = a[1] = a[2] = 32.0f;` stores 0, 2, 1, and `p[0] = p[2] = x;` 0, 2; single statements in rising order come out as 2, 0, 1 (HudRenderWeaponIcons). `a = b = c = 0` stores a, c, b (VfxAddNew).
  `p->a = g.b = value;` stores into g.b first (FETaskOptionDolby). `p->list[0] = p->list[1] = v;` loads the pointer once and a `+= 2` behind it again (CycleShadowRender).
- **The same store through another pointer type:** when the original loads a member again only behind some of the stores, those have the member's type and the others don't. `*(T **) &p` made 53 differing instructions 0 (ColX_PointersFixup).
  A store through `*(u32 *) &p[2]` isn't one to an element of an array, `((u32 *) p)[2]` is: loads of globals move over the second only (TRdr_VUShape).
- **A parameter that gets another value further down** (`pVerts = verts;`) keeps loads and stores through it in order (DMAHUDSetSprite).
- **A matrix copied with `ldl/ldr/sdl/sdr`** is `memcpy(pData, m, sizeof(m))` with a `u32 *`; the pointer's type sets the alignment. A float that travels with `lw` and `sw` into such a list is a `memcpy` of 4 bytes (XRenderObject).
- `ld` of 64 bits on two neighbouring u32 members is `a == 0 && b == 0`, or `a || b` (OC_WorldDetectBike, XRenderObject). `p->MaskA | (u64) p->MaskB << 32` explains an `lwu` (SfxBatchPostProcess).
- `sVec3 min = { expr, expr, expr };` with values that aren't constant makes a temporary and copies it (OC_WorldDetectStaticBike). `s32 pos[2] = { 0 };` calls memset at its place among the declarations (FERaceReward).
- **A constant vector is multiplied out** when Vec3_Set stands directly in front of Vec3_MulMat (Rdr_SetupCamera has both forms).
- Locals in the block of an `if` and in a nameless block of a `case` take different places on the stack: places are used again only for the second (VfxAttachThisPos).
- **The slot of a branch stays empty though the load at its target could go there:** the member may be `volatile`. A cast as a probe tells at once (FETaskVolumeBGM).
- `gCycleVar.pCycles[i]->x` read again at each use, against a pointer that is set once: count the loads of the list (VfxBrakeLights, WeaponControlDisruptor).
- A parameter on the stack that is read with `lhu` or `lbu` is recorded as `int`, as it is passed, but its type is u16 or u8 (CardCreateIconHeader).
- **GCSE** moves a comparison that is needed on two ways to the earlier one.
- **A loop of few instructions gets a `nop` more** in front of its branch (against a fault of the processor). The compiler counts an `__asm__` as one instruction, whatever its text has: DISABLE_INTERRUPTS needs its `nop` as a statement of its own (setD3_CHCR).
- **Uses inside `do { ... } while (0)` count double,** which can turn a pair of registers round, but such a loop also aligns the next label to 8 bytes: look for the `nop` before you believe in a macro.
- **The compiler's own dumps** (`-da`) answer most riddles about registers: refs and life of each register (`.greg`), "redundant" and "copying" places (`.gcse`), the type class behind each `mem` (`.combine`).

## From XGRA (USA) (SN's 2.95.3-114, -O2 -ffast-math)

A function of this game that shows the point is named in brackets.

### What the records tell

- **The line numbers are nearly a transcript.** `show.py` prints them for each instruction, also in headers. A line without code only stays in the records if a block starts or ends behind it, or if a line between it and the next
  one had a record as well; so `[4219]` in front of 4223 can mean that a statement stood there whose code went elsewhere (`bStarting = 1;` in a delay slot, SoundProcessTrigger).
- **An inlined function is a block with its parameters.** The records list the locals of an inlined function in reverse at depth 1 and as declared at depth 2; its parameters the other way round. Without such a block the
  original wrote the member directly: `&gXG4CameraVar.XG4Camera[ct].pos`, not XG4CameraGetPos(ct), and the loop's registers differ (WeaponControlNuke).
- **A block without variables** is a local that the compiler removed, not a call without a prototype: `s32 pad = pParams->uParameters.scInt[0]; F(pad);` (ScriptFnFeckSetActivePad).
- **Locals that leave no record at all:** one that only holds a constant, a pointer that the loop optimiser replaces, a copy of a global's address, a register local whose address is taken. They still count: see "Locals without a record".
- A function's own block ends before the epilogue when it has a `return;` in the middle, and at its end when it hasn't (AnimObjRenderXG).
- A `static` that the code no longer uses has a record. `match` says `static X: missing`; it belongs into the function.
- The place of a global's record among the functions is its place in the file when it has a value. One without a value comes at the end.

### Declarations that change the code

- **A small array of another file that is reached with `lui`/`addiu`** was declared without a size in the original's header: `UNSIZED` in `tools/extract.py` (gInputPadMapping). A small scalar of the same file reached through `$gp` has a
  value, `int x = 0;`; without one it is common and takes `lui`.
- **`extern const` outside the file that sets it:** the bound of `for (i = 0; i < gPlayerVar.numPlayers; i++)` is read once although the loop calls functions (PickupProcessAll). `CONST_ELSEWHERE` in `tools/extract.py`.
- **The return type of a library function:** `$v0` is free behind the call only when it is `void` (sceGsSetDefDBuff, mpegStrPlay). SplineGetPosVel returns a `bool`; with `void` the next register is another one (CountDownRender).
- FLT_MAX is a constant of the compiler's own in `.sdata`, loaded with `lui; lwc1` (XAI_ModifyILTs). `ffff7f7f` in a listing is that, not a global without a name.

### Floating point under -ffast-math

- `sqrtf` and `fabsf` are single instructions; `sinf`, `cosf`, `atanf` are calls. MIN and MAX of floats become `min.s` and `max.s` by themselves (XG4ColSphereCast). MINF and MAXF, which are assembly, stood only where the records
  have `__result`, `__a` and `__b` (ControlsDampedInput).
- **Products with a constant are regrouped:** `x * 0.05f * (20.0f - y)` becomes `x * (0.05f * (20.0f - y))`, `a * (b * 15000.0f)` becomes `a * 15000 * b`. Where the original multiplies as written, the first product or the constant was in a
  local of its own: `speed = a * 225.0f; x = speed * b;` (Criteria_Update), `f32 camScale = 15000.0f;` (WeatherRainBlobControl). `a / 5.0f * c` keeps its order, `a * (c * 0.2f)` doesn't.
- `x / const` is `x * (1 / const)`. Odd factors read back: 58.823524 is `/ 0.017f`, 0.00392157 `/ 255.0f`, 0.0009765625 `/ 1024.0f`. 0x3c8efa35 is the literal 0.017453292f; `DEG2RAD(1.0f)` is one bit more (XRotate). A literal such as
  0.008333333f is the original's own when `1.0f / 120.0f` comes out one bit higher (XG4CameraParticleClip).
- **Sums and products keep the order they are written in**: the left operand is the left register of the original's `add.s` or `mul.s`. When only registers differ in vector code, exchange the operands first: `Vec3_Add(&a, &a, &b)` against
  `Vec3_Add(&a, &b, &a)` (XG4CameraFollowBikePredict), `a + b * i` against `b * i + a` (XEffectsDepthOfField). `-5.0f + x` is an `add.s`, `x - 5.0f` a `sub.s` (ObjectBikeSmallSetup).
- **Comparisons:** `if (d > max) { continue; }` is `c.olt max,d`, a nested `if` `c.ole`. `if (!(a < b))` becomes `b <= a`: when the original has `c.olt.s` and jumps over an assignment, the source had an empty branch for `a < b` and the
  assignment in its `else` (ParticleSystemUpdateGeneric). `a >= b` and `b <= a` load in another order (CardSlotCheckFreeSpace).
- `-(f32) F() * 0.001f` is `cvt, neg.s, mul.s`; `-F() * 0.001f` a `negu` in front of the `cvt` (WeatherRainCloudControl). `f = (f32) i + (f32) F();` adds floats where `i + F()` adds integers (WeaponControlLev_Gunturret).

### Integers

- `addu v0,v0,s1; andi v0,v0,0xffff` in front of a `return` of a u16: the sum went into a u32 local first (RandomGetRange2).
- A division by a constant with the check `beql c,zero; break 7` needs no local for the divisor: the plain literal gives it too (WeatherWhiteoutFade).
- `time = n + time % n;` is `addu time,n,rest`; in two statements it is `addu time,rest,n` (AnimOutputFrame). `t - (x - 400)` becomes `t + 400 - x`; written like that it becomes `(t - x) + 400` (WeatherRainCloudControl).
- `slt` between a u32 count and a s32 counter: the count is cast, `ct < (s32) gCycleVar.numCycles` (WeaponControlCannon).
- A chain of ORs takes its constant where the source has it: `t1 | t2 | t3 | 0x10001 | (x << 4)` (XRenderObject). `(u64) (u32) (a | b) << 32` for a packet word; without the `(u32)` two registers change places.
- `(x & 2) == 0` as a value is `sra; xori; andi 1`.

### Conditions, jumps and equal ends

- **Equal ends of two arms are merged, but only after scheduling.** Signs that a statement stood in both arms: code behind the `if` doesn't mix with it (WeaponControlHeatseeker); a member is stored and loaded again in the very next
  instruction (XAIGetStartGrid_t_Pos); a constant sits in a saved register outside a loop although it is used once (XReportTimeBars). `if (a) { p->h = h = 512.0f; } else { p->h = h = 480.0f; }` (DaveWeatherSetupCameraMatrix).
- `bnez x,L; b end; L:` for an early return: it had a statement that was deleted late, a store of a value the member already has: `if (!p) { v->num = 0; return; }` (PickupInit).
- **Inline functions with a condition:** `return p ? a : b;` and `if (!p) { return b; } return a;` both end as one `movn`, but only the second hides the values from the statements before it (CycleGetInput, XG4CameraGameloopUpdate).
  `if (x >= 10 && x <= 25) { return true; } return false;` is `li 1; sltu; movn`, `return x >= 10 && x <= 25;` a `sltiu` (PhysicsApplyModifiers).
- `beq 1; bnez end` in place of `beqz; beq 1`: a third `case` with only `break` (XG4CameraRaceover). A `beq` for each of several cases in place of `sltiu`: each case had its own copy of the statements (WeatherRainSetup).
- A `switch` loads its constant first, an `if` doesn't (SoundWeaponSubSetupRocket).
- A dead `li v0,1`, or a load without a branch, is an `if`/`else` with two equal arms (FogControlUpdate).
- Three compares without a branch are an inline check whose result nothing uses (Mat33_IsUnit, PhysicsInitCycle).

### Loops

- Moved out of a loop, or not: the loop optimiser counts instructions, before equal ends are merged and dead code is gone. A constant that is hoisted only on your side means that the original's loop was larger: the same statement in both arms
  (XAIWeaponBikeTargets), or locals that are set to 0 and never read (SoundProcessTrigger).
- A pointer to the element: `p = &table[n]; p->a = ...` against `table[n].a = ...` differ in the base that the loop pointer gets (TriggersFogDefault). Constants in registers in front of the loop, one address register with `+0` offsets, or a loop
  that ends in `slt` on the address, all point to a pointer local (MpegPlayAllTextures).
- `return;` in place of `break;` at the end of a `for` body leaves the test at the end; with `break` the loop is turned (Col_TriArrayOBBHierIntersect). An endless loop that is entered in its middle is `for (;;)`, not `while (1)` (XAISplineAdjustT).
- A counter over two arrays with different first index: `for (n = 255; n < 319; n++) { a[n]; b[n - 255]; }` counts down over two pointers; `a[255 + n]; b[n]` doesn't (SndKickTheIOP).
- Moving an array by one element: `memcpy(&a[i], &a[i + 1], sizeof(...))` and `a[i] = a[i + 1];` give different loops (WeaponElectricalUpdateBike). For single structures, too, `memcpy` gives other registers than `=` (ControlsGetControls).
- Two loads in a loop that ends in `while (*p != -1)`: a do-while with `x = *p++;` (XG4ColFindPolysApproxInBoxEx).
- Empty loops of five `nop`: the loop is there, what it did in a debug build isn't.

### Locals without a record

- **A class pointer** (`sWorldRenderClass *pWorldRender = &gWorldRender;`): a `lui` on a line among the declarations, and an address register that only some of the accesses share (WorldRenderProcess). Whether `gPSysClass.x` or `pPSysClass->x`
  stood in the source shows in the address: `addiu v1,a1,%lo; lw N(v1)` against `addiu a1,a1,%lo; lw N(a1)` (ParticleSystemRenderGeneric).
- **A pointer set in front of a call** decides which address the loop optimiser hoists as `lui gX+OFFSET` (ShadowDoShadows). A copy of a node pointer keeps the register of an inline function's parameter alive over a call (XAIGetLookAhead_t_Pos).
- **A local that only holds a constant** can decide which values leave a loop first, and so exchange two saved registers (setImageTag). `i = 0;` at the top *and* in the `for` gives `move i,other_zero` (FeckLibInput).
- **A recorded local in another register** than yours is often assigned once more in code that is gone (ControlsDebugInfo), or holds the argument of an inline function: `tempval = x * x + z * z; dist = Math_Sqrt(tempval);` (WeaponLev_GunturretAim).
- **An expression in two calls** lands in one register with its own temporaries; a local for it takes others when it is set elsewhere too (GameRaceUpdate).
- **Stack slots** of a block's locals are free again at the end of the *enclosing* braces: `else { if (b) { sVec3 v; } }` frees v for later blocks, `} else if (b) { sVec3 v; }` doesn't. A frame that is 16 bytes too large or too small can
  be just that (ParticleSystemUpdateGeneric).

### Where functions stand

- Inline helpers of a library's `.c` file stand at the top of the file; `show.py` gives them low line numbers. With that alone six functions of the prototype matched untouched (Collision.c).
- An inline function must be defined in front of the function that inlines it: Mat33_Det stands in front of Mat33_CopyInverse.
- Where a call of an inline function stands, in front of or behind a calculation, can change the registers of the whole function: XDMAAddFlush took XRenderObject from 344 different instructions to 32.

### When only registers differ

- Move an initialisation from the declaration to where the value is first needed, even when it leaves no code: `damageDone = damage;` inside the `if` (DestructDamageReceive).
- Exchange operands, turn comparisons round, look for a local without a record, then for an assignment that is gone. The compiler's own dumps say which variable was served first: the priority is `floor(log2(uses)) * uses / length`. In two functions
  that showed which variable had one use too few.

## Optimised files, found in Music 3000

Ten files have `-O2`, dj_supermixer.c has `-O1`. The debug info lists most locals, but not one that was merged with another, that only holds a constant, or that comes from a division (`mflo`).

### -O2: values and registers

| code | source |
|---|---|
| a constant stays in a register for `mult`, `div` or `div.s` | a local with that value: `float nr_lines = 256.0f;`. `x / 256.0f` turns into a multiplication |
| `li v1,-1; slt t,v1,x; addiu y,x,15; movn y,x,t; sra 4` | plain `x / 16`, signed |
| `slt; movz` or `movn` | `a < b ? a : b`. `<=` and `>=` come from library.h's MIN and MAX |
| `move v1,T; movz v1,n` | `cond ? T : n`, with n read into a local before. Read in place it gives `movn` |
| `li a,1; slt c,i,n; movn a,zero,c` | `if (i >= n) { a = 1; } else { a = 0; }`. The other order, or `?:`, gives `slt; xori` |
| two of three locals change registers | the two may be initialised in a statement of their own: `maxr = maxi = 0.0f;` |
| the only difference is that two locals have each other's register | their scope: put one into the block where it is used (hum_spawn_finished), or the names are the wrong way round (findNote: the debug info gives the register) |
| `(y + r * t + 2) + t` in this order | `y + r * t + (t - 2) + 4`: write what the numbers mean (offset 4, height t - 2). Every form with a plain `+ 2 + t` failed |
| `a = 0.0f; b = 0.0f;` / `a = b = 0.0f;` | `sw zero` / `mtc1` |
| a chain of constants, or-ed in several steps | some came from locals: literals alone are folded into one |
| `lb` for a parameter on the stack that the debug info calls int | it is a `char` (NARROW in `tools/extract.py`) |
| `memcpy` that begins with `or; andi 7` and has two loops | a structure of more than 64 bytes. An assignment gives one loop |

### -O2: jumps and loops

| code | source |
|---|---|
| an early exit goes to the function's last `return`, and the variable is used once less than in your version | `break` in place of `return x`. `if (c != 0) { continue; } break;` and `if (c == 0) { break; }` differ in the jump |
| `return x; ... return y;` with the jump the other way round | `if (!(a < b)) { return y; } return x;`. For floats `a >= b` is another instruction |
| `slt; beqz; slt; xori` / two jumps to `li v0,1` | `return a && b;` / `if (a && b) { return 1; } return 0;` |
| the loop counts down | without calls in it the compiler turns `for (i = 0; i < n; i++)` round itself; with calls the source does it |
| a store never stands in the delay slot of the jump behind it, or a global is loaded twice without a store in between | the global is `volatile` |
| no tail call at the end / tail calls | `if (n <= 0) { return; }` at the top / `if (n > 0) { ... }` around everything |
| `*to++` in all arms, one `addiu` behind them | the same: the compiler joins them |
| `$v0` is free right behind a call | the function returns nothing |
| functions in another order | `inline` functions come out at the end of the file |
| 4 `nop` more before a jump back, in a loop that isn't short | the assembler, not the source (Load_Video_Library_Riff) |

### -O1

| code | source |
|---|---|
| `move v1,zero; sll v1,v1,2`; addresses worked out again in each block; lines in order | how to tell `-O1` |
| (x_offset + 75) worked out in front of the loop | `x + 75 + x_offset`; `(n - 2) + track` is `n + (track - 2)` |
| `li 2; slt; movz` / `slti; movn` | `x < 3 ? 1 : 2` / `x > 2 ? 2 : 1` |
| which of two loads leaves the loop first | the order of the operands: `info.y + xyz.y` |
| the shift stands in front of the multiplication | `(n - 1) << 1`. `* 2` lets it move |
| the compiler stops with "Internal compiler error in function const_hash" | a structure copied from a constant element of an initialised const table. The original had a local with initial values |

## Optimised files (-O2), from MTV Music Generator 2: render.c, rendfunc.c, file.c

There are no drafts and no recorded places of locals, but the debug info has the register of each local that has one.

| code | source |
|---|---|
| `sltiu` or `sltu` at the end of a loop over a table | the bound is unsigned: `i < sizeof(t) / sizeof(t[0])` |
| `(x + 4) + pos` against `x + (pos + 4)` | the grouping is kept: `(x + 4 + pos)` and `(x + pos + 4)` are different code |
| `c.lt.s` in a minimum or maximum | `a < b ? a : b`, `a > b ? a : b`; the MIN and MAX of library.h give `c.le.s` |
| `mov.s` in the slot of `bc1f`, one result | `if (r < 0.0f) { r = 0.0f; } return r;` |
| two loads of the result | `if (r < 0.0f) { return 0.0f; } return r;` |
| `slt; movz` or `movn` | `MIN(len, x)` of ints; `if (x == n) { w = ...; }` on a local |
| no `j` to the last function called, where another function has it | something stands behind the call, or the function begins with `if (!p) { return; }` |
| `lbu` from the caller's stack when the function starts | the parameter is `unsigned char`, though the debug info says `int` |
| `move` of the first register behind `sra; sll; subu` | `a / 2048` followed by `a % 2048` |
| the body of another function inside, and that function as well | it is `inline`, not `static` |
| a constant that isn't folded, `li v1,128; dsll v0,v1,8` | a variable; it leaves no record |
| two line numbers for one call | the last argument had a statement of its own: `frame = a - o * b; f(x, frame);` |
| an address that starts at `t + 16` and has a line of its own for its step | a second counter, `t[nr]` with `nr++` in the body |
| many lines between a `switch` and its first statement | each case has its own body; the compiler merged the equal ones |
| `mult a,s0,a` against `mult a,a,s0` | the order of the factors: `o * lag` against `lag * o` |
| `if` against `?:` for a limit | `if (x < a) { x = b; }` leaves constants alone that `x = x < a ? b : x` folds |
| `x + 16 > 640` in one branch and `x + 160 > 640` in the other | each branch has its own test; only the end is shared |
| `move s3,a2; move s5,s3` at the start | `local = param`: the compiler turns the two around, so s3 is the local and s5 the parameter |

The register of a recorded local says who is who: in render_save_to_mem the second loop counts in s3, and s3 is `offset`, not `i`.

## What the line and scope records give

- **A line per statement.** `.mdebug` has a `$LMn` symbol where each source line starts: its value is the address, its
  index field the line. All 1,897 functions have them. Several can sit at one address: the last is the statement there,
  the others left no code (a brace, a declaration, a statement without effect).
- **A condition has one line however long it is,** so a branch without a line of its own belongs to an expression: `&&`,
  `||`, `?:`.
- **The step of a `for` has the line of its head again.** That is how `for` and `while` are told apart.
- **`} else if (x) {`** is noted at the jump over it, not at the test.
- **Blocks.** N_LBRAC/N_RBRAC mark a nested block only when it has no variables of its own and something was declared in it
  all the same. A call without a prototype does that, because the implicit declaration belongs to the block; so does `extern`.
  The function's own block is marked when no variable is declared at its top. The game called game_SndPlaySystem,
  Magmtx_RotateY and others without a prototype. It matters for floats, which then travel as doubles in integer registers;
  see the table.
- **A nested block with variables isn't marked.** It leaves records without code instead: one for its first line, unless that
  declaration has a value, and one for its closing brace. Which variables are in it isn't recorded.
- **Code moved by the compiler.** Even at -O0 it merges a block into its only predecessor, so a loop's exit code sits at the
  exit test and a lone `return` at the end of the function. The line numbers put it back.
- `show.py NAME` prints lines and blocks now.

### Switches and copies

- The values of `switch` get their stack slots in the order in which the switches end. A slot out of order means that the nesting is
  wrong (render_raster: the switch ends before the code behind it, and each case ends in `continue`).
- `&a[i + n]` and `a + i + n` give different code: one load moves. Try both.
- A structure is copied with `ld/sd` only if its type is aligned to 8 or more, else with `ldl/ldr`.
- `(&p->color)->red` where `p->color.red` gives other code: a macro that takes the address (COLOR2INT, SET_VECTOR).
- An empty branch in a draft in front of an `else`, with a compare of doubles, is usually a plain `if`.
- **Swapped stack slots of two switches** mean that the switches stand one behind the other, not one in the other: the first one ends first and keeps the first slot (game_PlayBound).
- **`case N: break;`** can leave nothing but a wider range test, because the compiler merges it with its neighbours (GSND_PlayHolePre). The Japanese release still has the jumps,
  and its jump tables show such cases, too (GSND_JikkyoBound).

### Tables

- A table of a file that was declared as `name[]` has the record `ar1;0;-1` for its type, whatever its length. All 135 are written that way
  in src/. If ours then comes out too short (DECLARE), the original wrote the zeros at the end out: a closing 0, for example.
- `(&game->score)->point[0]`, as in ADVANTAGE_COURT(&game->score), and `game->score.point[0]` can be different code
  (game_SetServerAndReturner, game_PointProc).

### Local variables

- **`do { } while (0)` in a macro** leaves no code, but it keeps the compiler from moving the end of an outer loop in front of an inner loop's body
  (RwIm3DVertexSetRGBA in game_DrwSpecGround).
- When all loop variables rotate through several registers, and the debug info lists them before a local with a lower place on the stack, they
  were declared `register`. A `register` variable with a constant value leaves no debug record.
- **`register`.** When the debug info lists a local before others that have lower stack offsets, a whole group was declared
  `register`: k, s, scl, grav_k and bl_rs in BALL_MoveFast. Only one of them gets a register; the others go behind the ordinary locals.
- **`for (; x;)`** exists: the jump back has the line of the head, and there is nothing to step (ExAnimStop, RhSkinAnimStopAllAnims).
- **A draft's gotos** around a product may be `x * (c ? -1.0f : 1.0f) > 0.0f`: the compiler moves the product into both arms.
