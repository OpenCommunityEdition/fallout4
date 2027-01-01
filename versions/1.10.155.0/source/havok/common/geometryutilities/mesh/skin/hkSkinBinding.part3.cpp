#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f625d0
// hkSkinBinding::hkSkinBinding   hkskinbinding.cpp:31
namespace f4m_141f625e0 {
struct DispatchObject141f625e0 { const void* dispatch; };
extern const char DAT_142ea4148[];

DispatchObject141f625e0* hkSkinBinding_ctor(DispatchObject141f625e0* self)
{
    self->dispatch = DAT_142ea4148;
    return self;
}
}   // namespace f4m_141f625e0

// @f4 0x141f628d0
// hkSkinBinding::`scalar deleting destructor'
namespace f4m_141f628e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkSkinBinding : public hkReferencedObject {
public:
    uint64_t pad10[5];

    virtual ~hkSkinBinding();

    static void operator delete(void* p) {
        hkSkinBinding* obj = static_cast<hkSkinBinding*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkSkinBinding);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141f628e0
void* hkSkinBinding_scalar_deleting_destructor(hkSkinBinding* self, unsigned int flags) {
    self->hkSkinBinding::~hkSkinBinding();
    if (flags & 1) {
        hkSkinBinding::operator delete(self);
    }
    return self;
}
}   // namespace f4m_141f628e0
