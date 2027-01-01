#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141930ec0
// hkpPulleyConstraintData::operator delete   hkppulleyconstraintdata.h:54
namespace f4m_141930ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// A constraint holding two bodies on a rope over two pulleys.  src: PC_PDB_2019
class hkpPulleyConstraintData : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// The class allocator: blocks go back to the heap of the calling thread's router.  src: PC_PDB_2019 0x141930ed0
void hkpPulleyConstraintData::operator delete(void* p, size_t nbytes)
{
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSize == 0xffff) ? static_cast<int>(nbytes) : b->m_memSize);
}
}   // namespace f4m_141930ed0
