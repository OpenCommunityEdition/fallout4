#pragma once
#include "bscore/bscoretypes.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

class Actor;
class BGSScene;
class BGSSceneAction;
class BSFixedString;
class BSStorage;
class TESObjectREFR;

namespace {

class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
    SceneResultsCallBack(const SceneResultsCallBack &);
public:
    SceneResultsCallBack(unsigned int);
    SceneResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString &GetType() const;
    virtual bool Load(const BSStorage &);
private:
    SceneResultsCallBack &operator=(const SceneResultsCallBack &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiSceneFormID;
};

}

class CalculateActorScenePackageFunctor {
public:
    CalculateActorScenePackageFunctor(BGSScene *apParentScene);
    BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
    BGSScene *pParentScene;
    Actor *pActor;
};

class CalculateDialogueActionPlayerFOVFunctor {
public:
    CalculateDialogueActionPlayerFOVFunctor(BGSScene *apParentScene);
    BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
    BGSScene *pParentScene;
    float fFOV;
    float fChangeRate;
};

class CompleteReferenceCurrentActionFunctor {
public:
    CompleteReferenceCurrentActionFunctor(BGSScene *apParentScene);
    BSContainer::ForEachResult operator()(BGSSceneAction *apAction);
    BGSScene *pParentScene;
    TESObjectREFR *pRef;
};
