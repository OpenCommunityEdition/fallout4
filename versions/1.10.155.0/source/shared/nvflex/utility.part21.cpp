#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x14027d9b0
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1058
namespace f4m_14027d9c0 {
struct A {
    uint8_t pad0[0x20];
    uint64_t x;
};

void BSCRC32_GenerateCRC(void* dst, uint64_t src, uint32_t size, uint32_t flag);
uint8_t BSTScatterTableKernel_SetAt(A* a, uint64_t x, uint32_t c, uint64_t d, uint64_t e, uint64_t f);
void BSTScatterTableBase_Rehash(A* a);

void BSTScatterTableBase_SetAtImpl(A* self, uint64_t b, uint64_t c, uint64_t d)
{
    uint32_t v;
    BSCRC32_GenerateCRC(&v, b, 0xc, 0);
    uint32_t n = v;
    while (!BSTScatterTableKernel_SetAt(self, self->x, n, b, c, d))
    {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_14027d9c0

// @f4 0x14027e600
// hkGeometry::~hkGeometry
namespace f4m_14027e610 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142c4a7c0[];struct Object{void* vtable;void* field08;ArrayStorage first;ArrayStorage second;void hkGeometry_dtor();};void Object::hkGeometry_dtor(){second.release(16);first.release(16);vtable=DAT_142c4a7c0;}
}   // namespace f4m_14027e610

// @f4 0x14027e6b0
// hkGeometry::operator delete   hkgeometry.h:30
namespace f4m_14027e6c0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_14027e6c0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls14027e6c0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkGeometry_op_delete(uint64_t a2);
};

void Cls14027e6c0::hkGeometry_op_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget_14027e6c0* tgt = *(DispatchTarget_14027e6c0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_14027e6c0
