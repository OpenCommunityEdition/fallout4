#pragma once
#include "bscore/bsstring.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/tesmagictargetform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/objects/bgsnavmeshableobject.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class BGSLoadFormBuffer;
class BGSLocalizedString;
class BGSSaveFormBuffer;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class TBO_InstanceData;
class TESBoundObject;
class TESCondition;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESWaterForm;
namespace BSStreamer { class ScrapStreamer; }
namespace TESObjectACTIDefs { struct RadioReceiverData; }

namespace TESObjectACTIDefs {

struct RadioReceiverData {
    RadioReceiverData(float afFreq, float afVolume, BGSSoundOutput *apOutputOverride, bool abActive, bool aNoStatic)
        : pOutputOverride(apOutputOverride), fFrequency(afFreq), fVolume(afVolume > 1.0f ? 1.0f : afVolume < 0.0f ? 0.0f : afVolume),
          bActive(abActive), NoStatic(aNoStatic) {}
    RadioReceiverData() : pOutputOverride(0), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}
    bool operator==(const TESObjectACTIDefs::RadioReceiverData &arOther) const {
        return pOutputOverride == arOther.pOutputOverride && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume &&
                bActive == arOther.bActive &&
               NoStatic == arOther.NoStatic;
    }
    bool operator!=(const TESObjectACTIDefs::RadioReceiverData &arOther) const { return !(*this == arOther); }
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    BGSSoundOutput *pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};

}  // namespace TESObjectACTIDefs

class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm,
        public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet,
        public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
public:
    enum ActiFlags {
        AF_NO_DISPLACEMENT = 1,
        AF_NO_SANDBOX,
        AF_IS_PROCEDURAL_WATER = 4,
        AF_IS_LOD_WATER = 8,
        AF_IS_A_RADIO = 16,
    };
    TESObjectACTI();
    virtual ~TESObjectACTI();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    void LoadActivatorData(TESFile *apFile);
    virtual void InitItemImpl();
    void InitActivatorData();
    void SetDangerous(bool abVal);
    void SetIgnoreInteraction(bool abVal);
    bool GetContinuousBroadcast() const;
    void SetContinuousBroadcast(bool);
    void SetNonPipboyRadio(bool);
    bool GetNonPipboyRadio();
    void SetNoVoiceFilter(bool);
    bool GetNoVoiceFilter();
    static bool IsSwitch(const TESForm *apForm);
    const TESCondition *GetConditions() const;
    TESCondition *GetConditions();
    virtual TESWaterForm *GetWaterType() const { return pWaterForm; }
    void SetWaterType(TESWaterForm *pWat) { pWaterForm = pWat; }
    static bool GetCanInteract(TESObjectREFR &arActorRef, TESObjectREFR &arActivatorRef);
    virtual unsigned int GetFullNameLength() const;
    virtual const char *GetFullName() const;
    virtual bool IsHeadingMarker() const { return (GetFormFlags() & 0x4) ? true : false; }
    virtual bool GetPlayable(const TBO_InstanceData *) const { return true; }
    virtual bool IsHeadtrackMarker() const { return (GetFormFlags() & 0x400) ? true : false; }
    virtual bool Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aicount);
    bool GetActivateOverrideText(BGSLocalizedString &arOutString) const;
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSString &arstrResultString);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *apActor, bool abOwned, TESObjectREFR *apItemActivated, float afMoralityMult) const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    BGSSoundDescriptorForm *GetLoopingSound() { return pSoundLoop; }
    void SetLoopingSound(BGSSoundDescriptorForm *apSound) { pSoundLoop = apSound; }
    BGSSoundDescriptorForm *GetActivateSound() { return pSoundActivate; }
    void SetActivateSound(BGSSoundDescriptorForm *apSound) { pSoundActivate = apSound; }
    bool CheckFlag(TESObjectACTI::ActiFlags aeFlag) const { return (aeFlag & uiFlags) != 0; }
    void SetFlag(TESObjectACTI::ActiFlags aeFlag, bool abVal) {
        if (abVal)
            uiFlags |= aeFlag;
        else
            uiFlags &= ~aeFlag;
    }
    virtual bool IsWater() const;
    bool QIsProceduralWater() const { return (uiFlags & AF_IS_PROCEDURAL_WATER) != 0; }
    void SetIsProceduralWater(bool abSet) {
        if (abSet)
            uiFlags |= AF_IS_PROCEDURAL_WATER;
        else
            uiFlags &= ~AF_IS_PROCEDURAL_WATER;
    }
    bool QIsLODWater() const { return (uiFlags & AF_IS_LOD_WATER) != 0; }
    void SetIsLODWater(bool abSet) {
        if (abSet)
            uiFlags |= AF_IS_LOD_WATER;
        else
            uiFlags &= ~AF_IS_LOD_WATER;
    }
    bool QNoDisplacement() const { return uiFlags & AF_NO_DISPLACEMENT; }
    void SetNoDisplacement(bool);
    virtual bool GetIgnoredBySandbox() const { return (uiFlags & AF_NO_SANDBOX) != 0; }
    bool QIsRadio() const { return (uiFlags & AF_IS_A_RADIO) != 0; }
    void SetIsRadio(bool);
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData &arOutData) const;
    float QRadioFrequency() const;
    float QRadioVolume() const;
    bool QRadioStartsActive() const;
    bool GetRadioDoesntPlayStatic() const;
    BGSSoundOutput *QRadioOutputOverride() const;
    static void ClearStaticData();
    static const unsigned int uiTypeID = ACTI_ID;
protected:
    BGSSoundDescriptorForm *pSoundLoop;
    BGSSoundDescriptorForm *pSoundActivate;
    TESWaterForm *pWaterForm;
    unsigned short uiFlags;
};
