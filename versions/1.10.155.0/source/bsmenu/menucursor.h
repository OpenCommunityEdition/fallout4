#pragma once
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"

class CursorMoveEvent;
class InputEvent;
class MenuCursor;
class ThumbstickEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class MenuCursor : public BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>, public BSInputEventSingleUser {
public:
    MenuCursor();
    virtual ~MenuCursor() {}
    int QCursorX() const { return iCursorPosX; }
    int QCursorY() const { return iCursorPosY; }
    void CenterCursor();
    void SetCursorBounds(int aiMinX, int aiMinY, int aiMaxX, int aiMaxY);
    void RefreshCursorPos();
    void ForceCursorPos(int aiX, int aiY);
    void ForceCenterCursor();
    bool HasCursorConstraints() const {
        return 0.0f != fLeftConstraintPct || 0.0f != fRightConstraintPct || 0.0f != fTopConstraintPct || 0.0f != fBottomConstraintPct;
    }
    void GetCursorConstraints(float & arLeftPct, float & arRightPct, float & arTopPct, float & arBottomPct);
    void SetCursorConstraints(float afLeftPct, float afRightPct, float afTopPct, float afBottomPct);
    void SetCursorConstraintsRaw(unsigned int auiTLX, unsigned int auiTLY, unsigned int auiWidth, unsigned int auiHeight);
    void ClearConstraints();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apCursorEvent);
    virtual void HandleEvent(const CursorMoveEvent * apCursorEvent);
    void RegisterCursor();
    void UnregisterCursor();
    bool QCursorsRegistered() const { return uiRegisteredCursors > 0; }
    bool GetShouldForceOSCursor() {
        bool bForceOSCursorPos2 = bForceOSCursorPos;
        bForceOSCursorPos = false;
        return bForceOSCursorPos2;
    }
    void SetGamepadCursorSpeed(float afCursorSpeed) { fGamepadCursorSpeed = afCursorSpeed; }
    void RestoreDefaultGamepadCursorSpeed();
    void EnableGamepadCursorOverride() { _AllowGamepadCursorOverride = true; }
    void DisableGamepadCursorOverride() { _AllowGamepadCursorOverride = false; }
protected:
    void SetCursorPos(int aiX, int aiY);
    int iCursorPosX;  // 0x24
    int iCursorPosY;  // 0x28
    int iMinCursorX;  // 0x2c
    int iMinCursorY;  // 0x30
    int iMaxCursorX;  // 0x34
    int iMaxCursorY;  // 0x38
    float fLeftConstraintPct;  // 0x3c
    float fRightConstraintPct;  // 0x40
    float fTopConstraintPct;  // 0x44
    float fBottomConstraintPct;  // 0x48
    float fGamepadCursorSpeed;  // 0x4c
    unsigned int uiRegisteredCursors;  // 0x50
    bool bForceOSCursorPos;  // 0x54
    bool _AllowGamepadCursorOverride;  // 0x55
};
