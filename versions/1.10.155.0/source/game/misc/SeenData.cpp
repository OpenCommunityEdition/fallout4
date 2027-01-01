#include "bsmain/xinisetting.h"
#include "game/misc/seendata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

extern const float CELL_WIDTH_FLOAT;

const float SeenData::fPosSize = CELL_WIDTH_FLOAT * 0.0625f;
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

#ifdef BETAVERSION
void IntSeenData::DrawSeenData(NiNode *apDrawNode, const NiPoint3 &aSeenStart, bool abDrawSeen) {
    NiPoint3 kPoint3(static_cast<float>((cSectionX << 12) + 2048), static_cast<float>((cSectionY << 12) + 2048), aSeenStart.z);
    SeenData::DrawSeenData(apDrawNode, kPoint3, abDrawSeen);
    if (pNextSection)
        pNextSection->DrawSeenData(apDrawNode, aSeenStart, abDrawSeen);
}
#endif
