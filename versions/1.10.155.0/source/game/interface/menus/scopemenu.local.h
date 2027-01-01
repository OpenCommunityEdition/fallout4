#pragma once
#include "game/interface/uimessagedata.h"
#include "scaleform/kernel/sf_refcount.h"

class BGSDefaultObject;
class ScopeMenu;

namespace ScopeMenuUtil {

class FadeCallback : public IFadeDoneCallback {
public:
    enum State {
        STATE_BEGIN,
        STATE_ENTERING_FADE_IN,
        STATE_ENTERING_FADE_OUT,
        STATE_SCOPE_SHOWN,
        STATE_EXITING_FADE_OUT,
        STATE_EXITING_COMPLETE,
        STATE_DISABLED,
    };
    FadeCallback(ScopeMenu & arMenu);
    ScopeMenuUtil::FadeCallback::State QState() const;
    void Disable();
    void Transition(ScopeMenuUtil::FadeCallback::State aeTargetState);
protected:
    virtual void OnFadeComplete();
    ScopeMenuUtil::FadeCallback::State eState;  // 0x10
    Scaleform::Ptr<ScopeMenu> spMenu;  // 0x18
    bool bFadeInterrupted;  // 0x20
};

struct KeywordSoundData {
    BGSDefaultObject * pKeyword;  // 0x0
    BGSDefaultObject * pSoundIn;  // 0x8
    BGSDefaultObject * pSoundOut;  // 0x10
};

}  // namespace ScopeMenuUtil
