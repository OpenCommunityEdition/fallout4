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
    STARTSCENEACTIONDATA(TESQuest *apParent) {
        pScene = 0;
        pParentQuest = apParent;
        usSceneStartPhase = 0;
    }
    void Copy(STARTSCENEACTIONDATA *apCopy);
    void SetSceneStartPhase(unsigned short);
    unsigned short QSceneStartPhase() const;
    TESCondition *QSceneConditions();
    const void SetSceneConditions(TESCondition *);
    BGSScene *pScene;
    unsigned short usSceneStartPhase;
    TESQuest *pParentQuest;
    TESCondition SceneConditions;
};

class BGSSceneActionStartScene : public BGSSceneAction {
public:
    BGSSceneActionStartScene();
    virtual ~BGSSceneActionStartScene();
    virtual void InitItem(BGSScene *apParentScene);
    virtual bool Load(TESFile *apFile);
    virtual void ClearData();
    virtual void Copy(BGSSceneAction *apCopy);
    const BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator> &QSceneArray() const;
    unsigned int QSceneCount() const;
    virtual SCENE_ACTION_TYPE GetActionType() const;
    void SetRunEndEarly(bool);
    bool QRunEndEarly() const { return (iFlags & 0x1000) ? true : false; }
    void SetRunEndofPhase(bool);
    bool QRunEndofPhase() const { return (iFlags & 0x4000) ? true : false; }
    bool QEndSceneSayGreeting() const { return bEndSceneSayGreeting; }
    BGSScene *QScene() const;
    unsigned short QSceneStartPhase();
    void FindScene();
    virtual void StartAction(BGSScene *apParentScene);
    virtual void EndAction(BGSScene *apParentScene);
    virtual void ResetActionData(BGSScene *apParentScene);
    virtual void LoadGame(BGSScene *apParentScene, BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator> ScenesA;
    BGSScene *pScene;
    unsigned short usSceneStartPhase;
    bool bEndSceneSayGreeting;
};
