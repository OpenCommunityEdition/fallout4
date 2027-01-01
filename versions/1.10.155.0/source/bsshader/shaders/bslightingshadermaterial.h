#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bsshadermaterial.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSLightingShaderMaterialBase;
class BSLightingShaderMaterialEnvmap;
class BSShaderData;
class BSShaderMaterial;
class BSShaderProperty;
class BSTextureSet;
class NiStream;
class NiTexture;
namespace BSResource { template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
#ifdef BETAVERSION
    enum LIGHTING_SHADER_MATERIAL_DIFFERENCES : unsigned int {
        MD_BASEMAP = 1,
        MD_NORMALMAP,
        MD_GLOWMAP,
        MD_SMOOTHSPECMAP,
        MD_LOOKUPMAP,
        MD_ALPHA,
        MD_SMOOTHNESS,
        MD_SPEC_RED,
        MD_SPEC_GREEN,
        MD_SPEC_BLUE,
        MD_SPEC_SCALE,
        MD_REFRACTION_POW,
        MD_SUBSURF_ROLLOFF,
        MD_RIMLIGHT_POW,
        MD_BACKLIGHT_POW,
        MD_LOOKUP_SCALE,
        MD_FRESNEL_POWER,
        MD_WETNESS_SPEC_SCALE,
        MD_WETNESS_SPEC_POWER,
        MD_WETNESS_SPEC_MIN,
        MD_WETNESS_ENVMAP_SCALE,
        MD_WETNESS_FRESNEL_POWER,
        MD_WETNESS_METALNESS,
        MD_DISPLACEMENTMAP,
        MD_LS_END,
    };
#endif
    virtual const BSLightingShaderMaterialEnvmap * IsLightingShaderMaterialEnvmap() const { return 0; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void DoReceiveValuesFromRootMaterial(const BSShaderData & arRootData);
public:
    BSLightingShaderMaterialBase();
    virtual ~BSLightingShaderMaterialBase();
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual BSShaderMaterial * Create() const = 0;
    virtual BSShaderMaterial * GetDefault() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty * apShaderProp);
    void LoadTextureSet(const char * apcFilename, BSTextureSet * apTextureSet, bool abDoXenonSpecularCheck);
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    static BSLightingShaderMaterialBase * CreateOnScrapHeap(unsigned int auiFeature);
    NiTexture * QDiffuseTexture() const { return spDiffuseTexture; }
    NiTexture * QNormalTexture() const { return spNormalTexture; }
    NiTexture * QRimLightingTexture() const { return spRimSoftLightingTexture; }
    NiTexture * QSoftLightingTexture() const { return spRimSoftLightingTexture; }
    NiTexture * QSmoothnessSpecMaskTexture() const { return spSmoothnessSpecMaskTexture; }
    NiTexture * QLookupTexture() const { return spLookupTexture; }
protected:
    void LoadBaseTextures(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    void LoadBaseTextures(const BSTextureSet * apTextureSet);
    void PrefetchBaseTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    bool IsBaseCopy(const BSLightingShaderMaterialBase * apMaterial) const;
private:
    virtual bool DoIsCopy(const BSShaderMaterial * apMaterial) const;
#ifdef BETAVERSION
public:
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
    virtual void Print() const;
private:
#endif
public:
    static BSLightingShaderMaterialBase * pLightingDefault;
    NiColor kSpecularColor;  // 0x38
    NiPointer<NiTexture> spDiffuseTexture;  // 0x48
    NiPointer<NiTexture> spNormalTexture;  // 0x50
    NiPointer<NiTexture> spRimSoftLightingTexture;  // 0x58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;  // 0x60
    NiPointer<NiTexture> spLookupTexture;  // 0x68
    BSGraphics::TextureAddressMode eTextureClampMode;  // 0x70
    NiPointer<BSTextureSet> spTextureSet;  // 0x78
    float fMaterialAlpha;  // 0x80
    float fRefractionPower;  // 0x84
    float fSmoothness;  // 0x88
    float fSpecularColorScale;  // 0x8c
    float fFresnelPower;  // 0x90
    float fWetnessControl_SpecScale;  // 0x94
    float fWetnessControl_SpecPowerScale;  // 0x98
    float fWetnessControl_SpecMin;  // 0x9c
    float fWetnessControl_EnvMapScale;  // 0xa0
    float fWetnessControl_FresnelPower;  // 0xa4
    float fWetnessControl_Metalness;  // 0xa8
    float fSubSurfaceLightRolloff;  // 0xac
    float fRimLightPower;  // 0xb0
    float fBackLightPower;  // 0xb4
    float fLookupScale;  // 0xb8
    BSNonReentrantSpinLock LoadTextureSetLock;  // 0xbc
#ifdef BETAVERSION
public:
    void ConcatPrintData(char *apBuffer, unsigned int auiSize) const;
#endif
};

class BSLightingShaderMaterial : public BSLightingShaderMaterialBase {
public:
    virtual BSShaderMaterial * Create() const;
    virtual unsigned int GetFeature() const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static void CreateDefault();
    static void DestroyDefault();
};

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialEnvmap();
    virtual ~BSLightingShaderMaterialEnvmap();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    virtual const BSLightingShaderMaterialEnvmap * IsLightingShaderMaterialEnvmap() const { return this; }
    NiTexture * QEnvTexture() const { return spEnvTexture; }
    NiTexture * QEnvMaskTexture() const { return spEnvMaskTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
    virtual void DoReceiveValuesFromRootMaterial(const BSShaderData & arRootData);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spEnvTexture;  // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;  // 0xc8
    float fEnvmapScale;  // 0xd0
    bool bUseScreenSpaceReflections;  // 0xd4
    bool bWetnessControl_UseScreenSpaceReflections;  // 0xd5
};

class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialEye();
    virtual ~BSLightingShaderMaterialEye();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    NiTexture * QEnvTexture() const { return spEnvTexture; }
    NiTexture * QEnvMaskTexture() const { return spEnvMaskTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spEnvTexture;  // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;  // 0xc8
    NiPoint3 kEyeCenter[2];  // 0xd0
    float fEnvmapScale;  // 0xe8
};

class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialGlowmap();
    virtual ~BSLightingShaderMaterialGlowmap();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    NiTexture * QGlowTexture() const { return spGlowTexture; }
private:
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spGlowTexture;  // 0xc0
};

class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialParallax();
    virtual ~BSLightingShaderMaterialParallax();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    NiTexture * QHeightTexture() const { return spHeightTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spHeightTexture;  // 0xc0
};

class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialParallaxOcc();
    virtual ~BSLightingShaderMaterialParallaxOcc();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    NiTexture * QHeightTexture() const { return spHeightTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spHeightTexture;  // 0xc0
    float fParallaxOccMaxPasses;  // 0xc8
    float fParallaxOccScale;  // 0xcc
};

class BSLightingShaderMaterialDismemberment : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialDismemberment();
    virtual ~BSLightingShaderMaterialDismemberment();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    NiTexture * QDisplacementTexture() const { return spDisplacementTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spDisplacementTexture;  // 0xc0
};

class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialFace();
    virtual ~BSLightingShaderMaterialFace();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    NiTexture * QWrinkleTexture() const { return spWrinklesTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spWrinklesTexture;  // 0xc0
};

class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialSkinTint();
    virtual ~BSLightingShaderMaterialSkinTint();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
#endif
    NiColorA kTintColor;  // 0xc0
};

class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialHairTint();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
#endif
    NiColor kTintColor;  // 0xc0
};

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialLandscape();
    virtual ~BSLightingShaderMaterialLandscape();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
#endif
    static void InitINISettings();
    NiTexture * QLandscapeDiffuseTexture(unsigned int uiIndex) const { return spLandscapeDiffuseTexture[uiIndex]; }
    NiTexture * QLandscapeNormalTexture(unsigned int uiIndex) const { return spLandscapeNormalTexture[uiIndex]; }
    NiTexture * QLandscapeSmoothSpecTexture(unsigned int uiIndex) const { return spLandscapeSmoothSpecTexture[uiIndex]; }
    NiTexture * QLandscapeLODBlendTexture() const { return spLandscapeLODBlendTexture; }
    NiTexture * QLandscapeNoiseTexture() const { return spLandscapeNoiseTexture; }
    NiTexture * QLandscapeDetailNormalTexture() const { return spLandscapeDetailNormalTexture; }
    static const unsigned int NUM_LANDSCAPE_TEXTURES;
    static bool bCachedDefaultLandscape_WetnessControl_UseScreenSpaceReflections;
    static float fCachedDefaultLandscape_WetnessControl_SpecScale;
    static float fCachedDefaultLandscape_WetnessControl_SpecPowerScale;
    static float fCachedDefaultLandscape_WetnessControl_SpecMin;
    static float fCachedDefaultLandscape_WetnessControl_EnvMapScale;
    static float fCachedDefaultLandscape_WetnessControl_FresnelPower;
    static float fCachedDefaultLandscape_WetnessControl_Metalness;
    bool bLandscape_WetnessControl_UseScreenSpaceReflections[3];  // 0xc0
    float fLandscape_WetnessControl_SpecScale[3];  // 0xc4
    float fLandscape_WetnessControl_SpecPowerScale[3];  // 0xd0
    float fLandscape_WetnessControl_SpecMin[3];  // 0xdc
    float fLandscape_WetnessControl_EnvMapScale[3];  // 0xe8
    float fLandscape_WetnessControl_FresnelPower[3];  // 0xf4
    float fLandscape_WetnessControl_Metalness[3];  // 0x100
    unsigned int uiNumLandscapeTextures;  // 0x10c
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];  // 0x110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];  // 0x128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];  // 0x140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;  // 0x158
    NiPointer<NiTexture> spLandscapeNoiseTexture;  // 0x160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;  // 0x168
    NiColorA kLandBlendParams;  // 0x170
    float fTerrainTexOffsetX;  // 0x180
    float fTerrainTexOffsetY;  // 0x184
    float fTerrainTexFade;  // 0x188
};

class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialLODLandscape();
    virtual ~BSLightingShaderMaterialLODLandscape();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
#endif
    NiTexture * QParentDiffuseTexture() const { return spParentDiffuseTexture; }
    NiTexture * QParentNormalTexture() const { return spParentNormalTexture; }
    NiTexture * QLandscapeNoiseTexture() const { return spLandscapeNoiseTexture; }
    NiTexture * QLandscapeDetailNormalTexture() const { return spLandscapeDetailNormalTexture; }
    NiPointer<NiTexture> spParentDiffuseTexture;  // 0xc0
    NiPointer<NiTexture> spParentNormalTexture;  // 0xc8
    NiPointer<NiTexture> spLandscapeNoiseTexture;  // 0xd0
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;  // 0xd8
    float fTerrainTexOffsetX;  // 0xe0
    float fTerrainTexOffsetY;  // 0xe4
    float fTerrainTexFade;  // 0xe8
};

class BSLightingShaderMaterialSnow : public BSLightingShaderMaterialBase {
public:
#ifdef BETAVERSION
    enum LIGHTING_SHADER_MATERIAL_DIFFERENCES_SNOW {
        MD_LS_SNOW = 25,
        MD_LS_SPARKLE_R,
        MD_LS_SPARKLE_G,
        MD_LS_SPARKLE_B,
        MD_LS_SNOW_END,
    };
#endif
    BSLightingShaderMaterialSnow();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
#endif
    NiColorA kSparkleParams;  // 0xc0
};

class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase {
public:
    BSLightingShaderMaterialMultiLayerParallax();
    virtual ~BSLightingShaderMaterialMultiLayerParallax();
    virtual BSShaderMaterial * Create() const;
    virtual void CopyMembers(const BSShaderMaterial * apSource);
    virtual unsigned int ComputeCRC32(unsigned int auiUnique, bool aCombining) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture ** apTextures, unsigned int auiArraySize) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream & kStream);
    virtual void LoadBinary(NiStream & kStream);
    NiTexture * QLayerTexture() const { return spLayerTexture; }
    NiTexture * QEnvTexture() const { return spEnvTexture; }
    NiTexture * QEnvMaskTexture() const { return spEnvMaskTexture; }
private:
    virtual void OnPrefetchTextures(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apOutHandles, const BSTextureSet * apTextureSet) const;
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > * apInHandles);
    virtual void OnLoadTextureSet(const BSTextureSet * apTextureSet);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual unsigned __int64 Compare(const BSShaderMaterial &) const;
    virtual bool DiffToString(const BSShaderMaterial &, unsigned __int64, char *, unsigned int) const;
private:
#endif
public:
    NiPointer<NiTexture> spLayerTexture;  // 0xc0
    NiPointer<NiTexture> spEnvTexture;  // 0xc8
    NiPointer<NiTexture> spEnvMaskTexture;  // 0xd0
    float fParallaxLayerThickness;  // 0xd8
    float fParallaxRefractionScale;  // 0xdc
    float fParallaxInnerLayerUScale;  // 0xe0
    float fParallaxInnerLayerVScale;  // 0xe4
    float fEnvmapScale;  // 0xe8
};
