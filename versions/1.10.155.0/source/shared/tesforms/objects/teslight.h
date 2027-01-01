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
    int time;
    unsigned int radius;
    unsigned int color;
    unsigned int flags;
    float fFallOffExponent;
    float fFOV;
    float fNearDistance;
    float fFlickerPeriodRecip;
    float fFlickerIntensityAmplitude;
    float fFlickerMovementAmplitude;
    float fAttenConstant;
    float fAttenScalar;
    float fAttenExponent;
    float GodrayNearClipDistance;
};

class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon, public BGSMessageIcon,
        public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm, public BGSEquipType, public BGSPropertySheet,
        public BGSOpenCloseForm, public BGSKeywordForm {
public:
    struct InstanceData : public TBO_InstanceData {
    };
    TESObjectLIGH();
    virtual ~TESObjectLIGH();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
    virtual void UnClone3D(TESObjectREFR *pRequester);
    void SetSound(BGSSoundDescriptorForm *apSound) { pSound = apSound; }
    BGSSoundDescriptorForm *GetSound() const { return pSound; }
    float GetWeight();
    void SetWeight(float);
    int GetValue();
    void SetValue(int);
    int GetTime() { return data.time; }
    void SetTime(int);
    unsigned int GetRadius() { return data.radius; }
    void SetRadius(unsigned int);
    float GetAttenuationConstant() const { return data.fAttenConstant; }
    void SetAttenuationConstant(float);
    float GetAttenuationScalar() const { return data.fAttenScalar; }
    void SetAttenuationScalar(float);
    float GetAttenuationExponent() const { return data.fAttenExponent; }
    void SetAttenuationExponent(float);
    float GetNearDistance() { return data.fNearDistance; }
    void SetNearDistance(float);
    float QFlickerPeriod() const;
    void SetFlickerPeriod(float);
    float QFlickerIntensityAmplitude() const;
    void SetFlickerIntensityAmplitude(float);
    float QFlickerMovementAmplitude() const;
    void SetFlickerMovementAmplitude(float);
    unsigned int GetColor() { return data.color; }
    void SetColor(int aiRed, int aiGreen, int aiBlue) { data.color = RGB(aiRed, aiGreen, aiBlue); }
    void SetColor(unsigned int);
    float GetFade() { return fFade; }
    void SetFade(float);
    float GetFallOffExponent() { return data.fFallOffExponent; }
    void SetFallOffExponent(float);
    float GetFOV() { return data.fFOV; }
    void SetFOV(float);
    bool GetDynamic() const { return data.flags & LF_DYNAMIC; }
    void SetDynamic(bool abVal) {
        if (abVal)
            data.flags |= LF_DYNAMIC;
        else
            data.flags &= ~LF_DYNAMIC;
    }
    bool GetCanCarry() const { return (data.flags & LF_CAN_CARRY) != 0; }
    void SetCanCarry(bool);
    bool GetNegative() const;
    void SetNegative(bool);
    bool GetDeepCopy() const;
    void SetDeepCopy(bool);
    bool GetOffByDefault() const { return (data.flags & LF_OFF_BY_DEFAULT) != 0; }
    void SetOffByDefault(bool abVal) {
        if (abVal)
            data.flags |= LF_OFF_BY_DEFAULT;
        else
            data.flags &= ~LF_OFF_BY_DEFAULT;
    }
    bool GetShowRadius() const;
    void SetShowRadius(bool);
    bool GetFlicker() const { return (data.flags & LF_FLICKER) != 0; }
    void SetFlicker(bool);
    bool GetFlickerSlow() const { return (data.flags & LF_FLICKER_SLOW) != 0; }
    void SetFlickerSlow(bool);
    bool GetPulse() const { return (data.flags & LF_PULSE) != 0; }
    void SetPulse(bool);
    bool GetPulseSlow() const { return (data.flags & LF_PULSE_SLOW) != 0; }
    void SetPulseSlow(bool);
    bool GetSpotShadow() const { return (data.flags & LF_SPOT_SHADOW) != 0; }
    void SetSpotShadow(bool);
    bool GetHemiShadow() const { return (data.flags & LF_HEMI_SHADOW) != 0; }
    void SetHemiShadow(bool);
    bool GetOmniShadow() const { return (data.flags & LF_OMNI_SHADOW) != 0; }
    void SetOmniShadow(bool);
    bool GetPortalStrict() const { return (data.flags & LF_PORTAL_STRICT) != 0; }
    void SetPortalStrict(bool);
    bool GetSpotNonShadow() const { return (data.flags & LF_SPOT) != 0; }
    void SetSpotNonShadow(bool);
    bool GetBoxNonShadow() const;
    void SetBoxNonShadow(bool);
    bool GetSpecular() const { return !((data.flags & LF_NO_SPECULAR) != 0); }
    void SetSpecular(bool);
    bool GetAttenuationOnly() const { return (data.flags & LF_ATTEN_ONLY) != 0; }
    void SetAttenuationOnly(bool);
    bool GetIgnoreRoughness() const { return (data.flags & LF_NO_ROUGHNESS) != 0; }
    void SetIgnoreRoughness(bool);
    bool GetIgnoreRim() const { return (data.flags & LF_NO_RIM) != 0; }
    void SetIgnoreRim(bool);
    bool GetAmbientOnly() const { return (data.flags & LF_AMBIENT_ONLY) != 0; }
    void SetAmbientOnly(bool);
    float QGodRayNearClipDistance() const { return data.GodrayNearClipDistance; }
    void SetGodRayNearClipDistance(float);
    BGSLensFlare *GetLensFlare() const { return pLensFlare; }
    void SetLensFlare(BGSLensFlare *);
    BGSGodRays *QGodRays() const { return pGodRays; }
    void SetGodRays(BGSGodRays *);
    bool GetShadow() const;
    bool GetNoFlicker() const {
        return !((data.flags & LF_FLICKER) ? true : false) && !((data.flags & LF_FLICKER_SLOW) ? true : false) && !((data.flags & LF_PULSE) ? true : false) &&
               !((data.flags & LF_PULSE_SLOW) ? true : false);
    }
    void SetNoFlicker();
    const char *GetFlickerEffectText();
    NiColor *GetEmittanceColor() { return &EmittanceColor; }
    static void SwitchLight(TESObjectREFR &arLight, bool abOff);
    virtual void HandleOpenStart(TESObjectREFR *, TESObjectREFR *, bool);
    virtual void HandleCloseStart(TESObjectREFR *, TESObjectREFR *, bool);
    NiLight *GenDynamic(TESObjectREFR *apRequester, NiAVObject *apModel, bool abForceDynamic, bool abUseLightRadius,
                        bool abAffectRequesterOnly, NiPointer<BSLight> *apBSLightOut, float afShadowDepthBias, bool abForceShadowsOff);
    static NiNode *GetLightAttachNode(NiAVObject *apModel);
    static void StopParticlesRecursive(NiNode *pNode);
    void FixGravity(const NiPoint3 &);
    void Update(const NiPointer<NiLight> &arLightData, TESObjectREFR *apRequester, float afDeltaTime);
    void Update(const REFR_LIGHT &arLightData, TESObjectREFR *apRequester, float afDeltaTime);
    const BSFixedString &QGoboTexture() const { return kGoboTexture.GetTextureNameFS(); }
    virtual bool Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount);
    void InitializeGlowLight(Actor *);
    virtual NiAVObject *LoadGraphics(TESObjectREFR *apRef);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *) const;
    virtual void SetEquipSlot(BGSEquipSlot *);
    virtual float GetDesirability(TBO_InstanceData *, const TESForm *) const;
protected:
    OBJ_LIGH *GetData();
    void FixGravityRecursive(NiNode *, const NiPoint3 &);
private:
    static bool GetLightDistance(NiAVObject *pObject, const NiPoint3 &rLightPoint, float &rfRadius);
public:
    static const unsigned int uiTypeID = LIGH_ID;
private:
    OBJ_LIGH data;
    float fFade;
    BGSSoundDescriptorForm *pSound;
    TESTexture kGoboTexture;
    NiColor EmittanceColor;
    BGSLensFlare *pLensFlare;
    BGSGodRays *pGodRays;
};
