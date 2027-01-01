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
    bool Load(TESFile *apFile);
    void InitItem(BGSScene *apParentScene);
    void ClearData();
    void Copy(BGSScenePhase *apCopy);
    const TESCondition &QStartConditions() const { return StartConditions; }
    const TESCondition &QCompletionConditions() const { return CompletionConditions; }
    bool QWalkAwayPhase() const { return (iPhaseFlags & 0x1) ? true : false; }
    void SetWalkAwayPhase(bool);
    bool QDontRunEndScriptPhase() const { return (iPhaseFlags & 0x2) ? true : false; }
    void SetDontRunEndScriptPhase(bool);
    bool QInheritPhase() const { return (iPhaseFlags & 0x4) ? true : false; }
    void SetInheritPhase(bool abInherit) {
        if (abInherit)
            iPhaseFlags |= 0x4;
        else
            iPhaseFlags &= ~0x4;
    }
    void RunEndScript(BGSScene *apParent, unsigned int auiPhaseIndex);
    void GetQuestStages(unsigned short &arusBeginStage, unsigned short &arusEndStage) const;
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);
    bool QActive() const { return bActive; }
    void SetActive(bool abFlag) { bActive = abFlag; }
    bool StartPhase(BGSScene *apParent, unsigned int auiPhaseIndex);
    bool EndPhase(BGSScene *apParent, unsigned int auiPhaseIndex, bool abActionsDone);
    bool HasScriptRun() const { return bScriptEndRun; }
    void SceneScriptFinished() { bRunEnd = true; }
    static void ScriptCallback(unsigned int auiSceneId, unsigned int auiPhaseID);
    bool CheckStartConditions(BGSScene *apParent) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void Revert(BGSLoadFormBuffer *);
protected:
    TESCondition StartConditions;
    TESCondition CompletionConditions;
    unsigned short iPhaseFlags;
private:
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};
