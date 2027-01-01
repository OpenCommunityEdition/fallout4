#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bseffectshaderpropertyfloatcontroller.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSEffectShaderPropertyFloatController.cpp"

NiObject *BSEffectShaderPropertyFloatController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 23);
    BSEffectShaderPropertyFloatController *pkObject = new BSEffectShaderPropertyFloatController;
    NiFloatInterpController::CopyMembers(pkObject, kCloning);
    pkObject->SetType(QType());
    return pkObject;
}

NiObject *BSEffectShaderPropertyFloatController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 24);
    return new BSEffectShaderPropertyFloatController;
}

namespace CreateNS_BSEffectShaderPropertyFloatController {

NiObject *Create() {
    return BSEffectShaderPropertyFloatController::CreateObject();
}

}  // namespace CreateNS_BSEffectShaderPropertyFloatController

void BSEffectShaderPropertyFloatController::CopyMembers(BSEffectShaderPropertyFloatController *pkDest, NiCloningProcess &kCloning) {
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
    pkDest->uiType = uiType;
}

void BSEffectShaderPropertyFloatController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiType);
}

void BSEffectShaderPropertyFloatController::LinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 57);
    NiFloatInterpController::LinkObject(kStream);
}

bool BSEffectShaderPropertyFloatController::RegisterStreamables(NiStream &kStream) {
    return NiFloatInterpController::RegisterStreamables(kStream);
}

void BSEffectShaderPropertyFloatController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiType);
}

bool BSEffectShaderPropertyFloatController::IsEqual(NiObject *pkObject) {
    return NiFloatInterpController::IsEqual(pkObject);
}

BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController() : uiType(0) {}

bool BSEffectShaderPropertyFloatController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pRTTI = pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &BSEffectShaderProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSEffectShaderPropertyFloatController::InitSDM() {
    uiFloatOffsetTableA[0] = 33;
    uiFloatOffsetTableA[1] = 14;
    uiFloatOffsetTableA[2] = 15;
    uiFloatOffsetTableA[3] = 16;
    uiFloatOffsetTableA[4] = 17;
    uiFloatOffsetTableA[5] = 0x3FFFFFFF;
    uiFloatOffsetTableA[6] = 3;
    uiFloatOffsetTableA[7] = 7;
    uiFloatOffsetTableA[8] = 4;
    uiFloatOffsetTableA[9] = 8;
}
