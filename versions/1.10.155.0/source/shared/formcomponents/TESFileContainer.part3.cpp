#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140150dd0
// TESFileArray::RemoveNonMasters   tesfilecontainer.cpp:211
namespace f4m_140150de0 {
// Elements of the source array are game objects carrying a flag at +0x334,
// tested by TESFile_GetMaster.
struct SourceObject;

// Layout of the input container: pointer array at +0, element count at +8.
struct SourceArray {
    SourceObject** objects;
    uint32_t count;
};

// A temporary array built on the stack while the filtered elements are gathered.
struct TempArray {
    void** data;
    void** cur;
    uint32_t capacity;
};

extern "C" {
bool TESFile_GetMaster(SourceObject* obj);
void* TESFileArray_GetOrCreate(void** items, uint32_t count);
void MemoryManager_AutoScrapBuffer_ctor(void*** out, uint64_t byteCount, uint32_t itemSize);
void MemoryManager_AutoScrapBuffer_dtor(void*** holder);
}

// TESFileArray_RemoveNonMasters: collects the flagged objects of the input array and returns the
// interned array object for the collected set (or null when nothing qualified).
void* TESFileArray_RemoveNonMasters(SourceArray* self)
{
    uint32_t n = self->count;
    if (n != 0) {
        TempArray temp;
        MemoryManager_AutoScrapBuffer_ctor(&temp.data, (uint64_t)n * 8u, 8u);
        temp.cur = temp.data;
        temp.capacity = n;

        void* result = nullptr;
        uint32_t kept = 0;
        for (uint32_t i = 0; i < self->count; ++i) {
            SourceObject* obj = self->objects[i];
            if (obj != nullptr && TESFile_GetMaster(obj))
                temp.cur[kept++] = obj;
        }

        if (kept != 0)
            result = TESFileArray_GetOrCreate(temp.cur, kept);
        MemoryManager_AutoScrapBuffer_dtor(&temp.data);
        return result;
    }
    return self;
}
}   // namespace f4m_140150de0

// @f4 0x140151320
// TESFileContainer::KillAll   tesfilecontainer.cpp:369
namespace f4m_140151330 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct OwnedBuffer {
    void* data;
};

struct BufferArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern BufferArray DAT_1458d36a0;

// Frees every buffer in the global list and empties it.
void TESFileContainer_KillAll() {
    for (uint32_t i = 0; i < DAT_1458d36a0.base.size; ++i) {
        OwnedBuffer* buffer = static_cast<OwnedBuffer**>(DAT_1458d36a0.allocator.data)[i];
        if (buffer) {
            void* data = buffer->data;
            if (data) {
                GetMemoryManager().Deallocate(data, false);
                buffer->data = 0;
            }
            GetMemoryManager().Deallocate(buffer, false);
        }
    }
    if (DAT_1458d36a0.allocator.data) {
        DAT_1458d36a0.allocator.Deallocate();
        DAT_1458d36a0.base.size = 0;
    }
}
}   // namespace f4m_140151330

// @f4 0x1401515e0
// `anonymous namespace'::TESFileTempArray::TESFileTempArray   tesfilecontainer.cpp:35
namespace f4m_1401515f0 {
extern "C" void MemoryManager_AutoScrapBuffer_ctor(void* self, uint64_t size, uint32_t align);

struct FUN_1401515f0_Struct {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" FUN_1401515f0_Struct* TESFileTempArray_ctor(FUN_1401515f0_Struct* self, uint32_t count)
{
    MemoryManager_AutoScrapBuffer_ctor(self, static_cast<uint64_t>(count) << 3, 8);
    void* data = self->unk00;
    self->unk10 = count;
    self->unk08 = data;
    return self;
}
}   // namespace f4m_1401515f0

// @f4 0x1401516c0
// TESFileArray::~TESFileArray
namespace f4m_1401516d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESFileArray_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1401516d0

// @f4 0x140151780
// TESFileArray::`scalar deleting destructor'
namespace f4m_140151790 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140151790 {
    void* head;
};

extern "C" Cls_140151790* TESFileArray_scalar_deleting_destructor(Cls_140151790* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140151790
