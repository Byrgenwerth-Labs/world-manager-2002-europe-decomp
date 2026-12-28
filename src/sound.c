// sound.c -- the sounds of the menus and of a match, all from one file that is loaded at the start

#include "common.h"

#define SAMPLES_START 0x15010    // in sound memory, where SOUND.SAM begins
#define SAMPLE_HEADER 64         // bytes in front of the sound itself
#define SAMPLE_VOICES 24         // of each of the two cores

static int GetSampleAddr(int Sample);
static int GetSampleSize(int Sample);
static int GetNoSamples(void);
static void PlaySample(int Core, int Voice, int Sample);
static void PlaySampleVol(int Core, int Voice, int Sample, int Vol);
static void StopSample(int Core, int Voice);
static void Volume(int Controll, int Vol);
static int TallyAllSamples(void);
static void LoadSamples_IOP(void);

static SampleDataT SampleData[] = {
    { 0, 4272 },
    { 4272, 2080 },
    { 6352, 3856 },
    { 10208, 1328 },
    { 11536, 624 },
    { 12160, 736 },
    { 12896, 912 },
    { 13808, 4464 },
    { 18272, 928 },
    { 19200, 672 },
    { 19872, 47072 },
    { 66944, 2400 },
    { 69344, 5184 },
    { 74528, 11520 },
    { 86048, 73232 },
    { 159280, 106128 },
    { 265408, 72272 },
    { 337680, 95648 },
    { 433328, 76048 },
    { 509376, 113872 },
    { 623248, 80592 },
    { 703840, 76256 },
    { 780096, 90608 },
    { 870704, 160000 },
    { 1030704, 58416 },
    { 1089120, 8288 },
    { -1, -1 }
};
int CrowdSoundLevel;
static int gDataTopAddr;
static int LastSoundsOkay;
static int NextHorn;

/*
================
InitSoundStuff

Loads the sounds into sound memory, sets the main volume of both cores and gives every voice full volume and its pitch
================
*/
void InitSoundStuff(void)
{
    int Size;
    int i;

    sceSdRemoteInit();

    LoadSamples_IOP();

    sceSdRemote(1, rSdInit, 0);
    sceSdRemote(1, rSdSetParam, 0 | SD_P_MVOLL, 0x3FFF);
    sceSdRemote(1, rSdSetParam, 1 | SD_P_MVOLL, 0x3FFF);
    sceSdRemote(1, rSdSetParam, 0 | SD_P_MVOLR, 0x3FFF);
    sceSdRemote(1, rSdSetParam, 1 | SD_P_MVOLR, 0x3FFF);

    Size = TallyAllSamples();
    Size = sceSdRemote(1, rSdVoiceTrans, 0, SD_TRANS_MODE_WRITE, gDataTopAddr, SAMPLES_START, Size);
    sceSdRemote(1, rSdVoiceTrans, 1);    // guess: rSdVoiceTransStatus was meant, which waits for the end of the transfer

    if (Size == TallyAllSamples()) {
        printf("rSdVoiceTrans... OK\n");
    } else {
        printf("rSdVoiceTrans returned=0x%x Expecting=0x%x\n", Size, TallyAllSamples());
    }

    for (i = 0; i < SAMPLE_VOICES; i++) {
        sceSdRemote(1, rSdSetParam, 0 | (i << 1) | SD_VP_VOLL, 0x3FFF);
        sceSdRemote(1, rSdSetParam, 0 | (i << 1) | SD_VP_VOLR, 0x3FFF);
        sceSdRemote(1, rSdSetParam, 1 | (i << 1) | SD_VP_VOLL, 0x3FFF);
        sceSdRemote(1, rSdSetParam, 1 | (i << 1) | SD_VP_VOLR, 0x3FFF);

        sceSdRemote(1, rSdSetParam, 0 | (i << 1) | SD_VP_PITCH, 0x800);
        sceSdRemote(1, rSdSetParam, 1 | (i << 1) | SD_VP_PITCH, 0x800);
    }
}

/*
================
GetSampleAddr

Where a sample begins in sound memory
================
*/
static int GetSampleAddr(int Sample)
{
    return SAMPLES_START + SampleData[Sample].Loc + SAMPLE_HEADER;
}

/*
================
GetSampleSize
================
*/
static int GetSampleSize(int Sample)
{
    return SampleData[Sample].Size - SAMPLE_HEADER;
}

/*
================
GetNoSamples
================
*/
static int GetNoSamples(void)
{
    long i;

    i = 0;
    while (SampleData[i].Size != -1) {
        i++;
    }
    return i;
}

/*
================
TallyAllSamples

The size of all samples together, which is that of SOUND.SAM
================
*/
static int TallyAllSamples(void)
{
    int Total;
    int i;    // our name

    if (SampleData[0].Size == -1) {
        printf("ERROR: TallyAllSamples");
        return -1;
    }

    Total = 0;
    i = 0;
    do {
        Total += SampleData[i].Size;
        i++;
    } while (SampleData[i].Size != -1);

    printf("Total = %d\n", Total);
    return Total;
}

/*
================
PlaySample

Plays a sample at full volume on both speakers
================
*/
static void PlaySample(int Core, int Voice, int Sample)
{
    sceSdRemote(1, rSdSetAddr, Core | (Voice << 1) | SD_VA_SSA, GetSampleAddr(Sample));
    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLL, 0x3FFF);
    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLR, 0x3FFF);
    sceSdRemote(1, rSdSetSwitch, Core | SD_S_KON, 1 << Voice);
}

/*
================
PlaySampleVol

Plays a sample on both speakers. 0x3FFF is full volume.
================
*/
static void PlaySampleVol(int Core, int Voice, int Sample, int Vol)
{
    sceSdRemote(1, rSdSetAddr, Core | (Voice << 1) | SD_VA_SSA, GetSampleAddr(Sample));
    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLL, Vol);
    sceSdRemote(1, rSdSetParam, Core | (Voice << 1) | SD_VP_VOLR, Vol);
    sceSdRemote(1, rSdSetSwitch, Core | SD_S_KON, 1 << Voice);
}

/*
================
StopSample

Stops the sample playing on the selected voice
================
*/
static void StopSample(int Core, int Voice)
{
    sceSdRemote(1, rSdSetSwitch, Core | SD_S_KOFF, 1 << Voice);
}

/*
================
Volume

Sets one of the volumes; Controll is the number of its register in the sound chip
================
*/
static void Volume(int Controll, int Vol)
{
    sceSdRemote(1, rSdSetParam, Controll, Vol);
}

/*
================
LoadSamples_IOP

Loads SOUND.SAM into the memory of the second processor, from where the sound chip fetches it. Tries again until it works.
================
*/
static void LoadSamples_IOP(void)
{
    int Size;

    Size = TallyAllSamples();
    printf("allocate IOP heap memory - \n");
    sceSifInitIopHeap();

    while (!(gDataTopAddr = (int) sceSifAllocIopHeap(Size))) {
        printf("\nCan't alloc heap \n");
    }
    printf("alloced 0x%x  \n", gDataTopAddr);

    while (sceSifLoadIopHeap("cdrom0:\\SOUND.SAM;1", (void *) gDataTopAddr) < 0) {
        printf("\nCan't load PCM file to iop heap \n");
    }
}

static int voice = 0;

/*
================
PlaySound

Plays a sound at full volume unless the player has switched the sounds off. Each sound takes the next voice of the first core.
================
*/
void PlaySound(short SoundNo)
{
    if (SoundVolumeOption > 0) {
        PlaySample(0, voice, SoundNo);
        voice = (voice + 1) % SAMPLE_VOICES;
    }
}

/*
================
PlaySoundVol

As PlaySound(), with a volume up to 0x3FFF
================
*/
void PlaySoundVol(short SoundNo, short Vol)
{
    if (SoundVolumeOption > 0) {
        PlaySampleVol(0, voice, SoundNo, Vol);
        voice = (voice + 1) % SAMPLE_VOICES;
    }
}

/*
================
Beep

The sound of the menus, always with the first voice
================
*/
void Beep(void)
{
    if (SoundVolumeOption > 0) {
        PlaySample(0, 0, 0);
    }
}

int SoundVolumeOption = 10;
int SoundsOkay = 1;

/*
================
IngameSFX

Plays a sound of the match while SoundsOkay allows it
================
*/
void IngameSFX(short SoundNo)
{
    if (SoundVolumeOption > 0 && SoundsOkay) {
        PlaySound(SoundNo);
    }
}

/*
================
InitIngameSFX

The crowd is silent, and the first horn is still to be drawn
================
*/
void InitIngameSFX(void)
{
    LastSoundsOkay = 0;
    NextHorn = 0;
}

/*
================
UninitIngameSFX

Stops the noise of the crowd
================
*/
void UninitIngameSFX(void)
{
    StopSample(1, 0);
    StopSample(1, 1);
}

/*
================
ProcessIngameSFX

Is called again and again during a match. Starts and stops the noise of the crowd, which has three levels and is one sample for each speaker,
and blows a horn now and then.
================
*/
void ProcessIngameSFX(void)
{
    if (LastSoundsOkay != SoundsOkay) {
        if (SoundsOkay && SoundVolumeOption > 0) {
            switch (CrowdSoundLevel) {
            case 0:
                PlaySample(1, 0, 18);
                PlaySample(1, 1, 19);
                break;
            case 1:
                PlaySample(1, 0, 16);
                PlaySample(1, 1, 17);
                break;
            case 2:
                PlaySample(1, 0, 14);
                PlaySample(1, 1, 15);
                break;
            }
        } else {
            StopSample(1, 0);
            StopSample(1, 1);
        }
        LastSoundsOkay = SoundsOkay;
    }

    if (SoundsOkay) {
        if (NextHorn == 0) {
            NextHorn = rand() % 1000;
        } else {
            NextHorn--;
            if (NextHorn == 0) {
                PlaySoundVol(25, rand() % 0x3FFF);
            }
        }
    }
}

/*
================
UninitSoundStuff

Silences all voices of both cores
================
*/
void UninitSoundStuff(void)
{
    int core;
    int voice;

    for (core = 0; core < 2; core++) {
        for (voice = 0; voice < SAMPLE_VOICES; voice++) {
            StopSample(core, voice);
        }
    }
}
