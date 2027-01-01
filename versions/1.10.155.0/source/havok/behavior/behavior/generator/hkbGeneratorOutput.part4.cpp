#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14187da50
// hkAllocate<hkVector4f>   hkmemoryrouter.h:288
namespace f4m_14187da60 {
// src: PC_PDB_2019 0x14187da60

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};

class hkVector4f
{
public:
    float m_quad[4];  // 0x00
};

template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template hkVector4f* hkAllocate<hkVector4f>(int numberOfObjects, int alignment);
}   // namespace f4m_14187da60
