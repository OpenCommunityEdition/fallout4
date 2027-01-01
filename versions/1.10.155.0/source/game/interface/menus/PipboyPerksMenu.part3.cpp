#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140b99180
// PipboyPerksData::ForEachPerkChain<<lambda_9e60007a9a4cfff6cd49e6d1294e8216> >   pipboyperksdata.h:88
namespace f4m_140b99190 {
extern "C" uint32_t PipboyArray_GetSize(const void* obj);
extern "C" void lambda_9e60007a_op_call(void* self, void* item);

struct ObjectWithValue28_140b99190 {
    uint64_t unk00[20];
    void* unkA0;
};

struct SubObject_140b99190 {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void PipboyPerksData_ForEachPerkChain(ObjectWithValue28_140b99190* self, void* param_rdx)
{
    uint32_t count = PipboyArray_GetSize(self->unkA0);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject_140b99190* obj = static_cast<SubObject_140b99190*>(self->unkA0);
            void* item = obj->unk18[i];
            lambda_9e60007a_op_call(param_rdx, item);
            ++i;
        } while (i < PipboyArray_GetSize(self->unkA0));
    }
}
}   // namespace f4m_140b99190

// @f4 0x142a88790
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a887a0 {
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
}   // namespace f4m_142a887a0

// @f4 0x142a887c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a887d0 {
// src: reasoned - static-init thunk: hands the object at BSPointerHandleManager_HandleManagerLock to BSReadWriteLock_ctor.
extern "C" char BSPointerHandleManager_HandleManagerLock;
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a887d0

// @f4 0x142a887d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a887e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a887e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a887e0

// @f4 0x142bcf3b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf3c0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcf3c0
