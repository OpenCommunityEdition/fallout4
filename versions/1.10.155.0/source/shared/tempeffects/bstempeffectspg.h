#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bstempeffect.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSShaderParticleGeometryData;
class BSGeometry;
class BSTempEffectSPG;
class NiRTTI;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class BSTempEffectSPG : public BSTempEffect {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSTempEffectSPG();
    virtual ~BSTempEffectSPG();
    virtual TEMP_EFFECT_TYPE GetType() const { return TEMP_EFFECT_SPG; }
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    static void FadeInSPG(BGSShaderParticleGeometryData * apData, float afFadeInTime);
    static void FadeOutSPG(BGSShaderParticleGeometryData * apData, float afFadeOutTime);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
protected:
    void StartFadeIn(float afTime) {
        fTotalFadeTime = afTime;
        fFadeTime = 0;
        bFadeIn = true;
    }
    void StartFadeOut(float afTime) {
        fTotalFadeTime = afTime;
        fFadeTime = 0;
        bFadeIn = false;
    }
    void CreateGeometry();
    void KeepVisible();
public:
    static const NiRTTI ms_RTTI;
protected:
    static BSTHashMap<BGSShaderParticleGeometryData *, BSTempEffectSPG *, BSTDefaultScatterTable> AllEffectsMap;
    BGSShaderParticleGeometryData * pSPGData;  // 0x30
    NiPointer<BSGeometry> spGeometry;  // 0x38
    float fTotalFadeTime;  // 0x40
    float fFadeTime;  // 0x44
    bool bFadeIn;  // 0x48
};
