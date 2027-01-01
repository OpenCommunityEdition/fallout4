#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsgfxeventbuffer.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_event.h"

namespace InterfaceStrings { const BSFixedString &QTopMenu(); }
extern SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G;

SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);

void MenuCursor::RegisterCursor() {
    ++uiRegisteredCursors;
    if (uiRegisteredCursors != 0)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(),
            BSGFxEventBuffer::QInstance().GetMouseEvent(Scaleform::GFx::Event::MouseMove, 0, iCursorPosX, iCursorPosY, 0.0f, 0));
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

void MenuCursor::RefreshCursorPos() {
    if (uiRegisteredCursors > 0)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(),
            BSGFxEventBuffer::QInstance().GetMouseEvent(Scaleform::GFx::Event::MouseMove, 0, iCursorPosX, iCursorPosY, 0.0f, 0));
}

void MenuCursor::RestoreDefaultGamepadCursorSpeed() {
    fGamepadCursorSpeed = fDefaultGamepadCursorSpeed_G.Float();
}
