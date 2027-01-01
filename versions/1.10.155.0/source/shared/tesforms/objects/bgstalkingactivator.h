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
    virtual bool GetReflectedByAutoWater();
    BGSTalkingActivator();
    virtual ~BGSTalkingActivator();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual bool GetDangerous() const;
    void SetVoiceType(BGSVoiceType * apVoiceType);
    virtual void SetObjectVoiceType(BGSVoiceType * apVoiceType);
    virtual BGSVoiceType * GetObjectVoiceType() const;
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    void SetTempRef(TESObjectREFR * pref);
    Actor * GetTempRef();
    Actor * AddActorExtra(TESObjectREFR *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    static const unsigned int uiTypeID;
protected:
    TESObjectREFR * pTempRef;  // 0x148
    BGSVoiceType * pVoiceType;  // 0x150
};
