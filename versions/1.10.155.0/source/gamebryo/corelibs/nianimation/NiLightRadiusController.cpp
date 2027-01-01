#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilightradiuscontroller.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiLightRadiusController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *NiLightRadiusController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiLightRadiusController *pLightRadiusController = new NiLightRadiusController;
    NiFloatInterpController::CopyMembers(pLightRadiusController, kCloning);
    return pLightRadiusController;
}

namespace CreateNS_NiLightRadiusController {

NiObject *Create() {
    return NiLightRadiusController::CreateObject();
}

}  // namespace CreateNS_NiLightRadiusController

NiObject *NiLightRadiusController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 15);
    return new NiLightRadiusController;
}

NiLightRadiusController::NiLightRadiusController() {
}

NiLightRadiusController::~NiLightRadiusController() {
}

void NiLightRadiusController::GetTargetFloatValue(float &arfValue) {
    NiObjectNET *data = m_pkTarget;
    if (data)
        arfValue = static_cast<NiLight *>(data)->GetSpecularColor().r;
}

bool NiLightRadiusController::InterpTargetIsCorrectType(NiObjectNET *apTarget) const {
    if (apTarget) {
        const NiRTTI *pkTmp = apTarget->GetRTTI();
        if (pkTmp) {
            do {
                if (pkTmp == &NiLight::ms_RTTI)
                    return true;
                pkTmp = pkTmp->GetBaseRTTI();
            } while (pkTmp);
        }
    }
    return false;
}

void NiLightRadiusController::CopyMembers(NiLightRadiusController *apDest, NiCloningProcess &arCloning) {
    NiFloatInterpController::CopyMembers(apDest, arCloning);
}

void NiLightRadiusController::LoadBinary(NiStream &arStream) {
    NiFloatInterpController::LoadBinary(arStream);
}

void NiLightRadiusController::LinkObject(NiStream &arStream) {
    NiFloatInterpController::LinkObject(arStream);
}

bool NiLightRadiusController::RegisterStreamables(NiStream &arStream) {
    return NiFloatInterpController::RegisterStreamables(arStream);
}

void NiLightRadiusController::SaveBinary(NiStream &arStream) {
    NiFloatInterpController::SaveBinary(arStream);
}

bool NiLightRadiusController::IsEqual(NiObject *apObject) {
    return NiFloatInterpController::IsEqual(apObject);
}
