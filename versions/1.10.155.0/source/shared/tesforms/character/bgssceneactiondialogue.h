#pragma once
#include "bsdevices/bsinputenablemanager.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"

class Actor;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSceneActionDialogue;
class BGSSoundOutput;
class BSInputEnableLayer;
class BSTArrayHeapAllocator;
class TESFile;
class TESTopic;
struct FOVDATA;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct FOVDATA {
    FOVDATA() : fFOV(0.0f), fChangeRate(0.0f) {}
    float fFOV;
    float fChangeRate;
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
    BGSSceneActionDialogue()
        : pTopic(0), fMaxLoopTime(10.0f), fMinLoopTime(1.0f), fCurrentLoopTimer(0.0f), pAnimFaceArchType(0), pSubtypeKeyword(0), pOutputModel(0), iHeadTargetValue(0), fHeadTrackChangeTimer(0.0f) {}
    virtual ~BGSSceneActionDialogue() { PlayerDialogueFOVOverrideMap.Remove(this); }
    virtual bool Load(TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    static void KillSDM();
    virtual void Copy(BGSSceneAction *apCopy);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator> &aiCopyTo);
    BGSSoundOutput *QSoundOutputModel() const { return pOutputModel; }
    void SetSoundOutputModel(BGSSoundOutput *apModel) { pOutputModel = apModel; }
    virtual void OnDelete();
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual bool QIsLooping() const;
    void SetIsLooping(bool);
    TESTopic *QTopic() const { return pTopic; }
    float QMaxLoopTime() const { return fMaxLoopTime; }
    void SetMaxLoopTime(float);
    float QMinLoopTime() const { return fMinLoopTime; }
    void SetMinLoopTime(float);
    void SetHeadTrack(unsigned int);
    unsigned int GetHeadTrackID(unsigned int) const;
    bool QHeadtrackPlayer() const { return (iFlags & 0x20000) ? true : false; }
    void SetHeadTrackPlayer(bool);
    bool QInsidePlayerHead() const;
    void SetInsidePlayerHead(bool);
    bool QKeepHeadtrackTarget() const { return (iFlags & 0x1000) ? true : false; }
    void SetKeepHeadtrackTarget(bool);
    virtual bool QFaceHeadTrackTarget(const BGSScene *apParentScene) const;
    void SetFaceHeadTrackTarget(bool);
    bool QFaceTargetComplete() const { return (iFlags & 0x400000) ? true : false; }
    void SetFaceTargetComplete(bool);
    bool QStartedTalking() const { return (iFlags & 0x4000) ? true : false; }
    void SetStartedTalking(bool abFace) {
        if (abFace)
            iFlags |= 0x4000;
        else
            iFlags &= ~0x4000;
    }
    bool QUseSubtype() const { return (iFlags & 0x400) ? true : false; }
    void SetUseSubType(bool);
    bool QLockPlayerControls() const { return (iFlags & 0x100000) ? true : false; }
    void SetLockPlayerControls(bool);
    void SetSubtypeKeyword(BGSKeyword *);
    BGSKeyword *QSubtypeKeyword() const { return pSubtypeKeyword; }
    void SetAnimFaceArchType(BGSKeyword *);
    BGSKeyword *QDialogueAnimFaceArchType() const { return pAnimFaceArchType; }
    bool QCameraSpeakerTarget() const { return (iFlags & 0x200000) ? false : true; }
    void SetCameraSpeakerTarget(bool);
    float GetMaxDialogueFOV() {
        FOVDATA data;
        PlayerDialogueFOVOverrideMap.GetAt(this, data);
        return data.fFOV;
    }
    void SetMaxDialogueFOV(float afFOV) {
        if (afFOV <= 0.0f) {
            PlayerDialogueFOVOverrideMap.Remove(this);
        } else {
            FOVDATA data;
            PlayerDialogueFOVOverrideMap.GetAt(this, data);
            data.fFOV = afFOV;
            PlayerDialogueFOVOverrideMap.SetAt(this, data);
        }
    }
    float GetFOVChangeRate() {
        FOVDATA data;
        PlayerDialogueFOVOverrideMap.GetAt(this, data);
        return data.fChangeRate;
    }
    void SetFOVChangeRate(float afChange) {
        FOVDATA data;
        PlayerDialogueFOVOverrideMap.GetAt(this, data);
        if (data.fFOV > 0.0f) {
            data.fChangeRate = afChange;
            PlayerDialogueFOVOverrideMap.SetAt(this, data);
        }
    }
    virtual void StartAction(BGSScene *apParentScene);
    virtual void EndAction(BGSScene *apParentScene);
    virtual void UpdateAction(BGSScene *apParentScene);
    void ComputeCurrentHeadtrackTarget(BGSScene *apParentScene, Actor *apActor);
    virtual void LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual float GetActionPercentDone(const BGSScene *apParentScene);
protected:
    static BSTHashMap<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable> PlayerDialogueFOVOverrideMap;
    TESTopic *pTopic;
    float fMaxLoopTime;
    float fMinLoopTime;
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;
    float fCurrentLoopTimer;
    BGSKeyword *pAnimFaceArchType;
    BGSKeyword *pSubtypeKeyword;
    BGSSoundOutput *pOutputModel;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputLayer;
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;
};
