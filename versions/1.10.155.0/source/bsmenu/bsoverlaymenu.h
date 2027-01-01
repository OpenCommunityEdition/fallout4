#pragma once
#include "bsmenu/imenu.h"
#include "scaleform/kernel/sf_refcount.h"

class UIMessage;
namespace Scaleform { namespace GFx { class Movie; }}

class BSOverlayMenu : public IMenu {
public:
    BSOverlayMenu(const UIMessage &);
    virtual ~BSOverlayMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    bool GetScaleformMovie(Scaleform::Ptr<Scaleform::GFx::Movie> &aspMovie) const;
    void SetVisible(bool abVisible);
protected:
    void SetInteractionMode(bool abInteracting);
public:
    static const char MenuName[0];
protected:
    bool bInteractionMode;
};
