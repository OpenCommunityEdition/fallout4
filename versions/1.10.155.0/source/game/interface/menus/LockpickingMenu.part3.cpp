#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14129c930
// LockpickingMenu::HandleEvent   lockpickingmenu.cpp:1012
namespace f4m_14129c940 {
class BSFixedString;
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class LockpickingButtonEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint8_t unk08[0x1c];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

// src: RTTI (LockpickingMenu's input handler base at +0x10); fields from this function
struct LockpickingInputHandlerView {
    uint8_t unk000[0x1a2];
    bool unk1A2;   // 1A2 (set: the rotate control is ignored)
};

extern const void* strRotatePick_f;   // the rotate control (a BSFixedString)
extern const void* strRotateLock_f;   // the pick control (a BSFixedString)
extern float DAT_143808778;         // the rotate speed
extern float DAT_145b5b6d4;         // the frame time
void LockpickingMenu_RotateLockpick(LockpickingMenu* menu, float amount);   // rotates the lock
void LockpickingMenu_RotateLockInputHelper(LockpickingMenu* menu, float value);    // turns the pick

// src: RTTI (slot 4 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// Rotates the lock by the cubed thumbstick value (scaled by speed and frame time) for the rotate control, or turns the
// pick for the pick control, and marks the event handled.
void LockpickingMenu_HandleEvent(LockpickingInputHandler* handler, LockpickingButtonEvent* event)
{
    if (!reinterpret_cast<LockpickingInputHandlerView*>(handler)->unk1A2 &&
        *reinterpret_cast<const void* const*>(event->v02()) == strRotatePick_f) {
        float value = event->value;
        LockpickingMenu_RotateLockpick(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), value * value * value * DAT_143808778 * DAT_145b5b6d4);
        event->handled = 2;
        return;
    }
    if (*reinterpret_cast<const void* const*>(event->v02()) == strRotateLock_f) {
        LockpickingMenu_RotateLockInputHelper(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), event->value);
    }
    event->handled = 2;
}
}   // namespace f4m_14129c940

// @f4 0x14129c9e0
// LockpickingMenu::HandleEvent   lockpickingmenu.cpp:1055
namespace f4m_14129c9f0 {
class LockpickingMenu;

// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct LockpickControlName {
    const char* data;
};

extern LockpickControlName strRotatePick_f;  // the control the menu turns the pick with
extern float DAT_143808790;               // mouse-to-pick scale
extern float DAT_145b5b6d4;               // pick sensitivity setting

// src: modding community (MouseMoveEvent: InputEvent with the handled state at +0x24, mouse X at +0x38; slot 2
// gives the user-event name)
class LockpickMouseMoveEvent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const LockpickControlName* GetUserEvent();  // slot 2

    uint8_t unk08[0x1c];
    int handled;     // 24 (2 = stop)
    uint8_t unk28[0x10];
    int mouseInputX; // 38
};

// src: RTTI (.?AVLockpickingMenu@@: its BSInputEventUser part is at +0x10); fields from this function
struct LockpickingMenuInputView {
    uint8_t unk000[0x1a2];
    bool busy;  // 1A2 (LockpickingMenu + 1B2)
};

void LockpickingMenu_RotateLockpick(LockpickingMenu* menu, float delta);  // turns the pick

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 6) and RTTI (LockpickingMenu). Turns the pick by
// the horizontal mouse move when the move is the pick control and the menu is not busy; the event stops here.
void OnMouseMoveEvent(LockpickingMenuInputView* input, LockpickMouseMoveEvent* event)
{
    if (!input->busy) {
        if (event->GetUserEvent()->data == strRotatePick_f.data) {
            LockpickingMenu_RotateLockpick(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(input) - 0x10),
                          (float)event->mouseInputX * DAT_143808790 * DAT_145b5b6d4);
        }
    }
    event->handled = 2;
}
}   // namespace f4m_14129c9f0

// @f4 0x14129ca60
// LockpickingMenu::HandleEvent   lockpickingmenu.cpp:978
namespace f4m_14129ca70 {
class BSFixedString;
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class LockpickingButtonEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint8_t unk08[0x1c];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

extern const void* strRotateLock_f;   // the control handled here (a BSFixedString)
void LockpickingMenu_RotateLockInputHelper(LockpickingMenu* menu, float value);                                   // turns the pick
bool IMenu_ShouldHandleEvent(LockpickingInputHandler* handler, LockpickingButtonEvent* event);       // the base check
void IMenu_HandleEvent(LockpickingInputHandler* handler, LockpickingButtonEvent* event);       // the base handling

// src: RTTI (slot 8 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// For its control, turns the pick by the event's value and marks the event handled; other events go to the base.
void LockpickingMenu_HandleEvent_2(LockpickingInputHandler* handler, LockpickingButtonEvent* event)
{
    if (*reinterpret_cast<const void* const*>(event->v02()) == strRotateLock_f) {
        LockpickingMenu_RotateLockInputHelper(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), event->value);
        event->handled = 2;
        return;
    }
    if (IMenu_ShouldHandleEvent(handler, event)) {
        IMenu_HandleEvent(handler, event);
    }
}
}   // namespace f4m_14129ca70
