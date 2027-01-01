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

// @f4 0x142113c10
// MenuCursor::SetCursorBounds   menucursor.cpp:73
namespace f4m_142113c20 {
struct Object_142113c20
{
    void MenuCursor_SetCursorBounds(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    void MenuCursor_CenterCursor(); // applies the settings

    uint8_t  unk00[0x2C];
    uint32_t unk2C; // 0x2C
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    uint32_t unk38; // 0x38
};

// Stores the four settings and applies them.
void Object_142113c20::MenuCursor_SetCursorBounds(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    unk2C = a;
    unk30 = b;
    unk38 = d;
    unk34 = c;
    MenuCursor_CenterCursor();
}
}   // namespace f4m_142113c20

// @f4 0x142113c30
// MenuCursor::RefreshCursorPos   menucursor.cpp:172
namespace f4m_142113c40 {
class BSFixedString;  // src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType { MouseMove = 1 };  // src: PDB 1.10.155
};
class MouseEvent : public Event {};
}  // namespace GFx
}  // namespace Scaleform

class BSGFxEventBuffer {  // src: PDB 1.10.155
public:
    Scaleform::GFx::MouseEvent* GetMouseEvent(Scaleform::GFx::Event::EventType eventType, unsigned int arg2, int cursorX, int cursorY, float arg5, unsigned int arg6);
};

extern "C" BSGFxEventBuffer* DAT_145aa46f8;  // BSGFxEventBuffer::pinstanceS

namespace InterfaceStrings {  // src: PDB 1.10.155
const BSFixedString& QTopMenu();  // src: PC_PDB_2019 0x14204c750
}  // namespace InterfaceStrings

class BSUIScaleformData {  // src: PDB 1.10.155
public:
    static void SendUIScaleformEvent(const BSFixedString& eventName, Scaleform::GFx::Event* event);  // src: PC_PDB_2019 0x14204fd90
};

class MenuCursor {  // src: PDB 1.10.155
public:
    void RefreshCursorPos();  // src: PC_PDB_2019 0x142113c40

private:
    char _pad0[0x24];
    int iCursorPosX;                 // 0x24
    int iCursorPosY;                 // 0x28
    int iMinCursorX;                 // 0x2c
    int iMinCursorY;                 // 0x30
    int iMaxCursorX;                 // 0x34
    int iMaxCursorY;                 // 0x38
    float fLeftConstraintPct;        // 0x3c
    float fRightConstraintPct;       // 0x40
    float fTopConstraintPct;         // 0x44
    float fBottomConstraintPct;      // 0x48
    float fGamepadCursorSpeed;       // 0x4c
    unsigned int uiRegisteredCursors;  // 0x50
    bool bForceOSCursorPos;          // 0x54
    bool _AllowGamepadCursorOverride;  // 0x55
};

void MenuCursor::RefreshCursorPos()
{
    if (uiRegisteredCursors > 0) {
        Scaleform::GFx::MouseEvent* mouseEvent = DAT_145aa46f8->GetMouseEvent(
            Scaleform::GFx::Event::MouseMove, 0, iCursorPosX, iCursorPosY, 0.0f, 0);
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), mouseEvent);
    }
}
}   // namespace f4m_142113c40

// @f4 0x142113ca0
// MenuCursor::ForceCursorPos   menucursor.cpp:143
namespace f4m_142113cb0 {
// An object with a byte flag at +0x54.  src: reasoned name
struct Object {
    char unknown000[0x54];
    uint8_t flag;

    void MenuCursor_ForceCursorPos();
};

void MenuCursor_SetCursorPos(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::MenuCursor_ForceCursorPos()
{
    MenuCursor_SetCursorPos(this);
    flag = 1;
}
}   // namespace f4m_142113cb0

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

// @f4 0x142113d00
// MenuCursor::GetCursorConstraints   menucursor.cpp:89
namespace f4m_142113d10 {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;

struct Object
{
	char pad00[0x3c];
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};



Arg4* MenuCursor_GetCursorConstraints(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4)
{
	apArg1->u0 = apThis->u3c;
	apArg2->u0 = apThis->u40;
	apArg3->u0 = apThis->u44;
	apArg4->u0 = apThis->u48;
	return apArg4;
}
}   // namespace f4m_142113d10

// @f4 0x142113d30
// MenuCursor::SetCursorConstraints   menucursor.cpp:103
namespace f4m_142113d40 {
uint64_t MenuCursor_SetCursorPos(float, uint32_t, uint32_t);

uint64_t MenuCursor_SetCursorConstraints(uint64_t arg1, float arg2, float arg3, float arg4, float arg5)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
    *reinterpret_cast<float*>(arg1 + 0x3c) = arg2;
    *reinterpret_cast<float*>(arg1 + 0x40) = arg3;
    *reinterpret_cast<float*>(arg1 + 0x44) = arg4;
    *reinterpret_cast<float*>(arg1 + 0x48) = arg5;
    return MenuCursor_SetCursorPos(arg5, value2, value1);
}
}   // namespace f4m_142113d40

// @f4 0x142113d60
// MenuCursor::SetCursorConstraintsRaw   menucursor.cpp:119
namespace f4m_142113d70 {
struct MenuCursor;

struct MenuCursor
{
    void SetCursorConstraintsRaw(uint32_t, uint32_t, uint32_t, uint32_t);

    uint8_t unknown000[0x24];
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
};

void MenuCursor_SetCursorPos(MenuCursor*, int, int);  // MenuCursor::SetCursorPos (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void MenuCursor::SetCursorConstraintsRaw(uint32_t tLX, uint32_t tLY, uint32_t width, uint32_t height)
{
    float amount;

    amount = 1.0f / (float)(this->iMaxCursorX - this->iMinCursorX);
    this->fLeftConstraintPct = (float)(tLX - this->iMinCursorX) * amount;
    this->fRightConstraintPct = (float)(this->iMaxCursorX - tLX - width) * amount;
    amount = 1.0f / (float)(this->iMaxCursorY - this->iMinCursorY);
    this->fTopConstraintPct = (float)(tLY - this->iMinCursorY) * amount;
    this->fBottomConstraintPct = (float)(this->iMaxCursorY - tLY - height) * amount;
    MenuCursor_SetCursorPos(this, this->iCursorPosX, this->iCursorPosY);
}
}   // namespace f4m_142113d70

// @f4 0x142113e20
// MenuCursor::ClearConstraints   menucursor.cpp:130
namespace f4m_142113e30 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x3c];
	unsigned __int64 u3c;
	unsigned __int64 u44;
};
#pragma pack(pop)

void MenuCursor_ClearConstraints(Object* apThis)
{
	apThis->u3c = 0;
	apThis->u44 = 0;
}
}   // namespace f4m_142113e30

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

// @f4 0x142113fb0
// MenuCursor::RegisterCursor   menucursor.cpp:38
namespace f4m_142113fc0 {
extern "C" void* DAT_145aa46f8;
extern "C" void* BSGFxEventBuffer_GetMouseEvent(void* a, int b, int c, int d, int e, float f, int g);
extern "C" void* InterfaceStrings_QTopMenu();
extern "C" void BSUIScaleformData_SendUIScaleformEvent(void* a, void* b);

struct Cls_142113fc0 {
    uint8_t unk00[0x24];
    int unk24;
    int unk28;
    uint8_t unk2c[0x24];
    int unk50;
};

extern "C" void MenuCursor_RegisterCursor(Cls_142113fc0* self)
{
    if (++self->unk50 == 0) {
        return;
    }
    int eax = self->unk28;
    int r9d = self->unk24;
    void* rcx = DAT_145aa46f8;
    void* rbx = BSGFxEventBuffer_GetMouseEvent(rcx, 1, 0, r9d, eax, 0.0f, 0);
    void* rax = InterfaceStrings_QTopMenu();
    BSUIScaleformData_SendUIScaleformEvent(rax, rbx);
}
}   // namespace f4m_142113fc0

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

// @f4 0x1421140a0
// MenuCursor::RestoreDefaultGamepadCursorSpeed   menucursor.cpp:206
namespace f4m_1421140b0 {
struct Object;

struct Object
{
	char pad00[0x4c];
	float f4c;
};

extern float DAT_143867450;

void MenuCursor_RestoreDefaultGamepadCursorSpeed(Object* apThis)
{
	float v0 = DAT_143867450;
	apThis->f4c = v0;
}
}   // namespace f4m_1421140b0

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

// @f4 0x1421142a0
// MenuCursor::`scalar deleting destructor'
namespace f4m_1421142b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a67210;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Singleton holder: clears the instance pointer when destroyed.
struct CursorSingleton_1421142b0
{
    ~CursorSingleton_1421142b0() { DAT_145a67210 = 0; }
};

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}
    uint64_t pad2;
};

// src: RTTI
class MenuCursor : public CursorSingleton_1421142b0
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    virtual ~MenuCursor() {}

    void* MenuCursor_scalar_deleting_destructor(uint32_t flags);

    uint64_t pad08;                 // 0x08
    BSInputEventUser inputUser;     // 0x10
};

void* MenuCursor::MenuCursor_scalar_deleting_destructor(uint32_t flags)
{
    this->MenuCursor::~MenuCursor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1421142b0
