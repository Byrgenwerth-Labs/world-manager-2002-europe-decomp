// match_dis.h -- instruction text for the R5900 instructions that this compiler emits
//
// dis() leaves the operand that may be an address to its caller: it writes the text with "@" in that place.

#ifndef MATCH_DIS_H
#define MATCH_DIS_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define OP(w) ((w) >> 26)
#define RS(w) ((w) >> 21 & 31)
#define RT(w) ((w) >> 16 & 31)
#define RD(w) ((w) >> 11 & 31)
#define SA(w) ((w) >> 6 & 31)
#define FN(w) ((w) & 63)
#define IMM(w) ((int32_t) (int16_t) (w))

enum { OP_J = 2, OP_JAL = 3, OP_ADDIU = 9, OP_LUI = 15, REG_GP = 28, REG_SP = 29, REG_FP = 30 };

// $8 to $11 carry the fifth to eighth argument, so they are a4 to a7 here.
static const char *const dis_reg[32] = {
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"
};

static const char *const dis_op[64] = {
    [4] = "beq", [5] = "bne", [6] = "blez", [7] = "bgtz", [8] = "addi", [9] = "addiu", [10] = "slti", [11] = "sltiu",
    [12] = "andi", [13] = "ori", [14] = "xori", [15] = "lui", [20] = "beql", [21] = "bnel", [22] = "blezl", [23] = "bgtzl",
    [24] = "daddi", [25] = "daddiu", [26] = "ldl", [27] = "ldr", [30] = "lq", [31] = "sq", [32] = "lb", [33] = "lh",
    [34] = "lwl", [35] = "lw", [36] = "lbu", [37] = "lhu", [38] = "lwr", [39] = "lwu", [40] = "sb", [41] = "sh",
    [42] = "swl", [43] = "sw", [44] = "sdl", [45] = "sdr", [46] = "swr", [49] = "lwc1", [54] = "lqc2", [55] = "ld",
    [57] = "swc1", [62] = "sqc2", [63] = "sd"
};

static const char *const dis_special[64] = {
    [0] = "sll", [2] = "srl", [3] = "sra", [4] = "sllv", [6] = "srlv", [7] = "srav", [8] = "jr", [9] = "jalr",
    [10] = "movz", [11] = "movn", [12] = "syscall", [13] = "break", [15] = "sync", [16] = "mfhi", [17] = "mthi",
    [18] = "mflo", [19] = "mtlo", [20] = "dsllv", [22] = "dsrlv", [23] = "dsrav", [24] = "mult", [25] = "multu",
    [26] = "div", [27] = "divu", [32] = "add", [33] = "addu", [34] = "sub", [35] = "subu", [36] = "and", [37] = "or",
    [38] = "xor", [39] = "nor", [42] = "slt", [43] = "sltu", [44] = "dadd", [45] = "daddu", [46] = "dsub", [47] = "dsubu",
    [56] = "dsll", [58] = "dsrl", [59] = "dsra", [60] = "dsll32", [62] = "dsrl32", [63] = "dsra32"
};

static const char *const dis_fpu[64] = {
    [0] = "add.s", [1] = "sub.s", [2] = "mul.s", [3] = "div.s", [4] = "sqrt.s", [5] = "abs.s", [6] = "mov.s", [7] = "neg.s",
    [13] = "trunc.w.s", [36] = "cvt.w.s", [40] = "max.s", [41] = "min.s", [48] = "c.f.s", [50] = "c.eq.s", [52] = "c.lt.s",
    [54] = "c.le.s", [60] = "c.lt.s", [62] = "c.le.s"
};

static inline int is_branch(uint32_t w)
{
    uint32_t op = OP(w);
    return (op >= 4 && op <= 7) || (op >= 20 && op <= 23) || (op == 1 && (RT(w) & 0xE) == 0) || (op == 1 && (RT(w) & 0x1E) == 0x10)
        || (op == 17 && RS(w) == 8);
}

static inline int is_memory(uint32_t w)
{
    uint32_t op = OP(w);
    return op == 26 || op == 27 || op == 30 || op == 31 || (op >= 32 && op <= 46) || op == 49 || op >= 54;
}

// Names the operation alone, for telling a different instruction from a different operand.
static inline const char *dis_name(uint32_t w)
{
    uint32_t op = OP(w);
    const char *n = NULL;
    if (!w) {
        return "nop";
    }
    if (op == 0) {
        n = dis_special[FN(w)];
        if ((FN(w) == 37 || FN(w) == 45 || FN(w) == 33) && !RT(w)) {
            n = "move";
        }
        if (FN(w) == 35 && !RS(w)) {
            n = "negu";
        }
    } else if (op == 1) {
        static const char *const r[4] = {"bltz", "bgez", "bltzl", "bgezl"}, *const l[4] = {"bltzal", "bgezal", "bltzall", "bgezall"};
        n = (RT(w) & 0x1C) == 0 ? r[RT(w) & 3] : (RT(w) & 0x1C) == 0x10 ? l[RT(w) & 3] : NULL;
    } else if (op == OP_J || op == OP_JAL) {
        n = op == OP_J ? "j" : "jal";
    } else if (op == 17) {
        static const char *const b[4] = {"bc1f", "bc1t", "bc1fl", "bc1tl"};
        n = RS(w) == 0 ? "mfc1" : RS(w) == 4 ? "mtc1" : RS(w) == 2 ? "cfc1" : RS(w) == 6 ? "ctc1" : RS(w) == 8 ? b[RT(w) & 3]
            : RS(w) == 16 ? dis_fpu[FN(w)] : RS(w) == 20 && FN(w) == 32 ? "cvt.s.w" : NULL;
    } else {
        n = dis_op[op];
        if (op == OP_ADDIU && !RS(w)) {
            n = "li";
        }
        if (op == 4 && !RT(w)) {
            n = RS(w) ? "beqz" : "b";
        }
        if (op == 5 && !RT(w)) {
            n = "bnez";
        }
    }
    return n;
}

// Vector unit 0 and the 128-bit instructions, as tools/ee.py writes them: change both. Its --test compares each with the original's assembler.
static const char *const ee_upper[64] = {
    [28] = "mulq", [29] = "maxi", [30] = "muli", [31] = "minii", [32] = "addq", [33] = "maddq", [34] = "addi", [35] = "maddi", [36] =
    "subq", [37] = "msubq", [38] = "subi", [39] = "msubi", [40] = "add", [41] = "madd", [42] = "mul", [43] = "max", [44] = "sub", [45] =
    "msub", [46] = "opmsub", [47] = "mini"
};
static const char *const ee_accumulator[64] = {
    [28] = "mulaq", [30] = "mulai", [32] = "addaq", [33] = "maddaq", [34] = "addai", [35] = "maddai", [36] = "subaq", [37] = "msubaq", [38]
    = "subai", [39] = "msubai", [40] = "adda", [41] = "madda", [42] = "mula", [44] = "suba", [45] = "msuba", [46] = "opmula"
};
static const char *const ee_one[64] = {
    [16] = "itof0", [17] = "itof4", [18] = "itof12", [19] = "itof15", [20] = "ftoi0", [21] = "ftoi4", [22] = "ftoi12", [23] = "ftoi15", [29]
    = "abs", [48] = "move", [49] = "mr32"
};
static const char *const ee_mmi[128] = {
    [0] = "paddw", [1] = "psubw", [2] = "pcgtw", [3] = "pmaxw", [4] = "paddh", [5] = "psubh", [6] = "pcgth", [7] = "pmaxh", [8] = "paddb",
    [9] = "psubb", [10] = "pcgtb", [16] = "paddsw", [17] = "psubsw", [18] = "pextlw", [19] = "ppacw", [20] = "paddsh", [21] = "psubsh", [22]
    = "pextlh", [23] = "ppach", [24] = "paddsb", [25] = "psubsb", [26] = "pextlb", [27] = "ppacb", [30] = "pext5", [31] = "ppac5", [33] =
    "pabsw", [34] = "pceqw", [35] = "pminw", [36] = "padsbh", [37] = "pabsh", [38] = "pceqh", [39] = "pminh", [42] = "pceqb", [48] =
    "padduw", [49] = "psubuw", [50] = "pextuw", [52] = "padduh", [53] = "psubuh", [54] = "pextuh", [56] = "paddub", [57] = "psubub", [58] =
    "pextub", [59] = "qfsrv", [64] = "pmaddw", [66] = "psllvw", [67] = "psrlvw", [68] = "pmsubw", [72] = "pmfhi", [73] = "pmflo", [74] =
    "pinth", [76] = "pmultw", [77] = "pdivw", [78] = "pcpyld", [80] = "pmaddh", [81] = "phmadh", [82] = "pand", [83] = "pxor", [84] =
    "pmsubh", [85] = "phmsbh", [90] = "pexeh", [91] = "prevh", [92] = "pmulth", [93] = "pdivbw", [94] = "pexew", [95] = "prot3w", [96] =
    "pmadduw", [99] = "psravw", [104] = "pmthi", [105] = "pmtlo", [106] = "pinteh", [108] = "pmultuw", [109] = "pdivuw", [110] = "pcpyud",
    [114] = "por", [115] = "pnor", [122] = "pexch", [123] = "pcpyh", [126] = "pexcw"
};
static const char *const ee_second[64] = {
    [0] = "madd", [1] = "maddu", [4] = "plzcw", [16] = "mfhi1", [17] = "mthi1", [18] = "mflo1", [19] = "mtlo1", [24] = "mult1", [25] =
    "multu1", [26] = "div1", [27] = "divu1", [32] = "madd1", [33] = "maddu1", [52] = "psllh", [54] = "psrlh", [55] = "psrah", [60] =
    "psllw", [62] = "psrlw", [63] = "psraw"
};

static inline int dis_ee(uint32_t w, char *out, size_t size)
{
    static const char *const broadcast[7] = {"add", "sub", "madd", "msub", "max", "mini", "mul"}, *const sum[7] = {"adda", "suba", "madda", "msuba", NULL, NULL, "mula"};
    const char *rs = dis_reg[RS(w)], *rt = dis_reg[RT(w)], *rd = dis_reg[RD(w)], *n;
    uint32_t t = RT(w), s = RD(w), d = SA(w), fn = FN(w), op = d << 2 | (fn & 3);
    char where[5] = "", bc = "xyzw"[fn & 3], fs = "xyzw"[w >> 21 & 3], ft = "xyzw"[w >> 23 & 3];
    for (int i = 0, k = 0; i < 4; i++) {
        if (w >> (24 - i) & 1) {
            where[k++] = "xyzw"[i];
            where[k] = 0;
        }
    }
    if (OP(w) == 28) {
        if ((n = ee_second[fn])) {
            int one = !strncmp(n, "mf", 2), move = !strncmp(n, "mt", 2);
            return fn >= 52 ? snprintf(out, size, "%-8s %s,%s,%u", n, rd, rt, SA(w)) : one ? snprintf(out, size, "%-8s %s", n, rd) : move ? snprintf(out, size, "%-8s %s", n, rs)
                : fn == 4 ? snprintf(out, size, "%-8s %s,%s", n, rd, rs) : fn == 26 || fn == 27 ? snprintf(out, size, "%-8s %s,%s", n, rs, rt)
                : snprintf(out, size, "%-8s %s,%s,%s", n, rd, rs, rt);
        }
        int part = fn == 8 ? 0 : fn == 40 ? 1 : fn == 9 ? 2 : fn == 41 ? 3 : -1;
        if (part < 0 || !(n = ee_mmi[32 * part + d])) {
            return 0;
        }
        return strstr(" pmfhi pmflo ", n) ? snprintf(out, size, "%-8s %s", n, rd) : strstr(" pmthi pmtlo ", n) ? snprintf(out, size, "%-8s %s", n, rs)
            : strstr(" pabsw pabsh pext5 ppac5 pexeh prevh pexew prot3w pexch pcpyh pexcw ", n) ? snprintf(out, size, "%-8s %s,%s", n, rd, rt)
            : snprintf(out, size, "%-8s %s,%s,%s", n, rd, rs, rt);
    }
    if (OP(w) != 18) {
        return 0;
    }
    if (!(w >> 25 & 1)) {
        n = RS(w) == 1 ? "qmfc2" : RS(w) == 2 ? "cfc2" : RS(w) == 5 ? "qmtc2" : RS(w) == 6 ? "ctc2" : NULL;
        return n ? snprintf(out, size, "%s%s %s,%s%u", n, w & 1 ? ".i" : "", rt, RS(w) & 1 ? "vf" : "vi", s) : 0;
    }
    if (fn < 28) {
        return snprintf(out, size, "v%s%c.%s vf%u,vf%u,vf%u%c", broadcast[fn >> 2], bc, where, d, s, t, bc);
    }
    if ((n = ee_upper[fn])) {
        return fn < 40 ? snprintf(out, size, "v%s.%s vf%u,vf%u,%c", n, where, d, s, n[strlen(n) - 1] == 'q' ? 'Q' : 'I') : snprintf(out, size, "v%s.%s vf%u,vf%u,vf%u", n, where, d, s, t);
    }
    if (fn == 56) {
        return snprintf(out, size, "vcallms 0x%X", (w >> 6 & 0x7FFF) << 3);
    }
    if (fn < 60) {
        return 0;
    }
    if (d < 7 && sum[d]) {
        return snprintf(out, size, "v%s%c.%s ACC,vf%u,vf%u%c", sum[d], bc, where, s, t, bc);
    }
    if (op < 64 && (n = ee_accumulator[op])) {
        return op < 40 ? snprintf(out, size, "v%s.%s ACC,vf%u,%c", n, where, s, n[strlen(n) - 1] == 'q' ? 'Q' : 'I') : snprintf(out, size, "v%s.%s ACC,vf%u,vf%u", n, where, s, t);
    }
    if (op < 64 && (n = ee_one[op])) {
        return snprintf(out, size, "v%s.%s vf%u,vf%u", n, where, t, s);
    }
    return op == 47 ? snprintf(out, size, "vnop") : op == 59 ? snprintf(out, size, "vwaitq") : op == 56 ? snprintf(out, size, "vdiv Q,vf%u%c,vf%u%c", s, fs, t, ft)
        : op == 57 ? snprintf(out, size, "vsqrt Q,vf%u%c", t, ft) : op == 58 ? snprintf(out, size, "vrsqrt Q,vf%u%c,vf%u%c", s, fs, t, ft)
        : op == 31 ? snprintf(out, size, "vclipw.xyz vf%u,vf%uw", s, t) : op == 61 ? snprintf(out, size, "vmfir.%s vf%u,vi%u", where, t, s)
        : op == 60 ? snprintf(out, size, "vmtir vi%u,vf%u%c", t, s, fs) : 0;
}

static inline void dis(uint32_t w, char *out, size_t size)
{
    uint32_t op = OP(w), fn = FN(w);
    const char *n = dis_name(w), *rs = dis_reg[RS(w)], *rt = dis_reg[RT(w)], *rd = dis_reg[RD(w)];
    if (!n && dis_ee(w, out, size)) {
        return;
    }
    if (!n) {
        snprintf(out, size, ".word    0x%08x", w);
    } else if (!w) {
        snprintf(out, size, "nop");
    } else if (is_branch(w)) {
        if ((op == 4 && !RS(w) && !RT(w)) || op == 17) {
            snprintf(out, size, "%-8s @", n);
        } else if ((op == 4 || op == 5 || op == 20 || op == 21) && RT(w)) {
            snprintf(out, size, "%-8s %s,%s,@", n, rs, rt);
        } else {
            snprintf(out, size, "%-8s %s,@", n, rs);
        }
    } else if (op == 0) {
        if (fn <= 3 || fn >= 56) {
            snprintf(out, size, "%-8s %s,%s,%u", n, rd, rt, SA(w));
        } else if (fn == 8 || fn == 17 || fn == 19) {
            snprintf(out, size, "%-8s %s", n, rs);
        } else if (fn == 9) {
            snprintf(out, size, "%-8s %s", n, rs);
        } else if (fn == 16 || fn == 18) {
            snprintf(out, size, "%-8s %s", n, rd);
        } else if (fn == 12 || fn == 13 || fn == 15) {
            snprintf(out, size, fn == 13 ? "%-8s %u" : "%s", n, w >> 6 & 1023);
        } else if (fn >= 24 && fn <= 27) {
            snprintf(out, size, "%-8s %s,%s,%s", n, rd, rs, rt);
        } else if (!strcmp(n, "move")) {
            snprintf(out, size, "%-8s %s,%s", n, rd, rs);
        } else if (!strcmp(n, "negu")) {
            snprintf(out, size, "%-8s %s,%s", n, rd, rt);
        } else if ((fn >= 4 && fn <= 7) || (fn >= 20 && fn <= 23)) {
            snprintf(out, size, "%-8s %s,%s,%s", n, rd, rt, rs);
        } else {
            snprintf(out, size, "%-8s %s,%s,%s", n, rd, rs, rt);
        }
    } else if (op == OP_J || op == OP_JAL) {
        snprintf(out, size, "%-8s @", n);
    } else if (op == 17) {
        if (RS(w) < 8) {
            snprintf(out, size, "%-8s %s,f%u", n, rt, RD(w));
        } else if (fn >= 48) {
            snprintf(out, size, "%-8s f%u,f%u", n, RD(w), RT(w));
        } else if ((fn >= 5 && fn <= 7) || fn == 4 || fn == 13 || fn == 32 || fn == 36) {
            snprintf(out, size, "%-8s f%u,f%u", n, SA(w), fn == 4 ? RT(w) : RD(w));
        } else {
            snprintf(out, size, "%-8s f%u,f%u,f%u", n, SA(w), RD(w), RT(w));
        }
    } else if (op == OP_LUI) {
        snprintf(out, size, "%-8s %s,@", n, rt);
    } else if (is_memory(w)) {
        if (op == 49 || op == 57) {
            snprintf(out, size, "%-8s f%u,@(%s)", n, RT(w), rs);
        } else if (op == 54 || op == 62) {
            snprintf(out, size, "%-8s vf%u,@(%s)", n, RT(w), rs);
        } else {
            snprintf(out, size, "%-8s %s,@(%s)", n, rt, rs);
        }
    } else if (!strcmp(n, "li")) {
        snprintf(out, size, "%-8s %s,@", n, rt);
    } else {
        snprintf(out, size, "%-8s %s,%s,@", n, rt, rs);
    }
}

#endif
