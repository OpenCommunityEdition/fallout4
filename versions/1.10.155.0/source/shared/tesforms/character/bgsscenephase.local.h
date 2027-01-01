#pragma once
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSStorage;

namespace {

class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback {
    ScenePhaseResultsCallBack(const ScenePhaseResultsCallBack &);
public:
    ScenePhaseResultsCallBack(unsigned int, unsigned int);
    ScenePhaseResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString &GetType() const;
    virtual bool Load(const BSStorage &);
private:
    ScenePhaseResultsCallBack &operator=(const ScenePhaseResultsCallBack &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiSceneFormID;
    unsigned int uiPhaseID;
};

}
