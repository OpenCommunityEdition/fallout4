#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f8b0
// NiInitOptions::NiInitOptions   niinitoptions.cpp:21
namespace f4m_141b3f8c0 {
// src: PC_PDB_2019 0x141b3f8c0
struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned long long& rstSize);
    virtual void Deallocate(void* pvMem);
};

struct NiStandardAllocator : public NiAllocator {
    NiStandardAllocator() {}
    virtual ~NiStandardAllocator();
    virtual void* Allocate(unsigned long long& rstSize);
    virtual void Deallocate(void* pvMem);
};

struct MemoryManager {
protected:
    static void UpdateInitState(char* apName, unsigned int* apState);
    friend struct NiInitOptions;
public:
    void* Allocate(unsigned long long aSize, unsigned int aAlign, bool abAlignedAlloc);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct NiInitOptions {
    NiAllocator* m_pkAllocator;
    bool m_bAllocatedInternally;

    NiInitOptions();
};

NiInitOptions::NiInitOptions()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    }
    void* pMem = DAT_1438cc980.Allocate(8, 0, false);
    m_pkAllocator = new (pMem) NiStandardAllocator();
    m_bAllocatedInternally = true;
}
}   // namespace f4m_141b3f8c0

// @f4 0x141b3f980
// NiStandardAllocator::NiStandardAllocator
namespace f4m_141b3f990 {
struct DispatchObject141b3f990 { const void* dispatch; };
extern const char DAT_142e0f218[];

DispatchObject141b3f990* NiStandardAllocator_ctor(DispatchObject141b3f990* self)
{
    self->dispatch = DAT_142e0f218;
    return self;
}
}   // namespace f4m_141b3f990

// @f4 0x141b3f990
// NiStandardAllocator::~NiStandardAllocator
namespace f4m_141b3f9a0 {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void NiStandardAllocator_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::NiStandardAllocator_dtor()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace f4m_141b3f9a0

// @f4 0x141b3f9a0
// NiStandardAllocator::`scalar deleting destructor'
namespace f4m_141b3f9b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (.?AVNiStandardAllocator@@)
class NiStandardAllocator : public NiAllocator {
public:
    virtual ~NiStandardAllocator() {}
};

// src: RTTI (slot 0 of NiStandardAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStandardAllocator* object, unsigned int flags)
{
    object->NiStandardAllocator::~NiStandardAllocator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b3f9b0
