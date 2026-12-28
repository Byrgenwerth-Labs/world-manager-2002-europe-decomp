// library.h -- what the game uses of other people's libraries
//
// Written by hand. Sony's functions have no recorded prototypes, and no header of theirs was at hand. Theirs are written from general knowledge of the
// libraries, with the types of types.h. The calls confirm how many parameters there are and which are floats, nothing more. Add a function here when a
// new one turns up.

#ifndef HH_LIBRARY_H
#define HH_LIBRARY_H

#include "types.h"

#ifndef NULL
#define NULL 0
#endif
#define TRUE 1
#define FALSE 0

// C library (newlib)
#define va_start(ap, last) \
    ((ap) = ((va_list) __builtin_next_arg(last) \
            - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)))    // stdarg.h of the compiler (va-mips.h, for the EABI)
#define va_arg(ap, type) (*(type *) (((ap) += 8) - 8))
#define va_end(ap) ((void) 0)

// stdio.h: putchar() writes into the buffer by itself and calls __swbuf() when that is full. Warning() has these instructions, one for one
extern struct _reent *_impure_ptr;
int __swbuf(int c, FILE *fp);
#define stdout (_impure_ptr->_stdout)
#define __sputc(c, p) \
    (--(p)->_w < 0 ? \
        (p)->_w >= (p)->_lbfsize ? \
            (*(p)->_p = (c)), *(p)->_p != '\n' ? \
                (int) *(p)->_p++ : \
                __swbuf('\n', p) : \
            __swbuf((int) (c), p) : \
        (*(p)->_p = (c), (int) *(p)->_p++))
#define putc(x, fp) __sputc(x, fp)
#define putchar(x) putc(x, stdout)

int sprintf(char *str, const char *format, ...);
int fflush(FILE *fp);
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
char *strcat(char *dst, const char *src);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
size_t strlen(const char *s);
char *strstr(const char *s, const char *find);
int puts(const char *s);
void qsort(void *base, size_t n, size_t size, int (*compare)(const void *, const void *));
// ctype.h
extern const char _ctype_[];                               // what kind of character each one is; 2: a small letter
#define toupper(c) ({ int __x = (c); ((_ctype_ + 1)[__x] & 2) ? __x - 'a' + 'A' : __x; })

int atoi(const char *s);
int abs(int x);                                            // GCC puts it into the code itself
int rand(void);
void *malloc(size_t nbytes);
void free(void *aptr);
void exit(int status);
double sqrt(double x);
double acos(double x);
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double floor(double x);
double fabs(double x);
float sqrtf(float x);
float sinf(float x);
float cosf(float x);
float atan2f(float y, float x);
float logf(float x);
float fabsf(float x);

// Sony: the buttons of a pad, a bit for each
#define SCE_PADL2 0x0001
#define SCE_PADR2 0x0002
#define SCE_PADL1 0x0004
#define SCE_PADR1 0x0008
#define SCE_PADRup 0x0010       // triangle
#define SCE_PADRright 0x0020    // circle
#define SCE_PADRdown 0x0040     // cross
#define SCE_PADRleft 0x0080     // square
#define SCE_PADselect 0x0100
#define SCE_PADstart 0x0800
#define SCE_PADLup 0x1000
#define SCE_PADLright 0x2000
#define SCE_PADLdown 0x4000
#define SCE_PADLleft 0x8000

// Sony: the numbers of the GS's registers, which follow the value of each in a packet
#define SCE_GS_PRIM 0x00
#define SCE_GS_RGBAQ 0x01
#define SCE_GS_UV 0x03
#define SCE_GS_XYZF2 0x04
#define SCE_GS_XYZ2 0x05
#define SCE_GS_TEX0_1 0x06
#define SCE_GS_TEX0_2 0x07
#define SCE_GS_CLAMP_1 0x08
#define SCE_GS_CLAMP_2 0x09
#define SCE_GS_TEX1_1 0x14
#define SCE_GS_TEX1_2 0x15
#define SCE_GS_XYOFFSET_1 0x18
#define SCE_GS_PRMODECONT 0x1A
#define SCE_GS_PRMODE 0x1B
#define SCE_GS_MIPTBP1_1 0x34
#define SCE_GS_MIPTBP2_1 0x36
#define SCE_GS_TEXA 0x3B
#define SCE_GS_FOGCOL 0x3D
#define SCE_GS_TEXFLUSH 0x3F
#define SCE_GS_SCISSOR_1 0x40
#define SCE_GS_ALPHA_1 0x42
#define SCE_GS_ALPHA_2 0x43
#define SCE_GS_DIMX 0x44
#define SCE_GS_DTHE 0x45
#define SCE_GS_COLCLAMP 0x46
#define SCE_GS_TEST_1 0x47
#define SCE_GS_TEST_2 0x48
#define SCE_GS_PABE_1 0x49
#define SCE_GS_FBA_1 0x4A
#define SCE_GS_FBA_2 0x4B
#define SCE_GS_FRAME_1 0x4C
#define SCE_GS_FRAME_2 0x4D
#define SCE_GS_ZBUF_1 0x4E
#define SCE_GS_ZBUF_2 0x4F
#define SCE_GS_BITBLTBUF 0x50
#define SCE_GS_TRXPOS 0x51
#define SCE_GS_TRXREG 0x52
#define SCE_GS_TRXDIR 0x53
#define SCE_GS_FINISH 0x61

// ... and their contents
#define SCE_GS_SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u_long) (prim) | ((u_long) (iip) << 3) | ((u_long) (tme) << 4) | ((u_long) (fge) << 5) | ((u_long) (abe) << 6) \
            | ((u_long) (aa1) << 7) | ((u_long) (fst) << 8) | ((u_long) (ctxt) << 9) | ((u_long) (fix) << 10))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u_long) (tbp) | ((u_long) (tbw) << 14) | ((u_long) (psm) << 20) | ((u_long) (tw) << 26) | ((u_long) (th) << 30) \
            | ((u_long) (tcc) << 34) | ((u_long) (tfx) << 35) | ((u_long) (cbp) << 37) | ((u_long) (cpsm) << 51) \
            | ((u_long) (csm) << 55) | ((u_long) (csa) << 56) | ((u_long) (cld) << 61))
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u_long) (nloop) | ((u_long) (eop) << 15) | ((u_long) (pre) << 46) | ((u_long) (prim) << 47) | ((u_long) (flg) << 58) \
            | ((u_long) (nreg) << 60))
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16) | ((u_long) (a) << 24) | ((u_long) (q) << 32))
#define SCE_GS_SET_UV(u, v) ((u_long) (u) | ((u_long) (v) << 16))
#define SCE_GS_SET_XYZ(x, y, z) ((u_long) (x) | ((u_long) (y) << 16) | ((u_long) (z) << 32))
#define SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) \
    ((u_long) (lcm) | ((u_long) (mxl) << 2) | ((u_long) (mmag) << 5) | ((u_long) (mmin) << 6) | ((u_long) (mtba) << 9) \
            | ((u_long) (l) << 19) | ((u_long) (k) << 32))
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long) (sbp) | ((u_long) (sbw) << 16) | ((u_long) (spsm) << 24) | ((u_long) (dbp) << 32) | ((u_long) (dbw) << 48) \
            | ((u_long) (dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long) (ssax) | ((u_long) (ssay) << 16) | ((u_long) (dsax) << 32) | ((u_long) (dsay) << 48) | ((u_long) (dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long) (rrw) | ((u_long) (rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long) (xdr))
#define SCE_VIF1_SET_NOP(irq) ((u_int) (irq) << 31)
#define SCE_VIF1_SET_MSKPATH3(msk, irq) ((u_int) (msk) | ((u_int) 0x06 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_FLUSHA(irq) (((u_int) 0x13 << 24) | ((u_int) (irq) << 31))
#define SCE_VIF1_SET_DIRECT(count, irq) ((u_int) (count) | ((u_int) 0x50 << 24) | ((u_int) (irq) << 31))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long) (ofx) | ((u_long) (ofy) << 32))
#define SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst) \
    ((u_long) (ate) | ((u_long) (atst) << 1) | ((u_long) (aref) << 4) | ((u_long) (afail) << 12) | ((u_long) (date) << 14) \
            | ((u_long) (datm) << 15) | ((u_long) (zte) << 16) | ((u_long) (ztst) << 17))
#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u_long) (wms) | ((u_long) (wmt) << 2) | ((u_long) (minu) << 4) | ((u_long) (maxu) << 14) | ((u_long) (minv) << 24) \
            | ((u_long) (maxv) << 34))
#define SCE_GS_SET_ZBUF(zbp, psm, zmsk) ((u_long) (zbp) | ((u_long) (psm) << 24) | ((u_long) (zmsk) << 32))
#define SCE_GS_SET_TEXA(ta0, aem, ta1) ((u_long) (ta0) | ((u_long) (aem) << 15) | ((u_long) (ta1) << 32))
#define SCE_GS_SET_FOGCOL(r, g, b) ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16))
#define SCE_GS_SET_ALPHA(a, b, c, d, fix) \
    ((u_long) (a) | ((u_long) (b) << 2) | ((u_long) (c) << 4) | ((u_long) (d) << 6) | ((u_long) (fix) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1) \
    ((u_long) (scax0) | ((u_long) (scax1) << 16) | ((u_long) (scay0) << 32) | ((u_long) (scay1) << 48))
#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u_long) (fbp) | ((u_long) (fbw) << 16) | ((u_long) (psm) << 24) | ((u_long) (fbmask) << 32))
#define SCE_GIF_PACKED_AD 0x0E                             // a register's value and its number

// The instruction that waits until all stores are done. C can't give it; the macro's name is ours
#define SYNC() __asm__ __volatile__("sync.l")
// Sony's macro for the end of an interrupt handler (eekernel.h)
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

// Sony: the EE's registers, with the names of its eeregs.h. volatile: they change by themselves, and the original reads and writes each one as often as
// the source does
#define T0_COUNT ((volatile u_int *) 0x10000000)
#define T0_MODE ((volatile u_int *) 0x10000010)
#define T0_COMP ((volatile u_int *) 0x10000020)
#define IPU_CMD ((volatile u_int *) 0x10002000)              // image processing unit
#define IPU_CTRL ((volatile u_int *) 0x10002010)
#define IPU_BP ((volatile u_int *) 0x10002020)
#define GIF_MODE ((volatile u_int *) 0x10003010)
#define VIF1_FBRST ((volatile u_int *) 0x10003C10)
#define VIF1_STAT ((volatile u_int *) 0x10003C00)
#define VIF1_FIFO ((volatile u_long128 *) 0x10005000)
#define D1_CHCR ((volatile u_int *) 0x10009000)              // channel 1, to vector unit 1
#define D1_MADR ((volatile u_int *) 0x10009010)
#define D1_QWC ((volatile u_int *) 0x10009020)
#define D1_TADR ((volatile u_int *) 0x10009030)
#define D2_CHCR ((volatile u_int *) 0x1000A000)              // channel 2, to the graphics interface
#define D2_QWC ((volatile u_int *) 0x1000A020)
#define D2_TADR ((volatile u_int *) 0x1000A030)
#define D3_CHCR ((volatile u_int *) 0x1000B000)              // channel 3, from the image processing unit
#define D3_MADR ((volatile u_int *) 0x1000B010)
#define D3_QWC ((volatile u_int *) 0x1000B020)
#define D4_CHCR ((volatile u_int *) 0x1000B400)              // channel 4, to the image processing unit
#define D4_MADR ((volatile u_int *) 0x1000B410)
#define D4_QWC ((volatile u_int *) 0x1000B420)
#define D4_TADR ((volatile u_int *) 0x1000B430)
#define D_CTRL ((volatile u_int *) 0x1000E000)
#define D_STAT ((volatile u_int *) 0x1000E010)
#define D_ENABLER ((volatile u_int *) 0x1000F520)            // which DMA channels are held, to read
#define D_ENABLEW ((volatile u_int *) 0x1000F590)            // the same, to write
#define GS_PMODE ((volatile u_long *) 0x12000000)          // which of the GS's two pictures are shown
#define GS_CSR ((volatile u_long *) 0x12001000)            // the GS's status: bit 13 says which field is shown

// Sony: values that the functions below take, with the names of its headers. No header of Sony's was at hand: the names are from general knowledge
#define SCE_RDONLY 0x0001                                  // sceOpen, sceMcOpen
#define SCE_WRONLY 0x0002
#define SCE_RDWR 0x0003
#define SCE_CREAT 0x0200
#define SCE_TRUNC 0x0400
#define SCE_SEEK_SET 0                                     // sceLseek
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2
#define SCECdINIT 0                                        // sceCdInit
#define SCECdSpinNom 1                                     // sceCdRMode.spindlctrl
#define SCECdComplete 2                                    // sceCdDiskReady: the drive has finished
#define SCECdFuncRead 1                                    // what the function of sceCdCallback() is told: a read is over
#define SCECdSecS2048 0                                    // sceCdRMode.datapattern: only the 2048 bytes of data of each sector
#define sceMcTypePS2 2                                     // sceMcGetInfo: the kind of card
#define sceMcResSucceed 0                                  // the results that sceMcSync hands over; from 0 on also a number of bytes or files
#define sceMcResChangedCard (-1)                           // another card than at the last call
#define sceMcResNoFormat (-2)
#define sceMcResNoEntry (-4)                               // no such file; of sceMcMkdir: the directory is there already
#define STMBLK 1                                           // sceCdStRead: wait for the data
#define WRITEBACK_DCACHE 0                                 // FlushCache
#define INTC_VBLANK_S 2                                    // AddIntcHandler: the start of the vertical blank
#define DMAC_GIF 2                                         // AddDmacHandler
#define DMAC_FROM_IPU 3
#define SCE_DMA_VIF1 1                                     // sceDmaGetChan
#define SCE_DMA_GIF 2
#define SCE_GS_NOINTERLACE 0                               // sceGsResetGraph
#define SCE_GS_INTERLACE 1
#define SCE_GS_NTSC 2
#define SCE_GS_PAL 3
#define SCE_GS_FIELD 0
#define SCE_GS_FRAME 1
#define SCE_GS_CLEAR 1                                     // sceGsSetDefDBuff
#define SCE_GS_PSMCT32 0                                   // how the GS stores pixels
#define SCE_GS_PSMCT24 1
#define SCE_GS_PSMCT16 2
#define SCE_GS_PSMCT16S 10
#define SCE_GS_PSMT8 19                                    // a number for each pixel, of a colour in a table
#define SCE_GS_PSMT4 20
#define SCE_GS_PSMZ32 48                                   // and depths
#define SCE_GS_PSMZ24 49
#define SCE_GS_PSMZ16 50
#define SCE_GS_PSMZ16S 58
#define scePadReqStateComplete 0                           // scePadGetReqState
#define scePadReqStateFaild 1                              // Sony's spelling
#define scePadStateDiscon 0                                // scePadGetState
#define scePadStateFindCTP1 2
#define scePadStateExecCmd 5
#define scePadStateStable 6
#define DMAC_VIF1 1                                        // AddDmacHandler
#define rSdInit 0x8000                                     // sceSdRemote: which function of libsd it calls
#define rSdSetParam 0x8010
#define rSdSetSwitch 0x8030
#define rSdSetAddr 0x8050
#define rSdVoiceTrans 0x80D0
#define rSdBlockTrans 0x80E0
#define rSdVoiceTransStatus 0x80F0
#define rSdBlockTransStatus 0x8100
#define SD_TRANS_MODE_WRITE 0                              // rSdVoiceTrans
#define SD_TRANS_MODE_STOP 2                               // rSdBlockTrans
#define SD_TRANS_MODE_WRITE_FROM 3
#define SD_BLOCK_LOOP 0x10
#define SD_VP_VOLL 0                                       // rSdSetParam, with the core and twice the voice: the volume, left and right, and the pitch
#define SD_VP_VOLR 0x100
#define SD_VP_PITCH 0x200
#define SD_P_MVOLL 0x980                                   // and with the core alone: the volume of all
#define SD_P_MVOLR 0xA80
#define SD_P_BVOLL 0xF80                                   // and of the sound that rSdBlockTrans plays
#define SD_P_BVOLR 0x1080
#define SD_S_KON 0x1500                                    // rSdSetSwitch: starts voices, one bit for each
#define SD_S_KOFF 0x1600                                   // and stops them
#define SD_VA_SSA 0x2040                                   // rSdSetAddr: where the sample of a voice begins

// The same place in memory, past the data cache. The name is ours
#define UNCACHED(p) ((__typeof__(p)) ((u_int) (p) + 0x20000000))

// Sony: kernel, files, serial interface to the I/O processor
void FlushCache(int operation);
int DIntr(void);
int EIntr(void);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
int AddDmacHandler(int channel, int (*handler)(int), int next);
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);
int CreateSema(struct SemaParam *param);
int DeleteSema(int id);
int SignalSema(int id);
int WaitSema(int id);
int CreateThread(struct ThreadParam *param);
int DeleteThread(int thread);
int StartThread(int thread, void *arg);
int TerminateThread(int thread);
int GetThreadId(void);
int ChangeThreadPriority(int thread, int priority);
int RotateThreadReadyQueue(int priority);
int iWakeupThread(int thread);
extern void *_gp;    // the linker's: only its address means something. A thread starts with it in $gp
extern char _heap_size;    // the linker's: its address is the size of the memory behind the program
int sceOpen(const char *name, int flags, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int size);
int sceLseek(int fd, int offset, int whence);
int sceFsReset(void);
void sceSifInitRpc(unsigned int mode);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifDmaStat(unsigned int id);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifLoadModule(const char *name, int args, const char *argp);
int sceSifInitIopHeap(void);
void *sceSifAllocIopHeap(unsigned int size);
void *sceSifAllocSysMemory(int type, unsigned int size, void *addr);
int sceSifFreeIopHeap(void *addr);
int sceSifLoadIopHeap(const char *name, void *addr);

// Sony: disc
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdGetError(void);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p);
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode);
int sceCdSync(int mode);
void *sceCdCallback(void (*func)(int));
int sceCdInitEeCB(int priority, void *stack, int stack_size);

// Sony: graphics and DMA
// VSync: not declared: its calls, in DelayWithInput (menus/menucont.c) and DebugEscape (pmw/buildplr.c), had no declaration in sight.
// It isn't in Sony's documents: the name is all that is known
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsResetPath(void);
sceGsGParam *sceGsGetGParam(void);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
int (*sceGsSyncVCallback(int (*function)(int)))(int);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsPutDrawEnv(sceGifTag *giftag);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff *db, int id);
int sceGsSetDefTexEnv(sceGsTexEnv *tex, int flush, short tbp0, short tbw, short psm, short w, short h, short tfx, short cbp, short cpsm, short cld, short filter);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr);
int sceGsSetDefStoreImage(sceGsStoreImage *image, short sbp, short sbw, short spsm, short x, short y, short w, short h);
int sceGsExecStoreImage(sceGsStoreImage *image, u_long128 *dstaddr);
int sceDmaReset(int mode);
sceDmaChan *sceDmaGetChan(int id);
void sceDmaSend(sceDmaChan *d, void *tag);
void sceDmaSendN(sceDmaChan *d, void *addr, int size);
int sceDevVif0Reset(void);
int sceDevVu0Reset(void);

// Sony: vector unit 0
int sceVpu0Reset(void);
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1);
void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);
void sceVu0UnitMatrix(sceVu0FMATRIX m);
void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);
void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2);
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode);
void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1, int mode);
void sceVu0RotTransPersN(sceVu0IVECTOR *v0, sceVu0FMATRIX m, sceVu0FVECTOR *v1, int n, int mode);

// Sony: memory card
int sceMcInit(void);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcSeek(int fd, int offset, int whence);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcDelete(int port, int slot, const char *name);
int sceMcFormat(int port, int slot);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);
int sceMcGetEntSpace(int port, int slot, const char *path);


// Sony: controllers, sound
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadRead(int port, int slot, unsigned char *rdata);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadSetActDirect(int port, int slot, const unsigned char *data);
int sceSdRemoteInit(void);
int sceSdRemote(int mode, ...);
int sceSdRemoteCallbackInit(int priority);

// The game's own program for VU1, from an assembler file. The names are in the symbol table, the types aren't recorded. Each packet ends where the label behind
// it stands, and the three matrices are the end of the constants
extern u_long128 VU1_DMA_ConstData[];
extern sceVu0FMATRIX VU1_DMA_WorldScreenMatrix;
extern sceVu0FMATRIX VU1_DMA_WorldClipMatrix;
extern sceVu0FMATRIX VU1_DMA_ClipScreenMatrix;
extern u_long128 VU1_DMA_EndConstData[];
extern u_long128 VU1_DMA_Program[];                        // at the same address: the program itself
extern u_long128 VU1_DMA_RedoProgram[];
extern u_long128 VU1_DMA_EndRedoProgram[];

#endif
