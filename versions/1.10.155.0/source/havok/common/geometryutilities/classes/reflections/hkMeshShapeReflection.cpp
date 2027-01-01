#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x141ac18d0
// cleanupLoadedObjecthkMeshSection   hkmeshshapereflection.cpp:137
namespace f4m_141ac18e0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMeshSection_f() {
}
}   // namespace f4m_141ac18e0

// @f4 0x141ac18e0
// finishLoadedObjecthkMeshSectionCinfo   hkmeshshapereflection.cpp:191
namespace f4m_141ac18f0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMeshSectionCinfo_f() {
}
}   // namespace f4m_141ac18f0

// @f4 0x141ac18f0
// cleanupLoadedObjecthkMeshSectionCinfo   hkmeshshapereflection.cpp:197
namespace f4m_141ac1900 {
class Allocator_141ac1900 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct HalfBuffer_141ac1900 {
    uint32_t field00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* data;
    uint32_t field18;
    int32_t count;
};

void cleanupLoadedObjecthkMeshSectionCinfo_f(HalfBuffer_141ac1900* buffer)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141ac1900* allocator = reinterpret_cast<Allocator_141ac1900*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ac1900

// @f4 0x141ac1990
// hkMeshSectionCinfo::~hkMeshSectionCinfo
namespace f4m_141ac19a0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkMeshBoneIndexMapping {
    short* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMeshSectionCinfo {
    void* m_vertexBuffer;
    void* m_material;
    hkMeshBoneIndexMapping m_boneMatrixMap;
    ~hkMeshSectionCinfo();
};

// src: PC_PDB_2019 0x141ac19a0
hkMeshSectionCinfo::~hkMeshSectionCinfo()
{
    m_boneMatrixMap.m_size = 0;
    if ((m_boneMatrixMap.m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_boneMatrixMap.m_data, (m_boneMatrixMap.m_capacityAndFlags & 0x3FFFFFFF) * sizeof(short));
    }
    m_boneMatrixMap.m_data = 0;
    m_boneMatrixMap.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141ac19a0

// @f4 0x141ac1a10
// hkMeshSectionCinfo::operator delete   hkmeshshape.h:180
namespace f4m_141ac1a20 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMeshSectionCinfo_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_141ac1a20

// @f4 0x141ac1a50
// hkMeshSectionCinfo::`scalar deleting destructor'
namespace f4m_141ac1a60 {
class Allocator_141ac1a60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsHolder_141ac1a60 {
    uint8_t unk00[0x58];
    void* unk58;
};

class TlsObject_141ac1a60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct Object_141ac1a60 {
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    uint32_t field18;
    int32_t count;
};

Object_141ac1a60* hkMeshSectionCinfo_scalar_deleting_destructor(Object_141ac1a60* buffer, int flags)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141ac1a60* allocator = reinterpret_cast<Allocator_141ac1a60*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        TlsHolder_141ac1a60* holder = static_cast<TlsHolder_141ac1a60*>(TlsGetValue((*reinterpret_cast<DWORD*>(&hkMemoryRouter_s_memoryRouter))));
        TlsObject_141ac1a60* object = static_cast<TlsObject_141ac1a60*>(holder->unk58);
        object->unk10(buffer, 0x40);
    }

    return buffer;
}
}   // namespace f4m_141ac1a60

// @f4 0x142aeaf30
// `dynamic initializer for 'hkMeshMaterialClass''   hkmeshshapereflection.cpp:59
namespace f4m_142aeaf40 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkMeshMaterialClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkMeshMaterialClass()
{
    hkClass_ctor(hkMeshMaterialClass_f, "hkMeshMaterial", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeaf40

// @f4 0x142aeaf90
// `dynamic initializer for 'hkMeshSectionCinfoClass''   hkmeshshapereflection.cpp:181
namespace f4m_142aeafa0 {
extern unsigned char hkMeshSectionCinfoClass_Members_f[];
extern unsigned char hkMeshSectionCinfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMeshSectionCinfoClass()
{
    hkClass_ctor(hkMeshSectionCinfoClass_f, "hkMeshSectionCinfo", 0, 64, 0, 0, 0, 0, hkMeshSectionCinfoClass_Members_f, 9, 0, 0, 0, 2);
}
}   // namespace f4m_142aeafa0

// @f4 0x142aeb000
// `dynamic initializer for 'hkMeshSectionCinfoClass_Members''   hkmeshshapereflection.cpp:159
namespace f4m_142aeb010 {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t DAT_143841738;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t DAT_143841788;

// src: REASONED; Copies two static values in order.
void init_hkMeshSectionCinfoClass_Members() {
    DAT_143841738 = hkMeshSectionPrimitiveTypeEnum;
    DAT_143841788 = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace f4m_142aeb010

// @f4 0x142aeb020
// `dynamic initializer for 'hkMeshSectionClass''   hkmeshshapereflection.cpp:127
namespace f4m_142aeb030 {
extern unsigned char hkMeshSectionEnums[];
extern unsigned char hkMeshSectionClass_Members_f[];
extern unsigned char hkMeshSectionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMeshSectionClass()
{
    hkClass_ctor(hkMeshSectionClass_f, "hkMeshSection", 0, 64, 0, 0, hkMeshSectionEnums, 2, hkMeshSectionClass_Members_f, 11, 0, 0, 0, 2);
}
}   // namespace f4m_142aeb030

// @f4 0x142aeb090
// `dynamic initializer for 'hkMeshSectionClass_Members''   hkmeshshapereflection.cpp:100
namespace f4m_142aeb0a0 {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t DAT_1438414d0;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t DAT_143841598;

// src: REASONED; Copies two static values in order.
void init_hkMeshSectionClass_Members() {
    DAT_1438414d0 = hkMeshSectionPrimitiveTypeEnum;
    DAT_143841598 = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace f4m_142aeb0a0

// @f4 0x142aeb0b0
// `dynamic initializer for 'hkMeshShapeClass''   hkmeshshapereflection.cpp:243
namespace f4m_142aeb0c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshShapeClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern hkClassEnum const hkMeshShapeEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshShape"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshShape()
{
    hkClass_ctor(&hkMeshShapeClass_f, "hkMeshShape", &hkReferencedObjectClass_f, 0x10, 0, 0, hkMeshShapeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb0c0
