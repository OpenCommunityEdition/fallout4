#include "bscore/bstarray.h"
#include "bscore/bstvalueevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/ui.h"
#include "bsmovie/movieplayer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menucontrols.local.h"
#include "game/interface/menus/holotapemenu.local.h"
#include "game/interface/menus/pipboymenu.h"
#include "game/interface/pipboymanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/src/kernel/sf_keycodes.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSSaveLoadManager *pSaveLoadManager;
extern SettingT<GameSettingCollection> sPipboyUnavailable;
extern SettingT<INISettingCollection> fPipboyLightDelay;
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }
namespace PowerArmor { BGSKeyword *GetPipboyLightOverrideKeyword(); }
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
namespace InterfaceStrings { const BSFixedString &QTopMenu(); }
namespace UIUtils { void UpdateGamepadDependentButtonCodes(bool abUsingGamepad); }
#undef BS_FILE
#define BS_FILE "Interface\\MenuControls.cpp"
extern MoviePlayer *pMoviePlayer;

SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);

MenuControls::MenuControls() : pConvertHandler(0), pDisconnectHandler(0), pClickHandler(0), pQuickSaveLoadHandler(0),
    pMenuOpenHandler(0), pScreenshotHandler(0), pCameraZoomHandler(0), pPipboyHandler(0) {
    RegisterHandlers();
}

bool MenuControls::ShouldProcessMenuInput() {
    return !(pMoviePlayer && pMoviePlayer->GetPlaying() && !pMoviePlayer->GetPlayingBackground());
}

void MenuControls::RegisterHandler(BSInputEventUser *apHandler) {
    if (apHandler) {
        apHandler->SetInputEventHandlingEnabled(true);
        HandlersA.Add(apHandler);
    }
}

void GFxConvertHandler::HandleEvent(const CharacterEvent *apEvent) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 142);
    Scaleform::GFx::CharEvent *pevent = BSGFxEventBuffer::QInstance().GetCharEvent(apEvent->QChar(), 0);
    if (pevent)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), pevent);
    apEvent->SetHandled_Continue();
}

void GFxConvertHandler::HandleDirectionalEvent(DIRECTION_VAL aeDir, bool abPressed) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 152);
    Scaleform::Key::Code ecode = Scaleform::Key::KeyCount;
    int type = abPressed ? 5 : 6;
    switch (aeDir) {
    case DV_UP:
        ecode = Scaleform::Key::Up;
        break;
    case DV_RIGHT:
        ecode = Scaleform::Key::Right;
        break;
    case DV_DOWN:
        ecode = Scaleform::Key::Down;
        break;
    case DV_LEFT:
        ecode = Scaleform::Key::Left;
        break;
    }
    Scaleform::GFx::KeyEvent *pevent = BSGFxEventBuffer::QInstance().GetKeyEvent(static_cast<Scaleform::GFx::Event::EventType>(type),
        ecode, 0, 0, 0);
    if (pevent)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), pevent);
}

bool DisconnectHandler::ShouldHandleEvent(const InputEvent *apEvent) {
    return apEvent->QEventType() == IET_DEVICE_CONNECT;
}

void DisconnectHandler::HandleEvent(const DeviceConnectEvent *apEvent) {
    UI::QInstance().UpdateControllerType();
    bool bconnected = apEvent->QConnected();
    UIUtils::UpdateGamepadDependentButtonCodes(bconnected);
    ControlMap::QInstance().SetIgnoreKeyboardMouse(bconnected);
    apEvent->SetHandled_Continue();
}

void ClickHandler::HandleEvent(const ButtonEvent *apEvent) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    if (const_cast<ButtonEvent *>(apEvent)->QJustPressed() || (apEvent->QAnalogValue() == 0.0f && apEvent->QHeldDownSecs() >= 0.0f)) {
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(),
            BSGFxEventBuffer::QInstance().GetMouseEvent(static_cast<Scaleform::GFx::Event::EventType>(const_cast<ButtonEvent *>(apEvent)->QJustPressed() ? 2 : 3), 0, MenuCursor::QInstance().QCursorX(), MenuCursor::QInstance().QCursorY(), 0.0f, 0));
        apEvent->SetHandled_Continue();
    }
}

CameraZoomHandler::CameraZoomHandler() : fDisablePipboyOnZoomTimer(0.0f) {}

PipboyHandler::PipboyHandler() : bButtonHoldDebounce(false), bPressRegistered(false) {
}

bool PipboyHandler::IsValidPipboyOpenEvent(const BSFixedString &arEventName) {
    if (operator!=(arEventName, UserEvents::QPipboy())) {
        if (operator!=(arEventName, UserEvents::QQuickStats())) {
            if (operator!=(arEventName, UserEvents::QQuickInventory())) {
                if (operator!=(arEventName, UserEvents::QQuickData())) {
                    if (operator!=(arEventName, UserEvents::QQuickMap())) {
                        if (operator!=(arEventName, UserEvents::QQuickRadio()))
                            return false;
                    }
                }
            }
        }
    }
    return true;
}

void PipboyHandler::HandleEvent(const ButtonEvent *apEvent) {
    bool pipboyDisabled = false;
    if (apEvent->QAnalogValue() == 0.0f && apEvent->QHeldDownSecs() >= 0.0f && !apEvent->QEventType()
        && IsValidPipboyOpenEvent(apEvent->QRawUserEvent()) && !BSInputEnableManager::QInstance().UserEventEnabled(256)) {
        UI *ui = &UI::QInstance();
        if (!ui->GetMenuOpen(InterfaceStrings::QTerminalMenu())) {
            SendHUDMessage::ShowHUDMessage(sPipboyUnavailable.uValue.str, 0, true, true);
            pipboyDisabled = true;
        }
    }
    if (!pPlayer || pPlayer->GetUnderAIControl())
        return;
    if (apEvent->QAnalogValue() != 0.0f && apEvent->QHeldDownSecs() == 0.0f) {
        bButtonHoldDebounce = false;
        bPressRegistered = true;
        apEvent->SetHandled_Continue();
    }
    if (bPressRegistered && !bButtonHoldDebounce) {
        const BSFixedString &pipboy = UserEvents::QPipboy();
        if (operator==(const_cast<ButtonEvent *>(apEvent)->QUserEvent(), pipboy) && (apEvent->QAnalogValue() != 0.0f
            && apEvent->QHeldDownSecs() >= fPipboyLightDelay.uValue.f)) {
            if (BSInputEnableManager::QInstance().OtherEventEnabled(64)) {
                bool allowLight = true;
                if (PowerArmor::QActorInPowerArmor(*pPlayer)) {
                    PlayerCharacter *player = pPlayer;
                    allowLight = player->WornHasKeyword(PowerArmor::GetPipboyLightOverrideKeyword());
                }
                if (allowLight) {
                    TaskQueueInterface::GetInstance()->QueueTogglePipboyLight();
                    apEvent->SetHandled_Stop();
                }
            }
            bButtonHoldDebounce = true;
        }
    }
    if (apEvent->QAnalogValue() == 0.0f && apEvent->QHeldDownSecs() >= 0.0f) {
        if (!bButtonHoldDebounce && bPressRegistered) {
            Actor *pactor = pPlayer->GetActorDoingPlayerCommand();
            if (pactor) {
                if (pPlayer->GetCurrentAIProcess()->QCommandType() != COMMAND_HEAL) {
                    pactor->SetCommandState(false, false);
                    if (pactor->GetCurrentAIProcess() && !pactor->GetCurrentAIProcess()->GetCommandPackage())
                        pPlayer->GetCurrentAIProcess()->QueueDialogueToSay(pPlayer, DT_COMMANDDIALOGUE, DST_COMMANDDIALOGUE_RELEASE, 0,
                            pactor);
                }
                apEvent->SetHandled_Stop();
            } else if (!GetPipboyBlocked() && !pipboyDisabled) {
                pSaveLoadManager->BufferSceneScreenShot();
                PipboyMenu::UpdateStoredPipboyPage(const_cast<ButtonEvent *>(apEvent)->QUserEvent());
                PipboyManager *manager = &PipboyManager::QInstance();
                manager->PlayPipboyOpenAnim(InterfaceStrings::QPipboyMenu());
                apEvent->SetHandled_Stop();
            }
        }
        bButtonHoldDebounce = false;
        bPressRegistered = false;
    }
}

ScreenshotHandler::ScreenshotHandler() {
    InputEventHandlingEnabled = true;
    bScreenshotQueued = false;
    bMultiScreenshotQueued = false;
}

void ScreenshotHandler::HandleEvent(const ButtonEvent *apEvent) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 646);
    bool bResult = apEvent->QAnalogValue() == 0.0f && apEvent->QHeldDownSecs() >= 0.0f;
    if (bResult)
        bScreenshotQueued = operator==(const_cast<ButtonEvent *>(apEvent)->QUserEvent(), UserEvents::QScreenshot());
    apEvent->SetHandled_Stop();
}

void MenuControls::PerFrameReset() {
    MenuOpenHandler::bMenuOpenedThisFrame = false;
}

bool MenuControls::IsScreenshotQueued() {
    if (pScreenshotHandler && pScreenshotHandler->bScreenshotQueued) {
        pScreenshotHandler->bScreenshotQueued = false;
        return true;
    }
    return false;
}

bool MenuControls::IsMultiScreenshotQueued() {
    if (pScreenshotHandler && pScreenshotHandler->bMultiScreenshotQueued) {
        pScreenshotHandler->bMultiScreenshotQueued = false;
        return true;
    }
    return false;
}

bool MenuControls::QueueScreenshot() {
    if (pScreenshotHandler && !pScreenshotHandler->bScreenshotQueued) {
        pScreenshotHandler->bScreenshotQueued = true;
        return true;
    }
    return false;
}
