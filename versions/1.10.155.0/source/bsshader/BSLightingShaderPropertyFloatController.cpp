#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bslightingshaderpropertyfloatcontroller.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSLightingShaderPropertyFloatController.cpp"

namespace CreateNS_BSLightingShaderPropertyFloatController {

NiObject *Create() {
    return BSLightingShaderPropertyFloatController::CreateObject();
}

}  // namespace CreateNS_BSLightingShaderPropertyFloatController

void BSLightingShaderPropertyFloatController::CopyMembers(BSLightingShaderPropertyFloatController *pkDest, NiCloningProcess &kCloning) {
    NiFloatInterpController::CopyMembers(pkDest, kCloning);
    pkDest->uiType = uiType;
}

void BSLightingShaderPropertyFloatController::LoadBinary(NiStream &kStream) {
    NiFloatInterpController::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, uiType);
}

void BSLightingShaderPropertyFloatController::LinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 57);
    NiFloatInterpController::LinkObject(kStream);
}

bool BSLightingShaderPropertyFloatController::RegisterStreamables(NiStream &kStream) {
    return NiFloatInterpController::RegisterStreamables(kStream);
}

void BSLightingShaderPropertyFloatController::SaveBinary(NiStream &kStream) {
    NiFloatInterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiType);
}

bool BSLightingShaderPropertyFloatController::IsEqual(NiObject *pkObject) {
    return NiFloatInterpController::IsEqual(pkObject);
}

BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController() : uiType(0) {}

bool BSLightingShaderPropertyFloatController::InterpTargetIsCorrectType(NiObjectNET *pkTarget) const {
    if (pkTarget) {
        const NiRTTI *pRTTI = pkTarget->GetRTTI();
        for (const NiRTTI *pRTTI2 = pRTTI; pRTTI2; pRTTI2 = pRTTI2->GetBaseRTTI()) {
            if (pRTTI2 == &BSLightingShaderProperty::ms_RTTI)
                return true;
        }
    }
    return false;
}
