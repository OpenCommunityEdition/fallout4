#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/teswaterform.h"

SettingT<INISettingCollection> TESWaterForm::iWaterNoiseResolution("iWaterNoiseResolution:Water", 256);

WaterShaderData::WaterShaderData() {
    Initialize();
}

WaterShaderData *TESWaterForm::GetData() {
    return &Data;
}

void TESWaterForm::InitializeData() {
    cAlpha = 75;
    cFlags = 0;
    pWaterSound = 0;
    pMaterialType = 0;
    pImageSpace = 0;
    kAngularVelocity = NiPoint3::ZERO;
    kLinearVelocity = kAngularVelocity;
    Data.Initialize();
    pWaterWeatherControl[0] = 0;
    pWaterWeatherControl[1] = 0;
    pWaterWeatherControl[2] = 0;
}

bool TESWaterForm::GetDangerous() const {
    return (cFlags & 1) != 0;
}

void TESWaterForm::SetDangerous(bool abVal) {
    if (abVal)
        cFlags |= 1;
    else
        cFlags &= ~0x1;
}

void TESWaterForm::SetSoundDirectional(bool abVal) {
    if (abVal)
        cFlags |= 4;
    else
        cFlags &= ~0x4;
}

unsigned int TESWaterForm::GetNoiseTextureNameLength(unsigned int auiWhich) {
    switch (auiWhich) {
    case 2:
        return NoiseTexture2.GetTextureNameFS().QLength();
    case 1:
        return NoiseTexture1.GetTextureNameFS().QLength();
    case 0:
        return NoiseTexture0.GetTextureNameFS().QLength();
    }
    return 0;
}

const char *TESWaterForm::GetNoiseTextureName(unsigned int auiWhich) {
    switch (auiWhich) {
    case 2:
        return NoiseTexture2.GetTextureNameFS().QString();
    case 1:
        return NoiseTexture1.GetTextureNameFS().QString();
    case 0:
        return NoiseTexture0.GetTextureNameFS().QString();
    }
    return 0;
}

void TESWaterForm::SetNoiseTexture(unsigned int auiWhich, NiTexture *apTexture) {
    switch (auiWhich) {
    case 2:
        spNoiseTexture2 = apTexture;
        break;
    case 1:
        spNoiseTexture1 = apTexture;
        break;
    case 0:
        spNoiseTexture0 = apTexture;
        break;
    }
}

void TESWaterForm::GetNoiseTexture(unsigned int auiWhich, NiPointer<NiTexture> &aspTexture) {
    switch (auiWhich) {
    case 2:
        aspTexture = spNoiseTexture2;
        break;
    case 1:
        aspTexture = spNoiseTexture1;
        break;
    case 0:
        aspTexture = spNoiseTexture0;
        break;
    }
}

float TESWaterForm::GetAlpha() const {
    return static_cast<float>(cAlpha) * 0.01f;
}

TESObjectACTI *TESWaterForm::GetProceduralWater() {
    if (!pPlaceableAutoWater) {
        TESObjectACTI *pACTI = new TESObjectACTI;
        pPlaceableAutoWater = pACTI;
        pACTI->SetTemporary();
        pPlaceableAutoWater->SetIsProceduralWater(true);
        pPlaceableAutoWater->SetWaterType(this);
    }
    return pPlaceableAutoWater;
}

TESObjectACTI *TESWaterForm::GetPlaceableLODWater() {
    if (!pPlaceableLODWater) {
        TESObjectACTI *pACTI = new TESObjectACTI;
        pPlaceableLODWater = pACTI;
        pACTI->SetTemporary();
        pPlaceableLODWater->SetIsLODWater(true);
        pPlaceableLODWater->SetWaterType(this);
    }
    return pPlaceableLODWater;
}

void TESWaterForm::SetWaterMaterial(BSWaterShaderMaterial *apMaterial) {
    if (pWaterShaderMaterial != apMaterial) {
        if (pWaterShaderMaterial)
            BSMaterialManager::QInstance().UnregisterMaterial(pWaterShaderMaterial);
        pWaterShaderMaterial = apMaterial;
        if (apMaterial)
            apMaterial->IncRef();
    }
}

void TESWaterForm::TryReleaseWaterMaterial() {
    if (pWaterShaderMaterial && pWaterShaderMaterial->QRefCount() == 1) {
        BSMaterialManager::QInstance().UnregisterMaterial(pWaterShaderMaterial);
        pWaterShaderMaterial = 0;
    }
}
