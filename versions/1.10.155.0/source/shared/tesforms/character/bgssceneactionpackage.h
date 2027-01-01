#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgssceneaction.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class BSTArrayHeapAllocator;
class TESFile;
class TESPackage;

class BGSSceneActionPackage : public BGSSceneAction {
public:
    class CalculateCurrentScenePackageFunctor {
    public:
        CalculateCurrentScenePackageFunctor();
        BSContainer::ForEachResult operator()(TESPackage * apPackage);
        unsigned int iIndex;  // 0x0
        Actor * pActor;  // 0x8
    };
    BGSSceneActionPackage();
    virtual bool Load(TESFile * apFile);
    virtual void InitItem(BGSScene * apParentScene);
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual void Copy(BGSSceneAction * apCopy);
    bool QHoldPackageNextScene() const;
    void SetHoldPackageNextScene(bool);
    const BSTArray<TESPackage *, BSTArrayHeapAllocator> & QPackageArray() const;
    virtual void StartAction(BGSScene * apParentScene);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene * apParentScene);
    virtual void CleanUpActionActor(BGSScene * apParentScene);
    virtual void LoadGame(BGSScene * apParentScene, BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual bool IsPackageActive(BGSScene * apParentScene, TESPackage * apPackage, Actor * apActor) const;
    void CalculateCurrentScenePackage(BGSScene * apParentScene, Actor * apActor);
protected:
    TESPackage * QPackageAt(unsigned int aiIndex) const;
    unsigned int iCurrentPackIndex;  // 0x20
    BSTArray<TESPackage *, BSTArrayHeapAllocator> PackagesA;  // 0x28
};
