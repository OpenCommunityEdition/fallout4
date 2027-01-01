#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>

// @f4 0x1428e38c0
// ??0SystemAllocator@Umbra@@QEAA@XZ
namespace f4m_1428e38d0 {

uint32_t Umbra_Thread_allocTls();

struct Lock
{
    Lock() {}
    virtual ~Lock();
};

struct Object_1428e38d0 : Lock
{
    __forceinline Object_1428e38d0() { value = Umbra_Thread_allocTls(); }
    virtual ~Object_1428e38d0();

    uint32_t value;
};

// addr: 0x1428e38d0
// src: reasoned
Object_1428e38d0* Umbra_SystemAllocator_ctor(Object_1428e38d0* object)
{
    object->Object_1428e38d0::Object_1428e38d0();
    return object;
}

}   // namespace f4m_1428e38d0

// @f4 0x1428e3900
// ??1SystemAllocator@Umbra@@UEAA@XZ
namespace f4m_1428e3910 {
namespace Umbra
{
class Thread
{
 public:
    static void freeTls(int index);
};

class Allocator
{
 public:
    virtual ~Allocator() {}
    virtual void* allocate(size_t size, const char* info) = 0;
    virtual void deallocate(void* memory) = 0;
};

class SystemAllocator : public Allocator
{
 public:
    virtual ~SystemAllocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);

 private:
    int m_tlsIndex;
};

// src: PDB 1.10.155 0x1428e3910 (Umbra::SystemAllocator::~SystemAllocator)
SystemAllocator::~SystemAllocator()
{
    Thread::freeTls(m_tlsIndex);
}
}
}   // namespace f4m_1428e3910

// @f4 0x1428e3940
// ??_GSystemAllocator@Umbra@@UEAAPEAXI@Z
namespace f4m_1428e3950 {
// src: PC_PDB_2019 0x1428e3950

void FreeDefaultAlignedAllocation(void* p);

namespace Umbra {

class Thread {
public:
    static void freeTls(int slot);
};

class Allocator {
public:
    virtual ~Allocator() {}

    static void operator delete(void* p)
    {
        FreeDefaultAlignedAllocation(p);
    }
};

class SystemAllocator : public Allocator {
public:
    int tlsSlot;

    virtual ~SystemAllocator()
    {
        Thread::freeTls(tlsSlot);
    }
};

}  // namespace Umbra

void* FUN_1428e3940(Umbra::SystemAllocator* object, unsigned int flags)
{
    object->Umbra::SystemAllocator::~SystemAllocator();
    if (flags & 1)
    {
        FreeDefaultAlignedAllocation(object);
    }
    return object;
}
}   // namespace f4m_1428e3950
