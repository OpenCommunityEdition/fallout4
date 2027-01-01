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
