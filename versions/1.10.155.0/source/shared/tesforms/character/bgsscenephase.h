#pragma once
#include "shared/ai/tescondition.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BGSScenePhase;
class TESFile;

class BGSScenePhase {
public:
    BGSScenePhase();
    ~BGSScenePhase();
    bool Load(TESFile * apFile);
    void InitItem(BGSScene * apParentScene);
    void ClearData();
    void Copy(BGSScenePhase * apCopy);
    const TESCondition & QStartConditions() const;
    const TESCondition & QCompletionConditions() const;
    bool QWalkAwayPhase() const;
    void SetWalkAwayPhase(bool);
    bool QDontRunEndScriptPhase() const;
    void SetDontRunEndScriptPhase(bool);
    bool QInheritPhase() const;
    void SetInheritPhase(bool abInherit);
    void RunEndScript(BGSScene * apParent, unsigned int auiPhaseIndex);
    void GetQuestStages(unsigned short & arusBeginStage, unsigned short & arusEndStage) const;
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);
    bool QActive() const;
    void SetActive(bool abFlag);
    bool StartPhase(BGSScene * apParent, unsigned int auiPhaseIndex);
    bool EndPhase(BGSScene * apParent, unsigned int auiPhaseIndex, bool abActionsDone);
    bool HasScriptRun() const;
    void SceneScriptFinished();
    static void ScriptCallback(unsigned int auiSceneId, unsigned int auiPhaseID);
    bool CheckStartConditions(BGSScene * apParent) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void Revert(BGSLoadFormBuffer *);
protected:
    TESCondition StartConditions;  // 0x0
    TESCondition CompletionConditions;  // 0x8
    unsigned short iPhaseFlags;  // 0x10
private:
    bool bActive;  // 0x12
    bool bScriptEndRun;  // 0x13
    bool bRunEnd;  // 0x14
};
