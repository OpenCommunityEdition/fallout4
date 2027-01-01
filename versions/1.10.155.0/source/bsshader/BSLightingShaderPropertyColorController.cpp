#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bslightingshaderpropertycolorcontroller.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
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
#define BS_FILE "BSLightingShaderPropertyColorController.cpp"

NiObject *BSLightingShaderPropertyColorController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 23);
    BSLightingShaderPropertyColorController *pkObject = new BSLightingShaderPropertyColorController;
    NiPoint3InterpController::CopyMembers(pkObject, kCloning);
    pkObject->SetType(QType());
    return pkObject;
}

NiObject *BSLightingShaderPropertyColorController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 24);
    return new BSLightingShaderPropertyColorController;
}

namespace CreateNS_BSLightingShaderPropertyColorController {

NiObject *Create() {
    return BSLightingShaderPropertyColorController::CreateObject();
}

}  // namespace CreateNS_BSLightingShaderPropertyColorController

void BSLightingShaderPropertyColorController::CopyMembers(BSLightingShaderPropertyColorController *pkDest, NiCloningProcess &kCloning) {
    NiPoint3InterpController::CopyMembers(pkDest, kCloning);
    pkDest->uiType = uiType;
}

void BSLightingShaderPropertyColorController::LoadBinary(NiStream &kStream) {
    NiPoint3InterpController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiType);
}

void BSLightingShaderPropertyColorController::LinkObject(NiStream &kStream) {
    NiPoint3InterpController::LinkObject(kStream);
}

bool BSLightingShaderPropertyColorController::RegisterStreamables(NiStream &kStream) {
    return NiPoint3InterpController::RegisterStreamables(kStream);
}

void BSLightingShaderPropertyColorController::SaveBinary(NiStream &kStream) {
    NiPoint3InterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiType);
}

bool BSLightingShaderPropertyColorController::IsEqual(NiObject *pkObject) {
    return NiPoint3InterpController::IsEqual(pkObject);
}

BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController() : uiType(0) {}

bool BSLightingShaderPropertyColorController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pRTTI = pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &BSLightingShaderProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSLightingShaderPropertyColorController::InitSDM() {
    uiOffsetTableA[0] = 56;
    uiOffsetTableA[1] = 0xFFFFFFFF;
}
