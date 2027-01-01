#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e131b0
// finishLoadedObjecthkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimationreflection.cpp:70
namespace f4m_141e131c0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98938;

void finishLoadedObjecthkaInterleavedUncompressedAnimation_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98938;
    }
}
}   // namespace f4m_141e131c0

// @f4 0x141e131d0
// cleanupLoadedObjecthkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimationreflection.cpp:76
namespace f4m_141e131e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaInterleavedUncompressedAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e131e0

// @f4 0x141e131e0
// getVtablehkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimationreflection.cpp:80
namespace f4m_141e131f0 {
extern unsigned char DAT_142e98938[];

void* getVtablehkaInterleavedUncompressedAnimation_f()
{
    return DAT_142e98938;
}
}   // namespace f4m_141e131f0

// @f4 0x141e131f0
// hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation   hkainterleaveduncompressedanimation.h:86
namespace f4m_141e13200 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e98938[];

Object* hkaInterleavedUncompressedAnimation_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e98938;
    return apArg1;
}
}   // namespace f4m_141e13200

// @f4 0x141e13200
// hkaInterleavedUncompressedAnimation::~hkaInterleavedUncompressedAnimation
namespace f4m_141e13210 {
class Allocator;

class Allocator_141e13210 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Object2_141e13210 {
    void* data;        
    uint32_t field;    
    int32_t count;     
};

struct Object_141e13210 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint64_t unk28;           
    uint64_t unk30;           
    Object2_141e13210 first;   
    Object2_141e13210 second;  
};

static inline void releaseBuffer_141e13210(Allocator_141e13210* allocator, Object2_141e13210* buffer, uint32_t elementSize)
{
    int32_t count = buffer->count;
    buffer->field = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * elementSize;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}

void hkaAnimation_dtor(Object_141e13210* object);

void hkaInterleavedUncompressedAnimation_dtor(Object_141e13210* object)
{
    Allocator_141e13210* allocator = reinterpret_cast<Allocator_141e13210*>(&hkContainerHeapAllocator_s_alloc);
    releaseBuffer_141e13210(allocator, &object->second, 4);
    releaseBuffer_141e13210(allocator, &object->first, 48);
    return hkaAnimation_dtor(object);
}
}   // namespace f4m_141e13210

// @f4 0x141e132a0
// hkaInterleavedUncompressedAnimation::operator delete   hkainterleaveduncompressedanimation.h:22
namespace f4m_141e132b0 {
// src: PC_PDB_2019 0x141e132b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* (__stdcall* imp_TlsGetValue)(unsigned long tlsSlot);   // the imported TlsGetValue

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);               // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);    // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkaInterleavedUncompressedAnimation
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hkaInterleavedUncompressedAnimation::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hkaInterleavedUncompressedAnimation*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace f4m_141e132b0

// @f4 0x141e132f0
// hkaInterleavedUncompressedAnimation::`scalar deleting destructor'
namespace f4m_141e13300 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaInterleavedUncompressedAnimation_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141e13300(hkObj* self, uint32_t flags) {
    hkaInterleavedUncompressedAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e13300

// @f4 0x142b14110
// `dynamic initializer for 'hkaInterleavedUncompressedAnimationClass''   hkainterleaveduncompressedanimationreflection.cpp:60
namespace f4m_142b14120 {
extern unsigned char hkaInterleavedUncompressedAnimationClass_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaInterleavedUncompressedAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaInterleavedUncompressedAnimationClass()
{
    hkClass_ctor(hkaInterleavedUncompressedAnimationClass_f, "hkaInterleavedUncompressedAnimation", hkaAnimationClass, 88, 0, 0, 0, 0, hkaInterleavedUncompressedAnimationClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b14120

// @f4 0x142b14180
// `dynamic initializer for 'hkaInterleavedUncompressedAnimationTypeInfo''   hkainterleaveduncompressedanimationreflection.cpp:102
namespace f4m_142b14190 {
extern const void* hkaInterleavedUncompressedAnimationTypeInfo_f;
extern const void* DAT_146576ed8;
extern void (*DAT_146576ee0)();
extern void (*DAT_146576ee8)();
extern void* DAT_146576ef0;
extern unsigned __int64 DAT_146576ef8;
extern char DAT_142dddb70[];
extern char DAT_142e989e0[];
void* getVtablehkaInterleavedUncompressedAnimation_f();
void finishLoadedObjecthkaInterleavedUncompressedAnimation_f();
void cleanupLoadedObjecthkaInterleavedUncompressedAnimation_f();

void init_hkaInterleavedUncompressedAnimationTypeInfo()
{
	void* pResult = getVtablehkaInterleavedUncompressedAnimation_f();
	hkaInterleavedUncompressedAnimationTypeInfo_f = DAT_142dddb70;
	DAT_146576ed8 = DAT_142e989e0;
	DAT_146576ee0 = finishLoadedObjecthkaInterleavedUncompressedAnimation_f;
	DAT_146576ee8 = cleanupLoadedObjecthkaInterleavedUncompressedAnimation_f;
	DAT_146576ef0 = pResult;
	DAT_146576ef8 = 0x58;
}
}   // namespace f4m_142b14190
