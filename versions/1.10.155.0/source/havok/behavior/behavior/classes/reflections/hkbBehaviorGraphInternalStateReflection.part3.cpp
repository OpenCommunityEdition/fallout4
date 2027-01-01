#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfd70
// finishLoadedObjecthkbBehaviorGraphInternalState   hkbbehaviorgraphinternalstatereflection.cpp:72
namespace f4m_141ddfd80 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e48df8;

void finishLoadedObjecthkbBehaviorGraphInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e48df8;
    }
}
}   // namespace f4m_141ddfd80

// @f4 0x141ddfd90
// cleanupLoadedObjecthkbBehaviorGraphInternalState   hkbbehaviorgraphinternalstatereflection.cpp:78
namespace f4m_141ddfda0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraphInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfda0

// @f4 0x141ddfda0
// getVtablehkbBehaviorGraphInternalState   hkbbehaviorgraphinternalstatereflection.cpp:82
namespace f4m_141ddfdb0 {
extern unsigned char DAT_142e48df8[];

void* getVtablehkbBehaviorGraphInternalState_f()
{
    return DAT_142e48df8;
}
}   // namespace f4m_141ddfdb0

// @f4 0x141ddfde0
// cleanupLoadedObjecthkbNodeInternalStateInfo   hkbbehaviorgraphinternalstatereflection.cpp:150
namespace f4m_141ddfdf0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbNodeInternalStateInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfdf0

// @f4 0x141ddfdf0
// getVtablehkbNodeInternalStateInfo   hkbbehaviorgraphinternalstatereflection.cpp:154
namespace f4m_141ddfe00 {
// src: PC_PDB_2019 0x141ddfe00

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNodeInternalStateInfo
{
public:
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x10];
    hkStringPtr m_name;
    char m_rest[8];
};

const void* getVtablehkbNodeInternalStateInfo()
{
    hkbNodeInternalStateInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141ddfe00

// @f4 0x141de0140
// hkbBehaviorGraphInternalState::operator delete   hkbbehaviorgraphinternalstate.h:55
namespace f4m_141de0150 {
// src: PC_PDB_2019 0x141de0150

// The delete path hands the block back to the Havok heap allocator. The shared headers do not
// declare the allocator interface or the thread-local memory router, so only what this function
// reads is declared here.

// The block header of a reference-counted object: the reference count occupies the low half of
// the count word, the upper half records the allocation size (0xFFFF means the size from the
// delete expression applies).
struct hkObjectHeader
{
    void* m_vtable;                     // 0x00
    unsigned __int16 m_referenceCount;  // 0x08
    unsigned __int16 m_allocatedSize;   // 0x0a
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];  // 0x00: stack and temporary allocators of the thread
    hkMemoryAllocator* m_heap;       // 0x58: allocator the router frees to
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbBehaviorGraphInternalState
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbBehaviorGraphInternalState::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkObjectHeader* header = static_cast<const hkObjectHeader*>(p);
    unsigned __int64 size = nbytes;
    if (header->m_allocatedSize != 0xffff)
        size = header->m_allocatedSize;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace f4m_141de0150

// @f4 0x141de0200
// hkbBehaviorGraphInternalState::`scalar deleting destructor'
namespace f4m_141de0210 {
extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

void hkbBehaviorGraphInternalState_dtor(void* self);  // hkbBehaviorGraphInternalState::~hkbBehaviorGraphInternalState

// hkMemoryAllocator interface, only the free slot is used here.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned int size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

// hkbBehaviorGraphInternalState, hkReferencedObject base at offset 0 (size 40).
struct hkbBehaviorGraphInternalState
{
    void* vftable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

// hkbBehaviorGraphInternalState::`scalar deleting destructor'  // src: PC_PDB_2019 0x141de0210
hkbBehaviorGraphInternalState* hkbBehaviorGraphInternalState_scalar_deleting_destructor(hkbBehaviorGraphInternalState* self, int flags)
{
    hkbBehaviorGraphInternalState_dtor(self);
    if ((flags & 1) != 0)
    {
        unsigned short memSize = self->m_memSizeAndFlags;
        unsigned int size = 40;
        if (memSize != 0xFFFF)
            size = memSize;
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_141de0210

// @f4 0x142af9be0
// `dynamic initializer for 'hkbBehaviorGraphInternalStateClass''   hkbbehaviorgraphinternalstatereflection.cpp:62
namespace f4m_142af9bf0 {
extern unsigned char hkbBehaviorGraphInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBehaviorGraphInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBehaviorGraphInternalStateClass()
{
    hkClass_ctor(hkbBehaviorGraphInternalStateClass_f, "hkbBehaviorGraphInternalState", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbBehaviorGraphInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142af9bf0

// @f4 0x142af9c50
// `dynamic initializer for 'hkbBehaviorGraphInternalStateTypeInfo''   hkbbehaviorgraphinternalstatereflection.cpp:104
namespace f4m_142af9c60 {
// Static initializer of the Havok type info for hkbBehaviorGraphInternalState: name, scoped name, the load/cleanup
// hooks, the class vtable and the object size.

struct hkTypeInfo
{
	const char* typeName;              // 00
	const char* scopedName;            // 08
	void (*finishLoadedObject)();      // 10
	void (*cleanupLoadedObject)();     // 18
	const void* vtable;                // 20
	uint64_t size;                     // 28
};

extern hkTypeInfo hkbBehaviorGraphInternalStateTypeInfo_f;

const void* getVtablehkbBehaviorGraphInternalState_f();  // returns the class vtable
void finishLoadedObjecthkbBehaviorGraphInternalState_f();         // finish loaded object
void cleanupLoadedObjecthkbBehaviorGraphInternalState_f();         // cleanup loaded object

void init_hkbBehaviorGraphInternalStateTypeInfo()
{
	const void* vtable = getVtablehkbBehaviorGraphInternalState_f();
	hkbBehaviorGraphInternalStateTypeInfo_f.typeName = "hkbBehaviorGraphInternalState";
	hkbBehaviorGraphInternalStateTypeInfo_f.scopedName = "!hkbBehaviorGraphInternalState";
	hkbBehaviorGraphInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbBehaviorGraphInternalState_f;
	hkbBehaviorGraphInternalStateTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbBehaviorGraphInternalState_f;
	hkbBehaviorGraphInternalStateTypeInfo_f.vtable = vtable;
	hkbBehaviorGraphInternalStateTypeInfo_f.size = 0x28;
}
}   // namespace f4m_142af9c60

// @f4 0x142af9cb0
// `dynamic initializer for 'hkbNodeInternalStateInfoClass''   hkbbehaviorgraphinternalstatereflection.cpp:134
namespace f4m_142af9cc0 {
extern unsigned char hkbNodeInternalStateInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbNodeInternalStateInfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbNodeInternalStateInfoClass()
{
    hkClass_ctor(hkbNodeInternalStateInfoClass_f, "hkbNodeInternalStateInfo", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbNodeInternalStateInfoClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142af9cc0

// @f4 0x142af9d20
// `dynamic initializer for 'hkbNodeInternalStateInfoTypeInfo''   hkbbehaviorgraphinternalstatereflection.cpp:176
namespace f4m_142af9d30 {
extern const char* hkbNodeInternalStateInfoTypeInfo_f;
extern const char* DAT_146565c38;
extern void* DAT_146565c40;
extern void* DAT_146565c48;
extern void* DAT_146565c50;
extern unsigned __int64 DAT_146565c58;
void* getVtablehkbNodeInternalStateInfo_f();
void finishLoadedObjecthkbNodeInternalStateInfo(void* apObject);
void cleanupLoadedObjecthkbNodeInternalStateInfo_f(void* apObject);

void init_hkbNodeInternalStateInfoTypeInfo()
{
	void* pType = getVtablehkbNodeInternalStateInfo_f();
	hkbNodeInternalStateInfoTypeInfo_f = "hkbNodeInternalStateInfo";
	DAT_146565c38 = "!hkbNodeInternalStateInfo";
	DAT_146565c40 = finishLoadedObjecthkbNodeInternalStateInfo;
	DAT_146565c48 = cleanupLoadedObjecthkbNodeInternalStateInfo_f;
	DAT_146565c50 = pType;
	DAT_146565c58 = 0x30;
}
}   // namespace f4m_142af9d30
