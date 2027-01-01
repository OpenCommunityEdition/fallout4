#include "gamebryo/corelibs/nianimation/nifloatcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiFloatController::~NiFloatController() {
    m_spFloatData = 0;
}

void NiFloatController::CopyMembers(NiFloatController *pDest, NiCloningProcess &kCloning) {
    NiTimeController::CopyMembers(pDest, kCloning);
    if (m_spFloatData) {
        NiObject *pCreateClone = m_spFloatData->CreateClone(kCloning);
        pDest->m_spFloatData = static_cast<NiFloatData *>(pCreateClone);
    }
}

void NiFloatController::ProcessClone(NiCloningProcess &kCloning) {
    NiTimeController::ProcessClone(kCloning);
    if (m_spFloatData)
        m_spFloatData->ProcessClone(kCloning);
}

void NiFloatController::LoadBinary(NiStream &stream) {
    NiTimeController::LoadBinary(stream);
    stream.ReadLinkID();
}

void NiFloatController::LinkObject(NiStream &stream) {
    NiTimeController::LinkObject(stream);
    NiObject *pObjectFromLinkID = stream.GetObjectFromLinkID();
    m_spFloatData = static_cast<NiFloatData *>(pObjectFromLinkID);
}

bool NiFloatController::RegisterStreamables(NiStream &stream) {
    if (!NiTimeController::RegisterStreamables(stream))
        return false;
    m_spFloatData->RegisterStreamables(stream);
    return true;
}

void NiFloatController::SaveBinary(NiStream &stream) {
    NiTimeController::SaveBinary(stream);
    stream.SaveLinkID(m_spFloatData);
}

bool NiFloatController::IsEqual(NiObject *pObject) {
    if (!NiTimeController::IsEqual(pObject))
        return false;
    return m_spFloatData->IsEqual(static_cast<NiFloatController *>(pObject)->m_spFloatData) != false;
}
