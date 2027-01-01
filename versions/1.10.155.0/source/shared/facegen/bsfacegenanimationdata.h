#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsspinlock.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/faceemotionalidles.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesnpcdef.h"
#ifdef BETAVERSION
#include "sdk/facefx/fxsdk/inc/fxphonemeenum.h"
#include "shared/facegen/bsfacegendef.h"
#endif
#ifdef BETAVERSION
class Actor;
class IDebugText;
#endif

class BSFaceGenAnimationData;
class LipSynchAnim;
class NiRTTI;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace LipSynchAnimDB { struct DBTraits; }

class BSFaceGenAnimationData : public NiExtraData {
public:
    enum LIP_SYNC_STATE {
        LIP_SYNC_STATE_NONE,
        LIP_SYNC_STATE_PLAYING,
        LIP_SYNC_STATE_ENDING,
        LIP_SYNC_STATE_NO_LIP,
    };
    enum BlinkState {
        PreBlink,
        BlinkDown,
        BlinkUp,
        NoBlink_LookingDown,
        BlinkDead,
        PreDead,
        BLINK_STATE_COUNT,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
protected:
    bool UpdateMorphsFromLip(float afDeltaTime);
    void ReleaseLipHandleIfFinished();
    void UpdateBlinking(float afDeltaTime);
    void BlinkEyes(float afAmount);
    void ResetSpeechCurrentMorphs(float, bool, bool, bool, bool);
    void ResetAnimCurrentMorphs(float, bool, bool, bool);
public:
    BSFaceGenAnimationData();
    virtual ~BSFaceGenAnimationData();
    static const BSFixedString & Tag();
    static void InitSDM();
    static void KillSDM();
    static float GetSpeechDelay();
    float GetMorphValue(unsigned int auiMorph) const { return auiMorph < 54 ? CurrentMorphData[auiMorph] : -1.0f; }
    void SetMorphValue(unsigned int auiMorph, float afValue) {
        if (auiMorph < 54 && afValue >= 0.0f && afValue <= 1.0f)
            CurrentSpeechMorphData[auiMorph] = afValue;
    }
    void SetMorphValues(const float *afSourceValues) {
        memcpy_s(CurrentSpeechMorphData, sizeof(CurrentSpeechMorphData), afSourceValues, sizeof(CurrentSpeechMorphData));
    }
    void ResetCurrentMorphs(float afTime);
    void ResetCurrentMorphsForDeath(float afTime);
    bool GetChangedLastUpdate() const { return bChangedLastUpdate; }
    bool GetMustUpdate() const { return bMustUpdate; }
    void SetMustUpdate(bool abMustUpdate) { bMustUpdate = abMustUpdate; }
    bool GetDead() const { return bDead; }
    void SetDead(bool abDead, bool abInstant);
    SEX GetSex() const;
    void SetSex(SEX aeSex) { eSex = aeSex; }
    BSFaceGenAnimationData::LIP_SYNC_STATE QLipSyncState() const { return ucLipSynchState; }
    bool TransitionToExpression(const BSFixedString & arExpression);
    const BSFixedString & GetEmotionalExpression() const;
    unsigned int GetNumMorphs() const { return 0x36; }
    void SetLidsToFollowEyes(float afEyeUpDown);
    bool Update(float afTime, bool abProceduralBlinking);
    void CopyDataForCharGen(BSFaceGenAnimationData * apOldData);
    void SetLipSynchAnimResource(BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > & hanim);
    void SetSoundHandle(const BSSoundHandle aSoundHandle) { hCurrentSound = aSoundHandle; }
    const char * GetBlinkStateString();
    bool GetBlinkStatePreBlink() const { return eBlinkState == PreBlink; }
    float QBlinkTime() const { return fBlinkTime; }
    void ForceBlink() { fBlinkTime = 0; }
#ifdef BETAVERSION
    void DisableEmotionalStates() { bFaceEmotionalStateEnabled = false; }
    void EnableEmotionalStates() { bFaceEmotionalStateEnabled = true; }
    void ForceSpeechCopy() { bSpeechIsForced = true; }
#endif
    float QLidsFollowingEyes() { return fLidsFollowingEyes; }
    float GetSpeechMorphValue(unsigned int auiMorph) const { return auiMorph < 54 ? CurrentSpeechMorphData[auiMorph] : -1.0f; }
    float GetEmotionalMorphValue(unsigned int auiMorph) const { return auiMorph < 54 ? CurrentEmotionalStateData[auiMorph] : -1.0f; }
    static const NiRTTI ms_RTTI;
protected:
    float CurrentMorphData[54];  // 0x18
    float CurrentSpeechMorphData[54];  // 0xf0
    float CurrentEmotionalStateData[54];  // 0x1c8
    float fCurrentSpeechTime;  // 0x2a0
    FaceEmotionalIdles::InstanceData EmotionalIdleHandle;  // 0x2a4
    BSFaceGenAnimationData::BlinkState eBlinkState;  // 0x2a8
    float fBlinkTime;  // 0x2ac
    float fLidsFollowingEyes;  // 0x2b0
    BSSpinLock AnimLock;  // 0x2b4
    BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipSynchAnim;  // 0x2c0
    BSSoundHandle hCurrentSound;  // 0x2c8
    BSFixedString sExpression;  // 0x2d0
    bool bChangedLastUpdate;  // 0x2d8
    bool bMustUpdate;  // 0x2d9
    bool bDoNotUpdateNextTime;  // 0x2da
    bool bDead;  // 0x2db
    SEX eSex;  // 0x2dc
    BSFaceGenAnimationData::LIP_SYNC_STATE ucLipSynchState;  // 0x2e0
#ifdef BETAVERSION
    bool bFaceEmotionalStateEnabled;  // 0x2e4
    bool bSpeechIsForced;  // 0x2e5
#endif
#ifdef BETAVERSION   // only for the debug pages
public:
    float GetModifierValue(BS_FACEGEN_MODIFIER aeModifier) const;
    float GetPhonemeValue(OC3Ent::Face::FxPhoneme aePhoneme) const;
#endif
#ifdef BETAVERSION
public:
    void DisplayFaceAnimDebugText(IDebugText &arDebugText, Actor *apActor);
#endif
};
