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
        float fDecalMinWidth;
        float fEffectDuration;
        float fParallaxScale;
        BGSImpactData::ORIENTATION eOrient;
        unsigned char cFlags;
        unsigned char cParallaxPasses;
        float fDecalMaxWidth;
        float fDepth;
        float fDecalMinHeight;
        float fDecalMaxHeight;
        float fShininess;
        float fAngleThreshold;
        float fPlacementRadius;
        unsigned int iColor;
        SOUND_LEVEL eSoundLevel;
    };
    struct IMPACT_DATA_DATA {
        float fEffectDuration;
        BGSImpactData::ORIENTATION eOrient;
        float fAngleThreshold;
        float fPlacementRadius;
        SOUND_LEVEL eSoundLevel;
        unsigned char cFlags;
        unsigned char cResultOverride;
    };
    BGSImpactData();
    virtual ~BGSImpactData();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    bool GetUseTextureSetDecalData() const { return Data.cFlags & 1; }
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
    float GetDecalAngleThreshold() const { return Data.fAngleThreshold; }
    void SetDecalAngleThreshold(float);
    float GetPlacementRadius() const { return Data.fPlacementRadius; }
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
    float GetEffectDuration() const { return Data.fEffectDuration; }
    void SetEffectDuration(float);
    BGSImpactData::ORIENTATION GetImpactOrientation() const { return Data.eOrient; }
    void SetImpactOrientation(BGSImpactData::ORIENTATION);
    unsigned int GetDecalColor() const;
    void SetDecalColor(unsigned int);
    bool QDecalDoNotSubdivide() const;
    void SetDecalDoNotSubdivide(bool);
    BGSTextureSet *GetDecalTextureSet() const { return pDecalTextureSet; }
    void SetDecalTextureSet(BGSTextureSet *apSet) { pDecalTextureSet = apSet; }
    BGSTextureSet *GetSecondaryDecalTextureSet() const { return pDecalTextureSet2; }
    void SetSecondaryDecalTextureSet(BGSTextureSet *apSet) { pDecalTextureSet2 = apSet; }
    BGSSoundDescriptorForm *GetSound1() const { return pSound1; }
    void SetSound1(BGSSoundDescriptorForm *apSound) { pSound1 = apSound; }
    BGSSoundDescriptorForm *GetSound2() const { return pSound2; }
    void SetSound2(BGSSoundDescriptorForm *apSound) { pSound2 = apSound; }
    SOUND_LEVEL GetSoundLevel() const;
    void SetSoundLevel(int);
    int GetSoundLevelValue() const;
    BGSExplosion *QExplosion() const { return pExplosion; }
    void SetExplosion(BGSExplosion *apExplosion) { pExplosion = apExplosion; }
    BGSHazard *QHazard() const { return pHazard; }
    void SetHazard(BGSHazard *apHazard) { pHazard = apHazard; }
    ImpactResult QResultOverride() const { return static_cast<ImpactResult>(Data.cResultOverride); }
    void SetResultOverride(ImpactResult);
    float GetMaxFootstepParticleDist() const;
    bool HasMaxFootstepParticleDist() const;
    static void CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A &arProjectileMovement, const NiPoint3A &arSurfaceNormal, bool abBackface, NiPoint3A &arOrientationVec);
protected:
    BGSImpactData::IMPACT_DATA_DATA Data;
    BGSTextureSet *pDecalTextureSet;
    BGSTextureSet *pDecalTextureSet2;
    BGSSoundDescriptorForm *pSound1;
    BGSSoundDescriptorForm *pSound2;
    BGSExplosion *pExplosion;
    BGSHazard *pHazard;
    DecalData DData;
    float MaxFootstepParticleDist;
};
