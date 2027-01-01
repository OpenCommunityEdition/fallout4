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
    bool LoadChunk(TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    virtual void OnDelete();
    BGSSoundOutput *QSoundOutputModel() const { return pOutputModel; }
    void SetSoundOutputModel(BGSSoundOutput *apModel) { pOutputModel = apModel; }
    virtual void Copy(BGSSceneAction *apCopy);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator> &aiCopyTo);
    void SetHeadTrack(unsigned int);
    unsigned int GetHeadTrackID(unsigned int) const;
    bool QHeadtrackPlayer() const { return (iFlags & 0x20000) ? true : false; }
    void SetHeadTrackPlayer(bool);
    virtual bool QFaceHeadTrackTarget(const BGSScene *apParentScene) const;
    void SetFaceHeadTrackTarget(bool);
    bool QClearHeadtrackTarget() const { return (iFlags & 0x1000) ? true : false; }
    void SetClearHeadtrackTarget(bool);
    bool QCameraSpeakerTarget() const { return (iFlags & 0x200000) ? false : true; }
    void SetCameraSpeakerTarget(bool);
    bool QFaceTargetComplete() const { return (iFlags & 0x400000) ? true : false; }
    void SetFaceTargetComplete(bool);
    void ComputeCurrentHeadtrackTarget(BGSScene *apParentScene, Actor *apActor);
    TESTopic *QResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const { return pResponseTopicsA[aeType]; }
    void SetResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType, TESTopic *apTopic) { pResponseTopicsA[aeType] = apTopic; }
    bool QResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const { return (iFlags & pResponseUsesSubtypeFlagA[aeType]) != 0; }
    void SetResponseUsesSubType(SCENE_ACTION_PLAYER_RESPONSE_TYPE, bool);
    void SetResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType, BGSKeyword *apKeyword) {
        pResponseSubtypeKeywordsA[aeType] = apKeyword;
    }
    BGSKeyword *QResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const { return pResponseSubtypeKeywordsA[aeType]; }
    bool QResponseUsesSharedTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE);
    TESTopic *QCurrentTopic() const { return pCurrentTopic; }

    template <class Functor>
    BSContainer::ForEachResult ForEachResponseTopic(Functor &functor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (unsigned int i = 0; eresult == BSContainer::Continue && i < 4; ++i) {
            if (pResponseTopicsA[i])
                eresult = functor(pResponseTopicsA[i]);
        }
        return eresult;
    }

    static unsigned int pResponseUsesSubtypeFlagA[8];
    TESTopic *pResponseTopicsA[4];
    BGSKeyword *pResponseSubtypeKeywordsA[4];
    BGSSoundOutput *pOutputModel;
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;
    TESTopic *pCurrentTopic;
};
