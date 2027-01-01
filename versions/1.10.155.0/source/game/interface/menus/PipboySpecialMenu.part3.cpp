#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140b9e370
// PipboySpecialData::ForEachSpecial<<lambda_6d65ffcea9bc19737baf5ca45b88adb5> >   pipboyspecialdata.h:76
namespace f4m_140b9e380 {
extern "C" uint32_t PipboyArray_GetSize(const void* obj);
extern "C" void lambda_6d65ffce_op_call(void* self, void* item);

struct ObjectWithValue28_140b99190 {
    uint64_t unk00[20];
    void* unkA0;
};

struct SubObject_140b99190 {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void PipboySpecialData_ForEachSpecial(ObjectWithValue28_140b99190* self, void* param_rdx)
{
    uint32_t count = PipboyArray_GetSize(self->unkA0);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject_140b99190* obj = static_cast<SubObject_140b99190*>(self->unkA0);
            void* item = obj->unk18[i];
            lambda_6d65ffce_op_call(param_rdx, item);
            ++i;
        } while (i < PipboyArray_GetSize(self->unkA0));
    }
}
}   // namespace f4m_140b9e380

// @f4 0x142a893f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a89400 {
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
}   // namespace f4m_142a89400

// @f4 0x142a89420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a89430 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a89430

// @f4 0x142a89430
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a89440 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a89440()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a89440

// @f4 0x142bcf790
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf7a0 {
extern unsigned char DAT_1458cd038[];

typedef void (*CleanupFn)(int*);
typedef int* EntryPair[2];

// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries' // src: PDB 1.10.155
void destroy_HandleEntries()
{
    int count = 0x1FFFFF;
    EntryPair* entry = (EntryPair*)DAT_1458cd038;
    do
    {
        int* object = (*--entry)[0];
        if (object != nullptr && (_InterlockedDecrement((long*)(object + 2)) & 0x3FF) == 0)
        {
            CleanupFn* vtable = *(CleanupFn**)object;
            vtable[1](object);
        }
    } while (--count >= 0);
}
}   // namespace f4m_142bcf7a0
