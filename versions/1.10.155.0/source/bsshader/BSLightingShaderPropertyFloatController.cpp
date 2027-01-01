#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bslightingshaderpropertyfloatcontroller.h"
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
#define BS_FILE "BSLightingShaderPropertyFloatController.cpp"

NiObject *BSLightingShaderPropertyFloatController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 23);
    BSLightingShaderPropertyFloatController *pkObject = new BSLightingShaderPropertyFloatController;
    NiFloatInterpController::CopyMembers(pkObject, kCloning);
    pkObject->SetType(QType());
    return pkObject;
}

NiObject *BSLightingShaderPropertyFloatController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 24);
    return new BSLightingShaderPropertyFloatController;
}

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

void BSLightingShaderPropertyFloatController::InitSDM() {
    uiFloatOffsetTableA[0] = 132;
    uiFloatOffsetTableA[1] = 172;
    uiFloatOffsetTableA[2] = 176;
    uiFloatOffsetTableA[3] = 204;
    uiFloatOffsetTableA[4] = 216;
    uiFloatOffsetTableA[5] = 220;
    uiFloatOffsetTableA[6] = 224;
    uiFloatOffsetTableA[7] = 228;
    uiFloatOffsetTableA[8] = 208;
    uiFloatOffsetTableA[9] = 136;
    uiFloatOffsetTableA[10] = 140;
    uiFloatOffsetTableA[11] = 0xFFFFFFFF;
    uiFloatOffsetTableA[12] = 128;
    uiFloatOffsetTableA[13] = 0xFFFFFFFF;
    uiFloatOffsetTableA[14] = 0xFFFFFFFF;
    uiFloatOffsetTableA[15] = 0xFFFFFFFF;
    uiFloatOffsetTableA[16] = 192;
    uiFloatOffsetTableA[17] = 196;
    uiFloatOffsetTableA[18] = 200;
    uiFloatOffsetTableA[19] = 204;
    uiFloatOffsetTableA[20] = 12;
    uiFloatOffsetTableA[21] = 28;
    uiFloatOffsetTableA[22] = 16;
    uiFloatOffsetTableA[23] = 32;
    unsigned int *pData = uiFloatOffsetTableA;
    for (unsigned __int64 n = 24; n; --n)
        *pData++ >>= 2;
}
