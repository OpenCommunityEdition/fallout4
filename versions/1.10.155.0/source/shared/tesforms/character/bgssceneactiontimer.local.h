#pragma once
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSStorage;

namespace {

class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback {
    SceneActionResultsCallBack(const SceneActionResultsCallBack &);
public:
    SceneActionResultsCallBack(unsigned int, unsigned int);
    SceneActionResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString &GetType() const;
    virtual bool Load(const BSStorage &);
private:
    SceneActionResultsCallBack &operator=(const SceneActionResultsCallBack &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiSceneFormID;
    unsigned int uiActionId;
};

}
