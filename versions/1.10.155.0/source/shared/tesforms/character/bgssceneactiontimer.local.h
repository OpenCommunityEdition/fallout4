#pragma once
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSStorage;

namespace `anonymous-namespace' {

class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback {
    SceneActionResultsCallBack(const `anonymous-namespace'::SceneActionResultsCallBack &);
public:
    SceneActionResultsCallBack(unsigned int, unsigned int);
    SceneActionResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage &) const;
protected:
    virtual const BSFixedString & GetType() const;
    virtual bool Load(const BSStorage &);
private:
    `anonymous-namespace'::SceneActionResultsCallBack & operator=(const `anonymous-namespace'::SceneActionResultsCallBack &);
public:
    static const BSFixedString sCallbackTypeC;
private:
    unsigned int uiSceneFormID;  // 0x10
    unsigned int uiActionId;  // 0x14
};

}  // namespace `anonymous-namespace'
