#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bseffectshaderpropertycolorcontroller.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSEffectShaderPropertyColorController.cpp"

NiObject *BSEffectShaderPropertyColorController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 23);
    BSEffectShaderPropertyColorController *pkObject = new BSEffectShaderPropertyColorController;
    NiPoint3InterpController::CopyMembers(pkObject, kCloning);
    pkObject->SetType(QType());
    return pkObject;
}

namespace CreateNS_BSEffectShaderPropertyColorController {

NiObject *Create() {
    return BSEffectShaderPropertyColorController::CreateObject();
}

}  // namespace CreateNS_BSEffectShaderPropertyColorController

void BSEffectShaderPropertyColorController::CopyMembers(BSEffectShaderPropertyColorController *pkDest, NiCloningProcess &kCloning) {
    NiPoint3InterpController::CopyMembers(pkDest, kCloning);
    pkDest->uiType = uiType;
}

void BSEffectShaderPropertyColorController::LoadBinary(NiStream &kStream) {
    NiPoint3InterpController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiType);
}

void BSEffectShaderPropertyColorController::LinkObject(NiStream &kStream) {
    NiPoint3InterpController::LinkObject(kStream);
}

bool BSEffectShaderPropertyColorController::RegisterStreamables(NiStream &kStream) {
    return NiPoint3InterpController::RegisterStreamables(kStream);
}

void BSEffectShaderPropertyColorController::SaveBinary(NiStream &kStream) {
    NiPoint3InterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiType);
}

bool BSEffectShaderPropertyColorController::IsEqual(NiObject *pkObject) {
    return NiPoint3InterpController::IsEqual(pkObject);
}

BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController() : uiType(0) {}

bool BSEffectShaderPropertyColorController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pRTTI = pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &BSEffectShaderProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSEffectShaderPropertyColorController::InitSDM() {
    uiOffsetTableA[0] = 0xFFFFFFFF;
}
