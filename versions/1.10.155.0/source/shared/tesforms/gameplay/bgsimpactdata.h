#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/gameplay/bgsimpactdatadefs.h"
#include "shared/tesforms/gameplay/decaldata.h"

class BGSExplosion;
class BGSHazard;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class NiPoint3A;
class TESFile;

class BGSImpactData : public TESForm, public TESModel {
public:
    enum ORIENTATION {
        ORIENT_SURFACE_NORMAL,
        ORIENT_PROJ_VECTOR,
        ORIENT_PROJ_REFLECT,
        ORIENT_COUNT,
    };
    struct OLD_IMPACT_DATA_DATA {
        float fDecalMinWidth;  // 0x0
        float fEffectDuration;  // 0x4
        float fParallaxScale;  // 0x8
        BGSImpactData::ORIENTATION eOrient;  // 0xc
        unsigned char cFlags;  // 0x10
        unsigned char cParallaxPasses;  // 0x11
        float fDecalMaxWidth;  // 0x14
        float fDepth;  // 0x18
        float fDecalMinHeight;  // 0x1c
        float fDecalMaxHeight;  // 0x20
        float fShininess;  // 0x24
        float fAngleThreshold;  // 0x28
        float fPlacementRadius;  // 0x2c
        unsigned int iColor;  // 0x30
        SOUND_LEVEL eSoundLevel;  // 0x34
    };
    struct IMPACT_DATA_DATA {
        float fEffectDuration;  // 0x0
        BGSImpactData::ORIENTATION eOrient;  // 0x4
        float fAngleThreshold;  // 0x8
        float fPlacementRadius;  // 0xc
        SOUND_LEVEL eSoundLevel;  // 0x10
        unsigned char cFlags;  // 0x14
        unsigned char cResultOverride;  // 0x15
    };
    BGSImpactData();
    virtual ~BGSImpactData();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    bool GetUseTextureSetDecalData() const;
    void SetUseTextureSetDecalData(bool);
    void CopyDecalDataFromTextureSet();
    float GetDecalMinWidth() const;
    void SetDecalMinWidth(float);
    float GetDecalMaxWidth() const;
    void SetDecalMaxWidth(float);
    float GetDecalMinHeight() const;
    void SetDecalMinHeight(float);
    float GetDecalMaxHeight() const;
    void SetDecalMaxHeight(float);
    float GetDecalDepth() const;
    void SetDecalDepth(float);
    float GetDecalShininess() const;
    void SetDecalShininess(float);
    float GetDecalAngleThreshold() const;
    void SetDecalAngleThreshold(float);
    float GetPlacementRadius() const;
    void SetPlacementRadius(float);
    bool HasParallaxShadows() const;
    void SetParallaxShadows(bool);
    bool GetAlphaBlending() const;
    void SetAlphaBlending(bool);
    bool GetMultiplicativeBlending() const;
    void SetMultiplicativeBlending(bool);
    bool GetAlphaTesting() const;
    void SetAlphaTesting(bool);
    float GetDecalParallaxScale() const;
    void SetDecalParallaxScale(float);
    unsigned char GetDecalParallaxPasses() const;
    void SetDecalParallaxPasses(unsigned char);
    float GetEffectDuration() const;
    void SetEffectDuration(float);
    BGSImpactData::ORIENTATION GetImpactOrientation() const;
    void SetImpactOrientation(BGSImpactData::ORIENTATION);
    unsigned int GetDecalColor() const;
    void SetDecalColor(unsigned int);
    bool QDecalDoNotSubdivide() const;
    void SetDecalDoNotSubdivide(bool);
    BGSTextureSet * GetDecalTextureSet() const;
    void SetDecalTextureSet(BGSTextureSet * apSet);
    BGSTextureSet * GetSecondaryDecalTextureSet() const;
    void SetSecondaryDecalTextureSet(BGSTextureSet * apSet);
    BGSSoundDescriptorForm * GetSound1() const;
    void SetSound1(BGSSoundDescriptorForm * apSound);
    BGSSoundDescriptorForm * GetSound2() const;
    void SetSound2(BGSSoundDescriptorForm * apSound);
    SOUND_LEVEL GetSoundLevel() const;
    void SetSoundLevel(int);
    int GetSoundLevelValue() const;
    BGSExplosion * QExplosion() const;
    void SetExplosion(BGSExplosion * apExplosion);
    BGSHazard * QHazard() const;
    void SetHazard(BGSHazard * apHazard);
    ImpactResult QResultOverride() const;
    void SetResultOverride(ImpactResult);
    float GetMaxFootstepParticleDist() const;
    bool HasMaxFootstepParticleDist() const;
    static void CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A & arProjectileMovement, const NiPoint3A & arSurfaceNormal, bool abBackface, NiPoint3A & arOrientationVec);
protected:
    BGSImpactData::IMPACT_DATA_DATA Data;  // 0x50
    BGSTextureSet * pDecalTextureSet;  // 0x68
    BGSTextureSet * pDecalTextureSet2;  // 0x70
    BGSSoundDescriptorForm * pSound1;  // 0x78
    BGSSoundDescriptorForm * pSound2;  // 0x80
    BGSExplosion * pExplosion;  // 0x88
    BGSHazard * pHazard;  // 0x90
    DecalData DData;  // 0x98
    float MaxFootstepParticleDist;  // 0xbc
};
