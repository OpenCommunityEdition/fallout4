#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stddef.h>

// @f4 0x142a92ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a92ad0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a92ad0

// @f4 0x142a92af0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a92b00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a92b00

// @f4 0x142a92b00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a92b10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a92b10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a92b10

// @f4 0x142bd3f70
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd3f80 {
struct ReferenceObject
{
    virtual ~ReferenceObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceSlot
{
    ReferenceObject* object;
    uint64_t handleState;
};

const int32_t slotCount = 1 << 21;
const long referenceCountMask = 0x3ff;
extern ReferenceSlot DAT_1438cd038[slotCount];

void destroy_HandleEntries()
{
    int32_t index = slotCount - 1;
    ReferenceSlot* slot = DAT_1438cd038 + slotCount;
    do
    {
        ReferenceObject* object = (--slot)->object;
        if (object && ((_InterlockedExchangeAdd(&object->references, -1) - 1) & referenceCountMask) == 0)
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bd3f80

// @f4 0x142bd4080
// `PipboyRadioController::SetRadioStation'::`2'::`dynamic atexit destructor for 'strRadioTuneVar''
namespace f4m_142bd4090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRadioTuneVar_f;
void BSFixedString_dtor(void *object);

void SetRadioStation_2_destroy_strRadioTuneVar() { BSFixedString_dtor(&strRadioTuneVar_f); }
}   // namespace f4m_142bd4090
