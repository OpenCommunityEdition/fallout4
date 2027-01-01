#include <float.h>
#include <intrin.h>
#include <math.h>
#include "bscore/bsautolock.h"
#include "bscore/bscrc32.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include <windows.h>
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

namespace { extern bool bAllowTexturePrefetch; }
#undef BS_FILE
#define BS_FILE "Shaders\\BSLightingShaderMaterial.cpp"
extern const BSTextureSet::PrefetchArgs ctextures[6];
extern SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale;
extern SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale;
extern SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections;
extern SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin;
extern SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale;
extern SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower;
extern SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness;

SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections",
    true);

SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale("fDefaultLandscape_WetnessControl_SpecScale", 0.5f);
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale("fDefaultLandscape_WetnessControl_SpecPowerScale", 2.75f);
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin("fDefaultLandscape_WetnessControl_SpecMin", 0.3f);
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale("fDefaultLandscape_WetnessControl_EnvMapScale", 1.5f);
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower("fDefaultLandscape_WetnessControl_FresnelPower", 0.65f);
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness("fDefaultLandscape_WetnessControl_Metalness", 0.35f);

BSLightingShaderMaterialBase::~BSLightingShaderMaterialBase() {
    spDiffuseTexture = 0;
    spNormalTexture = 0;
    spRimSoftLightingTexture = 0;
    spSmoothnessSpecMaskTexture = 0;
}

BSShaderMaterial *BSLightingShaderMaterialBase::GetDefault() const {
    return pLightingDefault;
}

void BSLightingShaderMaterialBase::CopyMembers(const BSShaderMaterial *apSource) {
    BSShaderMaterial::CopyMembers(apSource);
    const BSLightingShaderMaterialBase *other = static_cast<const BSLightingShaderMaterialBase *>(apSource);
    spDiffuseTexture = other->spDiffuseTexture;
    spNormalTexture = other->spNormalTexture;
    spRimSoftLightingTexture = other->spRimSoftLightingTexture;
    spSmoothnessSpecMaskTexture = other->spSmoothnessSpecMaskTexture;
    spLookupTexture = other->spLookupTexture;
    eTextureClampMode = other->eTextureClampMode;
    spTextureSet = other->spTextureSet;
    fMaterialAlpha = other->fMaterialAlpha;
    fSmoothness = other->fSmoothness;
    fFresnelPower = other->fFresnelPower;
    fWetnessControl_SpecScale = other->fWetnessControl_SpecScale;
    fWetnessControl_SpecPowerScale = other->fWetnessControl_SpecPowerScale;
    fWetnessControl_SpecMin = other->fWetnessControl_SpecMin;
    fWetnessControl_EnvMapScale = other->fWetnessControl_EnvMapScale;
    fWetnessControl_FresnelPower = other->fWetnessControl_FresnelPower;
    fWetnessControl_Metalness = other->fWetnessControl_Metalness;
    kSpecularColor = other->kSpecularColor;
    fSpecularColorScale = other->fSpecularColorScale;
    fRefractionPower = other->fRefractionPower;
    fSubSurfaceLightRolloff = other->fSubSurfaceLightRolloff;
    fRimLightPower = other->fRimLightPower;
    fBackLightPower = other->fBackLightPower;
    fLookupScale = other->fLookupScale;
}

bool BSLightingShaderMaterialBase::IsBaseCopy(const BSLightingShaderMaterialBase *apMaterial) const {
    BSTextureSet *right = apMaterial->spTextureSet;
    BSTextureSet *left = spTextureSet;
    bool hasLeft = left ? true : false;
    bool hasRight = right ? true : false;
    if (hasLeft != hasRight || eTextureClampMode != apMaterial->eTextureClampMode)
        return false;
    if (fabsf(fMaterialAlpha - apMaterial->fMaterialAlpha) > 0.001f)
        return false;
    if (fabsf(fSmoothness - apMaterial->fSmoothness) > 0.001f)
        return false;
    if (fabsf(fFresnelPower - apMaterial->fFresnelPower) > 0.001f)
        return false;
    if (fabsf(fWetnessControl_SpecScale - apMaterial->fWetnessControl_SpecScale) > 0.001f)
        return false;
    if (fabsf(fWetnessControl_SpecPowerScale - apMaterial->fWetnessControl_SpecPowerScale) > 0.001f)
        return false;
    if (fabsf(fWetnessControl_SpecMin - apMaterial->fWetnessControl_SpecMin) > 0.001f)
        return false;
    if (fabsf(fWetnessControl_EnvMapScale - apMaterial->fWetnessControl_EnvMapScale) > 0.001f)
        return false;
    if (fabsf(fWetnessControl_FresnelPower - apMaterial->fWetnessControl_FresnelPower) > 0.001f)
        return false;
    if (fabsf(fWetnessControl_Metalness - apMaterial->fWetnessControl_Metalness) > 0.001f)
        return false;
    if (fabsf(kSpecularColor.r - apMaterial->kSpecularColor.r) >= 0.001f)
        return false;
    if (fabsf(kSpecularColor.g - apMaterial->kSpecularColor.g) >= 0.001f)
        return false;
    if (fabsf(kSpecularColor.b - apMaterial->kSpecularColor.b) >= 0.001f)
        return false;
    if (fabsf(fSpecularColorScale - apMaterial->fSpecularColorScale) > 0.001f)
        return false;
    if (fabsf(fRefractionPower - apMaterial->fRefractionPower) > 0.001f)
        return false;
    if (fabsf(fSubSurfaceLightRolloff - apMaterial->fSubSurfaceLightRolloff) > 0.001f)
        return false;
    if (fabsf(fRimLightPower - apMaterial->fRimLightPower) > 0.001f)
        return false;
    if (fabsf(fBackLightPower - apMaterial->fBackLightPower) > 0.001f)
        return false;
    if (fabsf(fLookupScale - apMaterial->fLookupScale) > 0.001f)
        return false;
    if (left) {
        if (!BSTextureSet::CompareTextureNames(left, right, BSShaderProperty::TEXTYPE_DIFFUSE))
            return false;
        if (!BSTextureSet::CompareTextureNames(spTextureSet, apMaterial->spTextureSet, BSShaderProperty::TEXTYPE_NORMAL))
            return false;
    }
    return true;
}

bool BSLightingShaderMaterialBase::DoIsCopy(const BSShaderMaterial *apMaterial) const {
    return IsBaseCopy(static_cast<const BSLightingShaderMaterialBase *>(apMaterial));
}

void BSLightingShaderMaterialBase::DoReceiveValuesFromRootMaterial(const BSShaderData &arRootData) {}

unsigned int BSLightingShaderMaterialBase::GetFeature() const {
    return 0;
}

unsigned int BSLightingShaderMaterialBase::GetType() const {
    return 2;
}

#ifdef BETAVERSION
void BSLightingShaderMaterialBase::GetViewerStrings(NiTPrimitiveArray<const char *> *apTPrimitiveArray) {}
#endif

void BSLightingShaderMaterialBase::LoadBaseTextures(const BSTextureSet *apTextureSet) {
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_DIFFUSE, spDiffuseTexture, true);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_NORMAL, spNormalTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_GLOW, spRimSoftLightingTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_SMOOTHSPEC, spSmoothnessSpecMaskTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_HEIGHT, spLookupTexture, true);
    NiTexture *ptmp = spSmoothnessSpecMaskTexture;
    NiTexture *pTexture = BSGraphics::gState.pDefaultTextureNormalMap;
    if (ptmp == pTexture) {
        NiTexture *pOtherTexture = BSGraphics::gState.pDefaultTextureWhite;
        if (spSmoothnessSpecMaskTexture != pOtherTexture)
            spSmoothnessSpecMaskTexture = pOtherTexture;
    }
}

void BSLightingShaderMaterialBase::LoadBaseTextures(const BSTextureSet *apTextureSet,
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits,
    BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(*apInHandles, BSShaderProperty::TEXTYPE_DIFFUSE, spDiffuseTexture, true);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(apInHandles[1], BSShaderProperty::TEXTYPE_NORMAL, spNormalTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(apInHandles[2], BSShaderProperty::TEXTYPE_GLOW, spRimSoftLightingTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(apInHandles[7], BSShaderProperty::TEXTYPE_SMOOTHSPEC,
        spSmoothnessSpecMaskTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(apInHandles[3], BSShaderProperty::TEXTYPE_HEIGHT, spLookupTexture, true);
    NiTexture *ptmp = spSmoothnessSpecMaskTexture;
    NiTexture *pTexture = BSGraphics::gState.pDefaultTextureNormalMap;
    if (ptmp == pTexture) {
        NiTexture *pOtherTexture = BSGraphics::gState.pDefaultTextureWhite;
        if (spSmoothnessSpecMaskTexture != pOtherTexture)
            spSmoothnessSpecMaskTexture = pOtherTexture;
    }
}

void BSLightingShaderMaterialBase::OnLoadTextureSet(const BSTextureSet *apTextureSet) {
    LoadBaseTextures(apTextureSet);
}

void BSLightingShaderMaterialBase::OnLoadTextureSet(const BSTextureSet *apTextureSet,
                                                    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                    BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                    BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                    BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    LoadBaseTextures(apTextureSet, apInHandles);
}

void BSLightingShaderMaterialBase::LoadTextureSet(const char *apcFilename, BSTextureSet *apTextureSet, bool abDoXenonSpecularCheck) {
    BSAutoLock<BSNonReentrantSpinLock> lock(LoadTextureSetLock);
    bool bResult = spDiffuseTexture == BSGraphics::gState.pDefaultTextureDiffuseMap || !spDiffuseTexture;
    if (bResult) {
        if (apTextureSet)
            spTextureSet = apTextureSet;
        BSTextureSet *ptmp = spTextureSet;
        if (ptmp) {
            if (bAllowTexturePrefetch) {
                BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                    BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                    BSResource::EntryDB<BSTextureDB::DBTraits> > hprefetchTextures[10];
                OnPrefetchTextures(hprefetchTextures, ptmp);
                OnLoadTextureSet(ptmp, hprefetchTextures);
            } else {
                OnLoadTextureSet(ptmp);
            }
        }
    }
}

void BSLightingShaderMaterialBase::ClearTextures() {
    spDiffuseTexture = 0;
    spNormalTexture = 0;
    spRimSoftLightingTexture = 0;
    spSmoothnessSpecMaskTexture = 0;
}

void BSLightingShaderMaterialBase::SaveBinary(NiStream &kStream) {
    NiStreamSaveBinary(kStream, eTextureClampMode);
    NiStreamSaveBinary(kStream, fMaterialAlpha);
    NiStreamSaveBinary(kStream, fRefractionPower);
    NiStreamSaveBinary(kStream, fSmoothness);
    kSpecularColor.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fSpecularColorScale);
    NiStreamSaveBinary(kStream, fSubSurfaceLightRolloff);
    float frim_unused = FLT_MAX;
    NiStreamSaveBinary(kStream, frim_unused);
    NiStreamSaveBinary(kStream, fBackLightPower);
    NiStreamSaveBinary(kStream, fLookupScale);
    NiStreamSaveBinary(kStream, fFresnelPower);
    NiStreamSaveBinary(kStream, fWetnessControl_SpecScale);
    NiStreamSaveBinary(kStream, fWetnessControl_SpecPowerScale);
    NiStreamSaveBinary(kStream, fWetnessControl_SpecMin);
    NiStreamSaveBinary(kStream, fWetnessControl_EnvMapScale);
    NiStreamSaveBinary(kStream, fWetnessControl_FresnelPower);
    NiStreamSaveBinary(kStream, fWetnessControl_Metalness);
}

void BSLightingShaderMaterialBase::LoadBinary(NiStream &kStream) {
    NiStreamLoadBinary(kStream, eTextureClampMode);
    NiStreamLoadBinary(kStream, fMaterialAlpha);
    NiStreamLoadBinary(kStream, fRefractionPower);
    NiStreamLoadBinary(kStream, fSmoothness);
    kSpecularColor.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fSpecularColorScale);
    NiStreamLoadBinary(kStream, fSubSurfaceLightRolloff);
    NiStreamLoadBinary(kStream, fRimLightPower);
    if (fRimLightPower == FLT_MAX)
        NiStreamLoadBinary(kStream, fBackLightPower);
    if (kStream.m_BSStreamHeader.uiVersion >= 122)
        NiStreamLoadBinary(kStream, fLookupScale);
    if (kStream.m_BSStreamHeader.uiVersion >= 124) {
        NiStreamLoadBinary(kStream, fFresnelPower);
        NiStreamLoadBinary(kStream, fWetnessControl_SpecScale);
        NiStreamLoadBinary(kStream, fWetnessControl_SpecPowerScale);
        NiStreamLoadBinary(kStream, fWetnessControl_SpecMin);
        NiStreamLoadBinary(kStream, fWetnessControl_EnvMapScale);
        NiStreamLoadBinary(kStream, fWetnessControl_FresnelPower);
        NiStreamLoadBinary(kStream, fWetnessControl_Metalness);
    }
}

BSShaderMaterial *BSLightingShaderMaterial::Create() const {
    AutoMemContext tempMemContext(MC_RENDER_SHADER, true, BS_FILE, 957);
    return new BSLightingShaderMaterial;
}

unsigned int BSLightingShaderMaterial::GetFeature() const {
    return 0;
}

void BSLightingShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(BSLightingShaderMaterialBase::pLightingDefault);
    BSLightingShaderMaterialBase::pLightingDefault = 0;
}

BSLightingShaderMaterialEnvmap::BSLightingShaderMaterialEnvmap() : spEnvTexture(BSGraphics::gState.pDefaultReflectionCubeMap),
    spEnvMaskTexture(BSGraphics::gState.pDefaultTextureNormalMap), fEnvmapScale(1.0f), bUseScreenSpaceReflections(false),
    bWetnessControl_UseScreenSpaceReflections(false) {
}

BSShaderMaterial *BSLightingShaderMaterialEnvmap::Create() const {
    return new BSLightingShaderMaterialEnvmap;
}

void BSLightingShaderMaterialEnvmap::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    const BSLightingShaderMaterialEnvmap *other = static_cast<const BSLightingShaderMaterialEnvmap *>(apSource);
    spEnvTexture = other->spEnvTexture;
    spEnvMaskTexture = other->spEnvMaskTexture;
    fEnvmapScale = other->fEnvmapScale;
    bUseScreenSpaceReflections = other->bUseScreenSpaceReflections;
    bWetnessControl_UseScreenSpaceReflections = other->bWetnessControl_UseScreenSpaceReflections;
}

void BSLightingShaderMaterialEnvmap::DoReceiveValuesFromRootMaterial(const BSShaderData &arRootData) {
    if (!bWetnessControl_UseScreenSpaceReflections)
        bWetnessControl_UseScreenSpaceReflections = arRootData.bWetnessControl_ScreenSpaceReflections;
}

BSLightingShaderMaterialEnvmap::~BSLightingShaderMaterialEnvmap() {
    spEnvTexture = 0;
    spEnvMaskTexture = 0;
}

void BSLightingShaderMaterialEnvmap::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spEnvTexture = 0;
    spEnvMaskTexture = 0;
}

unsigned int BSLightingShaderMaterialEnvmap::GetFeature() const {
    return 1;
}

void BSLightingShaderMaterialEnvmap::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fEnvmapScale);
    NiStreamSaveBinary(kStream, bUseScreenSpaceReflections);
    NiStreamSaveBinary(kStream, bWetnessControl_UseScreenSpaceReflections);
}

void BSLightingShaderMaterialEnvmap::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fEnvmapScale);
    if (kStream.m_BSStreamHeader.uiVersion >= 125) {
        NiStreamLoadBinary(kStream, bUseScreenSpaceReflections);
        NiStreamLoadBinary(kStream, bWetnessControl_UseScreenSpaceReflections);
    }
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialEnvmap::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 aDifferences, char *apBuf,
                                                  unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, aDifferences, apBuf, aBufLen);
    if (bDiffToString) {
        if ((aDifferences & 0x2000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Env map");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((aDifferences & 0x4000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Env map mask");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((aDifferences & 0x8000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Env map scale");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((aDifferences & 0x10000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Env map screenspacereflections");
            strcat_s(apBuf, aBufLen, "\n");
        }
    }
    return bDiffToString;
}
#endif

BSLightingShaderMaterialEye::~BSLightingShaderMaterialEye() {
    spEnvTexture = 0;
    spEnvMaskTexture = 0;
}

BSShaderMaterial *BSLightingShaderMaterialEye::Create() const {
    return new BSLightingShaderMaterialEye;
}

void BSLightingShaderMaterialEye::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    spEnvTexture = static_cast<const BSLightingShaderMaterialEye *>(apSource)->spEnvTexture;
    spEnvMaskTexture = static_cast<const BSLightingShaderMaterialEye *>(apSource)->spEnvMaskTexture;
    fEnvmapScale = static_cast<const BSLightingShaderMaterialEye *>(apSource)->fEnvmapScale;
    kEyeCenter[0] = static_cast<const BSLightingShaderMaterialEye *>(apSource)->kEyeCenter[0];
    kEyeCenter[1] = static_cast<const BSLightingShaderMaterialEye *>(apSource)->kEyeCenter[1];
}

void BSLightingShaderMaterialEye::OnLoadTextureSet(const BSTextureSet *apTextureSet) {
    LoadBaseTextures(apTextureSet);
    apTextureSet->GetTexture(BSShaderProperty::TEXTYPE_ENV, spEnvTexture, true);
}

void BSLightingShaderMaterialEye::OnLoadTextureSet(const BSTextureSet *apTextureSet,
                                                   BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                   BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                   BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                   BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->GetTexture(apInHandles[4], BSShaderProperty::TEXTYPE_ENV, spEnvTexture, true);
}

void BSLightingShaderMaterialEye::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spEnvTexture = 0;
    spEnvMaskTexture = 0;
}

unsigned int BSLightingShaderMaterialEye::GetFeature() const {
    return 16;
}

void BSLightingShaderMaterialEye::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fEnvmapScale);
    kEyeCenter[0].SaveBinary(kStream);
    kEyeCenter[1].SaveBinary(kStream);
}

void BSLightingShaderMaterialEye::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fEnvmapScale);
    kEyeCenter[0].LoadBinary(kStream);
    kEyeCenter[1].LoadBinary(kStream);
}

BSLightingShaderMaterialGlowmap::BSLightingShaderMaterialGlowmap() : spGlowTexture(BSGraphics::gState.pDefaultTextureNormalMap) {
}

BSLightingShaderMaterialGlowmap::~BSLightingShaderMaterialGlowmap() {
    spGlowTexture = 0;
}

void BSLightingShaderMaterialGlowmap::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    spGlowTexture = static_cast<const BSLightingShaderMaterialGlowmap *>(apSource)->spGlowTexture;
}

unsigned int BSLightingShaderMaterialGlowmap::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int CRC = BSLightingShaderMaterialBase::ComputeCRC32(auiUnique, aCombining);
    if (spTextureSet)
        BSCRC32::GenerateCRC(CRC, spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_GLOW), BSCRC32::FORCE_CASE_UPPER, CRC);
    return CRC;
}

void BSLightingShaderMaterialGlowmap::OnLoadTextureSet(const BSTextureSet *apTextureSet) {
    LoadBaseTextures(apTextureSet);
    apTextureSet->GetTexture(BSShaderProperty::TEXTYPE_GLOW, spGlowTexture, false);
}

void BSLightingShaderMaterialGlowmap::OnLoadTextureSet(const BSTextureSet *apTextureSet,
                                                       BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                       BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                       BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                       BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->GetTexture(apInHandles[2], BSShaderProperty::TEXTYPE_GLOW, spGlowTexture, false);
}

void BSLightingShaderMaterialGlowmap::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spGlowTexture = 0;
}

unsigned int BSLightingShaderMaterialGlowmap::GetFeature() const {
    return 2;
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialGlowmap::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                   unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString && (adifferences & 0x2000000) != 0)
        strcat_s(apBuf, aBufLen, " - Different glow map");
    return bDiffToString;
}
#endif

BSLightingShaderMaterialParallax::BSLightingShaderMaterialParallax() : spHeightTexture(BSGraphics::gState.pDefaultHeightMap) {
}

BSLightingShaderMaterialParallax::~BSLightingShaderMaterialParallax() {
    spHeightTexture = 0;
}

void BSLightingShaderMaterialParallax::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    spHeightTexture = static_cast<const BSLightingShaderMaterialParallax *>(apSource)->spHeightTexture;
}

unsigned int BSLightingShaderMaterialParallax::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int CRC = BSLightingShaderMaterialBase::ComputeCRC32(auiUnique, aCombining);
    if (spTextureSet)
        BSCRC32::GenerateCRC(CRC, spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_HEIGHT), BSCRC32::FORCE_CASE_UPPER, CRC);
    return CRC;
}

void BSLightingShaderMaterialParallax::OnLoadTextureSet(const BSTextureSet *apTextureSet) {
    LoadBaseTextures(apTextureSet);
    apTextureSet->GetTexture(BSShaderProperty::TEXTYPE_HEIGHT, spHeightTexture, false);
}

void BSLightingShaderMaterialParallax::OnLoadTextureSet(const BSTextureSet *apTextureSet,
                                                        BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                        BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                        BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->GetTexture(apInHandles[3], BSShaderProperty::TEXTYPE_HEIGHT, spHeightTexture, false);
}

void BSLightingShaderMaterialParallax::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spHeightTexture = 0;
}

unsigned int BSLightingShaderMaterialParallax::GetFeature() const {
    return 3;
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialParallax::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                    unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString && (adifferences & 0x2000000) != 0)
        strcat_s(apBuf, aBufLen, " - Different Parallax Height texture\n");
    return bDiffToString;
}
#endif

BSLightingShaderMaterialParallaxOcc::BSLightingShaderMaterialParallaxOcc() : spHeightTexture(BSGraphics::gState.pDefaultHeightMap),
    fParallaxOccMaxPasses(0.0f), fParallaxOccScale(0.0f) {
}

BSLightingShaderMaterialParallaxOcc::~BSLightingShaderMaterialParallaxOcc() {
    spHeightTexture = 0;
}

void BSLightingShaderMaterialParallaxOcc::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    const BSLightingShaderMaterialParallaxOcc *other = static_cast<const BSLightingShaderMaterialParallaxOcc *>(apSource);
    spHeightTexture = other->spHeightTexture;
    fParallaxOccMaxPasses = other->fParallaxOccMaxPasses;
    fParallaxOccScale = other->fParallaxOccScale;
}

void BSLightingShaderMaterialParallaxOcc::OnLoadTextureSet(const BSTextureSet *apTextureSet) {
    LoadBaseTextures(apTextureSet);
    apTextureSet->GetTexture(BSShaderProperty::TEXTYPE_HEIGHT, spHeightTexture, false);
}

void BSLightingShaderMaterialParallaxOcc::OnLoadTextureSet(const BSTextureSet *apTextureSet,
                                                           BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                           BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                           BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                           BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->GetTexture(apInHandles[3], BSShaderProperty::TEXTYPE_HEIGHT, spHeightTexture, false);
}

void BSLightingShaderMaterialParallaxOcc::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spHeightTexture = 0;
}

unsigned int BSLightingShaderMaterialParallaxOcc::GetFeature() const {
    return 7;
}

void BSLightingShaderMaterialParallaxOcc::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fParallaxOccMaxPasses);
    NiStreamSaveBinary(kStream, fParallaxOccScale);
}

void BSLightingShaderMaterialParallaxOcc::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fParallaxOccMaxPasses);
    NiStreamLoadBinary(kStream, fParallaxOccScale);
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialParallaxOcc::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                       unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString) {
        if ((adifferences & 0x2000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Parallax OCC height");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x4000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Parallax OCC max passes");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x8000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Parallax OCC scale");
            strcat_s(apBuf, aBufLen, "\n");
        }
    }
    return bDiffToString;
}
#endif

BSLightingShaderMaterialDismemberment::BSLightingShaderMaterialDismemberment() : spDisplacementTexture(BSGraphics::gState.pDefaultHeightMap) {
}

BSLightingShaderMaterialDismemberment::~BSLightingShaderMaterialDismemberment() {
    spDisplacementTexture = 0;
}

void BSLightingShaderMaterialDismemberment::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    spDisplacementTexture = static_cast<const BSLightingShaderMaterialDismemberment *>(apSource)->spDisplacementTexture;
}

unsigned int BSLightingShaderMaterialDismemberment::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int CRC = const_cast<BSLightingShaderMaterialDismemberment *>(this)->BSLightingShaderMaterialBase::ComputeCRC32(auiUnique,
        aCombining);
    BSTextureSet *textureSet = spTextureSet;
    unsigned int crc = CRC;
    if (textureSet) {
        const char *filename = textureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_HEIGHT);
        BSCRC32::GenerateCRC(crc, filename, BSCRC32::FORCE_CASE_UPPER, crc);
        return crc;
    }
    return CRC;
}

void BSLightingShaderMaterialDismemberment::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spDisplacementTexture = 0;
}

unsigned int BSLightingShaderMaterialDismemberment::GetFeature() const {
    return 20;
}

void BSLightingShaderMaterialDismemberment::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
}

void BSLightingShaderMaterialDismemberment::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialDismemberment::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                         unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString && (adifferences & 0x2000000) != 0)
        strcat_s(apBuf, aBufLen, " - Different dismember displacement texture\n");
    return bDiffToString;
}
#endif

BSLightingShaderMaterialFace::BSLightingShaderMaterialFace() : spWrinklesTexture(BSGraphics::gState.pDefaultTextureNormalMap) {
}

BSLightingShaderMaterialFace::~BSLightingShaderMaterialFace() {
    spWrinklesTexture = 0;
}

void BSLightingShaderMaterialFace::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    spWrinklesTexture = static_cast<const BSLightingShaderMaterialFace *>(apSource)->spWrinklesTexture;
}

unsigned int BSLightingShaderMaterialFace::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int CRC = BSLightingShaderMaterialBase::ComputeCRC32(auiUnique, aCombining);
    if (spTextureSet)
        BSCRC32::GenerateCRC(CRC, spTextureSet->GetTextureFilename(BSShaderProperty::TEXTYPE_WRINKLES), BSCRC32::FORCE_CASE_UPPER, CRC);
    return CRC;
}

void BSLightingShaderMaterialFace::OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                      BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                      BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                      BSResource::EntryDB<BSTextureDB::DBTraits> > *apOutHandles,
                                                      const BSTextureSet *apTextureSet) const {
    apTextureSet->AttemptPrefetch(apOutHandles, &ctextures[0], 6, 0);
}

void BSLightingShaderMaterialFace::OnLoadTextureSet(const BSTextureSet *apTextureSet,
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits,
    BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_DIFFUSE, spDiffuseTexture, true);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_NORMAL, spNormalTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_GLOW, spRimSoftLightingTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_SMOOTHSPEC, spSmoothnessSpecMaskTexture, false);
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(BSShaderProperty::TEXTYPE_HEIGHT, spLookupTexture, true);
    if (spSmoothnessSpecMaskTexture == BSGraphics::gState.pDefaultTextureNormalMap)
        spSmoothnessSpecMaskTexture = BSGraphics::gState.pDefaultTextureWhite;
    const_cast<BSTextureSet *>(apTextureSet)->GetTexture(apInHandles[5], BSShaderProperty::TEXTYPE_WRINKLES, spWrinklesTexture, false);
}

void BSLightingShaderMaterialFace::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spWrinklesTexture = 0;
}

unsigned int BSLightingShaderMaterialFace::GetFeature() const {
    return 4;
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialFace::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString && (adifferences & 0x2000000) != 0)
        strcat_s(apBuf, aBufLen, " - Different face wrinkle texture\n");
    return bDiffToString;
}
#endif

BSLightingShaderMaterialSkinTint::BSLightingShaderMaterialSkinTint() {}

BSLightingShaderMaterialSkinTint::~BSLightingShaderMaterialSkinTint() {}

void BSLightingShaderMaterialSkinTint::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    kTintColor = static_cast<const BSLightingShaderMaterialSkinTint *>(apSource)->kTintColor;
}

unsigned int BSLightingShaderMaterialSkinTint::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, &kTintColor, 16,
        const_cast<BSLightingShaderMaterialSkinTint *>(this)->BSLightingShaderMaterialBase::ComputeCRC32(auiUnique, aCombining));
    return uiCRC;
}

unsigned int BSLightingShaderMaterialSkinTint::GetFeature() const {
    return 5;
}

void BSLightingShaderMaterialSkinTint::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    kTintColor.SaveBinary(kStream);
}

void BSLightingShaderMaterialSkinTint::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    kTintColor.LoadBinary(kStream);
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialSkinTint::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                    unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString) {
        if ((adifferences & 0x2000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Skin tint red");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x4000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Skin tint green");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x8000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Skin tint blue");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x10000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Skin tint alpha");
            strcat_s(apBuf, aBufLen, "\n");
        }
    }
    return bDiffToString;
}
#endif

BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint() : kTintColor(NiColor::WHITE) {}

void BSLightingShaderMaterialHairTint::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    kTintColor = static_cast<const BSLightingShaderMaterialHairTint *>(apSource)->kTintColor;
}

unsigned int BSLightingShaderMaterialHairTint::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, &kTintColor, 12, BSLightingShaderMaterialBase::ComputeCRC32(auiUnique, aCombining));
    return uiCRC;
}

unsigned int BSLightingShaderMaterialHairTint::GetFeature() const {
    return 6;
}

void BSLightingShaderMaterialHairTint::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    kTintColor.SaveBinary(kStream);
}

void BSLightingShaderMaterialHairTint::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    kTintColor.LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.uiVersion < 122)
        fLookupScale = kTintColor.r;
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialHairTint::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                    unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString) {
        if ((adifferences & 0x2000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Hair tint red");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x4000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Hair tint green");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x8000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Hair tint blue");
            strcat_s(apBuf, aBufLen, "\n");
        }
    }
    return bDiffToString;
}
#endif

BSShaderMaterial *BSLightingShaderMaterialLandscape::Create() const {
    return new BSLightingShaderMaterialLandscape;
}

void BSLightingShaderMaterialLandscape::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    const BSLightingShaderMaterialLandscape *pSource = static_cast<const BSLightingShaderMaterialLandscape *>(apSource);
    for (unsigned int i = 0; i < 3; ++i) {
        spLandscapeDiffuseTexture[i] = pSource->spLandscapeDiffuseTexture[i];
        spLandscapeNormalTexture[i] = pSource->spLandscapeNormalTexture[i];
        spLandscapeSmoothSpecTexture[i] = pSource->spLandscapeSmoothSpecTexture[i];
    }
    spLandscapeLODBlendTexture = pSource->spLandscapeLODBlendTexture;
    spLandscapeNoiseTexture = pSource->spLandscapeNoiseTexture;
    kLandBlendParams = pSource->kLandBlendParams;
    fTerrainTexOffsetX = pSource->fTerrainTexOffsetX;
    fTerrainTexOffsetY = pSource->fTerrainTexOffsetY;
    fTerrainTexFade = pSource->fTerrainTexFade;
    uiNumLandscapeTextures = pSource->uiNumLandscapeTextures;
}

void BSLightingShaderMaterialLandscape::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    NiPointer<NiTexture> *cur = spLandscapeNormalTexture;
    __int64 iValue = 3;
    do {
        if (cur[-3])
            cur[-3] = 0;
        if (*cur)
            *cur = 0;
        if (cur[3])
            cur[3] = 0;
        cur = &cur[1];
        iValue -= 1;
    } while (iValue);
    if (spLandscapeLODBlendTexture)
        spLandscapeLODBlendTexture = 0;
    if (spLandscapeNoiseTexture)
        spLandscapeNoiseTexture = 0;
}

unsigned int BSLightingShaderMaterialLandscape::GetTextures(NiTexture **apTextures, unsigned int auiArraySize) const {
    unsigned int uisize = 0;
    if (spDiffuseTexture)
        apTextures[uisize++] = spDiffuseTexture;
    if (spNormalTexture)
        apTextures[uisize++] = spNormalTexture;
    if (spRimSoftLightingTexture)
        apTextures[uisize++] = spRimSoftLightingTexture;
    if (spSmoothnessSpecMaskTexture)
        apTextures[uisize++] = spSmoothnessSpecMaskTexture;
    for (unsigned int i = 0; i < uiNumLandscapeTextures; ++i) {
        if (spLandscapeDiffuseTexture[i])
            apTextures[uisize++] = spLandscapeDiffuseTexture[i];
        if (spLandscapeNormalTexture[i])
            apTextures[uisize++] = spLandscapeNormalTexture[i];
        if (spLandscapeNormalTexture[i])
            apTextures[uisize++] = spLandscapeSmoothSpecTexture[i];
    }
    if (spLandscapeLODBlendTexture)
        apTextures[uisize++] = spLandscapeLODBlendTexture;
    if (spLandscapeNoiseTexture)
        apTextures[uisize++] = spLandscapeNoiseTexture;
    if (spLandscapeDetailNormalTexture)
        apTextures[uisize++] = spLandscapeDetailNormalTexture;
    return uisize;
}

unsigned int BSLightingShaderMaterialLandscape::GetFeature() const {
    return 19;
}

void BSLightingShaderMaterialLandscape::InitINISettings() {
    float fFloat = fDefaultLandscape_WetnessControl_SpecScale.Float();
    float fFloat2 = fDefaultLandscape_WetnessControl_SpecPowerScale.Float();
    bCachedDefaultLandscape_WetnessControl_UseScreenSpaceReflections = bDefaultLandscape_WetnessControl_UseScreenSpaceReflections.Bool();
    fCachedDefaultLandscape_WetnessControl_SpecScale = fFloat;
    float fFloat3 = fDefaultLandscape_WetnessControl_SpecMin.Float();
    fCachedDefaultLandscape_WetnessControl_SpecPowerScale = fFloat2;
    float fFloat4 = fDefaultLandscape_WetnessControl_EnvMapScale.Float();
    fCachedDefaultLandscape_WetnessControl_SpecMin = fFloat3;
    float fFloat5 = fDefaultLandscape_WetnessControl_FresnelPower.Float();
    fCachedDefaultLandscape_WetnessControl_EnvMapScale = fFloat4;
    float fFloat6 = fDefaultLandscape_WetnessControl_Metalness.Float();
    fCachedDefaultLandscape_WetnessControl_FresnelPower = fFloat5;
    fCachedDefaultLandscape_WetnessControl_Metalness = fFloat6;
}

BSLightingShaderMaterialLODLandscape::~BSLightingShaderMaterialLODLandscape() {
    if (spParentDiffuseTexture)
        spParentDiffuseTexture = 0;
    if (spParentNormalTexture)
        spParentNormalTexture = 0;
    if (spLandscapeNoiseTexture)
        spLandscapeNoiseTexture = 0;
}

BSShaderMaterial *BSLightingShaderMaterialLODLandscape::Create() const {
    return new BSLightingShaderMaterialLODLandscape;
}

void BSLightingShaderMaterialLODLandscape::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    const BSLightingShaderMaterialLODLandscape *source = static_cast<const BSLightingShaderMaterialLODLandscape *>(apSource);
    spParentDiffuseTexture = source->spParentDiffuseTexture;
    spParentNormalTexture = source->spParentNormalTexture;
    spLandscapeNoiseTexture = source->spLandscapeNoiseTexture;
    fTerrainTexOffsetX = source->fTerrainTexOffsetX;
    fTerrainTexOffsetY = source->fTerrainTexOffsetY;
    fTerrainTexFade = source->fTerrainTexFade;
}

void BSLightingShaderMaterialLODLandscape::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spParentDiffuseTexture = 0;
    spParentNormalTexture = 0;
    spLandscapeNoiseTexture = 0;
}

unsigned int BSLightingShaderMaterialLODLandscape::GetFeature() const {
    return 18;
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialLODLandscape::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                        unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString) {
        if ((adifferences & 0x2000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Diffuse.");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x4000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Normal.");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x8000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Noise texture");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x10000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Texture offset x");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x20000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Texture offset y");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x40000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different ");
            strcat_s(apBuf, aBufLen, "Texture fade");
            strcat_s(apBuf, aBufLen, "\n");
        }
    }
    return bDiffToString;
}
#endif

BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow() : kSparkleParams(NiColorA::WHITE) {}

void BSLightingShaderMaterialSnow::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    kSparkleParams = static_cast<const BSLightingShaderMaterialSnow *>(apSource)->kSparkleParams;
}

unsigned int BSLightingShaderMaterialSnow::ComputeCRC32(unsigned int auiUnique, bool aCombining) const {
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, &kSparkleParams, 16,
        const_cast<BSLightingShaderMaterialSnow *>(this)->BSLightingShaderMaterialBase::ComputeCRC32(auiUnique, aCombining));
    return uiCRC;
}

unsigned int BSLightingShaderMaterialSnow::GetFeature() const {
    return 14;
}

void BSLightingShaderMaterialSnow::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    kSparkleParams.SaveBinary(kStream);
}

void BSLightingShaderMaterialSnow::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    kSparkleParams.LoadBinary(kStream);
}

#ifdef BETAVERSION
bool BSLightingShaderMaterialSnow::DiffToString(const BSShaderMaterial &arOther, unsigned __int64 adifferences, char *apBuf,
                                                unsigned int aBufLen) const {
    bool bDiffToString = BSLightingShaderMaterialBase::DiffToString(arOther, adifferences, apBuf, aBufLen);
    if (bDiffToString) {
        if ((adifferences & 0x4000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different Sparkle ");
            strcat_s(apBuf, aBufLen, "Red.");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x8000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different Sparkle ");
            strcat_s(apBuf, aBufLen, "Green.");
            strcat_s(apBuf, aBufLen, "\n");
        }
        if ((adifferences & 0x10000000) != 0) {
            strcat_s(apBuf, aBufLen, " - Different Sparkle ");
            strcat_s(apBuf, aBufLen, "Blue.");
            strcat_s(apBuf, aBufLen, "\n");
        }
    }
    return bDiffToString;
}
#endif

BSLightingShaderMaterialMultiLayerParallax::~BSLightingShaderMaterialMultiLayerParallax() {
    if (spLayerTexture)
        spLayerTexture = 0;
    if (spEnvTexture)
        spEnvTexture = 0;
    if (spEnvMaskTexture)
        spEnvMaskTexture = 0;
}

BSShaderMaterial *BSLightingShaderMaterialMultiLayerParallax::Create() const {
    return new BSLightingShaderMaterialMultiLayerParallax;
}

void BSLightingShaderMaterialMultiLayerParallax::CopyMembers(const BSShaderMaterial *apSource) {
    BSLightingShaderMaterialBase::CopyMembers(apSource);
    spLayerTexture = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->spLayerTexture;
    spEnvTexture = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->spEnvTexture;
    spEnvMaskTexture = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->spEnvMaskTexture;
    fParallaxLayerThickness = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->fParallaxLayerThickness;
    fParallaxRefractionScale = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->fParallaxRefractionScale;
    fParallaxInnerLayerUScale = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->fParallaxInnerLayerUScale;
    fParallaxInnerLayerVScale = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->fParallaxInnerLayerVScale;
    fEnvmapScale = static_cast<const BSLightingShaderMaterialMultiLayerParallax *>(apSource)->fEnvmapScale;
}

void BSLightingShaderMaterialMultiLayerParallax::OnLoadTextureSet(const BSTextureSet *apTextureSet) {
    LoadBaseTextures(apTextureSet);
    apTextureSet->GetTexture(BSShaderProperty::TEXTYPE_MULTILAYER, spLayerTexture, true);
    apTextureSet->GetTexture(BSShaderProperty::TEXTYPE_ENV, spEnvTexture, true);
}

void BSLightingShaderMaterialMultiLayerParallax::OnLoadTextureSet(const BSTextureSet *apTextureSet,
                                                                  BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                                  BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                                  BSResource::EntryDB<BSTextureDB::DBTraits> > *apInHandles) {
    LoadBaseTextures(apTextureSet, apInHandles);
    apTextureSet->GetTexture(apInHandles[6], BSShaderProperty::TEXTYPE_MULTILAYER, spLayerTexture, true);
    apTextureSet->GetTexture(apInHandles[4], BSShaderProperty::TEXTYPE_ENV, spEnvTexture, true);
}

void BSLightingShaderMaterialMultiLayerParallax::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spLayerTexture = 0;
    spEnvTexture = 0;
    spEnvMaskTexture = 0;
}

unsigned int BSLightingShaderMaterialMultiLayerParallax::GetFeature() const {
    return 11;
}

void BSLightingShaderMaterialMultiLayerParallax::SaveBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fParallaxLayerThickness);
    NiStreamSaveBinary(kStream, fParallaxRefractionScale);
    NiStreamSaveBinary(kStream, fParallaxInnerLayerUScale);
    NiStreamSaveBinary(kStream, fParallaxInnerLayerVScale);
    NiStreamSaveBinary(kStream, fEnvmapScale);
}

void BSLightingShaderMaterialMultiLayerParallax::LoadBinary(NiStream &kStream) {
    BSLightingShaderMaterialBase::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fParallaxLayerThickness);
    NiStreamLoadBinary(kStream, fParallaxRefractionScale);
    NiStreamLoadBinary(kStream, fParallaxInnerLayerUScale);
    NiStreamLoadBinary(kStream, fParallaxInnerLayerVScale);
    if (kStream.m_BSStreamHeader.uiVersion > 74) {
        NiStreamLoadBinary(kStream, fEnvmapScale);
        return;
    }
    fEnvmapScale = 0.0f;
}
