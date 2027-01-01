#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141930710
// hkpRagdollConstraintData::operator delete   hkpragdollconstraintdata.h:115
namespace f4m_141930720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkpRagdollConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141930720

// @f4 0x141930760
// hkpRagdollConstraintData::`scalar deleting destructor'
namespace f4m_141930770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkpConstraintData : public hkReferencedObject {
public:
    uint8_t m_pad10[0x10];
};

class hkpRagdollConstraintData : public hkpConstraintData {
public:
    uint8_t m_atoms[0x180];
    virtual ~hkpRagdollConstraintData();
};

// src: PC_PDB_2019 0x141930770
void* hkpRagdollConstraintData_scalar_deleting_destructor(hkpRagdollConstraintData* self, unsigned int flags) {
    self->hkpRagdollConstraintData::~hkpRagdollConstraintData();
    if (flags & 1) {
        int size = (self->m_memSizeAndFlags == 0xFFFF)
                       ? static_cast<int>(sizeof(hkpRagdollConstraintData))
                       : static_cast<int>(self->m_memSizeAndFlags);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141930770
