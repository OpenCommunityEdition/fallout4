#pragma once
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSStorage;

namespace `anonymous-namespace' {

class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback {
    ScenePhaseResultsCallBack(const `anonymous-namespace'::ScenePhaseResultsCallBack &);
public:
    ScenePhaseResultsCallBack(unsigned int, unsigned int);
    ScenePhaseResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString & GetType() const;
    virtual bool Load(const BSStorage &);
private:
    `anonymous-namespace'::ScenePhaseResultsCallBack & operator=(const `anonymous-namespace'::ScenePhaseResultsCallBack &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiSceneFormID;  // 0x10
    unsigned int uiPhaseID;  // 0x14
};

}  // namespace `anonymous-namespace'
