#include "f4_common.h"
#include <windows.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409e6000
// BSIdleInputWatcher::ProcessEvent   bsidleinputwatcher.cpp:97
namespace f4m_1409e6010 {
void* InterfaceStrings_QLoadingMenu();
void* InterfaceStrings_QConsole();
void* InterfaceStrings_QMainMenu();

struct Key_1409e6010
{
    void* value;
    uint8_t flag;
};

struct State_1409e6010
{
    uint8_t unk00[0x68];
    uint64_t tick;
    uint8_t counter;
};

int BSIdleInputWatcher_ProcessEvent(State_1409e6010* state, Key_1409e6010* key)
{
    void* a = *(void**)InterfaceStrings_QLoadingMenu();
    if (key->value == a)
        goto matched;

    void* b = *(void**)InterfaceStrings_QConsole();
    if (key->value == b)
        goto matched;

    void* c = *(void**)InterfaceStrings_QMainMenu();
    if (key->value != c)
        return 0;

matched:
    if (key->flag != 0)
    {
        ++state->counter;
        return 0;
    }

    if (state->counter != 0)
        --state->counter;

    state->tick = GetTickCount64();
    return 0;
}
}   // namespace f4m_1409e6010

// @f4 0x1409e6080
// BSIdleInputWatcher::ResetInputTime   bsidleinputwatcher.cpp:78
namespace f4m_1409e6090 {
// src: reasoned name. An object with a tick stamp at +0x78 and a frozen flag at +0x81.
struct TickStampOwner {
    char unk00[0x78];
    ULONGLONG stamp;  // 78
    char unk80;
    bool frozen;      // 81
};

// src: reasoned name. Stamps the object with the current tick count unless it is frozen.
void BSIdleInputWatcher_ResetInputTime(TickStampOwner* owner)
{
    if (!owner->frozen) {
        owner->stamp = GetTickCount64();
    }
}
}   // namespace f4m_1409e6090

// @f4 0x1409e60b0
// BSIdleInputWatcher::PerformInputProcessing   bsidleinputwatcher.cpp:34
namespace f4m_1409e60c0 {
// src: PC_PDB_2019 0x1409e60c0

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

class BSInputEnableManager {
public:
    bool UserEventEnabled(uint32_t auiFlags) const;
};

struct IdleInputEvent {
    bool bIdle;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
    virtual void PerformInputProcessing(const class InputEvent* apQueueHead);

    bool bEnabled;
};

struct MenuOpenCloseEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint32_t eDevice;
    int32_t iDeviceID;
    uint32_t eEventType;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    int32_t eHandled;
};

struct InputStateInner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiState;
};

struct InputStateHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    InputStateInner* pInner;
};

extern InputStateHolder* pMoviePlayer;
extern BSInputEnableManager* DAT_1458d0780;
extern void* DAT_145a5f668;
extern bool bresetWhenAble;
extern float DAT_143759740;

extern "C" bool BSInputDeviceManager_IsGamepadConnected(void* apDeviceManager);

class BSIdleInputWatcher : public BSInputEventReceiver,
                           public BSTEventSink<MenuOpenCloseEvent> {
public:
    uint64_t unk18;
    BSTEventSource<IdleInputEvent> kEventSource;
    uint64_t uiLastInputTime;
    uint8_t byDisableCount;
    bool bIsInputIdle;

private:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
};

void BSIdleInputWatcher::PerformInputProcessing(const InputEvent* apQueueHead) {
    if (byDisableCount != 0 ||
        (pMoviePlayer->pInner != 0 && pMoviePlayer->pInner->uiState != 0) ||
        !DAT_1458d0780->UserEventEnabled(3)) {
        if (!bresetWhenAble) {
            bresetWhenAble = true;
        }
        return;
    }

    if (bresetWhenAble) {
        if (!bIsInputIdle) {
            uiLastInputTime = GetTickCount64();
        }
        bresetWhenAble = false;
    }

    for (const InputEvent* pEvent = apQueueHead; pEvent != 0; pEvent = pEvent->pNext) {
        if (pEvent->QUserEvent().QLength() != 0) {
            if (!BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668) || pEvent->eDevice > 1) {
                uiLastInputTime = GetTickCount64();
                if (bIsInputIdle) {
                    bIsInputIdle = false;
                    IdleInputEvent kEvent;
                    kEvent.bIdle = false;
                    kEventSource.Notify(kEvent);
                }
            }
        }
    }

    if (!bIsInputIdle && uiLastInputTime != static_cast<uint64_t>(-1)) {
        if (static_cast<float>(GetTickCount64() - uiLastInputTime) > DAT_143759740 * 1000.0f) {
            bIsInputIdle = true;
            IdleInputEvent kEvent;
            kEvent.bIdle = true;
            kEventSource.Notify(kEvent);
        }
    }
}
}   // namespace f4m_1409e60c0

// @f4 0x1409e6230
// BSIdleInputWatcher::ShouldCheckForIdleness   bsidleinputwatcher.cpp:86
namespace f4m_1409e6240 {
// The process-wide state.  src: reasoned name
struct Global
{
    char pad000[0x18];
    void* m_p18;   // 0x18
};

// The sub-object.  src: reasoned name
struct Sub
{
    char pad000[0x30];
    int m_i30;   // 0x30
};

// The caller.  src: reasoned name
struct Self
{
    char pad000[0x80];
    unsigned char m_b80;   // 0x80
};

// The global state.  src: reasoned name
extern "C" Global* pMoviePlayer;

// The query target.  src: reasoned name
extern "C" void* DAT_1458d0780;

// Runs the query.  src: reasoned name
extern "C" bool BSInputEnableManager_UserEventEnabled(void* a1, int a2);

// Tests the state.
// src: reasoned name
bool BSIdleInputWatcher_ShouldCheckForIdleness(Self* self)
{
    if (self->m_b80 != 0)
        goto fail;

    {
        Sub* p = (Sub*)pMoviePlayer->m_p18;
        bool v = false;
        if (p != NULL)
            v = p->m_i30 != 0;
        if (v)
            goto fail;
    }

    if (!BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 3))
        goto fail;

    return true;
fail:
    return false;
}
}   // namespace f4m_1409e6240
