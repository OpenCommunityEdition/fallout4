#pragma once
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
    FOVDATA();
    float fFOV;  // 0x0
    float fChangeRate;  // 0x4
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
    BGSSceneActionDialogue();
    virtual ~BGSSceneActionDialogue();
    virtual bool Load(TESFile * apFile);
    virtual void InitItem(BGSScene * apParentScene);
    static void KillSDM();
    virtual void Copy(BGSSceneAction * apCopy);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator> & aiCopyTo);
    BGSSoundOutput * QSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput * apModel);
    virtual void OnDelete();
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual bool QIsLooping() const;
    void SetIsLooping(bool);
    TESTopic * QTopic() const;
    float QMaxLoopTime() const;
    void SetMaxLoopTime(float);
    float QMinLoopTime() const;
    void SetMinLoopTime(float);
    void SetHeadTrack(unsigned int);
    unsigned int GetHeadTrackID(unsigned int) const;
    bool QHeadtrackPlayer() const;
    void SetHeadTrackPlayer(bool);
    bool QInsidePlayerHead() const;
    void SetInsidePlayerHead(bool);
    bool QKeepHeadtrackTarget() const;
    void SetKeepHeadtrackTarget(bool);
    virtual bool QFaceHeadTrackTarget(const BGSScene * apParentScene) const;
    void SetFaceHeadTrackTarget(bool);
    bool QFaceTargetComplete() const;
    void SetFaceTargetComplete(bool);
    bool QStartedTalking() const;
    void SetStartedTalking(bool abFace);
    bool QUseSubtype() const;
    void SetUseSubType(bool);
    bool QLockPlayerControls() const;
    void SetLockPlayerControls(bool);
    void SetSubtypeKeyword(BGSKeyword *);
    BGSKeyword * QSubtypeKeyword() const;
    void SetAnimFaceArchType(BGSKeyword *);
    BGSKeyword * QDialogueAnimFaceArchType() const;
    bool QCameraSpeakerTarget() const;
    void SetCameraSpeakerTarget(bool);
    float GetMaxDialogueFOV();
    void SetMaxDialogueFOV(float afFOV);
    float GetFOVChangeRate();
    void SetFOVChangeRate(float afChange);
    virtual void StartAction(BGSScene * apParentScene);
    virtual void EndAction(BGSScene * apParentScene);
    virtual void UpdateAction(BGSScene * apParentScene);
    void ComputeCurrentHeadtrackTarget(BGSScene * apParentScene, Actor * apActor);
    virtual void LoadGame(BGSScene * apParentScene, BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    virtual float GetActionPercentDone(const BGSScene * apParentScene);
protected:
    static BSTHashMap<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable> PlayerDialogueFOVOverrideMap;
    TESTopic * pTopic;  // 0x20
    float fMaxLoopTime;  // 0x28
    float fMinLoopTime;  // 0x2c
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;  // 0x30
    float fCurrentLoopTimer;  // 0x48
    BGSKeyword * pAnimFaceArchType;  // 0x50
    BGSKeyword * pSubtypeKeyword;  // 0x58
    BGSSoundOutput * pOutputModel;  // 0x60
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputLayer;  // 0x68
    unsigned int iHeadTargetValue;  // 0x70
    float fHeadTrackChangeTimer;  // 0x74
};
