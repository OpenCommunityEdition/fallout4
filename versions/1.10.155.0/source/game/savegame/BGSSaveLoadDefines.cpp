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
