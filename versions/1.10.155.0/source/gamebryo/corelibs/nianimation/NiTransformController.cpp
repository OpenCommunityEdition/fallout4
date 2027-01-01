#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/nitransformcontroller.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "NiTransformController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiTransformController::NiTransformController() {
}

NiInterpolator *NiTransformController::CreatePoseInterpolator(unsigned short usIndex) {
    NiAVObject *pkTarget = static_cast<NiAVObject *>(m_pkTarget);
    NiQuaternion kRotate;
    kRotate.FromRotation(pkTarget->GetRotate());
    NiQuatTransform kTransform(pkTarget->GetTranslate(), kRotate, pkTarget->GetScale());
    return new NiTransformInterpolator(kTransform);
}

bool NiTransformController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        for (const NiRTTI *pkTmp = pkTarget->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == &NiAVObject::ms_RTTI)
                return true;
        }
    }
    return false;
}

bool NiTransformController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsTransformValueSupported();
}

bool NiTransformController::IsTransformController() const {
    return true;
}

NiObject *NiTransformController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiTransformController *pTransformController = new NiTransformController;
    NiSingleInterpController::CopyMembers(pTransformController, kCloning);
    return pTransformController;
}

void NiTransformController::CopyMembers(NiTransformController *pkDest, NiCloningProcess &kCloning) {
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiTransformController {

NiObject *Create() {
    return NiTransformController::CreateObject();
}

}  // namespace CreateNS_NiTransformController

NiObject *NiTransformController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 151);
    return new NiTransformController;
}

void NiTransformController::LoadBinary(NiStream &kStream) {
    NiSingleInterpController::LoadBinary(kStream);
}

void NiTransformController::LinkObject(NiStream &kStream) {
    NiSingleInterpController::LinkObject(kStream);
}

bool NiTransformController::RegisterStreamables(NiStream &kStream) {
    return NiSingleInterpController::RegisterStreamables(kStream);
}

void NiTransformController::SaveBinary(NiStream &kStream) {
    NiSingleInterpController::SaveBinary(kStream);
}

bool NiTransformController::IsEqual(NiObject *pkObject) {
    bool bResult = NiSingleInterpController::IsEqual(pkObject);
    return bResult != false;
}
