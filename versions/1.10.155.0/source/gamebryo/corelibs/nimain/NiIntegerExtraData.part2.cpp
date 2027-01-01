#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141bb5450
// NiIntegerExtraData::CreateClone   niintegerextradata.cpp:24
namespace f4m_141bb5460 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141bb5460
{
    explicit ScopedMemoryContext_141bb5460(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141bb5460() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiExtraData (ctor at 0x141b965e0)
class NiExtraData_FUN_141b965e0
{
public:
    NiExtraData_FUN_141b965e0() throw();
    virtual ~NiExtraData_FUN_141b965e0() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    void NiExtraData_CopyMembers(NiExtraData_FUN_141b965e0* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data08[0x18 - 0x8];
};

// src: RTTI
class NiIntegerExtraData : public NiExtraData_FUN_141b965e0
{
public:
    NiIntegerExtraData() throw() : value(0) {}
    virtual ~NiIntegerExtraData() throw();

    NiIntegerExtraData* NiIntegerExtraData_CreateClone(NiCloningProcess& cloning);   // CreateClone

    int value;      // 0x18
};

NiIntegerExtraData* NiIntegerExtraData::NiIntegerExtraData_CreateClone(NiCloningProcess& cloning)
{
    ScopedMemoryContext_141bb5460 context(0x3c);
    NiIntegerExtraData* clone = new NiIntegerExtraData;
    NiExtraData_CopyMembers(clone, cloning);
    clone->value = value;
    return clone;
}
}   // namespace f4m_141bb5460

// @f4 0x142aef210
// `dynamic initializer for 'NiIntegerExtraData::ms_RTTI''   niintegerextradata.cpp:19
namespace f4m_142aef220 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiIntegerExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegerExtraData type by name.  src: STRING "NiIntegerExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiIntegerExtraData_ms_RTTI, "NiIntegerExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142aef220
