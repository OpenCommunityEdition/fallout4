#include "bscore/bstimer.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "scaleform/gfx/gfx_event.h"

extern SettingT<INISettingCollection> fGamepadCursorDeadzone;
extern SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G;
namespace InterfaceStrings { const BSFixedString &QTopMenu(); }

SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);

MenuCursor::MenuCursor() : iCursorPosX(0), iCursorPosY(0), iMinCursorX(0), iMinCursorY(0), iMaxCursorX(0), iMaxCursorY(0),
    fLeftConstraintPct(0.0f), fRightConstraintPct(0.0f), fTopConstraintPct(0.0f), fBottomConstraintPct(0.0f),
    fGamepadCursorSpeed(fDefaultGamepadCursorSpeed_G.uValue.f), _AllowGamepadCursorOverride(false) {
}

void MenuCursor::RegisterCursor() {
    ++uiRegisteredCursors;
    RefreshCursorPos();
}

void MenuCursor::UnregisterCursor() {
    if (uiRegisteredCursors) {
        --uiRegisteredCursors;
        if (!uiRegisteredCursors)
            BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(),
                BSGFxEventBuffer::QInstance().GetMouseEvent(Scaleform::GFx::Event::MouseMove, 0, -1, -1, 0.0f, 0));
    }
}

void MenuCursor::CenterCursor() {
    float amount = iMaxCursorY - iMinCursorY;
    float scale = iMaxCursorX - iMinCursorX;
    SetCursorPos((static_cast<int>(iMaxCursorX - scale * fRightConstraintPct) + static_cast<int>(scale * fLeftConstraintPct + iMinCursorX)) / 2, (static_cast<int>(iMaxCursorY - amount * fBottomConstraintPct) + static_cast<int>(amount * fTopConstraintPct + iMinCursorY)) / 2);
}

void MenuCursor::SetCursorBounds(int aiMinX, int aiMinY, int aiMaxX, int aiMaxY) {
    iMinCursorX = aiMinX;
    iMinCursorY = aiMinY;
    iMaxCursorY = aiMaxY;
    iMaxCursorX = aiMaxX;
    CenterCursor();
}

void MenuCursor::GetCursorConstraints(float &arLeftPct, float &arRightPct, float &arTopPct, float &arBottomPct) {
    arLeftPct = fLeftConstraintPct;
    arRightPct = fRightConstraintPct;
    arTopPct = fTopConstraintPct;
    arBottomPct = fBottomConstraintPct;
}

void MenuCursor::SetCursorConstraints(float afLeftPct, float afRightPct, float afTopPct, float afBottomPct) {
    fLeftConstraintPct = afLeftPct;
    fRightConstraintPct = afRightPct;
    fTopConstraintPct = afTopPct;
    fBottomConstraintPct = afBottomPct;
    SetCursorPos(iCursorPosX, iCursorPosY);
}

void MenuCursor::SetCursorConstraintsRaw(unsigned int auiTLX, unsigned int auiTLY, unsigned int auiWidth, unsigned int auiHeight) {
    fLeftConstraintPct = static_cast<float>(auiTLX - iMinCursorX) * (1.0f / static_cast<float>(iMaxCursorX - iMinCursorX));
    fRightConstraintPct = static_cast<float>(iMaxCursorX - auiTLX - auiWidth) * (1.0f / static_cast<float>(iMaxCursorX - iMinCursorX));
    fTopConstraintPct = static_cast<float>(auiTLY - iMinCursorY) * (1.0f / static_cast<float>(iMaxCursorY - iMinCursorY));
    fBottomConstraintPct = static_cast<float>(iMaxCursorY - auiTLY - auiHeight) * (1.0f / static_cast<float>(iMaxCursorY - iMinCursorY));
    SetCursorPos(iCursorPosX, iCursorPosY);
}

void MenuCursor::ClearConstraints() {
    fLeftConstraintPct = 0.0f;
    fRightConstraintPct = 0.0f;
    fTopConstraintPct = 0.0f;
    fBottomConstraintPct = 0.0f;
}

void MenuCursor::ForceCursorPos(int aiX, int aiY) {
    SetCursorPos(aiX, aiY);
    bForceOSCursorPos = true;
}

void MenuCursor::ForceCenterCursor() {
    int y = (iMaxCursorY + iMinCursorY) / 2;
    SetCursorPos((iMaxCursorX + iMinCursorX) / 2, y);
    bForceOSCursorPos = true;
}

void MenuCursor::RefreshCursorPos() {
    if (uiRegisteredCursors > 0)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(),
            BSGFxEventBuffer::QInstance().GetMouseEvent(Scaleform::GFx::Event::MouseMove, 0, iCursorPosX, iCursorPosY, 0.0f, 0));
}

bool MenuCursor::ShouldHandleEvent(const InputEvent *apEvent) {
    if (apEvent->QEventType() != IET_CURSOR_MOVE) {
        if (const_cast<InputEvent *>(apEvent)->QUserEvent() != UserEvents::QCursor())
            return false;
    }
    return true;
}

void MenuCursor::HandleEvent(const ThumbstickEvent *apThumbstickEvent) {
    float dx = apThumbstickEvent->QXValue();
    float dy = -apThumbstickEvent->QYValue();
    if ((dx < 0.0f ? -dx : dx) < fGamepadCursorDeadzone.uValue.f)
        dx = 0.0f;
    if ((dy < 0.0f ? -dy : dy) < fGamepadCursorDeadzone.uValue.f)
        dy = 0.0f;
    SetCursorPos(static_cast<int>(appTimer.QDeltaSeconds() * dx * fGamepadCursorSpeed + iCursorPosX),
        static_cast<int>(appTimer.QDeltaSeconds() * dy * fGamepadCursorSpeed + iCursorPosY));
}

void MenuCursor::RestoreDefaultGamepadCursorSpeed() {
    fGamepadCursorSpeed = fDefaultGamepadCursorSpeed_G.Float();
}
