#pragma once
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class TESFile;

class BGSSceneActionTimer : public BGSSceneAction {
public:
    BGSSceneActionTimer();
    virtual ~BGSSceneActionTimer();
    virtual bool Load(TESFile * apFile);
    virtual void ClearData();
    virtual void Copy(BGSSceneAction * apCopy);
    unsigned short GetQuestStage() const;
    void SetQuestStage(unsigned short ausQuestStage);
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene * apParentScene);
    virtual void UpdateAction(BGSScene * apParentScene);
    virtual void ResetActionData(BGSScene * apParentScene);
    virtual void LoadGame(BGSScene * apParentScene, BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    void SceneScriptFinished();
    static void ScriptCallback(unsigned int auiSceneId, unsigned int auiActionID);
    void ComputeSeconds();
    float QSeconds() const;
protected:
    float fSeconds;  // 0x20
    float fMinSeconds;  // 0x24
    float fTimer;  // 0x28
    bool bScriptEndRun;  // 0x2c
    bool bRunEnd;  // 0x2d
    float fCurrentSeconds;  // 0x30
};
