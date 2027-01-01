#pragma once
#include "bssystem/bsfixedstring.h"

namespace UserEvents {

enum USER_EVENT_FLAG {
    UEF_MOVEMENT = 1,
    UEF_LOOKING,
    UEF_ACTIVATE = 4,
    UEF_MENU = 8,
    UEF_CONSOLE = 16,
    UEF_POV_SWITCH = 32,
    UEF_FIGHTING = 64,
    UEF_SNEAKING = 128,
    UEF_MAIN_FOUR = 256,
    UEF_WHEEL_ZOOM = 512,
    UEF_JUMPING = 0x400,
    UEF_VATS = 0x800,
    UEF_ALL = -1,
};

enum SENDER_ID {
    SENDER_NONE,
    SENDER_GAMEPLAY,
    SENDER_MENU,
    SENDER_SCRIPT,
};

enum INPUT_CONTEXT_ID {
    ICI_MAIN_GAMEPLAY,
    ICI_BASIC_MENU_NAV,
    ICI_THUMB_NAV,
    ICI_VIRT_CONTROLLER,
    ICI_CURSOR,
    ICI_LTHUMB_CURSOR,
    ICI_CONSOLE,
    ICI_DEBUG_TEXT,
    ICI_BOOK,
    ICI_DEBUG_OVERLAY,
    ICI_TFC,
    ICI_DEBUG_MAP,
    ICI_LOCKPICK,
    ICI_VATS,
    ICI_VATS_PLAYBACK,
    ICI_MULTI_ACTIVATE,
    ICI_WORKSHOP,
    ICI_SCOPE,
    ICI_SITWAIT,
    ICI_LOOKSMENU,
    ICI_WORKSHOP_ADDENDUM,
    ICI_PAUSEMENU,
    ICI_LEVELUPMENU,
    ICI_LEVELUPMENU_PREVNEXT,
    ICI_MAINMENU,
    ICI_QUICKCONTAINERMENU,
    ICI_SPECIALACTIVATEROLLOVER,
    ICI_TWOBUTTONROLLOVER,
    ICI_QUICKCONTAINERMENU_PERK,
    ICI_VERTIBIRD,
    ICI_PLAYBINKMENU,
    ICI_ROBOT_MOD_ADDENDUM,
    ICI_CREATION_CLUB,
    ICI_COUNT,
    ICI_NONE,
};

// The names of the events of the player's controls, as the control map has them.
#define USER_EVENT(name) \
    inline const BSFixedString &Q##name() { \
        static BSFixedString name##Str(#name); \
        return name##Str; \
    }

USER_EVENT(Accept)
USER_EVENT(Activate)
USER_EVENT(AlternateControlsKey)
USER_EVENT(ApplyCritical)
USER_EVENT(AutoMove)
USER_EVENT(Back)
USER_EVENT(CameraPath)
USER_EVENT(Cancel)
USER_EVENT(ChangePart)
USER_EVENT(Click)
USER_EVENT(CloseMenu)
USER_EVENT(Console)
USER_EVENT(ConsoleToggles)
USER_EVENT(Cursor)
USER_EVENT(Down)
USER_EVENT(DualAttack)
USER_EVENT(ForceRelease)
USER_EVENT(Forward)
USER_EVENT(Jump)
USER_EVENT(Land)
USER_EVENT(Left)
USER_EVENT(LeftStick)
USER_EVENT(Look)
USER_EVENT(LShoulder)
USER_EVENT(LTrigger)
USER_EVENT(L3)
USER_EVENT(Melee)
USER_EVENT(Move)
USER_EVENT(MultiActivateA)
USER_EVENT(MultiActivateB)
USER_EVENT(MultiActivateX)
USER_EVENT(MultiActivateY)
USER_EVENT(NextPage)
USER_EVENT(NextPart)
USER_EVENT(NextTarget)
USER_EVENT(PageDown)
USER_EVENT(PageUp)
USER_EVENT(Pause)
USER_EVENT(Pick)
USER_EVENT(PickNext)
USER_EVENT(PickPrevious)
USER_EVENT(Pipboy)
USER_EVENT(PrevPage)
USER_EVENT(PrevPart)
USER_EVENT(PrevTarget)
USER_EVENT(PrimaryAttack)
USER_EVENT(QuickContainerDown)
USER_EVENT(QuickContainerUp)
USER_EVENT(QCOpenTransferMenu)
USER_EVENT(QCTakeItem)
USER_EVENT(QuickContainerPerk)
USER_EVENT(QuickData)
USER_EVENT(QuickInventory)
USER_EVENT(Quickkeys)
USER_EVENT(QuickkeyUp)
USER_EVENT(QuickkeyDown)
USER_EVENT(QuickkeyLeft)
USER_EVENT(QuickkeyRight)
USER_EVENT(Quickkey1)
USER_EVENT(Quickkey2)
USER_EVENT(Quickkey3)
USER_EVENT(Quickkey4)
USER_EVENT(Quickkey5)
USER_EVENT(Quickkey6)
USER_EVENT(Quickkey7)
USER_EVENT(Quickkey8)
USER_EVENT(Quickkey9)
USER_EVENT(Quickkey10)
USER_EVENT(Quickkey11)
USER_EVENT(Quickkey12)
USER_EVENT(Quickload)
USER_EVENT(QuickMap)
USER_EVENT(QuickRadio)
USER_EVENT(Quicksave)
USER_EVENT(QuickStats)
USER_EVENT(ReadyWeapon)
USER_EVENT(Right)
USER_EVENT(RightStick)
USER_EVENT(RotateLeft)
USER_EVENT(RotateRight)
USER_EVENT(RShoulder)
USER_EVENT(RTrigger)
USER_EVENT(R3)
USER_EVENT(Run)
USER_EVENT(Screenshot)
USER_EVENT(SecondaryActivate)
USER_EVENT(SecondaryAttack)
USER_EVENT(Select)
USER_EVENT(Sneak)
USER_EVENT(SpecialActivate)
USER_EVENT(Sprint)
USER_EVENT(Steady)
USER_EVENT(StrafeLeft)
USER_EVENT(StrafeRight)
USER_EVENT(ToggleAlwaysRun)
USER_EVENT(TogglePOV)
USER_EVENT(Up)
USER_EVENT(VATS)
USER_EVENT(XButton)
USER_EVENT(YButton)
USER_EVENT(ZoomIn)
USER_EVENT(ZoomOut)
USER_EVENT(KeyDown)
USER_EVENT(KeyLeft)
USER_EVENT(KeyRight)
USER_EVENT(KeyUp)

#undef USER_EVENT

inline const BSFixedString &QMapLookMode() {
    static BSFixedString MapLookModeStr("MapLookMode");
    return MapLookModeStr;
}

}  // namespace UserEvents
