#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141b1dfb0
// IMemoryStore::IMemoryStore   imemorystore.cpp:23
namespace f4m_141b1dfc0 {
struct DispatchObject141b1dfc0 { const void* dispatch; };
extern const char DAT_142e0b458[];

DispatchObject141b1dfc0* IMemoryStore_ctor(DispatchObject141b1dfc0* self)
{
    self->dispatch = DAT_142e0b458;
    return self;
}
}   // namespace f4m_141b1dfc0

// @f4 0x141b1dfd0
// IMemoryStore::~IMemoryStore   imemorystore.cpp:28
namespace f4m_141b1dfe0 {
// src: RTTI
class IMemoryStoreBase
{
public:
    IMemoryStoreBase() {}
    virtual ~IMemoryStoreBase();

    void IMemoryStore_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMemoryStoreBase::IMemoryStore_dtor()
{
    this->IMemoryStoreBase::IMemoryStoreBase();
}
}   // namespace f4m_141b1dfe0

// @f4 0x141b1e000
// IMemoryStore::`scalar deleting destructor'
namespace f4m_141b1e010 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (.?AVIMemoryStore@@)
class IMemoryStore : public IMemoryStoreBase {
public:
    virtual ~IMemoryStore() {}
};

// src: RTTI (slot 0 of IMemoryStore's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStore* object, unsigned int flags)
{
    object->IMemoryStore::~IMemoryStore();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b1e010

// @f4 0x141b1e050
// IMemoryStoreBase::`scalar deleting destructor'
namespace f4m_141b1e060 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (slot 0 of IMemoryStoreBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStoreBase* object, unsigned int flags)
{
    object->IMemoryStoreBase::~IMemoryStoreBase();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b1e060
