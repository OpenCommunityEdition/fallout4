#include "bsmain/xinisetting.h"
#include "game/misc/seendata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"

SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);

SeenData::SeenData() {
    pSeenBits[0] = 0;
    pSeenBits[1] = 0;
    pSeenBits[2] = 0;
    pSeenBits[3] = 0;
    pSeenBits[4] = 0;
    pSeenBits[5] = 0;
    pSeenBits[6] = 0;
    pSeenBits[7] = 0;
}

SeenData::~SeenData() {}

unsigned int *SeenData::GetBits() {
    return pSeenBits;
}

float SeenData::GetSeenPosSize() {
    return fPosSize;
}

void SeenData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveDataEndian(pSeenBits, 32, 4, 0);
}

void SeenData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(pSeenBits, 32, 4);
}

IntSeenData::~IntSeenData() {
    delete pNextSection;
}
