#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game/gameenums.h"
#include "game/savegame/bgssaveloadfile.h"

extern unsigned int iSizeTypeSize[3];

void SaveGameDataToFileFunction(BGSSaveLoadFile *apFile, const void *apData, unsigned __int64 aSize) {
    apFile->Write(apData, aSize);
}

unsigned __int64 LoadGameDataFromFileFunction(BGSSaveLoadFile *apFile, void *apData, unsigned __int64 aSize) {
    return apFile->Read(apData, aSize);
}

SIZE_TYPE GetSizeTypeForSize(unsigned int aiSize) {
    if (aiSize > 255)
        return aiSize > 0xFFFF ? SIZE_INT : SIZE_SHORT;
    return SIZE_CHAR;
}

unsigned int GetSizeTypeSize(SIZE_TYPE aeSizeType) {
    return iSizeTypeSize[aeSizeType];
}

void SaveGameSizeToFile(BGSSaveLoadFile *apFile, unsigned int aiSize, SIZE_TYPE aeSizeType) {
    switch (aeSizeType) {
    case SIZE_CHAR: {
        unsigned char csize = aiSize;
        apFile->Write(&csize, 1);
        break;
    }
    case SIZE_SHORT: {
        unsigned short ssize = aiSize;
        apFile->Write(&ssize, 2);
        break;
    }
    case SIZE_INT:
        apFile->Write(&aiSize, 4);
        break;
    }
}

unsigned int LoadGameSizeFromFile(BGSSaveLoadFile *apFile, unsigned int &ariSize, SIZE_TYPE aeSizeType) {
    switch (aeSizeType) {
    case SIZE_CHAR: {
        unsigned char csize = 0;
        apFile->Read(&csize, 1);
        ariSize = csize;
        return 1;
    }
    case SIZE_SHORT: {
        unsigned short ssize = 0;
        apFile->Read(&ssize, 2);
        ariSize = ssize;
        return 2;
    }
    case SIZE_INT:
        apFile->Read(&ariSize, 4);
        return 4;
    default:
        return 0;
    }
}

void SaveGameStringToFile(BGSSaveLoadFile *apFile, const char *apString) {
    unsigned short usValue = static_cast<unsigned short>(apString ? strlen(apString) : 0);
    apFile->Write(&usValue, 2);
    if (apString)
        apFile->Write(apString, usValue);
}
