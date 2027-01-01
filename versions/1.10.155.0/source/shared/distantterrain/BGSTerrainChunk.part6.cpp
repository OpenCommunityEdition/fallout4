#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <Windows.h>
#include <emmintrin.h>
#include <limits.h>

// @f4 0x1407b8bd0
// BGSBtrDB::DBTraits::Destroy   bgsterrainchunk.cpp:716
namespace f4m_1407b8be0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BGSTerrainChunk_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BGSBtrDB_DBTraits_Destroy(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        BGSTerrainChunk_dtor(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_1407b8be0

// @f4 0x1407b9730
// BGSTerrainChunk::OnLoadFinished   bgsterrainchunk.cpp:322
namespace f4m_1407b9740 {
extern "C" void BGSTerrainManager_SetNeedsImmediateUpdate(void* self, int* a, int* b);

struct FUN_1407b9740_Struct {
    void* unk00;
    uint8_t unk08[0x18];
    uint8_t unk20;
};

extern "C" void BGSTerrainChunk_OnLoadFinished(FUN_1407b9740_Struct* self)
{
    self->unk20 = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self->unk00);
    int v30 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x4A));
    int v38 = static_cast<int>(*reinterpret_cast<int16_t*>(p + 0x48));
    void* inner = *reinterpret_cast<void**>(p);
    BGSTerrainManager_SetNeedsImmediateUpdate(inner, &v38, &v30);
}
}   // namespace f4m_1407b9740

// @f4 0x1407bd3b0
// BGSTerrainChunk::`scalar deleting destructor'
namespace f4m_1407bd3c0 {
// Deleting destructor: runs the destructor, then returns the block to the heap when bit 0 of the flags is set.
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

struct Object
{
    void BGSTerrainChunk_dtor();
    Object* BGSTerrainChunk_scalar_deleting_destructor(uint32_t flags);
};

Object* Object::BGSTerrainChunk_scalar_deleting_destructor(uint32_t flags)
{
    BGSTerrainChunk_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407bd3c0
