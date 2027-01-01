#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSGrassShaderProperty.cpp"

NiObject *BSGrassShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 23);
    return new BSGrassShaderProperty;
}

namespace CreateNS_BSGrassShaderProperty {

NiObject *Create() {
    return BSGrassShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSGrassShaderProperty

void BSGrassShaderProperty::LoadBinary(NiStream &kStream) {
    BSLightingShaderProperty::LoadBinary(kStream);
}

void BSGrassShaderProperty::LinkObject(NiStream &kStream) {
    BSShaderProperty::LinkObject(kStream);
}

bool BSGrassShaderProperty::RegisterStreamables(NiStream &kStream) {
    return BSShaderProperty::RegisterStreamables(kStream);
}

void BSGrassShaderProperty::SaveBinary(NiStream &kStream) {
    BSShaderProperty::SaveBinary(kStream);
}

bool BSGrassShaderProperty::IsEqual(NiObject *pkObject) {
    return this == pkObject;
}

void BSGrassShaderProperty::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
}

BSGrassShaderProperty::~BSGrassShaderProperty() {}

int BSGrassShaderProperty::QShader() const {
    return 4;
}

void BSGrassShaderProperty::CopyMembers(BSGrassShaderProperty *pDest, NiCloningProcess &arCloneData) {
    BSLightingShaderProperty::CopyMembers(pDest, arCloneData);
    pDest->TextureClampMode = TextureClampMode;
    pDest->fWavePeriod = fWavePeriod;
}

void BSGrassShaderProperty::SetFadeParameters(float afLowMinFade, float afLowMin, float afLowMax, float afLowMaxFade) {
    fGrassFadeParameters[0] = afLowMinFade;
    fGrassFadeParameters[1] = afLowMin - afLowMinFade;
    fGrassFadeParameters[3] = afLowMaxFade - afLowMax;
    fGrassFadeParameters[2] = afLowMax;
}
