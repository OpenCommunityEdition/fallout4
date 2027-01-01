#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/testexture.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class BGSEquipSlot;
class BGSGodRays;
class BGSLensFlare;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSLight;
class NiAVObject;
class NiLight;
class NiNode;
class NiPoint3;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
struct OBJ_LIGH;
struct REFR_LIGHT;
template <class T> class NiPointer;

enum TES_LIGHT_FLAGS {
    LF_DYNAMIC = 1,
    LF_CAN_CARRY,
    LF_NEGATIVE = 4,
    LF_FLICKER = 8,
    LF_DEEP_COPY = 16,
    LF_OFF_BY_DEFAULT = 32,
    LF_FLICKER_SLOW = 64,
    LF_PULSE = 128,
    LF_PULSE_SLOW = 256,
    LF_UNUSED_1 = 512,
    LF_SPOT_SHADOW = 0x400,
    LF_HEMI_SHADOW = 0x800,
    LF_OMNI_SHADOW = 0x1000,
    LF_PORTAL_STRICT = 0x2000,
    LF_SPOT = 0x4000,
    LF_NO_SPECULAR = 0x8000,
    LF_ATTEN_ONLY = 0x10000,
    LF_BOX = 0x20000,
    LF_NO_ROUGHNESS = 0x40000,
    LF_NO_RIM = 0x80000,
    LF_AMBIENT_ONLY = 0x100000,
    LF_UNUSED_2 = 0x200000,
    LF_RADIUS = -2147483648,
};

struct OBJ_LIGH {
    int time;  // 0x0
    unsigned int radius;  // 0x4
    unsigned int color;  // 0x8
    unsigned int flags;  // 0xc
    float fFallOffExponent;  // 0x10
    float fFOV;  // 0x14
    float fNearDistance;  // 0x18
    float fFlickerPeriodRecip;  // 0x1c
    float fFlickerIntensityAmplitude;  // 0x20
    float fFlickerMovementAmplitude;  // 0x24
    float fAttenConstant;  // 0x28
    float fAttenScalar;  // 0x2c
    float fAttenExponent;  // 0x30
    float GodrayNearClipDistance;  // 0x34
};

class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon, public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm, public BGSEquipType, public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    struct InstanceData : public TBO_InstanceData {
    };
    TESObjectLIGH();
    virtual ~TESObjectLIGH();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d);
    virtual void UnClone3D(TESObjectREFR * pRequester);
    void SetSound(BGSSoundDescriptorForm * apSound);
    BGSSoundDescriptorForm * GetSound() const;
    float GetWeight();
    void SetWeight(float);
    int GetValue();
    void SetValue(int);
    int GetTime();
    void SetTime(int);
    unsigned int GetRadius();
    void SetRadius(unsigned int);
    float GetAttenuationConstant() const;
    void SetAttenuationConstant(float);
    float GetAttenuationScalar() const;
    void SetAttenuationScalar(float);
    float GetAttenuationExponent() const;
    void SetAttenuationExponent(float);
    float GetNearDistance();
    void SetNearDistance(float);
    float QFlickerPeriod() const;
    void SetFlickerPeriod(float);
    float QFlickerIntensityAmplitude() const;
    void SetFlickerIntensityAmplitude(float);
    float QFlickerMovementAmplitude() const;
    void SetFlickerMovementAmplitude(float);
    unsigned int GetColor();
    void SetColor(int aiRed, int aiGreen, int aiBlue);
    void SetColor(unsigned int);
    float GetFade();
    void SetFade(float);
    float GetFallOffExponent();
    void SetFallOffExponent(float);
    float GetFOV();
    void SetFOV(float);
    bool GetDynamic() const;
    void SetDynamic(bool abVal);
    bool GetCanCarry() const;
    void SetCanCarry(bool);
    bool GetNegative() const;
    void SetNegative(bool);
    bool GetDeepCopy() const;
    void SetDeepCopy(bool);
    bool GetOffByDefault() const;
    void SetOffByDefault(bool abVal);
    bool GetShowRadius() const;
    void SetShowRadius(bool);
    bool GetFlicker() const;
    void SetFlicker(bool);
    bool GetFlickerSlow() const;
    void SetFlickerSlow(bool);
    bool GetPulse() const;
    void SetPulse(bool);
    bool GetPulseSlow() const;
    void SetPulseSlow(bool);
    bool GetSpotShadow() const;
    void SetSpotShadow(bool);
    bool GetHemiShadow() const;
    void SetHemiShadow(bool);
    bool GetOmniShadow() const;
    void SetOmniShadow(bool);
    bool GetPortalStrict() const;
    void SetPortalStrict(bool);
    bool GetSpotNonShadow() const;
    void SetSpotNonShadow(bool);
    bool GetBoxNonShadow() const;
    void SetBoxNonShadow(bool);
    bool GetSpecular() const;
    void SetSpecular(bool);
    bool GetAttenuationOnly() const;
    void SetAttenuationOnly(bool);
    bool GetIgnoreRoughness() const;
    void SetIgnoreRoughness(bool);
    bool GetIgnoreRim() const;
    void SetIgnoreRim(bool);
    bool GetAmbientOnly() const;
    void SetAmbientOnly(bool);
    float QGodRayNearClipDistance() const;
    void SetGodRayNearClipDistance(float);
    BGSLensFlare * GetLensFlare() const;
    void SetLensFlare(BGSLensFlare *);
    BGSGodRays * QGodRays() const;
    void SetGodRays(BGSGodRays *);
    bool GetShadow() const;
    bool GetNoFlicker() const;
    void SetNoFlicker();
    const char * GetFlickerEffectText();
    NiColor * GetEmittanceColor();
    static void SwitchLight(TESObjectREFR & arLight, bool abOff);
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    NiLight * GenDynamic(TESObjectREFR * apRequester, NiAVObject * apModel, bool abForceDynamic, bool abUseLightRadius, bool abAffectRequesterOnly, NiPointer<BSLight> * apBSLightOut, float afShadowDepthBias, bool abForceShadowsOff);
    static NiNode * GetLightAttachNode(NiAVObject * apModel);
    static void StopParticlesRecursive(NiNode * pNode);
    void FixGravity(const NiPoint3 &);
    void Update(const NiPointer<NiLight> & arLightData, TESObjectREFR * apRequester, float afDeltaTime);
    void Update(const REFR_LIGHT & arLightData, TESObjectREFR * apRequester, float afDeltaTime);
    const BSFixedString & QGoboTexture() const;
    virtual bool Activate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef, TESBoundObject * apObjecttoGet, int aiCount);
    void InitializeGlowLight(Actor *);
    virtual NiAVObject * LoadGraphics(TESObjectREFR * apRef);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual BGSEquipSlot * GetEquipSlot(const TBO_InstanceData *) const;
    virtual void SetEquipSlot(BGSEquipSlot *);
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
protected:
    OBJ_LIGH * GetData();
    void FixGravityRecursive(NiNode *, const NiPoint3 &);
private:
    static bool GetLightDistance(NiAVObject * pObject, const NiPoint3 & rLightPoint, float & rfRadius);
public:
    static const unsigned int uiTypeID;
private:
    OBJ_LIGH data;  // 0x148
    float fFade;  // 0x180
    BGSSoundDescriptorForm * pSound;  // 0x188
    TESTexture kGoboTexture;  // 0x190
    NiColor EmittanceColor;  // 0x1a0
    BGSLensFlare * pLensFlare;  // 0x1b0
    BGSGodRays * pGodRays;  // 0x1b8
};
