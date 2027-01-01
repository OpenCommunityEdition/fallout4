#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141c50f30
// NiStepFloatKey::CreateArray   nistepfloatkey.cpp:72
namespace f4m_141c50f40 {
// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;

// The engine memory manager singleton.  src: reasoned name
extern "C" char DAT_1438cc980[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Allocates a block through the memory manager.  src: traced callee
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t align, bool flag);

// One array entry: a value and a second float that the constructor leaves
// untouched.  src: reasoned name
struct Entry {
    float value;  // 0x00
    float other;  // 0x04

    Entry() : value(-1.0f) {}
    ~Entry() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block) throw();
};

// Allocates an entry array with every value initialised to -1.
// src: reasoned name
Entry* NiStepFloatKey_CreateArray(uint32_t count)
{
    return new Entry[count];
}
}   // namespace f4m_141c50f40
