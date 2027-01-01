#pragma once
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneactionconversationbase.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class TESFile;
class TESTopic;
class TESTopicInfo;

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
    BGSSceneActionNPCResponseDialogue();
    virtual bool Load(TESFile *apFile);
    virtual SCENE_ACTION_TYPE GetActionType() const;
    bool QInsidePlayerHead() const;
    void SetInsidePlayerHead(bool);
    bool QStartedTalking() const { return (iFlags >> 14) & 1; }
    void SetStartedTalking(bool abFace);
    virtual void StartAction(BGSScene *apParentScene);
    virtual void EndAction(BGSScene *apParentScene);
    virtual void UpdateAction(BGSScene *apParentScene);
    virtual void LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void InitLoadGame(BGSScene *, BGSLoadFormBuffer *);
    TESTopic *GetCurrentTopic(BGSScene *apParentScene) const;
    TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene) const;
    virtual float GetActionPercentDone(const BGSScene *apParentScene);
};
