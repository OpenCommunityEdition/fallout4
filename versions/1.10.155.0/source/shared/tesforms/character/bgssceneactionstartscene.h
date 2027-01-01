#pragma once
#include "bscore/bstarray.h"
#include "shared/ai/tescondition.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BSTArrayHeapAllocator;
class TESFile;
class TESQuest;
struct STARTSCENEACTIONDATA;

struct STARTSCENEACTIONDATA {
    STARTSCENEACTIONDATA(TESQuest * apParent);
    void Copy(STARTSCENEACTIONDATA * apCopy);
    void SetSceneStartPhase(unsigned short);
    unsigned short QSceneStartPhase() const;
    TESCondition * QSceneConditions();
    const void SetSceneConditions(TESCondition *);
    BGSScene * pScene;  // 0x0
    unsigned short usSceneStartPhase;  // 0x8
    TESQuest * pParentQuest;  // 0x10
    TESCondition SceneConditions;  // 0x18
};

class BGSSceneActionStartScene : public BGSSceneAction {
public:
    BGSSceneActionStartScene();
    virtual ~BGSSceneActionStartScene();
    virtual void InitItem(BGSScene * apParentScene);
    virtual bool Load(TESFile * apFile);
    virtual void ClearData();
    virtual void Copy(BGSSceneAction * apCopy);
    const BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator> & QSceneArray() const;
    unsigned int QSceneCount() const;
    virtual SCENE_ACTION_TYPE GetActionType() const;
    void SetRunEndEarly(bool);
    bool QRunEndEarly() const;
    void SetRunEndofPhase(bool);
    bool QRunEndofPhase() const;
    bool QEndSceneSayGreeting() const;
    BGSScene * QScene() const;
    unsigned short QSceneStartPhase();
    void FindScene();
    virtual void StartAction(BGSScene * apParentScene);
    virtual void EndAction(BGSScene * apParentScene);
    virtual void ResetActionData(BGSScene * apParentScene);
    virtual void LoadGame(BGSScene * apParentScene, BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator> ScenesA;  // 0x20
    BGSScene * pScene;  // 0x38
    unsigned short usSceneStartPhase;  // 0x40
    bool bEndSceneSayGreeting;  // 0x42
};
