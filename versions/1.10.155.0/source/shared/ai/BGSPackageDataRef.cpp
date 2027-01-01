#include "bscore/bsstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/packagetarget.h"
#include "shared/formcomponents/tesform.h"

unsigned int BGSPackageDataRef::GetAcquireType() const {
    return 1;
}

bool BGSPackageDataRef::GetHasFurtherTargets() const {
    return false;
}

void BGSPackageDataRef::AdvanceToNextTarget() {
}

int BGSPackageDataRef::GetCount() const {
    return 1;
}

void BGSPackageDataRef::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *apParentForm) const {
    if (Pointer)
        Pointer->GetDescription(arBuf, apParentForm);
}

void BGSPackageDataRef::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Pointer->SaveGame(apSaveGameBuffer);
}

void BGSPackageDataRef::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Pointer->LoadGame(apLoadGameBuffer);
}

void BGSPackageDataRef::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Pointer->LoadGame(apLoadGameBuffer);
}
