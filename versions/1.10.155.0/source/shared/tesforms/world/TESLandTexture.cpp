#include "bscore/bssimplelist.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/world/teslandtexture.h"

TESLandTexture::~TESLandTexture() {
    TESLandTexture::ClearData();
}

void TESLandTexture::InitializeData() {
    HavokData.cFriction = 30;
    HavokData.cRestitution = 30;
    cSpecularExponent = 30;
    pTextureSet = 0;
    pMaterialType = 0;
    iShaderTextureIndex = -1;
}

void TESLandTexture::QueueTexture(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) {
    if (pTextureSet)
        pTextureSet->QueueTextureSet(aePriority, apParent, true);
}

BSSimpleList<TESGrass *> *TESLandTexture::GetGrassList() {
    return &TextureGrassList;
}

unsigned int TESLandTexture::GetHavokMaterialType() const {
    if (pMaterialType)
        return pMaterialType->QMaterialID();
    return 0;
}

float TESLandTexture::GetHavokFrictionValue() const {
    if (static_cast<float>(HavokData.cFriction) * 0.01f > 1.0f)
        return 1.0f;
    return static_cast<float>(HavokData.cFriction) * 0.01f;
}

float TESLandTexture::GetHavokRestitutionValue() const {
    if (static_cast<float>(HavokData.cRestitution) * 0.01f > 1.99f)
        return 1.99f;
    return static_cast<float>(HavokData.cRestitution) * 0.01f;
}

unsigned char TESLandTexture::GetSpecularExponent() const {
    return cSpecularExponent;
}

void TESLandTexture::SetSpecularExponent(unsigned char acVal) {
    cSpecularExponent = acVal;
}
