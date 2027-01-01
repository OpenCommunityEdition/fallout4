#pragma once
#include <memory>
#include "bscore/bstevent.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxShaderFXTarget;
class MenuOpenCloseEvent;
class ThumbstickEvent;
class UIMessage;
template <class T> class BSTEventSource;

class CreationClubMenu : public GameMenuBase, private BSTEventSink<MenuOpenCloseEvent> {
public:
    CreationClubMenu(const UIMessage &);
    virtual ~CreationClubMenu();
    virtual void MapCodeObjectFunctions();
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    void UpdateCreationClub();
    void UpdateCreationClub_RenderLock();
    virtual void PreDisplay();
private:
    void OnRightStickInput(float afXDelta, float afYDelta);
    HUDColorTypes GetColorType() const { return HUDColorTypes::PLAYER_SET_COLOR; }
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHeaderPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pWalletPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCategoryListPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pDetailsPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCCButtons;
};
