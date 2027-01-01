#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc5160
// BSSegmentedTriShape::CreateObject   bssegmentedtrishape.cpp:68
namespace f4m_141bc5170 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bc5170
{
    explicit ScopedMemoryContext_141bc5170(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141bc5170() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// base class: ctor at 0x141bca4a0
class BSTriShape_FUN_141bca4a0
{
public:
    BSTriShape_FUN_141bca4a0() throw();
    virtual ~BSTriShape_FUN_141bca4a0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    char data08[0x150 - 0x8];
};

// segment data member: ctor at 0x141b9c4b0
struct Segments_FUN_141b9c4b0
{
    Segments_FUN_141b9c4b0() throw();

    char data[0x40];
};

// src: RTTI
class BSSegmentedTriShape : public BSTriShape_FUN_141bca4a0
{
public:
    virtual ~BSSegmentedTriShape() throw();

    Segments_FUN_141b9c4b0 segments;    // 0x150
};

BSSegmentedTriShape* BSSegmentedTriShape_CreateObject()
{
    ScopedMemoryContext_141bc5170 context(0x3b);
    return new BSSegmentedTriShape;
}
}   // namespace f4m_141bc5170

// @f4 0x142aef670
// `dynamic initializer for 'BSSegmentedTriShape::ms_RTTI''   bssegmentedtrishape.cpp:18
namespace f4m_142aef680 {
struct NiRTTI;

extern NiRTTI BSSegmentedTriShape_ms_RTTI;
extern const NiRTTI NiTriShape_ms_RTTI;
NiRTTI* NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* baseType);

NiRTTI* init_ms_RTTI()
{
    return NiRTTI_ctor(&BSSegmentedTriShape_ms_RTTI, "BSSegmentedTriShape", &NiTriShape_ms_RTTI);
}
}   // namespace f4m_142aef680
