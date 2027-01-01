#include <math.h>
#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

#undef BS_FILE
#define BS_FILE "BSShaderMaterial.cpp"

const BSFixedString BSShaderMaterialExtraData::TagS("SMED");

void BSShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(pDefault);
    pDefault = 0;
}

BSShaderMaterial::BSShaderMaterial() {
    uiHashKey = -1;
    uiUniqueCode = 0;
    kTexCoordOffset[0].x = 0.0f;
    kTexCoordOffset[0].y = 0.0f;
    kTexCoordOffset[1].x = 0.0f;
    kTexCoordOffset[1].y = 0.0f;
    kTexCoordScale[0].x = 1.0f;
    kTexCoordScale[1].x = 1.0f;
    kTexCoordScale[0].y = 1.0f;
    kTexCoordScale[1].y = 1.0f;
}

BSShaderMaterial::~BSShaderMaterial() {}

BSShaderMaterial *BSShaderMaterial::GetDefault() const {
    return pDefault;
}

BSShaderMaterial *BSShaderMaterial::Create() const {
    AutoMemContext tempMemContext(MC_RENDER_PROPERTY, true, BS_FILE, 87);
    return new BSShaderMaterial;
}

void BSShaderMaterial::CopyMembers(const BSShaderMaterial *apSource) {
    memcpy(kTexCoordOffset, apSource->kTexCoordOffset, 8);
    memcpy(&kTexCoordOffset[1], &apSource->kTexCoordOffset[1], 8);
    memcpy(kTexCoordScale, apSource->kTexCoordScale, 8);
    memcpy(&kTexCoordScale[1], &apSource->kTexCoordScale[1], 8);
}

bool BSShaderMaterial::DoIsCopy(const BSShaderMaterial *apShaderMaterial) const {
    return true;
}

bool BSShaderMaterial::IsCopy(const BSShaderMaterial *apMaterial) const {
    return GetType() == const_cast<BSShaderMaterial *>(apMaterial)->GetType()
        && fabsf(kTexCoordOffset[0].x - apMaterial->kTexCoordOffset[0].x) < 0.001f
        && fabsf(kTexCoordOffset[0].y - apMaterial->kTexCoordOffset[0].y) < 0.001f
        && fabsf(kTexCoordScale[0].x - apMaterial->kTexCoordScale[0].x) < 0.001f
        && fabsf(kTexCoordScale[0].y - apMaterial->kTexCoordScale[0].y) < 0.001f && DoIsCopy(apMaterial);
}

#ifdef BETAVERSION
unsigned __int64 BSShaderMaterial::Compare(const BSShaderMaterial &arOther) const {
    unsigned __int64 uiValue = 0;
    if (arOther.GetType() != GetType())
        uiValue = 1;
    return uiValue;
}
#endif
