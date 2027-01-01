#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141aab100
// hkDisplayMesh::operator delete   hkdisplaymesh.h:21
namespace f4m_141aab110 {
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

class hkDisplayMesh : public hkReferencedObject {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141aab110
void hkDisplayMesh::operator delete(void* p, unsigned __int64 nbytes) {
    hkDisplayMesh* obj = static_cast<hkDisplayMesh*>(p);
    uint16_t memSize = obj->m_memSizeAndFlags;
    unsigned __int64 size = nbytes;
    if (memSize != 0xffff) {
        size = memSize;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(obj, static_cast<int>(size));
}
}   // namespace f4m_141aab110
