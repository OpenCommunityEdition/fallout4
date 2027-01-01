#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f2e0
// NiBinaryStream::`scalar deleting destructor'
namespace f4m_141b3f2f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiBinaryStream@@)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream() {}
};

// src: RTTI (slot 0 of NiBinaryStream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBinaryStream* object, unsigned int flags)
{
    object->NiBinaryStream::~NiBinaryStream();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f2f0
