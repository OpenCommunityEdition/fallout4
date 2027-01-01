#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include <string.h>

// @f4 0x142113af0
// MenuCursor::MenuCursor   menucursor.cpp:34
namespace f4m_142113b00 {
extern SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G;

class InputEvent;
class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;
    uint32_t m_receiverId;
    BSInputEventReceiver() : m_receiverId(0xffffffff) {}
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharacterEvent(const InputEvent* apEvent);
    virtual void OnButtonEvent(const InputEvent* apEvent);

    bool m_inputEventHandlingEnabled;
    BSInputEventUser() : m_inputEventHandlingEnabled(true) {}
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent);
};

class MenuCursor;
extern "C" MenuCursor* DAT_145a67210;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM {
    uint8_t pad;
    BSTSingletonSDM() {
        DAT_145a67210 = static_cast<T*>(this);
    }
};

class MenuCursor :
    public BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>,
    public BSInputEventSingleUser
{
public:
    int iCursorPosX;
    int iCursorPosY;
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
    float fGamepadCursorSpeed;
    unsigned int uiRegisteredCursors;
    bool bForceOSCursorPos;
    bool _AllowGamepadCursorOverride;

    MenuCursor();
    virtual ~MenuCursor();
};

// src: PC_PDB_2019 0x142113b00
MenuCursor::MenuCursor()
    : iCursorPosX(0),
      iCursorPosY(0),
      iMinCursorX(0),
      iMinCursorY(0),
      iMaxCursorX(0),
      iMaxCursorY(0),
      fLeftConstraintPct(0.0f),
      fRightConstraintPct(0.0f),
      fTopConstraintPct(0.0f),
      fBottomConstraintPct(0.0f),
      fGamepadCursorSpeed(fDefaultGamepadCursorSpeed_G.uValue.f),
      _AllowGamepadCursorOverride(false)
{
}
}   // namespace f4m_142113b00

// @f4 0x142113b60
// MenuCursor::CenterCursor   menucursor.cpp:60
namespace f4m_142113b70 {
struct MenuCursor;

struct MenuCursor
{
    void CenterCursor();

    uint8_t unknown000[0x2c];
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
};

void MenuCursor_SetCursorPos(MenuCursor*, int, int);  // MenuCursor::SetCursorPos (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names, member names)
void MenuCursor::CenterCursor()
{
    float amount;
    float scale;

    amount = (float)(this->iMaxCursorY - this->iMinCursorY);
    scale = (float)(this->iMaxCursorX - this->iMinCursorX);
    MenuCursor_SetCursorPos(this, ((int)((float)this->iMaxCursorX - scale * this->fRightConstraintPct) + (int)(scale * this->fLeftConstraintPct + (float)this->iMinCursorX)) / 2, ((int)((float)this->iMaxCursorY - amount * this->fBottomConstraintPct) + (int)(amount * this->fTopConstraintPct + (float)this->iMinCursorY)) / 2);
}
}   // namespace f4m_142113b70

// @f4 0x142113cc0
// MenuCursor::ForceCenterCursor   menucursor.cpp:152
namespace f4m_142113cd0 {
extern "C" void MenuCursor_SetCursorPos(void* self, int32_t x, int32_t y);

struct FUN_142113cd0_Struct {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    int32_t unk30;
    int32_t unk34;
    int32_t unk38;
    uint8_t unk3c[0x18];
    uint8_t unk54;
};

extern "C" void MenuCursor_ForceCenterCursor(FUN_142113cd0_Struct* self)
{
    int32_t y = (self->unk38 + self->unk30) / 2;
    int32_t x = (self->unk34 + self->unk2c) / 2;
    MenuCursor_SetCursorPos(self, x, y);
    self->unk54 = 1;
}
}   // namespace f4m_142113cd0

// @f4 0x142113e40
// MenuCursor::ShouldHandleEvent   menucursor.cpp:179
namespace f4m_142113e50 {
struct FixedString142113e50 {
    const char* data;
};

// The function-local static BSFixedString "Cursor" and its guard bits.
extern FixedString142113e50 DAT_145a69010;
extern uint32_t DAT_145a69018;
// BSFixedString constructor from a C string.
void BSFixedString_ctor(FixedString142113e50* string, const char* text);
// At-exit destructor of the static string.
void QCursor_2_destroy_CursorStr();
int atexit_f(void (*function)());

// An input event; slot 2 returns its user-event name.
struct InputEvent142113e50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual const FixedString142113e50* GetUserEvent();
    char pad08[8];
    uint32_t eventType;  // 10
};

struct MenuCursor142113e50 {
    bool MenuCursor_ShouldHandleEvent(InputEvent142113e50* event);
};

// src: RTTI - MenuCursor, virtual function slot 1: handle mouse-move events (type 2) and the "Cursor" user event.
bool MenuCursor142113e50::MenuCursor_ShouldHandleEvent(InputEvent142113e50* event)
{
    if (event->eventType != 2)
    {
        if ((DAT_145a69018 & 1) == 0)
        {
            DAT_145a69018 |= 1;
            BSFixedString_ctor(&DAT_145a69010, "Cursor");
            atexit_f(QCursor_2_destroy_CursorStr);
        }
        if (event->GetUserEvent()->data != DAT_145a69010.data)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_142113e50

// @f4 0x142113eb0
// MenuCursor::HandleEvent   menucursor.cpp:186
namespace f4m_142113ec0 {
class MenuCursor;
class BSInputDeviceManager;

extern BSInputDeviceManager* DAT_145a5f668;  // the input device manager
extern int DAT_143867468;                    // the dead zone, in pixels, for cursor moves

bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* manager);         // whether the manager's test passes (cursor moves are filtered)
void MenuCursor_SetCursorPos(MenuCursor* cursor, int x, int y);      // moves the cursor to the position

// src: reasoned layout from this function: the mouse-move event (its position at +0x38)
struct CursorMouseMoveEvent {
    uint8_t unk00[0x38];
    int x;  // 38
    int y;  // 3C
};

// src: RTTI (.?AVMenuCursor@@: its BSInputEventUser part is at +0x10); fields from this function
struct MenuCursorInputView {
    void* vtable;          // MenuCursor + 10
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    int x;                 // 14 (MenuCursor + 24)
    int y;                 // 18 (MenuCursor + 28)
    uint8_t unk1C[0x45 - 0x1c];
    bool filterSmallMoves; // 45 (MenuCursor + 55)
};

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 5) and RTTI (MenuCursor). Moves the cursor to
// the event's position unless the move is filtered and stays within the dead zone on both axes.
void OnMouseMoveEvent(MenuCursorInputView* input, CursorMouseMoveEvent* event)
{
    if (BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668)) {
        if (!input->filterSmallMoves) {
            return;
        }
        if (abs(event->x - input->x) <= DAT_143867468 && abs(event->y - input->y) <= DAT_143867468) {
            return;
        }
    }
    MenuCursor_SetCursorPos(reinterpret_cast<MenuCursor*>(reinterpret_cast<char*>(input) - 0x10), event->x, event->y);
}
}   // namespace f4m_142113ec0

// @f4 0x142113f20
// MenuCursor::HandleEvent   menucursor.cpp:194
namespace f4m_142113f30 {
extern float DAT_143867480;     // mouse dead zone
extern float DAT_145b5b6d0;     // mouse scale

struct MouseEvent_142113f30
{
    char pad00[0x38];
    float deltaX;               // 0x38
    float deltaY;               // 0x3C
};

class MenuCursor;

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}
    void MenuCursor_HandleEvent(const MouseEvent_142113f30* event);

    uint64_t pad08;
    char pad10[4];
    int32_t x;                      // 0x14 (MenuCursor 0x24)
    int32_t y;                      // 0x18 (MenuCursor 0x28)
};

// src: RTTI
class MenuCursor
{
public:
    virtual ~MenuCursor() {}

    char pad08[8];
    BSInputEventUser inputUser;     // 0x10 (x/y live at 0x24/0x28)
    char pad30[0x4c - 0x30];
    float sensitivity;              // 0x4C

protected:
    void SetCursorPos(int x, int y);
    friend class BSInputEventUser;
};

void BSInputEventUser::MenuCursor_HandleEvent(const MouseEvent_142113f30* event)
{
    MenuCursor* cursor = (MenuCursor*)((char*)this - 0x10);
    float dx = event->deltaX;
    float dy = -event->deltaY;
    if (!((dx < 0.0f ? -dx : dx) >= DAT_143867480))
        dx = 0.0f;
    if (!((dy < 0.0f ? -dy : dy) >= DAT_143867480))
        dy = 0.0f;
    float newX = DAT_145b5b6d0 * dx * cursor->sensitivity + (float)x;
    float newY = DAT_145b5b6d0 * dy * cursor->sensitivity + (float)y;
    cursor->SetCursorPos((int)newX, (int)newY);
}
}   // namespace f4m_142113f30

// @f4 0x142114020
// MenuCursor::UnregisterCursor   menucursor.cpp:45
namespace f4m_142114030 {
extern void* DAT_145aa46f8;

void* BSGFxEventBuffer_GetMouseEvent(void* manager, int a, int b, int c, int d, float e, int f);
void* InterfaceStrings_QTopMenu();
void BSUIScaleformData_SendUIScaleformEvent(void* menu, void* arg);

struct Counter_142114030
{
    char pad[0x50];
    uint32_t count;

    void MenuCursor_UnregisterCursor();
};

void Counter_142114030::MenuCursor_UnregisterCursor()
{
    if (count != 0) {
        --count;
        if (count == 0) {
            void* arg = BSGFxEventBuffer_GetMouseEvent(DAT_145aa46f8, 1, 0, -1, -1, 0.0f, 0);
            BSUIScaleformData_SendUIScaleformEvent(InterfaceStrings_QTopMenu(), arg);
        }
    }
}
}   // namespace f4m_142114030

// @f4 0x1421140c0
// MenuCursor::SetCursorPos   menucursor.cpp:161
namespace f4m_1421140d0 {
struct Event_1421140d0;
struct Queue_1421140d0;
struct Factory_1421140d0;

Event_1421140d0* BSGFxEventBuffer_GetMouseEvent(Factory_1421140d0* factory, int type, int flags, int x, int y, float value, int extra);
Queue_1421140d0* InterfaceStrings_QTopMenu();
void BSUIScaleformData_SendUIScaleformEvent(Queue_1421140d0* queue, Event_1421140d0* event);
extern Factory_1421140d0* DAT_145aa46f8;

static inline int ClampToMargins(int value, int minimum, int maximum, float lowMargin, float highMargin)
{
    int range = maximum - minimum;
    int high = (int)((float)maximum - (float)range * highMargin);
    int low = (int)((float)range * lowMargin + (float)minimum);
    if (value > high)
        return high;
    if (value < low)
        return low;
    return value;
}

struct Cursor_1421140d0
{
    char pad00[0x24];
    int x;                      // 0x24
    int y;                      // 0x28
    int minX;                   // 0x2c
    int minY;                   // 0x30
    int maxX;                   // 0x34
    int maxY;                   // 0x38
    float lowMarginX;           // 0x3c
    float highMarginX;          // 0x40
    float lowMarginY;           // 0x44
    float highMarginY;          // 0x48
    char pad4c[0x50 - 0x4c];
    uint32_t listenerCount;     // 0x50

    void MenuCursor_SetCursorPos(int newX, int newY);
};

void Cursor_1421140d0::MenuCursor_SetCursorPos(int newX, int newY)
{
    x = ClampToMargins(newX, minX, maxX, lowMarginX, highMarginX);
    y = ClampToMargins(newY, minY, maxY, lowMarginY, highMarginY);
    if (listenerCount > 0)
    {
        Event_1421140d0* event = BSGFxEventBuffer_GetMouseEvent(DAT_145aa46f8, 1, 0, x, y, 0.0f, 0);
        BSUIScaleformData_SendUIScaleformEvent(InterfaceStrings_QTopMenu(), event);
    }
}
}   // namespace f4m_1421140d0
