// menutext.c -- loading the menu texts of the chosen language

#include "common.h"

static void TextFileName(char *Filename);
static short FruitSalad[] = { 0, 7 };
short PsychoticCowsOnAYacht;
unsigned char *EngTextList[2723];

/*
================
TextFileName

The path of the chosen language's text file. An unknown language leaves Filename as it is.
================
*/
static void TextFileName(char *Filename)
{
    switch (Language) {
    case 0:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "ENG");
        break;
    case 1:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "FRE");
        break;
    case 2:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "GER");
        break;
    case 3:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "ITA");
        break;
    case 4:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "SPA");
        break;
    case 6:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "CAT");
        break;
    case 5:
        sprintf(Filename, "\\TEXT\\%sTEXT.LFT;1", "POR");
        break;
    default:
        printf("Language not known");
        break;
    }
}

static char *MallocedStart = NULL;

/*
================
InitText

Loads the texts of the chosen language and notes where each of them begins. With several languages on the disc the first call takes the first
language, and enough memory for the largest file.
================
*/
void InitText(void)
{
    unsigned char Filename[40];
    short i;
    short Len;
    unsigned char *Malloced;
    int file;
    int size;

    if (FruitSalad[1] == 7) {
        if (Language < 7) {
            if (MallocedStart) {
                FreeMemory(&MallocedStart);
            }
            TextFileName(Filename);
            ReadWholeFile(Filename, &MallocedStart, MEMORY_MANUAL_NO_MOVE);
        }
    } else {
        if (!MallocedStart) {
            int Largest;

            Largest = 0;
            for (i = 0; FruitSalad[i] != 7; i++) {
                Language = FruitSalad[i];
                TextFileName(Filename);
                file = OpenFile(Filename);
                size = FileSize(file);
                CloseFile(file);
                printf("Text file '%s' %d bytes\n", Filename, size);

                if (size > Largest) {
                    Largest = size;
                }
            }

            AllocateMemory(&MallocedStart, Largest, MEMORY_MANUAL_NO_MOVE);
            printf("Allocating %d bytes for text\n", Largest);
            Language = FruitSalad[0];
        }

        if (Language < 7) {
            TextFileName(Filename);
            printf("language loading code - Loading %s\n", Filename);
            file = OpenFile(Filename);
            size = FileSize(file);
            FileRead(file, size, MallocedStart);
            CloseFile(file);
        }
    }

    Malloced = MallocedStart;
    for (i = 0; i < 2723; i++) {
        Len = 0;
        while (Malloced[Len++] != '\0') {    // with the zero at the end
        }
        EngTextList[i] = Malloced;
        Malloced += Len;
    }
}

/*
================
PsychoticCowsInAnAntiquesShop

Switches to the next language on the disc and loads its texts. Behind the last one Language is 7, no language, and the next call begins again with
the first. Nothing in the game calls it, and nothing reads PsychoticCowsOnAYacht.
================
*/
void PsychoticCowsInAnAntiquesShop(void)
{
    static short LanguageBackup;    // unused in the original as well
    static short fruit = 0;

    if (Language == 7) {
        fruit = 0;
    } else {
        fruit++;
    }

    Language = FruitSalad[fruit];
    InitText();
    PsychoticCowsOnAYacht = 1;
}

/*
================
ReloadCurrentLanguage

Reads the texts of the chosen language again, into the same memory. Where each text begins stays as it was.
================
*/
void ReloadCurrentLanguage(void)
{
    unsigned char Filename[40];
    int file;
    long size;    // our name

    TextFileName(Filename);
    printf("language loading code - Reloading %s\n", Filename);
    file = OpenFile(Filename);
    size = FileSize(file);
    FileRead(file, size, MallocedStart);
    CloseFile(file);
}
