#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nikeyframemanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiKeyframeManager.cpp"

bool NiKeyframeManager::TargetIsRequiredType() const {
    NiObjectNET *child = m_pkTarget;
    if (!child)
        return false;
    NiRTTI *pkTmp = const_cast<NiRTTI *>(child->GetRTTI());
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiAVObject::ms_RTTI)
            return true;
        pkTmp = const_cast<NiRTTI *>(pkTmp->GetBaseRTTI());
    } while (pkTmp);
    return false;
}

namespace CreateNS_NiKeyframeManager {

NiObject *Create() {
    return NiKeyframeManager::CreateObject();
}

}  // namespace CreateNS_NiKeyframeManager

NiObject *NiKeyframeManager::CreateObject() {
    AutoMemContext tempMemContext6(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiKeyframeManager;
}

bool NiKeyframeManager::RegisterStreamables(NiStream &kStream) {
    BSASSERT(141, false, "This object should never be streamed to disk.");
    return NiTimeController::RegisterStreamables(kStream);
}

void NiKeyframeManager::SaveBinary(NiStream &kStream) {
    BSASSERT(147, false, "This object should never be streamed to disk.");
    NiTimeController::SaveBinary(kStream);
}

bool NiKeyframeManager::IsEqual(NiObject *pkObject) {
    return NiTimeController::IsEqual(pkObject);
}
