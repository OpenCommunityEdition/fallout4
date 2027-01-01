#pragma once
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSInputEnableLayer;
class ButtonEvent;
class ImageSpaceModifierInstance;
class TESObjectWEAP;
class UIMessage;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace ScopeMenuUtil { class FadeCallback; }

class ScopeMenu : public GameMenuBase {
public:
    enum ScopeReason {
        IRON_SIGHTS_ENTER,
        IRON_SIGHTS_EXIT,
        VATS_SHOW,
        VATS_HIDE,
    };
    ScopeMenu(const UIMessage &);
    virtual ~ScopeMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void OnEnteringFade();
    void OnExitingFade();
    static void PlayIronSightsSound(const TESObjectWEAP & arWeapon, ScopeMenu::ScopeReason aeReason);
protected:
    BSTSmartPointer<ScopeMenuUtil::FadeCallback, BSTSmartPointerIntrusiveRefCount> spFadeCallback;  // 0xe0
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0xe8
    NiPointer<ImageSpaceModifierInstance> spImageSpaceMod;  // 0xf0
    bool bWasIn3rdPerson;  // 0xf8
};
