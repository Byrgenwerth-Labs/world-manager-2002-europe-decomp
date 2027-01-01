<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/banner-dark.svg">
  <img src="docs/readme/banner-light.svg" alt="World Manager 2002. Europe, a build of May 2002. Some lines leave no trace. With the share of its functions and code matched so far." width="100%">
</picture>

<div align="center">

*A byte-matching decompilation of Sven-Goeran Eriksson's World Manager 2002*<br>
*(PlayStation 2, Europe): C that the original compiler turns back*<br>
*into the game's own instructions, function by function.*

</div>

<div align="center">

<sub>[status](docs/status.svg) &nbsp;·&nbsp; [what the code revealed](NOTES.md) &nbsp;·&nbsp; [which C gives which code](docs/idioms.md) &nbsp;·&nbsp; [the source rules](AGENTS.md)</sub>

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-how-it-works-dark.svg">
  <img src="docs/readme/heading-how-it-works-light.svg" alt="How it works" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/how-it-works-dark.svg">
  <img src="docs/readme/how-it-works-light.svg" alt="The source in src/ is compiled again with the original compiler and options, and compared with the original, function by function." width="100%">
</picture>

A byte-matching decompilation of **Sven-Goeran Eriksson's World Manager 2002** for the PlayStation 2, SLES-50794, in the build of 30 May 2002: a football manager game whose matches can be watched and played in 3D. Its executable still has the debug info, so types, names, source files and lines are the originals. It is C, and optimised.

**State: finished but for 31 functions.** 3,355 of the 3,386 C functions of the game's own code compile to the original's bytes, 994,436 of 1,034,504 bytes (96.13 %). The others stand in `notes/open/`, each with what still differs. Five more functions, 684 bytes, are assembly for vector unit 0 in the original. They aren't written.

It shares much code with [World Challenge](https://github.com/Byrgenwerth-Labs/world-challenge-europe-decomp), the same developer's game of a month before, whose source comes from the same tree: 1,024 functions have a name that is there, too, and 368 of them gave this game's bytes without any change.

In 17 of the 31 open functions no instruction differs. A statement of the original left so little behind there that several different ones give the same code, and nothing tells which one is right. The source would have to guess, so they stay open:

<details>
<summary><b>The open functions</b></summary>

| Open function | File | Bytes | Differs in | What |
|---|---|---|---|---|
| SaveDataToCard | `disk.c` | 2,360 | 22 of 591 | the order and registers of the addresses of static variables: none with 22 unused inline functions in front, which a header must have had |
| RepayLoan | `funcs.c` | 180 | 23 of 45 | registers, all but one |
| SafeToDribble | `ko/global98.c` | 1,768 | 11 of 442 | registers, in front of the first loop |
| ball_deflection | `ko/ko4_ball.c` | 2,560 | 93 of 640 | most of them registers |
| player_throwing | `ko/players.c` | 2,008 | 16 of 502 | two registers that are exchanged |
| DisplayBallLine | `ko/polyman.c` | 1,276 | 5 of 319 | the order of the instructions in front of one loop |
| DrawCoachDataBars | `menus/j_mn21.c` | 1,512 | 59 of 378 | where the length of a bar is limited, and statements whose results nothing uses |
| CheckTrainingLevels | `menus/j_mn6.c` | 1,188 | 2 of 297 | the order of two instructions behind a call |
| Func_Tables | `menus/m_mn10.c` | 28 | 8 of 7 | the registers, and where the result is loaded |
| Init_M_MN18 | `menus/m_mn18.c` | 4,372 | 26 of 1,093 | the places on the stack where nine addresses are kept |
| Draw_TheCoverage | `menus/m_mn31.c` | 52 | 1 of 13 | a loop that never runs; what it did can't be seen |
| SetUpFinalists | `pmw/fixture.c` | 1,392 | 106 of 348 | most of them registers |
| PickSpareShirts | `pmw/managers.c` | 520 | 16 of 130 | registers, and where one jump goes |
| CreateRandomCoach | `pmw2/training.c` | 1,632 | 16 of 408 | a loop over the languages of a nation has lost its contents |
| GetTacticPosTextByCalculation | `funcs.c` | 1,136 | 0 of 284 | through which variable one number is returned can't be seen |
| check_proximity | `ko/global.c` | 148 | 0 of 37 | a statement in front of two `return -1;` can't be seen |
| CheckForShortPass | `ko/global98.c` | 540 | 0 of 135 | the form of one condition can't be seen |
| IG_P_PauseMenu | `martmenu/p_pause.c` | 3,832 | 0 of 958 | two start values that nothing reads are guesses |
| IGTacticsMenu | `martmenu/s_mn0.c` | 5,132 | 0 of 1,283 | a statement in an empty branch can't be seen |
| JMN2Special | `menus/j_mn2.c` | 1,432 | 0 of 358 | a test, and what was divided by 178, can't be seen |
| Draw_TheGraphics | `menus/m_mn29.c` | 1,168 | 0 of 292 | what was divided by 10, three times, can't be seen |
| Func_StatDown | `menus/m_mn30.c` | 204 | 0 of 51 | a statement that needed a 1 can't be seen |
| Func_StatUp | `menus/m_mn30.c` | 204 | 0 of 51 | a statement that needed a 1 can't be seen |
| QPredict2_CalcTeamPerformances | `menus/predict1.c` | 952 | 0 of 238 | what was divided can't be seen |
| SetConfidence | `pmw/access.c` | 48 | 0 of 12 | two tests that left no code can't be seen |
| SetMatchFitness | `pmw/access.c` | 48 | 0 of 12 | two tests that left no code can't be seen |
| StoreFixture | `pmw/fixture.c` | 284 | 0 of 71 | two tests that left no code can't be seen |
| CreateBufferItem | `pmw/play.c` | 1,884 | 0 of 471 | a value that is worked out twice and dropped once |
| AIAgeInjuries | `pmw2/fitness.c` | 752 | 0 of 188 | four tests whose content can't be seen, two of them of random numbers |
| DoDiet | `pmw2/fitness.c` | 860 | 0 of 215 | what was divided by 100 can't be seen |
| CalcPotentialImprovement | `pmw2/training.c` | 596 | 0 of 149 | three statements are guesses |

</details>

An instruction that stands at another place counts twice, once where it is missing and once where it is too much, so 8 of 7 is possible. A function that matches can still have a form that is a guess: NOTES.md, "Accepted forms", has each of them with its evidence.

NOTES.md says how the compiler was found, what the executable holds, which odd forms the source has and why, and what is still open.

<a id="setup"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-setup-dark.svg">
  <img src="docs/readme/heading-setup-light.svg" alt="Setup" width="100%">
</picture>

1. Put the game's executable, `SLES_507.94`, in `orig/` (7,503,447 bytes). SHA-1: `ec3b14165d519939233f2ed5f7063ac4b863ac8b`
2. Unpack these three compilers into folders of their names under one folder in WSL, and enter it as "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL:

   | File | SHA-1 |
   |---|---|
   | `ee-gcc2.9-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1.exe`, SN's compiler | `401245d4d6e54dd8028ee7e799ca97e3d8de18a1` |
   | `ee-gcc2.9-991111/ee/bin/as`, Sony's assembler | `97bacf4d891313c7aa696215d1c3cab11ed74c78` |
   | `ee-gcc2.9-991111a/bin/ee-gcc`, Sony's, only as the preprocessor | `df20c0ccd691b54780edfd9c51c836d3b7deb0cc` |

   SN's program is a Windows one and runs through WSL as it is. The scripts are written for Windows; plain Linux isn't tested.
3. `python tools/extract.py`, then `python tools/build.py --types`: all 2,694 layout checks must pass.
4. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
5. `python tools/compare.py` must say `3355 of 3386 functions match (994,436 of 1,034,504 bytes, 96.13%); 5 more have a body of assembly and are counted apart, 0 of them are written and identical; 1 files count without their lost texts` and end with exit code 0, and `wsl.exe -e build/bin/rules` must report 0 [match] findings. The 31 functions that are missing are no error; one that differs is.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

<a id="working-on-a-function"></a>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-working-dark.svg">
  <img src="docs/readme/heading-working-light.svg" alt="Working on a function" width="100%">
</picture>

```
python tools/show.py GetTextAddr                # instructions with source lines, variables with registers
python tools/show.py menus/a_mn1.c              # a file's functions, in order
python tools/texts.py GetTextAddr               # the texts that a function, or a file, uses
python tools/compare.py --todo 20               # the smallest functions still to do
python tools/compare.py                         # the gate: build what changed and compare everything
python tools/records.py mfunc.c                 # variables and blocks in the debug info, ours against the original's (no file: all of src/)
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match GetTextAddr                     # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match mfunc.c                         # one line for each function in the file
build/bin/draft mfunc.c                         # the variables at the top of a file, with their values
build/bin/near keeper_push                      # near-twins in this game
build/bin/rules                                 # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- A name that several files have is written with its file: `match menus/a_mn1.c Func_Done`.
- Below a MATCH, `structure:` means that the bytes are right but the records of the lines suggest another form of source.
- `CONSTANTS`, `ORDER`, `VALUE` and `DECLARE` lines are about the constants and variables of a file as a whole. They count.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, every address points at the same function, variable or constant as in the original, and it declares the same static variables. It must also pass the [match] rules (`rules`); until then it stands in `notes/open/`, not in `src/`.

<table>
<tr>
<td>
<details>
<summary><b>The progress map</b></summary>

<img src="docs/status.svg" alt="Progress map" width="780">

<sub>Left: every function in address order; green is matched, yellow-green is open. Right: every source file, sized by its functions, filled from the bottom with its matched share. Grey is assembly in the original, which is counted apart. `python tools/status_chart.py` redraws it from `config/functions.csv` and `notes/open/`. `python tools/progress_report.py FILE` writes an objdiff report for [ByteMatch](https://bytematch.dev); it counts every function, the libraries included.</sub>

<!-- status:figures -->3,355 of 3,386 functions matched (99.08%), 994,436 of 1,034,504 bytes (96.13%).

<!-- whole:figures -->With the libraries that the program contains: 3,899 of 4,054 functions (96.18%), 1,093,436 of 1,166,916 bytes (93.70%). [ByteMatch](https://bytematch.dev/Byrgenwerth-Labs/world-manager-2002-europe-decomp) shows these.

<!-- linked:figures -->Linked: 72 of 145 files, 257,424 of 1,035,188 bytes (24.87%), come out of the linker as they are in the original, with their constants and variables. [`config/linked.csv`](config/linked.csv) says why the others don't yet: a function is open, or variables stand in another order. `python tools/link.py --write` repeats it, after `tools/compare.py`. What this project doesn't have is known to the linker only by its address.

</details>
<details>
<summary><b>What is missing</b></summary>

The map and the first line of figures count the code of `src/`: 1,034,504 of the 1,178,888 bytes of code in the executable (88%). The rest isn't here:

| What | Functions | Bytes | |
|---|---|---|---|
| Functions of the game that are assembly in the original | 5 | 684 | listed in `config/original_asm.csv` |
| Libraries that come with the tools: Sony's, the C library, GCC's | 72 | 12,800 | part of every PS2 game |
| Without a name: the space between functions, and small pieces of the libraries |  | 7,028 |  |

The programs for the vector units, 4,016 bytes, are here: 1 file in [`vu/`](vu), in the language of Sony's assembler. `python tools/vu.py check orig/SLES_507.94 vu` compares them with the original, and all are identical. The figures don't count them.

More of the program's code is in [`named/`](named), compared by the functions' names alone, because it has no debug info or isn't the studio's: those parts of Sony's libraries, of the C library (newlib) and of GCC's own functions that are solved in one of these projects and have exactly the same instructions here (`named/shared/`). Of its 596 functions 544 match (99,000 bytes), with everything they refer to; 52 still differ. `python tools/named.py` compiles and compares them, and [`config/named.csv`](config/named.csv) lists each with its state. These are first versions; the names of types, members, parameters and of some files are ours. The map doesn't count them; the figures with the libraries do. newlib and GCC's library are other people's work under their own licences: `named/shared/newlib/COPYING.NEWLIB`, `named/shared/newlib/COPYING.GCC` and the heads of the files.

[`config/left_out.csv`](config/left_out.csv) names every function of it.

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

</details>
<details>
<summary><b>What counts</b></summary>

3,391 functions, 1,035,188 bytes, in 145 C files, five of the functions assembly, and 13 more files that hold only variables: all of the game's own code. GCC's library, newlib and Sony's libraries are not among them; `named/` has a part of these (NOTES.md, "What the executable holds").

</details>
<details>
<summary><b>Compiler</b></summary>

| | |
|---|---|
| Compiler | SN Systems ProDG for PS2, `ee-gcc2.9-991111b` (`cc1.exe`), C |
| Assembler | Sony's `as` of 2.9-ee-991111 |
| Preprocessor | Sony's `2.9-ee-991111a` |
| Flags | `-O2 -g -G0` for all files, assembler `-g -G0` |

</details>
<details>
<summary><b>Layout</b></summary>

| Path | |
|---|---|
| `src/` | the decompiled C, in the original's folders: `src/` is its `C:\Work\psx2\pm2001\` |
| `include/types.h`, `functions.h`, `globals.h` | generated from the debug info; don't edit |
| `include/library.h` | what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | names of ours for numbers that several files use |
| `config/functions.csv`, `files.csv`, `headers.csv`, `header_lines.csv`, `variables.csv`, `symbols.csv` | generated by `extract.py` |
| `config/accepted.csv`, `proposed.csv` | places with odd forms: those that are accepted, function by function, and those of the open functions, whose content can't be seen |
| `config/original_asm.csv` | the functions that are assembly in the original |
| `config/inlines.csv` | which inline function stands on which lines of a header |
| `config/lost_texts.csv` | texts of the original whose code is lost, so that `src/` can't have them |
| `config/toolchain.json` | compiler, flags, the original's folder, the encoding |
| `docs/idioms.md` | which C gives which instructions. The first section comes from World Challenge, the sister game |
| `notes/open/` | the best version of each function that isn't in `src/`, `NAME.c` |
| `NOTES.md` | what is known about the game and the compiler, and what is open |
| `AGENTS.md` | the source rules |

</details>
<details>
<summary><b>Is the comparison to be trusted?</b></summary>

There are two comparers, `tools/compare.py` and `build/bin/match`, written apart from each other. Two programs test them; run `tools/compare.py` first:

```
python tools/tests/pairtest.py                  # change addresses in the matching functions of the original, one at a time
wsl.exe -e build/bin/mutate -s src              # plant mistakes in the source, one in each function, three times. Exit code 1: some changes still match
```

NOTES.md, "Tests of the tools", says what came out.

The tools have tests of their own: `bash tools/selftest.sh FOLDER`, in WSL, where FOLDER is that of [Hard Hitter Tennis's decompilation](https://github.com/Byrgenwerth-Labs/hard-hitter-tennis-decomp), the project they come from. They need that game's executable in its `orig/`, and its compiler, `ee-gcc2.96`, beside this game's. One part of them plants mistakes in a copy of World Challenge's decompilation: `HH_PLANT` is its folder in WSL, with the executable in its `orig/`; without it `worldchallenge-decomp` beside this folder is taken.

</details>
<details>
<summary><b>Credits</b></summary>

The tools come from the earlier projects of the same series, [Hard Hitter Tennis](https://github.com/Byrgenwerth-Labs/hard-hitter-tennis-decomp) first, by way of [World Challenge](https://github.com/Byrgenwerth-Labs/world-challenge-europe-decomp), whose source helped with this one.

</details>
<details>
<summary><b>Licence</b></summary>

The project's own work is dedicated to the public domain under [CC0 1.0](LICENSE). That isn't every file: [LICENSE](LICENSE) names what it doesn't cover, among it code and libraries by others, which keep their own licences (some the GNU General Public License), the pictures of this page, and the game itself.

</details>
<details>
<summary><b>Disclaimer</b></summary>

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The texts and tables that stand in the code are here, because the source doesn't match without them. They belong to their owners.
This is an unofficial project, not connected with the game's developer or publishers, or with anybody whose name it uses.

Rights holders who have a concern about this repository can write to the e-mail address on
[the organization's GitHub profile](https://github.com/Byrgenwerth-Labs).

</details>
</td>
</tr>
</table>
