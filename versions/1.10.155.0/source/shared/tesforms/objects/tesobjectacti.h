#pragma once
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
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSStreamer { class ScrapStreamer; }
namespace TESObjectACTIDefs { struct RadioReceiverData; }

namespace TESObjectACTIDefs {

struct RadioReceiverData {
    RadioReceiverData(float afFreq, float afVolume, BGSSoundOutput * apOutputOverride, bool abActive, bool aNoStatic);
    RadioReceiverData();
    bool operator==(const TESObjectACTIDefs::RadioReceiverData & arOther) const;
    bool operator!=(const TESObjectACTIDefs::RadioReceiverData & arOther) const;
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    BGSSoundOutput * pOutputOverride;  // 0x0
    float fFrequency;  // 0x8
    float fVolume;  // 0xc
    bool bActive;  // 0x10
    bool NoStatic;  // 0x11
};

}  // namespace TESObjectACTIDefs

class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm, public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet, public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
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
    virtual bool Load(TESFile * apFile);
    void LoadActivatorData(TESFile * apFile);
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
    static bool IsSwitch(const TESForm * apForm);
    const TESCondition * GetConditions() const;
    TESCondition * GetConditions();
    virtual TESWaterForm * GetWaterType() const;
    void SetWaterType(TESWaterForm * pWat);
    static bool GetCanInteract(TESObjectREFR & arActorRef, TESObjectREFR & arActivatorRef);
    virtual unsigned int GetFullNameLength() const;
    virtual const char * GetFullName() const;
    virtual bool IsHeadingMarker() const;
    virtual bool GetPlayable(const TBO_InstanceData *) const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool Activate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef, TESBoundObject * apObjecttoGet, int aicount);
    bool GetActivateOverrideText(BGSLocalizedString & arOutString) const;
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor * apActor, bool abOwned, TESObjectREFR * apItemActivated, float afMoralityMult) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    BGSSoundDescriptorForm * GetLoopingSound();
    void SetLoopingSound(BGSSoundDescriptorForm * apSound);
    BGSSoundDescriptorForm * GetActivateSound();
    void SetActivateSound(BGSSoundDescriptorForm * apSound);
    bool CheckFlag(TESObjectACTI::ActiFlags aeFlag) const;
    void SetFlag(TESObjectACTI::ActiFlags aeFlag, bool abVal);
    virtual bool IsWater() const;
    bool QIsProceduralWater() const;
    void SetIsProceduralWater(bool abSet);
    bool QIsLODWater() const;
    void SetIsLODWater(bool abSet);
    bool QNoDisplacement() const;
    void SetNoDisplacement(bool);
    virtual bool GetIgnoredBySandbox() const;
    bool QIsRadio() const;
    void SetIsRadio(bool);
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData & arOutData) const;
    float QRadioFrequency() const;
    float QRadioVolume() const;
    bool QRadioStartsActive() const;
    bool GetRadioDoesntPlayStatic() const;
    BGSSoundOutput * QRadioOutputOverride() const;
    static void ClearStaticData();
    static const unsigned int uiTypeID;
protected:
    BGSSoundDescriptorForm * pSoundLoop;  // 0x128
    BGSSoundDescriptorForm * pSoundActivate;  // 0x130
    TESWaterForm * pWaterForm;  // 0x138
    unsigned short uiFlags;  // 0x140
};
