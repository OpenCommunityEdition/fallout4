#pragma once
#include <memory>
#include "bscore/bstvalueevent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxShaderFXTarget;
class FaderMenuDisplayState;
class IFadeDoneCallback;
class NiColorA;
class UIMessage;
struct FaderData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class FaderMenuDisplayState : public BSTValueEvent<NiColorA> {
public:
    FaderMenuDisplayState(const NiColorA &arValue) : BSTValueEvent(arValue) {}
    FaderMenuDisplayState(BSTValueEventFlag) {}
};

class FaderMenu : public GameMenuBase {
public:
    class FadeCallbackAccessor {
    public:
        ~FadeCallbackAccessor();
        void Set(const BSTSmartPointer<IFadeDoneCallback, BSTSmartPointerIntrusiveRefCount> &arCallback);
        void Clear();
        void Process();
    private:
        BSTSmartPointer<IFadeDoneCallback, BSTSmartPointerIntrusiveRefCount> spFadeDoneCallback;
    };
    FaderMenu(const UIMessage &);
    virtual ~FaderMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    bool QRemainVisible() const { return bRemainVisible; }
    void SetFadeActive(bool abFadeActive);
protected:
    void InitFade(const FaderData &arFaderData, bool abOnCreate);
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > FadeRect_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > LoadingIcon;
    FaderMenu::FadeCallbackAccessor m_FadeCallback;
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;
    bool bFadeIsVisible;
    bool bFadeIsBlack;
    bool bFadeIsActive;
    bool bRemainVisible;
    bool bBlockPlayerInput;
};
