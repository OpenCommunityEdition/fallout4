#pragma once
#include "shared/tesforms/objects/tesobjectacti.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSVoiceType;
class TESBoundObject;
class TESFile;
class TESObjectREFR;

class BGSTalkingActivator : public TESObjectACTI {
public:
    virtual bool GetReflectedByAutoWater() { return false; }
    BGSTalkingActivator();
    virtual ~BGSTalkingActivator();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual bool GetDangerous() const { return false; }
    void SetVoiceType(BGSVoiceType *apVoiceType) { pVoiceType = apVoiceType; }
    virtual void SetObjectVoiceType(BGSVoiceType *apVoiceType) { pVoiceType = apVoiceType; }
    virtual BGSVoiceType *GetObjectVoiceType() const { return pVoiceType; }
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    void SetTempRef(TESObjectREFR *pref);
    Actor *GetTempRef();
    Actor *AddActorExtra(TESObjectREFR *);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static const unsigned int uiTypeID = TACT_ID;
protected:
    TESObjectREFR *pTempRef;
    BGSVoiceType *pVoiceType;
};
