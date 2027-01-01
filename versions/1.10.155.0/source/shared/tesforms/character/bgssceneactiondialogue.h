#pragma once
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
    BGSSceneActionDialogue();
    virtual ~BGSSceneActionDialogue();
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
    bool QHeadtrackPlayer() const { return (iFlags >> 17) & 1; }
    void SetHeadTrackPlayer(bool);
    bool QInsidePlayerHead() const;
    void SetInsidePlayerHead(bool);
    bool QKeepHeadtrackTarget() const { return (iFlags >> 12) & 1; }
    void SetKeepHeadtrackTarget(bool);
    virtual bool QFaceHeadTrackTarget(const BGSScene *apParentScene) const;
    void SetFaceHeadTrackTarget(bool);
    bool QFaceTargetComplete() const { return (iFlags >> 22) & 1; }
    void SetFaceTargetComplete(bool);
    bool QStartedTalking() const { return (iFlags >> 14) & 1; }
    void SetStartedTalking(bool abFace) {
        if (abFace)
            iFlags |= 0x4000;
        else
            iFlags &= ~0x4000;
    }
    bool QUseSubtype() const { return (iFlags >> 10) & 1; }
    void SetUseSubType(bool);
    bool QLockPlayerControls() const { return (iFlags >> 20) & 1; }
    void SetLockPlayerControls(bool);
    void SetSubtypeKeyword(BGSKeyword *);
    BGSKeyword *QSubtypeKeyword() const { return pSubtypeKeyword; }
    void SetAnimFaceArchType(BGSKeyword *);
    BGSKeyword *QDialogueAnimFaceArchType() const { return pAnimFaceArchType; }
    bool QCameraSpeakerTarget() const { return !((iFlags >> 21) & 1); }
    void SetCameraSpeakerTarget(bool);
    float GetMaxDialogueFOV();
    void SetMaxDialogueFOV(float afFOV);
    float GetFOVChangeRate();
    void SetFOVChangeRate(float afChange);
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
