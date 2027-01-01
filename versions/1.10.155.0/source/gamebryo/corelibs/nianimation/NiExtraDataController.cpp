#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niextradatacontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiExtraDataController::NiExtraDataController(const BSFixedString &kExtraDataName) {
    SetExtraDataName(kExtraDataName);
}

NiExtraDataController::NiExtraDataController() {
}

NiExtraDataController::~NiExtraDataController() {}

void NiExtraDataController::SetTarget(NiObjectNET *pkTarget) {
    m_spExtraData = 0;
    NiTimeController::SetTarget(pkTarget);
    if (m_pkTarget) {
        NiExtraData *pExtraData = m_pkTarget->GetExtraData(m_kExtraDataName);
        m_spExtraData = pExtraData;
    }
}

const char *NiExtraDataController::GetCtlrID() {
    return m_kExtraDataName.QString();
}

void NiExtraDataController::CopyMembers(NiExtraDataController *pkDest, NiCloningProcess &kCloning) {
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
    pkDest->SetExtraDataName(m_kExtraDataName);
}

void NiExtraDataController::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
    kStream.LoadFixedString(m_kExtraDataName);
}

void NiExtraDataController::LinkObject(NiStream &kStream) {
    NiSingleInterpController::LinkObject(kStream);
}

void NiExtraDataController::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
    if (m_pkTarget) {
        NiExtraData *pExtraData = m_pkTarget->GetExtraData(m_kExtraDataName);
        m_spExtraData = pExtraData;
    }
}

bool NiExtraDataController::RegisterStreamables(NiStream &kStream) {
    if (!NiSingleInterpController::RegisterStreamables(kStream))
        return false;
    kStream.RegisterFixedString(m_kExtraDataName);
    return true;
}

void NiExtraDataController::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
    kStream.SaveFixedString(m_kExtraDataName);
}
