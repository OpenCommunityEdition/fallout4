#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>

// @f4 0x141c67f60
// NiPSysAirFieldInheritVelocityCtlr::CreateObject   nipsysairfieldinheritvelocityctlr.cpp:74
namespace f4m_141c67f70 {
struct Object {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142e28208;
void MemoryManager_UpdateInitState(char* manager, int* state);
void* MemoryManager_Allocate(char* manager, size_t size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* NiPSysAirFieldInheritVelocityCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Object* object = static_cast<Object*>(MemoryManager_Allocate(&DAT_1438cc980, 0x60, 0, false));    Object* result = 0;
    if (object) {
        NiPSysModifierFloatCtlr_ctor(object);
        object->vtable = &DAT_142e28208;
        result = object;
    }
    return result;
}
}   // namespace f4m_141c67f70
