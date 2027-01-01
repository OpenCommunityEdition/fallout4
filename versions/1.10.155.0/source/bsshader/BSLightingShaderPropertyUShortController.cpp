#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bslightingshaderpropertyushortcontroller.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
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
#define BS_FILE "BSLightingShaderPropertyUShortController.cpp"

NiObject *BSLightingShaderPropertyUShortController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 23);
    BSLightingShaderPropertyUShortController *pkObject = new BSLightingShaderPropertyUShortController;
    NiFloatInterpController::CopyMembers(pkObject, kCloning);
    pkObject->SetType(QType());
    return pkObject;
}

NiObject *BSLightingShaderPropertyUShortController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 24);
    return new BSLightingShaderPropertyUShortController;
}

namespace CreateNS_BSLightingShaderPropertyUShortController {

NiObject *Create() {
    return BSLightingShaderPropertyUShortController::CreateObject();
}

}  // namespace CreateNS_BSLightingShaderPropertyUShortController

void BSLightingShaderPropertyUShortController::CopyMembers(BSLightingShaderPropertyUShortController *pkDest, NiCloningProcess &kCloning) {
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
    pkDest->uiType = uiType;
}

void BSLightingShaderPropertyUShortController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiType);
}

void BSLightingShaderPropertyUShortController::LinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 57);
    NiFloatInterpController::LinkObject(kStream);
}

bool BSLightingShaderPropertyUShortController::RegisterStreamables(NiStream &kStream) {
    return NiFloatInterpController::RegisterStreamables(kStream);
}

void BSLightingShaderPropertyUShortController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiType);
}

bool BSLightingShaderPropertyUShortController::IsEqual(NiObject *pkObject) {
    return NiFloatInterpController::IsEqual(pkObject);
}

BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController() : uiType(0) {}

bool BSLightingShaderPropertyUShortController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pRTTI = pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &BSLightingShaderProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}

void BSLightingShaderPropertyUShortController::Update(NiUpdateData &arUpdateData) {
    BSWARNING(WARN_MODELS, "BSLightingShaderPropertyUShortController is unsupported");
}

void BSLightingShaderPropertyUShortController::InitSDM() {
    uiUShortOffsetTableA[0] >>= 1;
    uiUShortOffsetTableA[1] = 0x7FFFFFFF;
}
