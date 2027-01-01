#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a1b0
// hknpMinMaxQuadTree::MinMaxLevel::staticClass   hknpminmaxquadtreereflection.cpp:62
namespace f4m_141e0a1c0 {
extern unsigned char hknpMinMaxQuadTreeMinMaxLevelClass_f[];

void* hknpMinMaxQuadTree_MinMaxLevel_staticClass()
{
    return hknpMinMaxQuadTreeMinMaxLevelClass_f;
}
}   // namespace f4m_141e0a1c0

// @f4 0x141e0a1c0
// hknpMinMaxQuadTree::staticClass   hknpminmaxquadtreereflection.cpp:117
namespace f4m_141e0a1d0 {
extern unsigned char hknpMinMaxQuadTreeClass_f[];

void* hknpMinMaxQuadTree_staticClass()
{
    return hknpMinMaxQuadTreeClass_f;
}
}   // namespace f4m_141e0a1d0

// @f4 0x141e0a1d0
// finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel   hknpminmaxquadtreereflection.cpp:69
namespace f4m_141e0a1e0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpMinMaxQuadTreeMinMaxLevel_f() {
}
}   // namespace f4m_141e0a1e0

// @f4 0x141e0a1e0
// cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel   hknpminmaxquadtreereflection.cpp:75
namespace f4m_141e0a1f0 {
// src: PC_PDB_2019 0x141e0a1f0

// Memory allocator interface: the game's global allocator at hkContainerHeapAllocator_s_alloc is one of these.
class hkMemoryAllocator
{
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void blockFree(void* p, int numBytes);
};

// The allocator object itself, declared as raw storage and viewed as an allocator interface.
extern uint8_t hkContainerHeapAllocator_s_alloc[];

// An hkArray of 4-byte elements: data pointer, size, capacity with flags.
struct MinMaxLevelArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void cleanupLoadedObjecthknpMinMaxQuadTreeMinMaxLevel(MinMaxLevelArray* p)
{
    p->m_size = 0;
    if (p->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        allocator.blockFree(p->m_data, (p->m_capacityAndFlags & 0x3fffffff) * 4);
    }
    p->m_data = 0;
    p->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141e0a1f0

// @f4 0x141e0a250
// finishLoadedObjecthknpMinMaxQuadTree   hknpminmaxquadtreereflection.cpp:124
namespace f4m_141e0a260 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpMinMaxQuadTree_f() {
}
}   // namespace f4m_141e0a260

// @f4 0x141e0a260
// cleanupLoadedObjecthknpMinMaxQuadTree   hknpminmaxquadtreereflection.cpp:130
namespace f4m_141e0a270 {
extern "C" void hknpMinMaxQuadTree_dtor(void* self);
// src: PC_PDB_2019 0x141e0a270
void cleanupLoadedObjecthknpMinMaxQuadTree_f(void* self) { hknpMinMaxQuadTree_dtor(self); }
}   // namespace f4m_141e0a270

// @f4 0x141e0a270
// hknpMinMaxQuadTree::MinMaxLevel::MinMaxLevel   hknpminmaxquadtree.inl:26
namespace f4m_141e0a280 {
struct Obj_141e0a280
{
    void* hknpMinMaxQuadTree_MinMaxLevel_ctor();
};

void* Obj_141e0a280::hknpMinMaxQuadTree_MinMaxLevel_ctor()
{
    return this;
}
}   // namespace f4m_141e0a280

// @f4 0x141e0a280
// hknpMinMaxQuadTree::MinMaxLevel::operator new   hknpminmaxquadtree.h:29
namespace f4m_141e0a290 {
// src: PC_PDB_2019 0x141e0a290
namespace hknpMinMaxQuadTree {
class MinMaxLevel {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hknpMinMaxQuadTree::MinMaxLevel::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a290

// @f4 0x141e0a290
// hknpMinMaxQuadTree::operator new   hknpminmaxquadtree.h:56
namespace f4m_141e0a2a0 {
// src: PC_PDB_2019 0x141e0a2a0
class hknpMinMaxQuadTree {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpMinMaxQuadTree::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e0a2a0

// @f4 0x141e0a2a0
// hknpMinMaxQuadTree::operator delete   hknpminmaxquadtree.h:56
namespace f4m_141e0a2b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpMinMaxQuadTree_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_141e0a2b0

// @f4 0x141e0a2e0
// hknpMinMaxQuadTree::`scalar deleting destructor'
namespace f4m_141e0a2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMinMaxQuadTree_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e0a2f0(void* self, uint32_t flags) {
    hknpMinMaxQuadTree_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141e0a2f0

// @f4 0x142b13140
// `dynamic initializer for 'hknpMinMaxQuadTreeClass''   hknpminmaxquadtreereflection.cpp:114
namespace f4m_142b13150 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hknpMinMaxQuadTreeClass_f;
extern const hkClassMember hknpMinMaxQuadTreeClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hknpMinMaxQuadTreeClass()
{
    hkClass_ctor(&hknpMinMaxQuadTreeClass_f, "hknpMinMaxQuadTree", 0, 48,
        0, 0, 0, 0, &hknpMinMaxQuadTreeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b13150

// @f4 0x142b131a0
// `dynamic initializer for 'hknpMinMaxQuadTreeMinMaxLevelClass''   hknpminmaxquadtreereflection.cpp:59
namespace f4m_142b131b0 {
extern unsigned char hknpMinMaxQuadTree_MinMaxLevelClass_Members[];
extern unsigned char hknpMinMaxQuadTreeMinMaxLevelClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMinMaxQuadTreeMinMaxLevelClass()
{
    hkClass_ctor(hknpMinMaxQuadTreeMinMaxLevelClass_f, "hknpMinMaxQuadTreeMinMaxLevel", 0, 24, 0, 0, 0, 0, hknpMinMaxQuadTree_MinMaxLevelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b131b0
