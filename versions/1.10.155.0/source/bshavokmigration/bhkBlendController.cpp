#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavokmigration/bhkblendcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkBlendController.cpp"

NiImplementRTTI(bhkBlendController, NiTimeController);

bhkBlendController::bhkBlendController() {}

void bhkBlendController::CopyMembers(bhkBlendController *pDest, NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 57);
    NiTimeController::CopyMembers(pDest, arCloneData);
}

void bhkBlendController::LinkObject(NiStream &arStream) {
    NiTimeController::LinkObject(arStream);
}

bool bhkBlendController::RegisterStreamables(NiStream &arStream) {
    return NiTimeController::RegisterStreamables(arStream);
}

void bhkBlendController::SaveBinary(NiStream &arStream) {
    NiTimeController::SaveBinary(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
}

bool bhkBlendController::IsEqual(NiObject *apObject) {
    return true;
}

namespace CreateNS_bhkBlendController {

NiObject *Create() {
    return bhkBlendController::CreateObject();
}

}  // namespace CreateNS_bhkBlendController

void bhkBlendController::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 153);
    NiTimeController::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void bhkBlendController::Update(NiUpdateData &UpdateData) {}

void bhkBlendController::PostLinkObject(NiStream &arStream) {
    SetTarget(0);
}

bool bhkBlendController::TargetIsRequiredType() const {
    if (m_pkTarget) {
        const NiRTTI *pRTTI = m_pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAVObject::ms_RTTI)
                return true;
        }
    }
    return false;
}
