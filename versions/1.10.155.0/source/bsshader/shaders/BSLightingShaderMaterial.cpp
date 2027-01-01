#include "bscore/memorymanager.h"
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
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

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

BSShaderMaterial *BSLightingShaderMaterialBase::GetDefault() const {
    return pLightingDefault;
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

void BSLightingShaderMaterialBase::ClearTextures() {
    spDiffuseTexture = 0;
    spNormalTexture = 0;
    spRimSoftLightingTexture = 0;
    spSmoothnessSpecMaskTexture = 0;
}

unsigned int BSLightingShaderMaterial::GetFeature() const {
    return 0;
}

void BSLightingShaderMaterial::DestroyDefault() {
    BSMaterialManager::QInstance().UnregisterMaterial(BSLightingShaderMaterialBase::pLightingDefault);
    BSLightingShaderMaterialBase::pLightingDefault = 0;
}

BSShaderMaterial *BSLightingShaderMaterialEnvmap::Create() const {
    return new BSLightingShaderMaterialEnvmap;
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

BSLightingShaderMaterialEye::~BSLightingShaderMaterialEye() {
    spEnvTexture = 0;
    spEnvMaskTexture = 0;
}

BSShaderMaterial *BSLightingShaderMaterialEye::Create() const {
    return new BSLightingShaderMaterialEye;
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

BSLightingShaderMaterialGlowmap::~BSLightingShaderMaterialGlowmap() {
    spGlowTexture = 0;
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

BSLightingShaderMaterialParallax::~BSLightingShaderMaterialParallax() {
    spHeightTexture = 0;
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

BSLightingShaderMaterialParallaxOcc::~BSLightingShaderMaterialParallaxOcc() {
    spHeightTexture = 0;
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

BSLightingShaderMaterialDismemberment::~BSLightingShaderMaterialDismemberment() {
    spDisplacementTexture = 0;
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

BSLightingShaderMaterialFace::~BSLightingShaderMaterialFace() {
    spWrinklesTexture = 0;
}

void BSLightingShaderMaterialFace::OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                                      BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                                      BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                                      BSResource::EntryDB<BSTextureDB::DBTraits> > *apOutHandles,
                                                      const BSTextureSet *apTextureSet) const {
    apTextureSet->AttemptPrefetch(apOutHandles, &ctextures[0], 6, 0);
}

void BSLightingShaderMaterialFace::ClearTextures() {
    BSLightingShaderMaterialBase::ClearTextures();
    spWrinklesTexture = 0;
}

unsigned int BSLightingShaderMaterialFace::GetFeature() const {
    return 4;
}

BSLightingShaderMaterialSkinTint::BSLightingShaderMaterialSkinTint() {}

BSLightingShaderMaterialSkinTint::~BSLightingShaderMaterialSkinTint() {}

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

BSLightingShaderMaterialHairTint::BSLightingShaderMaterialHairTint() : kTintColor(NiColor::WHITE) {}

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

BSShaderMaterial *BSLightingShaderMaterialLandscape::Create() const {
    return new BSLightingShaderMaterialLandscape;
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

BSShaderMaterial *BSLightingShaderMaterialLODLandscape::Create() const {
    return new BSLightingShaderMaterialLODLandscape;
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

BSLightingShaderMaterialSnow::BSLightingShaderMaterialSnow() : kSparkleParams(NiColorA::WHITE) {}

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

BSShaderMaterial *BSLightingShaderMaterialMultiLayerParallax::Create() const {
    return new BSLightingShaderMaterialMultiLayerParallax;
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
