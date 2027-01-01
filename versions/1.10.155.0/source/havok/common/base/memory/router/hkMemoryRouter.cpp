#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <limits.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1414ae8b0
// hkMemoryRouter::replaceInstance   hkmemoryrouter.cpp:28
namespace f4m_1414ae8c0 {
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void*);

int hkMemoryRouter_replaceInstance(void* object)
{
    return TlsSetValue(hkMemoryRouter_s_memoryRouter, object);
}
}   // namespace f4m_1414ae8c0

// @f4 0x1414ae8d0
// hkMemoryRouter::hkMemoryRouter   hkmemoryrouter.cpp:38
namespace f4m_1414ae8e0 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	char pad70[0x8];
	unsigned int u78;
};

void hkLifoAllocator_ctor(Object*, unsigned int);

Object* hkMemoryRouter_ctor(Object* apThis)
{
	hkLifoAllocator_ctor(apThis, 0x8000);
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_1414ae8e0

// @f4 0x1414ae910
// hkMemoryRouter::resetPeakMemoryStatistics   hkmemoryrouter.cpp:104
namespace f4m_1414ae920 {
struct Object;
class Type1_60;
class Type2_58;
class Type3_68;
class Type4_50;

struct Object
{
	char pad00[0x50];
	Type4_50* p50;
	Type2_58* p58;
	Type1_60* p60;
	Type3_68* p68;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type3_68
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

class Type4_50
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};



void hkMemoryRouter_resetPeakMemoryStatistics(Object* apThis)
{
	apThis->p60->V10();
	apThis->p58->V10();
	apThis->p68->V10();
	apThis->p50->V10();
}
}   // namespace f4m_1414ae920

// @f4 0x1414ae950
// hkMemoryRouter::alignedAlloc   hkmemoryrouter.cpp:42
namespace f4m_1414ae960 {
struct Allocator_1414ae960
{
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct BlockHeader_1414ae960
{
    void* allocator;        
    uint32_t totalSize;     
    uint32_t offset;        
};

void* hkMemoryRouter_alignedAlloc(Allocator_1414ae960* allocator, uint64_t count, int alignment)
{
    uint32_t totalSize = (uint32_t)(count + alignment);
    void* base = allocator->unk08(totalSize + 16);

    uint8_t* data = (uint8_t*)(((uint64_t)base + 16 + (uint64_t)(alignment - 1)) & ~(uint64_t)((int64_t)alignment - 1));
    BlockHeader_1414ae960* header = ((BlockHeader_1414ae960*)data) - 1;

    header->allocator = allocator;
    header->totalSize = totalSize;
    header->offset = (uint32_t)(data - (uint8_t*)base);

    return data;
}
}   // namespace f4m_1414ae960

// @f4 0x1414ae9b0
// hkMemoryRouter::alignedFree   hkmemoryrouter.cpp:63
namespace f4m_1414ae9c0 {
class Allocator_1414ae9c0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Free(void* block, uint32_t size);
};

// Header stored just before the user pointer.
struct BlockHeader_1414ae9c0
{
    void* reserved;     // 0x00
    uint32_t size;      // 0x08
    int32_t offset;     // 0x0C
};

void hkMemoryRouter_alignedFree(Allocator_1414ae9c0* allocator, char* block)
{
    if (block)
    {
        BlockHeader_1414ae9c0* header = (BlockHeader_1414ae9c0*)(block - sizeof(BlockHeader_1414ae9c0));
        uint32_t size = header->size;
        int32_t offset = header->offset;
        header->reserved = 0;
        allocator->Free(block - offset, size + sizeof(BlockHeader_1414ae9c0));
    }
}
}   // namespace f4m_1414ae9c0

// @f4 0x1414ae9e0
// hkMemoryRouter::easyAlloc   hkmemoryrouter.cpp:74
namespace f4m_1414ae9f0 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual Result0* V1(unsigned int);
};

struct Member10_Result0
{
	char data[0x8];
};

struct Result0
{
	Object* p0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result0 k10;
};



void* hkMemoryRouter_easyAlloc(Object* apThis, unsigned int auiArg1)
{
	Result0* r0 = apThis->V1((unsigned int)auiArg1 + 0x10);
	r0->p0 = apThis;
	r0->u8 = (unsigned int)auiArg1;
	return &r0->k10;
}
}   // namespace f4m_1414ae9f0

// @f4 0x1414aea20
// hkMemoryRouter::getEasyAllocSize   hkmemoryrouter.cpp:82
namespace f4m_1414aea30 {
__int64 hkMemoryRouter_getEasyAllocSize(int a, int *p)
{
    return p[-2];
}
}   // namespace f4m_1414aea30

// @f4 0x1414aea30
// hkMemoryRouter::getEasyAllocStartAddress   hkmemoryrouter.cpp:88
namespace f4m_1414aea40 {
// Returns the second argument shifted back by sixteen bytes.
void* hkMemoryRouter_getEasyAllocStartAddress(void* unused, void* p)
{
    return (char*)p - 16;
}
}   // namespace f4m_1414aea40

// @f4 0x1414aea40
// hkMemoryRouter::easyFree   hkmemoryrouter.cpp:94
namespace f4m_1414aea50 {
struct hkMemoryAllocator {
    void* vtable;
};

struct hkMemoryRouter {
    static void easyFree(hkMemoryAllocator& b, void* p);
};

// src: PC_PDB_2019 0x1414aea50
void hkMemoryRouter::easyFree(hkMemoryAllocator& b, void* p) {
    if (!p) return;
    unsigned int n = *(unsigned int*)((char*)p - 8);
    void* q = (char*)p - 0x10;
    *(void**)q = 0;
    typedef void (*Fn)(hkMemoryAllocator*, void*, int);
    Fn f = (Fn)((void**)*(void**)(&b))[2];
    f(&b, q, (int)(n + 0x10));
}
}   // namespace f4m_1414aea50

// @f4 0x1414aea70
// hkThreadLocalData<hkMemoryRouter *>::hkThreadLocalData<hkMemoryRouter *>   hkthreadlocaldata.h:87
namespace f4m_1414aea80 {
uint32_t* hkThreadLocalData_ctor(uint32_t* index)
{
    *index = TlsAlloc();
    return index;
}
}   // namespace f4m_1414aea80

// @f4 0x142adfae0
// `dynamic initializer for 'hkMemoryRouter::s_memoryRouter''   hkmemoryrouter.cpp:25
namespace f4m_142adfaf0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t destroy_s_memoryRouter;

void atexit_f(uint32_t* key);

void init_s_memoryRouter()
{
    uint32_t key = TlsAlloc();
    hkMemoryRouter_s_memoryRouter = key;
    atexit_f(&destroy_s_memoryRouter);
}
}   // namespace f4m_142adfaf0

// @f4 0x142bfbfa0
// `dynamic atexit destructor for 'hkMemoryRouter::s_memoryRouter''
namespace f4m_142bfbfb0 {
struct RouterCleanup : hkMemoryRouter
{
    static void ReleaseSlot()
    {
        s_memoryRouter.~hkThreadLocalData();
    }
};

void destroy_s_memoryRouter_2()
{
    RouterCleanup::ReleaseSlot();
}
}   // namespace f4m_142bfbfb0
