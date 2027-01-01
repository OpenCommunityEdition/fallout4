#pragma once
#include "bscore/bstarray.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgsscenedefs.h"

class Actor;
class BGSKeyword;
class BGSScene;
class BGSSoundOutput;
class BSTArrayHeapAllocator;
class TESFile;
class TESTopic;

class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    BGSSceneActionConversationBase();
    bool LoadChunk(TESFile * apFile);
    virtual void InitItem(BGSScene * apParentScene);
    virtual void OnDelete();
    BGSSoundOutput * QSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput * apModel);
    virtual void Copy(BGSSceneAction * apCopy);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator> & aiCopyTo);
    void SetHeadTrack(unsigned int);
    unsigned int GetHeadTrackID(unsigned int) const;
    bool QHeadtrackPlayer() const;
    void SetHeadTrackPlayer(bool);
    virtual bool QFaceHeadTrackTarget(const BGSScene * apParentScene) const;
    void SetFaceHeadTrackTarget(bool);
    bool QClearHeadtrackTarget() const;
    void SetClearHeadtrackTarget(bool);
    bool QCameraSpeakerTarget() const;
    void SetCameraSpeakerTarget(bool);
    bool QFaceTargetComplete() const;
    void SetFaceTargetComplete(bool);
    void ComputeCurrentHeadtrackTarget(BGSScene * apParentScene, Actor * apActor);
    TESTopic * QResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    void SetResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType, TESTopic * apTopic);
    bool QResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    void SetResponseUsesSubType(SCENE_ACTION_PLAYER_RESPONSE_TYPE, bool);
    void SetResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType, BGSKeyword * apKeyword);
    BGSKeyword * QResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    bool QResponseUsesSharedTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE);
    TESTopic * QCurrentTopic() const;
    static unsigned int pResponseUsesSubtypeFlagA[8];
    TESTopic * pResponseTopicsA[4];  // 0x20
    BGSKeyword * pResponseSubtypeKeywordsA[4];  // 0x40
    BGSSoundOutput * pOutputModel;  // 0x60
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;  // 0x68
    unsigned int iHeadTargetValue;  // 0x80
    float fHeadTrackChangeTimer;  // 0x84
    TESTopic * pCurrentTopic;  // 0x88
};
