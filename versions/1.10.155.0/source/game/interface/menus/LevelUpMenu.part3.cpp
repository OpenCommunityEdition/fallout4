#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b38cc0
// LevelUpMenu::HandleEvent   levelupmenu.cpp:523
namespace f4m_140b38cd0 {
// src: PDB 1.10.155 ButtonEvent
struct ButtonEvent {
    void** vtable;
    char reserved0[0x1c];
    int eHandled;
    char reserved1[0x10];
    float fValue;
    float fHeldDownSecs;
};

typedef BSFixedString* UserEventFn(void*);

// Returns the event's interned user-event name. // src: PDB 1.10.155
static inline BSFixedString* userEvent(ButtonEvent* apEvent)
{
    return ((UserEventFn**)apEvent->vtable)[2](apEvent);
}

// src: PDB 1.10.155 LevelUpMenu
struct LevelUpMenu {
    void HandleEvent(ButtonEvent* apEvent); // src: PDB 1.10.155
};

extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d1c0d0[];
extern const char DAT_142d1c0d8[];
extern BSFixedString DAT_1458d4170;
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_145a673a0;
extern unsigned DAT_145a673a8;
extern BSFixedString DAT_145a673b0;
extern unsigned DAT_145a673b8;
extern BSFixedString strCurrZoomDirection;
extern unsigned DAT_145a673f0;

extern void BSFixedString_ctor(void* aString);
extern void BSFixedString_ctor_2(void* aString, const void* aSource);
extern void BSFixedString_op_assign(void* aString, const void* aSource);
extern BSFixedString* BSFixedString_QEmptyString();
extern void LevelUpMenu_ZoomGrid(void* aMenu, float aDelta);
extern const BSFixedString* UserEvents_QZoomOut();
extern bool IMenu_ShouldHandleEvent(void* aMenu, void* apEvent);
extern void IMenu_HandleEvent(void* aMenu, void* apEvent);
extern void atexit_f(void (*aCleanup)());
extern void HandleEvent_2_destroy_strCurrZoomDirection();
extern void QZoomIn_2_destroy_ZoomInStr();
extern void QZoomOut_2_destroy_ZoomOutStr();
extern void QEmptyString_2_destroy_empty();

void LevelUpMenu::HandleEvent(ButtonEvent* apEvent)
{
    unsigned guard;
    const BSFixedString* firstZoomDirection;
    float step;
    const BSFixedString* source;
    const BSFixedString* secondZoomDirection;

    guard = DAT_145a673f0;
    if ((guard & 1) == 0) {
        DAT_145a673f0 = guard | 1;
        BSFixedString_ctor(&strCurrZoomDirection);
        atexit_f(HandleEvent_2_destroy_strCurrZoomDirection);
    }
    guard = DAT_145a673a8;
    if ((guard & 1) == 0) {
        DAT_145a673a8 = guard | 1;
        BSFixedString_ctor_2(&DAT_145a673a0, DAT_142d1c0d0);
        atexit_f(QZoomIn_2_destroy_ZoomInStr);
    }
    if (userEvent(apEvent)->pData == DAT_145a673a0.pData)
        goto zoomKey;
    guard = DAT_145a673b8;
    if ((guard & 1) == 0) {
        DAT_145a673b8 = guard | 1;
        BSFixedString_ctor_2(&DAT_145a673b0, DAT_142d1c0d8);
        atexit_f(QZoomOut_2_destroy_ZoomOutStr);
    }
    if (userEvent(apEvent)->pData != DAT_145a673b0.pData)
        goto baseHandle;

zoomKey:
    if (apEvent->fValue != 0.0f) {
        if (apEvent->fHeldDownSecs == 0.0f) {
            guard = DAT_1458d4178;
            if ((guard & 1) == 0) {
                DAT_1458d4178 = guard | 1;
                BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
                atexit_f(QEmptyString_2_destroy_empty);
            }
            if (strCurrZoomDirection.pData != DAT_1458d4170.pData)
                goto heldBranch;
            firstZoomDirection = UserEvents_QZoomOut();
            step = (userEvent(apEvent)->pData == firstZoomDirection->pData) ? DAT_142c4b1f0 : DAT_142c48d60;
            LevelUpMenu_ZoomGrid((char*)this - 16, step);
            source = userEvent(apEvent);
            goto assignSource;
        }
heldBranch:
        if (apEvent->fValue != 0.0f) {
            if (apEvent->fHeldDownSecs >= 0.0f &&
                (strCurrZoomDirection.pData == userEvent(apEvent)->pData ||
                 strCurrZoomDirection.pData == BSFixedString_QEmptyString()->pData)) {
                secondZoomDirection = UserEvents_QZoomOut();
                step = (userEvent(apEvent)->pData == secondZoomDirection->pData) ? DAT_142c4b1f0 : DAT_142c48d60;
                LevelUpMenu_ZoomGrid((char*)this - 16, step);
                goto setHandled;
            }
            if (apEvent->fValue != 0.0f)
                goto setHandled;
        }
    }
    if (apEvent->fHeldDownSecs < 0.0f ||
        !(strCurrZoomDirection.pData == userEvent(apEvent)->pData ||
          strCurrZoomDirection.pData == BSFixedString_QEmptyString()->pData))
        goto setHandled;
    LevelUpMenu_ZoomGrid((char*)this - 16, 0.0);
    BSFixedString_op_assign(&strCurrZoomDirection, BSFixedString_QEmptyString());
    goto setHandled;
assignSource:
    BSFixedString_op_assign(&strCurrZoomDirection, source);
setHandled:
    apEvent->eHandled = 2;
baseHandle:
    if (IMenu_ShouldHandleEvent(this, apEvent))
        IMenu_HandleEvent(this, apEvent);
}
}   // namespace f4m_140b38cd0

// @f4 0x140b3a560
// nsLevelUpMenu::TickLevelUpReminder   levelupmenu.cpp:70
namespace f4m_140b3a570 {
// src: PC_PDB_2019 0x140b3a570
// Game/Interface/Menus/LevelUpMenu.cpp

extern bool DAT_145a67388;
extern float nsLevelUpMenu_LevelUpReminderTimer;
extern float DAT_145a67384;
extern float DAT_145b5b6d4;
extern float DAT_142c4b194;
extern const char* DAT_14372fd40;
extern unsigned int DAT_14372fd28;

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apText, const char* apSound, bool aUnk1, bool aUnk2);
}

namespace nsLevelUpMenu
{
void TickLevelUpReminder()
{
    if (!DAT_145a67388)
        return;

    nsLevelUpMenu_LevelUpReminderTimer -= DAT_145b5b6d4;
    if (nsLevelUpMenu_LevelUpReminderTimer < 0.0f)
        nsLevelUpMenu_LevelUpReminderTimer = 0.0f;
    if (nsLevelUpMenu_LevelUpReminderTimer == 0.0f)
    {
        SendHUDMessage::ShowHUDMessage(DAT_14372fd40, nullptr, true, true);
        DAT_145a67388 = true;
        float fDuration = (float)DAT_14372fd28 * DAT_142c4b194;
        nsLevelUpMenu_LevelUpReminderTimer = fDuration;
        DAT_145a67384 = fDuration;
    }
}
}
}   // namespace f4m_140b3a570
