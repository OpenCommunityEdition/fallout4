#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bsnialphapropertytestrefcontroller.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSNiAlphaPropertyTestRefController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *BSNiAlphaPropertyTestRefController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
    BSNiAlphaPropertyTestRefController *pNiAlphaPropertyTestRefController = new BSNiAlphaPropertyTestRefController;
    NiFloatInterpController::CopyMembers(pNiAlphaPropertyTestRefController, kCloning);
    return pNiAlphaPropertyTestRefController;
}

NiObject *BSNiAlphaPropertyTestRefController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 22);
    return new BSNiAlphaPropertyTestRefController;
}

namespace CreateNS_BSNiAlphaPropertyTestRefController {

NiObject *Create() {
    return BSNiAlphaPropertyTestRefController::CreateObject();
}

}  // namespace CreateNS_BSNiAlphaPropertyTestRefController

void BSNiAlphaPropertyTestRefController::CopyMembers(BSNiAlphaPropertyTestRefController *apDest, NiCloningProcess &arCloning) {
    NiFloatInterpController::CopyMembers(apDest, arCloning);
}

void BSNiAlphaPropertyTestRefController::LoadBinary(NiStream &arStream) {
    NiFloatInterpController::LoadBinary(arStream);
}

void BSNiAlphaPropertyTestRefController::LinkObject(NiStream &arStream) {
    NiFloatInterpController::LinkObject(arStream);
}

bool BSNiAlphaPropertyTestRefController::RegisterStreamables(NiStream &arStream) {
    return NiFloatInterpController::RegisterStreamables(arStream);
}

void BSNiAlphaPropertyTestRefController::SaveBinary(NiStream &arStream) {
    NiFloatInterpController::SaveBinary(arStream);
}

bool BSNiAlphaPropertyTestRefController::IsEqual(NiObject *apObject) {
    return NiFloatInterpController::IsEqual(apObject);
}

void BSNiAlphaPropertyTestRefController::Update(NiUpdateData &arUpdateData) {
    if ((m_uFlags & 0x20 ? true : false) & 1) {
        m_fScaledTime = INVALID_TIME;
    } else if (DontDoUpdate(arUpdateData.fTime)) {
        if (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate())
            return;
    }
    if (m_spInterpolator) {
        float fvalue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fvalue)) {
            if (m_pkTarget) {
                float limit = 255.0f;
                if (fvalue > limit) {
                    fvalue = limit;
                } else if (fvalue < 0.0f)
                    fvalue = 0.0f;
                static_cast<NiAlphaProperty *>(m_pkTarget)->SetTestRef(static_cast<unsigned char>(fvalue));
            }
        }
    }
}

bool BSNiAlphaPropertyTestRefController::InterpTargetIsCorrectType(NiObjectNET *apTarget) const {
    if (apTarget) {
        const NiRTTI *pRTTI = apTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &NiAlphaProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSNiAlphaPropertyTestRefController::GetTargetFloatValue(float &arfValue) {
    NiAlphaProperty *prop = static_cast<NiAlphaProperty *>(m_pkTarget);
    if (prop)
        arfValue = prop->GetTestRef();
    else
        arfValue = 0.0f;
}
