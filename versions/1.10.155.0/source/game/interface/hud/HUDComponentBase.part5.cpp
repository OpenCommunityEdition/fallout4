#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140a22cf0
// HUDComponentBase::EnableWidgetDisplayMS   hudcomponentbase.cpp:142
namespace f4m_140a22d00 {
extern uint64_t DAT_145b5b6d8;  // the current time stamp

// src: reasoned name. A timer: start and end stamps at +0xb0/+0xb8, a running flag at +0xc0, a done flag at +0xf1.
struct StampTimer {
    char unk00[0xb0];
    uint64_t start;   // B0
    uint64_t end;     // B8
    bool running;     // C0
    char unkC1[0x30];
    bool done;        // F1
};

// src: reasoned name. Starts the timer for the duration from now.
void HUDComponentBase_EnableWidgetDisplayMS(StampTimer* timer, uint32_t duration)
{
    timer->done = false;
    timer->start = DAT_145b5b6d8;
    timer->end = DAT_145b5b6d8 + duration;
    timer->running = true;
}
}   // namespace f4m_140a22d00

// @f4 0x140a22d30
// HUDComponentBase::SetWidgetDisplayEnabled   hudcomponentbase.cpp:148
namespace f4m_140a22d40 {
void HUDComponentBase_SetWidgetDisplayEnabled(int64_t argument1,char argument2)
{
  if (argument2 != '\0') {
    *(uint8_t *)(argument1 + 0xc0) = 0;
    *(uint8_t *)(argument1 + 0xf1) = 1;
    return;
  }
  *(uint8_t *)(argument1 + 0xc0) = 0;
  *(uint8_t *)(argument1 + 0xf1) = 0;
  return;
}
}   // namespace f4m_140a22d40

// @f4 0x140a22d60
// HUDComponentBase::IsWidgetDisplayEnabled   hudcomponentbase.cpp:160
namespace f4m_140a22d70 {
extern uint64_t DAT_145b5b6d8;  // the current time stamp

// src: reasoned name. An entry with a deadline at +0xb8, a deadline-enabled flag at +0xc0 and a forced flag at
// +0xf1.
class TimedEntry {
public:
    bool HUDComponentBase_IsWidgetDisplayEnabled() const;

    char unk00[0xb8];
    uint64_t deadline;  // b8
    bool timed;         // c0
    char unkc1[0xf1 - 0xc1];
    bool forced;  // f1
};

// Whether the entry is still active: forced, or timed with its deadline not yet reached.
bool TimedEntry::HUDComponentBase_IsWidgetDisplayEnabled() const
{
    return forced || (timed && DAT_145b5b6d8 < deadline);
}
}   // namespace f4m_140a22d70

// @f4 0x140a22da0
// HUDComponentBase::CanBeVisible   hudcomponentbase.cpp:57
namespace f4m_140a22db0 {
class HUDComponentBase;

struct HUDComponentBase_vtbl {
    void* unk00[8];
    bool (*CanShow)(HUDComponentBase* self);
};

// The player as the HUD asks it: slot 192 answers whether the HUD is hidden for the given reason.
class PlayerHUDState;
struct PlayerHUDState_vtbl {
    void* unk000[192];
    bool (*IsHUDHidden)(PlayerHUDState* self, int reason);
};
class PlayerHUDState {
public:
    PlayerHUDState_vtbl* vtbl;
};

extern PlayerHUDState* pPlayer;
extern uint64_t DAT_145b5b6d8;       // the frame counter the components' fade-in time is compared against

// A HUD element: always shown when forced, else only while its fade-in is pending.  src: F4SE 0.6.23 (GameMenus.h)
class HUDComponentBase {
public:
    HUDComponentBase_vtbl* vtbl;
    char unk08[0xb8 - 0x08];
    uint64_t showUntil;
    bool fading;
    char unkC1[0xf1 - 0xc1];
    bool forceVisible;

    bool Impl_IsVisible();
};

bool HUDComponentBase::Impl_IsVisible()
{
    if (forceVisible || (fading && DAT_145b5b6d8 < showUntil)) {
        if (vtbl->CanShow(this) && !pPlayer->vtbl->IsHUDHidden(pPlayer, 0))
            return true;
    }
    return false;
}
}   // namespace f4m_140a22db0

// @f4 0x142a78e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a78e20 {
struct ReferenceObject;

struct ReferenceSlot {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

extern ReferenceSlot DAT_1438cd038[0x200000];
void destroy_HandleEntries();
int atexit_f(void (*cleanup)());

int init_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->object = 0;
        ++slot;
    } while (remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a78e20

// @f4 0x142a78e40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a78e50 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a78e50

// @f4 0x142a78e50
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a78e60 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78e60()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a78e60

// @f4 0x142bc83c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc83d0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc83d0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc83d0
