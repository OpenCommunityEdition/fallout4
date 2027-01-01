#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSLightingShaderProperty.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);
SettingT<INISettingCollection> fDefaultEnvmapLODFadeStart("fEnvmapLODFadeStart:LightingShader", 0.09f);
SettingT<INISettingCollection> fDefaultEnvmapLODFadeEnd("fEnvmapLODFadeEnd:LightingShader", 0.1f);
SettingT<INISettingCollection> fDefaultDecalLODFadeStart("fDecalLODFadeStart:LightingShader", 0.05f);
SettingT<INISettingCollection> fDefaultDecalLODFadeEnd("fDecalLODFadeEnd:LightingShader", 0.06f);
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);
SettingT<INISettingCollection> fDefaultRefractionLODFadeEnd("fRefractionLODFadeEnd:LightingShader", 0.03f);
SettingT<INISettingCollection> fDefaultEyeEnvmapLODEnd("fEyeEnvmapLODEnd:LightingShader", 0.05f);
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);

NiObject *BSLightingShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 202);
    return new BSLightingShaderProperty;
}

namespace CreateNS_BSLightingShaderProperty {

NiObject *Create() {
    return BSLightingShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSLightingShaderProperty

bool BSLightingShaderProperty::IsEqual(NiObject *apObject) {
    return false;
}

void BSLightingShaderProperty::PostLinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 311);
    BSShaderProperty::PostLinkObject(kStream);
}

int BSLightingShaderProperty::QShader() const {
    return 8;
}

const BSFixedString &BSLightingShaderProperty::GetRootName() const {
    return rootName;
}

NiObject *BSLightingShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 697);
    BSLightingShaderProperty *pShaderProperty = new BSLightingShaderProperty;
    CopyMembers(pShaderProperty, arCloneData);
    return pShaderProperty;
}

void BSLightingShaderProperty::CopyMembers(BSLightingShaderProperty *pDest, NiCloningProcess &arCloneData) {
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    if ((ulFlags & 0x400000) > 0) {
        NiColor *pEmitColor2 = pEmitColor;
        NiColor *pEmitColor3 = pDest->pEmitColor;
        *pEmitColor3 = *pEmitColor2;
    } else {
        pDest->ReplaceEmitColor(pEmitColor);
    }
    pDest->kProjectedUVParams = kProjectedUVParams;
    pDest->kProjectedUVColor = kProjectedUVColor;
    pDest->fEmitColorScale = fEmitColorScale;
}

bool BSLightingShaderProperty::SetupGeometry(BSGeometry *apGeometry) {
    MakeValidForRendering(apGeometry);
    return true;
}

void BSLightingShaderProperty::LoadTextureSet(const char *apcfilename) {
    static_cast<BSLightingShaderMaterialBase *>(pMaterial)->LoadTextureSet(apcfilename, 0, (ulFlags & 0x1000) <= 0);
}
