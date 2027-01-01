#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

class Actor;
class BGSScene;
class BGSSceneAction;
class BSFixedString;
class BSStorage;
class TESObjectREFR;

namespace `anonymous-namespace' {

class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
    SceneResultsCallBack(const `anonymous-namespace'::SceneResultsCallBack &);
public:
    SceneResultsCallBack(unsigned int);
    SceneResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString & GetType() const;
    virtual bool Load(const BSStorage &);
private:
    `anonymous-namespace'::SceneResultsCallBack & operator=(const `anonymous-namespace'::SceneResultsCallBack &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiSceneFormID;  // 0x10
};

}  // namespace `anonymous-namespace'

class CalculateActorScenePackageFunctor {
public:
    CalculateActorScenePackageFunctor(BGSScene * apParentScene);
    BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
    BGSScene * pParentScene;  // 0x0
    Actor * pActor;  // 0x8
};

class CalculateDialogueActionPlayerFOVFunctor {
public:
    CalculateDialogueActionPlayerFOVFunctor(BGSScene * apParentScene);
    BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
    BGSScene * pParentScene;  // 0x0
    float fFOV;  // 0x8
    float fChangeRate;  // 0xc
};

class CompleteReferenceCurrentActionFunctor {
public:
    CompleteReferenceCurrentActionFunctor(BGSScene * apParentScene);
    BSContainer::ForEachResult operator()(BGSSceneAction * apAction);
    BGSScene * pParentScene;  // 0x0
    TESObjectREFR * pRef;  // 0x8
};
