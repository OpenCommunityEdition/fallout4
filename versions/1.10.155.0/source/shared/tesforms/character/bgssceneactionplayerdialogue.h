#pragma once
#include "bscore/bscoretypes.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"
#include "shared/tesforms/character/bgsscenedefs.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSSceneAction;
class TESFile;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;

class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
public:
    class ResetSpeechChallengeTopicInfosFunctor {
    public:
        ResetSpeechChallengeTopicInfosFunctor();
        BSContainer::ForEachResult operator()(TESTopic *apTopic);
    };
    BGSSceneActionPlayerDialogue();
    virtual bool Load(TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    virtual void Copy(BGSSceneAction *apCopy);
    void SetDialogueTarget(unsigned int aiValue) { iDialogueTarget = aiValue; }
    unsigned int QDialogueTargetID() const { return iDialogueTarget; }
    bool QPlayerStartedTalking() const { return (iFlags >> 25) & 1; }
    void SetPlayerStartedTalking(bool abTalk);
    bool QNPCStartedTalking() const { return (iFlags >> 14) & 1; }
    void SetNPCStartedTalking(bool abTalk);
    bool QResponseAnimStarted() const { return (iFlags >> 26) & 1; }
    void SetResponseAnimStarted(bool abStart);
    void SendHasSpeechChallenge(BGSScene *apParentScene);
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual void SetInput();
    TESTopic *QNPCResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    void SetNPCResponseTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType, TESTopic *apTopic);
    bool QNPCResponseUsesSubtype(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    void SetNPCResponseUsesSubType(SCENE_ACTION_PLAYER_RESPONSE_TYPE, bool);
    void SetNPCResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType, BGSKeyword *apKeyword);
    BGSKeyword *QNPCResponseSubtypeKeyword(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    bool QNPCResponseUsesSharedTopic(SCENE_ACTION_PLAYER_RESPONSE_TYPE);
    virtual void StartAction(BGSScene *apParentScene);
    virtual void EndAction(BGSScene *apParentScene);
    virtual void UpdateAction(BGSScene *apParentScene);
    void ResetSpeechChallengeInfo();
    virtual void LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    void DisplaySpeechChallenge(BGSScene *apParentScene);
    TESTopic *GetCurrentTopic(BGSScene *apParentScene, TESObjectREFR *apTarget) const;
    TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene, TESObjectREFR *apTarget, SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const;
    virtual float GetActionPercentDone(const BGSScene *apParentScene);
protected:
    unsigned int iDialogueTarget;
    TESTopic *pNPCResponseTopicsA[4];
    BGSKeyword *pNPCResponseSubtypeKeywordsA[4];
    TESTopic *pTopic;
    SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;
};
