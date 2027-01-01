#include <new>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bhkstickycontactaction.h"
#include "bshavokmigration/bhkunaryaction.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "bhkStickyContactAction.cpp"

StickyRandomProperties::StickyRandomProperties() : fStickTimeMin(0.5f), fStickTimeMax(3.0f), fStretchLenMin(0.3f), fStretchLenMax(1.0f) {}

StickyRandomProperties::StickyRandomProperties(float afStickTimeMin, float afStickTimeMax, float afStretchLenMin, float afStretchLenMax) :
                                               fStickTimeMin(afStickTimeMin), fStickTimeMax(afStickTimeMax),
                                               fStretchLenMin(afStretchLenMin), fStretchLenMax(afStretchLenMax) {}

bool StickyRandomProperties::operator==(const StickyRandomProperties &arRHS) const {
    return fStickTimeMin == arRHS.fStickTimeMin && fStickTimeMax == arRHS.fStickTimeMax && fStretchLenMin == arRHS.fStretchLenMin &&
        fStretchLenMax == arRHS.fStretchLenMax;
}

bhkStickyContactAction::~bhkStickyContactAction() {
    Kill();
    --iCount;
}

bhkStickyContactAction::bhkStickyContactAction() {
}

NiObject *bhkStickyContactAction::CreateObject() {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 110);
    return new bhkStickyContactAction;
}

namespace CreateNS_bhkStickyContactAction {

NiObject *Create() {
    return bhkStickyContactAction::CreateObject();
}

}  // namespace CreateNS_bhkStickyContactAction

void bhkStickyContactAction::KillCinfo(bool abCreated) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 141);
    if (abCreated && pInfo) {
        hkStickyContactActionCinfo *pcinfo = static_cast<hkStickyContactActionCinfo *>(pInfo);
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pcinfo);
        pInfo = 0;
    }
}

void bhkStickyContactAction::Init(const hkSerializableCinfo &arInfo) {
    AutoMemContext memContext(MC_HAVOK_ACTION, true, BS_FILE, 156);
    PostInit(arInfo);
}

void bhkStickyContactAction::CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData) {
    static_cast<bhkStickyContactAction *>(apDest)->spInitializationParams = spInitializationParams;
    bhkUnaryAction::CopyMembers(apDest, arCloneData);
}

void bhkStickyContactAction::SaveBinary(NiStream &arStream) {
    bhkUnaryAction::SaveBinary(arStream);
}

bool bhkStickyContactAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkStickyContactActionCinfo &cinfo = static_cast<hkStickyContactActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}

unsigned int bhkStickyContactAction::QCinfoSize() const {
    return 40;
}
