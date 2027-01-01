#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <string.h>
#include "NiPoint3.h"
#include <emmintrin.h>
#include <atomic>

// @f4 0x142488d90
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:47
namespace f4m_142488da0 {
uint32_t * BSPathingLocation_ctor(uint32_t *argument1)



{

  *argument1 = 0x7f7fffff;

  argument1[1] = 0x7f7fffff;

  argument1[2] = 0x7f7fffff;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  argument1[10] = 0xffff;

  return argument1;

}
}   // namespace f4m_142488da0

// @f4 0x142488dd0
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:66
namespace f4m_142488de0 {
struct RefCounted_142488de0 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Cls_142488de0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_142488de0* unk20;
    uint16_t unk28;
    uint8_t unk2a;
    uint8_t unk2b;
};

extern "C" Cls_142488de0* BSPathingLocation_ctor_2(Cls_142488de0* self, Cls_142488de0* src)
{
    self->unk00 = src->unk00;
    self->unk04 = src->unk04;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    RefCounted_142488de0* p = src->unk20;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->unk28 = src->unk28;
    self->unk2a = src->unk2a;
    self->unk2b = src->unk2b;
    return self;
}
}   // namespace f4m_142488de0

// @f4 0x142488e30
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:78
namespace f4m_142488e40 {
struct Shared_142488e40 {
    uint32_t pad00;
    uint32_t pad04;
    volatile long refCount;     // 0x08
};

struct Owner_142488e40 {
    char pad00[0x50];
    Shared_142488e40* shared;   // 0x50
};

struct Source_142488e40 {
    Owner_142488e40* owner;     // 0x00
    uint16_t id;                // 0x08
    char pad0a[6];
    float pos[3];               // 0x10
};

struct Result_142488e40 {
    float pos[3];               // 0x00
    char pad0c[4];
    Owner_142488e40* owner;     // 0x10
    void* pad18;                // 0x18
    Shared_142488e40* shared;   // 0x20
    uint16_t id;                // 0x28
    bool flagA;                 // 0x2a
    bool flagB;                 // 0x2b
};

Result_142488e40* BSPathingLocation_ctor_3(Result_142488e40* self, const Source_142488e40* src) {
    self->pos[0] = src->pos[0];
    self->pos[1] = src->pos[1];
    self->pos[2] = src->pos[2];
    Owner_142488e40* owner = src->owner;
    self->pad18 = 0;
    self->owner = owner;
    self->shared = owner->shared;
    Shared_142488e40* shared = owner->shared;
    if (shared)
        _InterlockedIncrement(&shared->refCount);
    uint16_t id = src->id;
    self->flagA = true;
    self->flagB = false;
    self->id = id;
    return self;
}
}   // namespace f4m_142488e40

// @f4 0x142488e80
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:91
namespace f4m_142488e90 {
struct Counted_142488e90
{
    virtual void* Destroy(uint32_t flags);

    volatile long refCount;     // 0x08
};

// Intrusive smart pointer: assignment adds a reference to the new object and drops the old one.
struct CountedPtr_142488e90
{
    CountedPtr_142488e90() throw() : object(0) {}

    CountedPtr_142488e90& operator=(Counted_142488e90* other)
    {
        Counted_142488e90* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
        return *this;
    }

    Counted_142488e90* object;
};

struct Node_142488e90
{
    uint8_t pad[0x50];
    Counted_142488e90* counted; // 0x50
};

struct Src_142488e90
{
    void* handle;               // 0x00
    uint16_t word;              // 0x08
    uint8_t pad0a[6];
    uint32_t a;                 // 0x10
    uint32_t b;                 // 0x14
    uint32_t c;                 // 0x18
};

Node_142488e90* BSNavmesh_QNavmeshInfo(void* handle);

struct Dest_FUN_142488e90
{
    Dest_FUN_142488e90(const Src_142488e90& src);

    uint32_t a;                 // 0x00
    uint32_t b;                 // 0x04
    uint32_t c;                 // 0x08
    uint32_t pad0c;
    Node_142488e90* node;       // 0x10
    uint64_t zero18;            // 0x18
    CountedPtr_142488e90 counted;   // 0x20
    uint16_t word;              // 0x28
    bool flag2a;                // 0x2a
    bool flag2b;                // 0x2b
};

Dest_FUN_142488e90::Dest_FUN_142488e90(const Src_142488e90& src)
    : a(src.a), b(src.b), c(src.c),
      node(src.handle ? BSNavmesh_QNavmeshInfo(src.handle) : 0),
      zero18(0), word(src.word), flag2a(true), flag2b(false)
{
    if (node)
        counted = node->counted;
}
}   // namespace f4m_142488e90

// @f4 0x142488f20
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:107
namespace f4m_142488f30 {
struct RefObject
{
    virtual ~RefObject();
    long m_iRefCount;
};

struct RefOwner
{
    char pad0[0x50];
    RefObject* m_pField50;
};

extern "C" RefOwner* BSNavmesh_QNavmeshInfo(void* aHandle);

struct RefSource
{
    void* m_pField00;
    unsigned short volatile m_usField08;
    char pad0A[0x0E];
    float m_fField18;
    float m_fField1C;
    float m_fField20;
};

struct RefTarget
{
    float m_fField00;
    float m_fField04;
    float m_fField08;
    char pad0C[0x04];
    RefOwner* m_pField10;
    void* m_pField18;
    RefObject* m_pField20;
    unsigned short m_usField28;
    unsigned char m_ucField2A;
    unsigned char m_ucField2B;
};

RefTarget* BSPathingLocation_ctor_4(RefTarget* self, const RefSource* src)
{
    self->m_fField00 = src->m_fField18;
    self->m_fField04 = src->m_fField1C;
    self->m_fField08 = src->m_fField20;

    self->m_pField10 = src->m_pField00 ? BSNavmesh_QNavmeshInfo(src->m_pField00) : NULL;
    self->m_pField18 = NULL;
    self->m_pField20 = NULL;
    self->m_usField28 = src->m_usField08;
    self->m_ucField2A = 1;
    self->m_ucField2B = 0;

    if (self->m_pField10)
    {
        RefObject* p = self->m_pField10->m_pField50;
        RefObject* old = self->m_pField20;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->m_iRefCount);
            self->m_pField20 = p;
            if (old && _InterlockedDecrement(&old->m_iRefCount) == 0)
                delete old;
        }
    }
    return self;
}
}   // namespace f4m_142488f30

// @f4 0x142488fc0
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:203
namespace f4m_142488fd0 {
struct Resource;
struct ResourceSource
{
    const void* dispatch;
    volatile long referenceCount;
};

struct ResourceResult
{
    Resource** entries;
    void* allocator;
    uint32_t count;
};

struct ResourceProvider
{
    virtual void Destroy();
    virtual ResourceResult* Resolve(ResourceSource* source);
};

extern ResourceProvider* DAT_1458ceb18;

struct ResourceKey
{
    uint32_t id;
    uint32_t type;
    uint32_t category;

    void CopyFrom(const ResourceKey& source)
    {
        id = source.id;
        type = source.type;
        category = source.category;
    }
};

struct ResourceLookup
{
    ResourceKey key;
    Resource* directResource;
    ResourceResult* results;
    ResourceSource* source;
    union
    {
        uint32_t packedState;
        struct
        {
            uint16_t index;
            uint8_t flags;
            uint8_t status;
        };
    };
};

ResourceLookup* BSPathingLocation_ctor_5(ResourceLookup* lookup, const ResourceKey& key,
                              ResourceSource* const& source)
{
    lookup->key.CopyFrom(key);
    lookup->source = source;
    if (source)
        _InterlockedIncrement(&source->referenceCount);
    lookup->packedState = 0xffff;

    if (source)
    {
        ResourceResult* results = DAT_1458ceb18->Resolve(source);
        lookup->results = results;
        if (results && results->count == 1)
        {
            Resource* resource = results->entries[0];
            lookup->results = 0;
            lookup->flags |= 1;
            lookup->directResource = resource;
        }
        else
        {
            lookup->directResource = 0;
            lookup->flags &= ~1;
        }
    }
    else
    {
        lookup->directResource = 0;
        lookup->results = 0;
    }

    return lookup;
}
}   // namespace f4m_142488fd0

// @f4 0x142489060
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:142
namespace f4m_142489070 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}

    float x;
    float y;
    float z;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();

    volatile long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    T* pPtr;
};

class BSNavmeshInfo {
public:
    uint32_t NavMeshID;                                 // 0x00
    NiPoint3 ApproxLocation;                            // 0x04
    void* pConnectedDoorsA;                             // 0x10
    uint32_t* pAdjacentMeshesA;                         // 0x18
    uint8_t AdjacentDynamicMeshesA[0x18];               // 0x20
    uint16_t usConnectedDoorCount;                      // 0x38
    uint16_t usAdjacentMeshCount;                       // 0x3a
    float fPreferredPercent;                            // 0x3c
    void* pNavMesh;                                     // 0x40
    void* pBounds;                                      // 0x48
    BSTSmartPointer<BSPathingCell> spCell;              // 0x50
    uint16_t usPreferredStartIndex;                     // 0x58
    uint8_t uiFlags;                                    // 0x5a
};

struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo);

    NiPoint3 Location;                                  // 0x00
    const BSNavmeshInfo* pNavMesh;                      // 0x10
    const NavmeshInfoArray* pNavMeshes;                 // 0x18
    BSTSmartPointer<BSPathingCell> spCell;              // 0x20
    uint16_t usTriangle;                                // 0x28
    uint8_t uiFlags;                                    // 0x2a
    uint8_t uiClientData;                               // 0x2b
};

// src: PC_PDB_2019 0x142489070
BSPathingLocation::BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo)
    : Location(arLocation),
      pNavMesh(apNavMeshInfo),
      pNavMeshes(0),
      spCell(apNavMeshInfo->spCell),
      usTriangle(0xffff),
      uiFlags(1),
      uiClientData(0)
{
}
}   // namespace f4m_142489070

// @f4 0x1424890b0
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:159
namespace f4m_1424890c0 {
struct Point_1424890c0
{
    void Set(const Point_1424890c0& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }

    int32_t x, y, z;
};

struct RefCounted_1424890c0
{
    void*         vtable;
    volatile long refCount; // 0x08
};

struct Source_1424890c0
{
    uint8_t               unk00[0x50];
    RefCounted_1424890c0* model; // 0x50
};

struct Object_1424890c0
{
    Object_1424890c0* BSPathingLocation_ctor_6(const Point_1424890c0& point, Source_1424890c0* source, uint16_t id); // constructor

    Point_1424890c0       point;  // 0x00
    uint8_t               unk0C[4];
    Source_1424890c0*     source; // 0x10
    void*                 unk18;  // 0x18
    RefCounted_1424890c0* model;  // 0x20
    uint16_t              id;     // 0x28
    uint8_t               active; // 0x2a
    uint8_t               unk2B;  // 0x2b
};

Object_1424890c0* Object_1424890c0::BSPathingLocation_ctor_6(const Point_1424890c0& p, Source_1424890c0* s, uint16_t i)
{
    point.Set(p);
    source = s;
    unk18 = NULL;
    model = s->model;
    if (s->model)
    {
        _InterlockedIncrement(&s->model->refCount);
    }
    id = i;
    active = 1;
    unk2B = 0;
    return this;
}
}   // namespace f4m_1424890c0

// @f4 0x142489100
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:174
namespace f4m_142489110 {
extern uint64_t DAT_1458ceb18;
void BSPathingLocation_SetupData(uint64_t, uint64_t, uint64_t);

uint32_t * BSPathingLocation_ctor_7(uint32_t *argument1,uint32_t *argument2,uint64_t argument3)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  argument1[10] = 0xffff;

  BSPathingLocation_SetupData((uint64_t)(argument1),(uint64_t)(argument3),(uint64_t)(DAT_1458ceb18 + 8));

  return argument1;

}
}   // namespace f4m_142489110

// @f4 0x142489160
// BSPathingLocation::BSPathingLocation   bspathinglocation.cpp:190
namespace f4m_142489170 {
void BSPathingLocation_SetupData(uint64_t, uint64_t, uint64_t);

uint32_t *

BSPathingLocation_ctor_8(uint32_t *argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  argument1[10] = 0xffff;

  BSPathingLocation_SetupData((uint64_t)(argument1),(uint64_t)(argument3),(uint64_t)(argument4));

  return argument1;

}
}   // namespace f4m_142489170

// @f4 0x1424891b0
// BSPathingLocation::~BSPathingLocation   bspathinglocation.cpp:52
namespace f4m_1424891c0 {
struct Counted_14253cdf0 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x20; the last reference destroys the pointee (deleting destructor).
void BSPathingLocation_dtor(char* object)
{
    Counted_14253cdf0* released = *reinterpret_cast<Counted_14253cdf0**>(object + 0x20);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace f4m_1424891c0

// @f4 0x1424891e0
// BSPathingLocation::operator=   bspathinglocation.cpp:119
namespace f4m_1424891f0 {
struct Object_1424891f0 {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unk0c;
};

struct CopyableRecord_1424891f0 {
    uint32_t field00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    Object_1424891f0* object;       
    uint16_t unk28;                 
    uint8_t unk2a;                  
    uint8_t unk2b;                  
};

CopyableRecord_1424891f0* BSPathingLocation_op_assign(CopyableRecord_1424891f0* dest, const CopyableRecord_1424891f0* src)
{
    dest->field00 = src->field00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;
    dest->unk28 = src->unk28;
    dest->unk2a = src->unk2a;

    Object_1424891f0* incoming = src->object;
    Object_1424891f0* previous = dest->object;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        dest->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    dest->unk2b = src->unk2b;
    return dest;
}
}   // namespace f4m_1424891f0

// @f4 0x142489270
// BSPathingLocation::SetNavMeshInfo   bspathinglocation.cpp:354
namespace f4m_142489280 {
struct RefCounted_142489280 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_142489280 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint64_t unk18;
    RefCounted_142489280* ptr20;
    uint16_t unk28;
    uint8_t unk2a;
};

extern "C" void BSPathingLocation_SetNavMeshInfo(Cls_142489280* self, void* arg)
{
    self->unk18 = 0;
    self->ptr10 = arg;
    RefCounted_142489280* rax = *reinterpret_cast<RefCounted_142489280**>(static_cast<uint8_t*>(arg) + 0x50);
    RefCounted_142489280* rcx = self->ptr20;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr20 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk2a |= 1;
    self->unk28 = 0xFFFF;
}
}   // namespace f4m_142489280

// @f4 0x1424892d0
// BSPathingLocation::SetLocation   bspathinglocation.cpp:371
namespace f4m_1424892e0 {
class RefObject_1424892e0
{
public:
    virtual void DeleteThis(uint32_t flags);   // 0x00
    volatile long refCount;                    // 0x08
};

struct Manager_1424892e0
{
    virtual void v0();
    virtual bool FUN_Lookup(void* key, RefObject_1424892e0** current, RefObject_1424892e0** found);   // 0x08
};

extern Manager_1424892e0* DAT_145a060e0;

class Record_1424892e0
{
public:
    void BSPathingLocation_SetLocation(const Record_1424892e0* other);

    uint32_t a;                     // 0x00
    uint32_t b;                     // 0x04
    uint32_t c;                     // 0x08
    char pad0c[0x20 - 0x0c];
    RefObject_1424892e0* object;    // 0x20
    uint16_t id;                    // 0x28
};

void BSPathingLocation_SetupData_2(Record_1424892e0* self, const Record_1424892e0* other, RefObject_1424892e0** object);

void Record_1424892e0::BSPathingLocation_SetLocation(const Record_1424892e0* other)
{
    RefObject_1424892e0* found = 0;
    a = other->a;
    b = other->b;
    c = other->c;
    id = 0xffff;
    bool ok = DAT_145a060e0->FUN_Lookup(this, &object, &found);
    RefObject_1424892e0* newObj = found;
    if (ok && newObj != object)
    {
        RefObject_1424892e0* old = object;
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        object = newObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
        BSPathingLocation_SetupData_2(this, other, &object);
    }
    RefObject_1424892e0* p = found;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}
}   // namespace f4m_1424892e0

// @f4 0x1424893b0
// BSPathingLocation::SetTriangleIndex   bspathinglocation.cpp:393
namespace f4m_1424893c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

void BSPathingLocation_SetTriangleIndex(UnkObject* self, uint16_t value) {
    self->unk28 = value;
}
}   // namespace f4m_1424893c0

// @f4 0x1424893c0
// BSPathingLocation::SetLocationAndCell   bspathinglocation.cpp:232
namespace f4m_1424893d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    Object5* m20;
    unsigned short m28;
    unsigned char m2a;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object5
{
    virtual void vf0(int, Object3*);
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual Object7* vf1(void*);
};

struct Object7
{
    Object8* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object8
{
    void* m0;
};

extern Object6* DAT_1458ceb18;

void* BSPathingLocation_SetLocationAndCell(Object2* apArg1, Object* apArg2, Object3* apArg3)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m4 = apArg2->m4;
    (&apArg1->m8)[0] = apArg2->m8;
    apArg1->m2a = 0;
    apArg1->m28 = 0xffff;
    if ((void*)apArg3->m0 != (void*)apArg1->m20)
    {
        void* value3 = apArg3->m0;
        Object5* value4 = apArg1->m20;
        if (apArg3->m0 != 0)
        {
            void* value = apArg3->m0;
            void* value2 = apArg1->m20;
            _InterlockedIncrement((long*)&apArg3->m0->m8);
            value3 = value;
            value4 = (Object5*)value2;
        }
        apArg1->m20 = (Object5*)value3;
        if (value4 != 0)
        {
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf0(1, apArg3);
            }
        }
    }
    Object7* result2 = (Object7*)DAT_1458ceb18->vf1(apArg3->m0);
    apArg1->m18 = result2;
    if (result2 != 0 && result2->m10 == 1)
    {
        void* value7 = result2->m0;
        void* value8 = result2->m0->m0;
        apArg1->m2a |= 1;
        apArg1->m18 = 0;
        apArg1->m10 = value8;
        return value7;
    }
    apArg1->m2a &= -2;
    apArg1->m10 = 0;
    return result2;
}
}   // namespace f4m_1424893d0

// @f4 0x142489750
// BSPathingLocation::GetBestNavMeshInfo   bspathinglocation.cpp:447
namespace f4m_142489760 {
uint64_t BSPathingLocation_GetBestNavMeshInfo(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2a);
            if (!((value3 & 1) == 0)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return value1;
}
}   // namespace f4m_142489760

// @f4 0x142489780
// BSPathingLocation::GetNavMeshInfos   bspathinglocation.cpp:469
namespace f4m_142489790 {
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArray_CopyTo(void* p);

class Source {
public:
    bool Fill(ScrapArray* out);

    void* pad0;
    void* pad1;
    void* item;
    void* other;
};

bool Source::Fill(ScrapArray* out)
{
    if (out->data) {
        out->size = 0;
    }
    if (item) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(out);
        uint32_t index = out->AddUninitialized(functor, out->capacity, 8);
        if (index != 0xffffffff) {
            void** slot = (void**)((uint8_t*)out->data + (uint64_t)index * 8);
            if (slot) {
                *slot = item;
            }
        }
    } else {
        if (other) {
            BSTArray_CopyTo(other);
        }
    }
    return out->size != 0;
}
}   // namespace f4m_142489790

// @f4 0x142489820
// BSPathingLocation::GetNavMesh   bspathinglocation.cpp:491
namespace f4m_142489830 {
extern "C" void BSNavmeshInfo_GetNavMesh(void* self, void* ptr);

struct RefCounted_142489830 {
    void* vtable;
    volatile long refCount;
    uint32_t pad0c;
};

struct Cls_142489830 {
    uint8_t unk00[0x10];
    void* field10;
};

extern "C" bool BSPathingLocation_GetNavMesh(Cls_142489830* self, RefCounted_142489830** slot)
{
    RefCounted_142489830* obj = *slot;
    if (obj != nullptr) {
        *slot = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DeletingDtor)(RefCounted_142489830*, int);
            DeletingDtor dtor = *reinterpret_cast<DeletingDtor*>(obj->vtable);
            dtor(obj, 1);
        }
    }
    if (self->field10 != nullptr) {
        BSNavmeshInfo_GetNavMesh(self->field10, slot);
    }
    return *slot != nullptr;
}
}   // namespace f4m_142489830

// @f4 0x142489880
// BSPathingLocation::GetNavMeshAndTriangle   bspathinglocation.cpp:506
namespace f4m_142489890 {
extern "C" bool BSNavmeshInfo_GetNavMesh_2(void* self);

struct Cls_142489890 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    uint16_t field28;
};

extern "C" bool BSPathingLocation_GetNavMeshAndTriangle(Cls_142489890* self, uint64_t param2, uint16_t* out)
{
    void* p = self->ptr10;
    if (p != nullptr && self->field28 != 0xFFFF) {
        if (BSNavmeshInfo_GetNavMesh_2(p)) {
            *out = self->field28;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142489890

// @f4 0x1424898e0
// BSPathingLocation::GetNavMeshAndTriangle   bspathinglocation.cpp:525
namespace f4m_1424898f0 {
extern "C" bool BSNavmeshInfo_GetNavMesh(void* self);

struct Cls_142489890 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    uint16_t field28;
};

extern "C" bool BSPathingLocation_GetNavMeshAndTriangle_2(Cls_142489890* self, uint64_t param2, uint16_t* out)
{
    void* p = self->ptr10;
    if (p != nullptr && self->field28 != 0xFFFF) {
        if (BSNavmeshInfo_GetNavMesh(p)) {
            *out = self->field28;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424898f0

// @f4 0x142489980
// BSPathingLocation::GetFastNavMeshTriLocation   bspathinglocation.cpp:560
namespace f4m_142489990 {
extern "C" bool BSNavmeshInfo_GetNavMesh(void* self, void** out);

struct Cls_142489990 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[0x10];
    uint16_t unk28;
};

struct RefCounted_142489990 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Out_142489990 {
    void* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" bool BSPathingLocation_GetFastNavMeshTriLocation(Cls_142489990* self, Out_142489990* out)
{
    void* rcx = self->unk10;
    bool bl = false;
    if (rcx != nullptr && self->unk28 != 0xffff) {
        void* result = nullptr;
        bool ok = BSNavmeshInfo_GetNavMesh(rcx, &result);
        rcx = result;
        if (ok) {
            out->unk00 = rcx;
            out->unk08 = self->unk28;
            bl = true;
            out->unk10 = self->unk00;
            out->unk14 = self->unk04;
            out->unk18 = self->unk08;
        }
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_142489990*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    return bl;
}
}   // namespace f4m_142489990

// @f4 0x142489a20
// BSPathingLocation::GetNavMesh   bspathinglocation.cpp:579
namespace f4m_142489a30 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* BSPathingLocation_GetNavMesh_2(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x40) : 0; }
}   // namespace f4m_142489a30

// @f4 0x142489a40
// BSPathingLocation::GetCell   bspathinglocation.cpp:1307
namespace f4m_142489a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSPathingLocation_GetCell(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_142489a50

// @f4 0x142489a50
// BSPathingLocation::HasNavMeshData   bspathinglocation.cpp:585
namespace f4m_142489a60 {
struct Object;
struct Type1_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x10];
	unsigned short u28;
};

struct Type1_10
{
	char pad00[0x40];
	unsigned __int64 u40;
};



unsigned char BSPathingLocation_HasNavMeshData(Object* apThis)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	if (v0->u40)
	{
	if (apThis->u28 != 0xffff)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_142489a60

// @f4 0x142489a80
// BSPathingLocation::ResolveNavMeshInfo   bspathinglocation.cpp:594
namespace f4m_142489a90 {
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global_1458ceb18
{
	void* m_00;  // 00
	void* m_08;  // 08
};

extern Global_1458ceb18* DAT_1458ceb18;

void BSPathingLocation_ResolveNavMeshInfo(void* a_object, void** a_entry);

// Calls BSPathingLocation_ResolveNavMeshInfo with the member at +8 of the object the global points to.
void BSPathingLocation_ResolveNavMeshInfo_2(void* a_object)
{
	BSPathingLocation_ResolveNavMeshInfo(a_object, &DAT_1458ceb18->m_08);
}
}   // namespace f4m_142489a90

// @f4 0x142489f60
// BSPathingLocation::ForceResolveNavMeshInfo   bspathinglocation.cpp:809
namespace f4m_142489f70 {
void BSPathingLocation_ResolveNavMeshInfo(void* self);

// src: reasoned - sets field +0x28 to 0xffff then tail-calls BSPathingLocation_ResolveNavMeshInfo
void BSPathingLocation_ForceResolveNavMeshInfo(void* self)
{
    *(unsigned short*)((char*)self + 0x28) = 0xffff;
    BSPathingLocation_ResolveNavMeshInfo(self);
}
}   // namespace f4m_142489f70

// @f4 0x142489f80
// BSPathingLocation::ResolveToClosestNavmeshAndTriangle   bspathinglocation.cpp:827
namespace f4m_142489f90 {
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global_1458ceb18
{
	void* m_00;  // 00
	void* m_08;  // 08
};

extern Global_1458ceb18* DAT_1458ceb18;

void BSPathingLocation_ResolveToClosestNavmeshAndTriangle(void* a_object, void** a_entry);

// Calls BSPathingLocation_ResolveToClosestNavmeshAndTriangle with the member at +8 of the object the global points to.
void BSPathingLocation_ResolveToClosestNavmeshAndTriangle_2(void* a_object)
{
	BSPathingLocation_ResolveToClosestNavmeshAndTriangle(a_object, &DAT_1458ceb18->m_08);
}
}   // namespace f4m_142489f90

// @f4 0x14248a7e0
// BSPathingLocation::ResolveNavMeshLocation   bspathinglocation.cpp:1048
namespace f4m_14248a7f0 {
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global_1458ceb18
{
	void* m_00;  // 00
	void* m_08;  // 08
};

extern Global_1458ceb18* DAT_1458ceb18;

void BSPathingLocation_ResolveNavMeshLocation(void* a_object, void** a_entry);

// Calls BSPathingLocation_ResolveNavMeshLocation with the member at +8 of the object the global points to.
void BSPathingLocation_ResolveNavMeshLocation_2(void* a_object)
{
	BSPathingLocation_ResolveNavMeshLocation(a_object, &DAT_1458ceb18->m_08);
}
}   // namespace f4m_14248a7f0

// @f4 0x14248a880
// BSPathingLocation::QValid   bspathinglocation.cpp:404
namespace f4m_14248a890 {
// BSPathingCell, virtual QValid at slot 8.  src: PDB 1.10.155
class BSPathingCell {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual bool QValid() = 0;
};

// src: PDB 1.10.155 BSPathingLocation
struct BSPathingLocation {
    float Location[3];
    void* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* pCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PDB 1.10.155 BSPathingLocation::QValid
bool BSPathingLocation_QValid(BSPathingLocation* pLocation)
{
    bool result = true;
    if ((pLocation->uiFlags & 2u) <= 0u) {
        BSPathingCell* pCell = pLocation->pCell;
        if (pCell == nullptr || !pCell->QValid())
            return false;
    }
    return result;
}
}   // namespace f4m_14248a890

// @f4 0x14248aa60
// BSPathingLocation::ClearTriangleData   bspathinglocation.cpp:818
namespace f4m_14248aa70 {
// An object with a 16-bit value at +0x28.
struct ShortValue_14248aa70
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	void* unk20;             // 20
	unsigned short m_value;  // 28

	void BSPathingLocation_ClearTriangleData();
};

// Sets the 16-bit value to all ones.
void ShortValue_14248aa70::BSPathingLocation_ClearTriangleData()
{
	m_value = 0xFFFF;
}
}   // namespace f4m_14248aa70

// @f4 0x14248aa70
// BSPathingLocation::PrintDebugText   bspathinglocation.cpp:1154
namespace f4m_14248aa80 {
int FormatTextBuffer(char* dest, size_t capacity, const char* format, ...);
struct NavMeshInfoID { unsigned id; };
struct NavMeshInfoList : BSTArrayHeapAllocator, BSTArrayBase {
    NavMeshInfoID* operator[](unsigned index) const {
        return static_cast<NavMeshInfoID**>(data)[index];
    }
};
struct PathingLocation {
    float x, y, z;
    NavMeshInfoID* mesh;
    NavMeshInfoList* meshes;
    void* cell;
    unsigned short triangle;
};

// src: STRING "<Unknown Pathing Location>"
void FormatPathingLocation(const PathingLocation& location, char* output, int size)
{
    if (location.mesh) {
        char meshID[260];
        FormatTextBuffer(meshID, sizeof(meshID), "%08x", location.mesh->id);
        if (location.triangle != 0xffff)
            FormatTextBuffer(output, size, "%s, Tri %u, %.2f %.2f %.2f", meshID,
                             location.triangle, location.x, location.y, location.z);
        else
            FormatTextBuffer(output, size, "%s, %.2f %.2f %.2f", meshID,
                             location.x, location.y, location.z);
    } else if (location.meshes) {
        char list[260];
        FormatTextBuffer(list, sizeof(list), "[");
        unsigned count = location.meshes->size < 20 ? location.meshes->size : 20;
        for (unsigned i = 0; i < count; ++i) {
            char meshID[260];
            FormatTextBuffer(meshID, sizeof(meshID), "%08x", (*location.meshes)[i]->id);
            strcat_s(list, sizeof(list), meshID);
            if (i < location.meshes->size - 1)
                strcat_s(list, sizeof(list), ", ");
        }
        strcat_s(list, sizeof(list), "]");
        FormatTextBuffer(output, size, "%.2f %.2f %.2f %s",
                         location.x, location.y, location.z, list);
    } else if (location.cell) {
        char cellName[260];
        cellName[0] = '\0';
        FormatTextBuffer(output, size, "<Cell %s has no navmesh>", cellName);
    } else {
        FormatTextBuffer(output, size, "<Unknown Pathing Location>");
    }
}
}   // namespace f4m_14248aa80

// @f4 0x14248ace0
// BSPathingLocation::IsValidLocation   bspathinglocation.cpp:1201
namespace f4m_14248acf0 {
// src: PC_PDB_2019 0x14248acf0

class NiPoint2 {
public:
    float x;
    float y;
    NiPoint2() {}
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
};

struct BSNavmeshInfo {
    uint8_t pad00[0x40];
    void* pNavMesh;
};

struct FindTriangleForLocationFilter {
    uint8_t pad00[8];
};

class BSPathingLocation;

class BSPathing {
public:
    struct CheckLineOfSightFilter;

    uint8_t pad00[0x08];
    FindTriangleForLocationFilter kDefaultFilter;

    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apHitLoc, CheckLineOfSightFilter* apFilter);
};

extern BSPathing* DAT_1458ceb18;
extern uint32_t DAT_146593d60;
extern __declspec(align(16)) NiPoint2 directionMultArray[8];
extern const __m128 DAT_14302de10;
extern const __m128 DAT_14302de20;
extern const __m128 DAT_14302de30;

class BSPathingLocation {
public:
    NiPoint3 Location;
    uint32_t pad0C;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;

    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool IsValidLocation(float afRadius);
};

bool BSPathingLocation::IsValidLocation(float afRadius) {
    bool bValid = true;
    if (ResolveNavMeshInfo(DAT_1458ceb18->kDefaultFilter) &&
        pNavMesh && pNavMesh->pNavMesh && usTriangle != 0xFFFF && afRadius > 0.0f) {
        if (!(DAT_146593d60 & 1)) {
            DAT_146593d60 |= 1;
            directionMultArray[1].x = 0.70710677f;
            directionMultArray[1].y = 0.70710677f;
            *reinterpret_cast<__m128*>(&directionMultArray[2]) = DAT_14302de10;
            *reinterpret_cast<__m128*>(&directionMultArray[4]) = DAT_14302de30;
            *reinterpret_cast<__m128*>(&directionMultArray[6]) = DAT_14302de20;
        }
        for (uint32_t i = 0; i < 8 && bValid; ++i) {
            NiPoint3 testLocation;
            testLocation.x = Location.x + afRadius * directionMultArray[i].x;
            testLocation.y = Location.y + afRadius * directionMultArray[i].y;
            testLocation.z = Location.z;
            bValid = DAT_1458ceb18->CheckLineOfSight(*this, testLocation, 0, 0);
        }
    } else {
        bValid = false;
    }
    return bValid;
}
}   // namespace f4m_14248acf0

// @f4 0x14248ae50
// BSPathingLocation::GetNavMeshHeightOffset   bspathinglocation.cpp:1224
namespace f4m_14248ae60 {
struct BSTSmartPointerIntrusiveRefCount {};
class BSNavmesh;
class BSNavmeshInfo;

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    long refs;
    bool ComputeTriangleZForLocation(unsigned short tri, const NiPoint3& loc, float& z) const throw();
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* p;
    BSTSmartPointer() throw() : p(0) {}
    ~BSTSmartPointer() throw() {}
    operator T*() const throw() { return p; }
    T* operator->() const throw() { return p; }
    BSTSmartPointer& operator=(T* v) throw() {
        T* old = p;
        p = v;
        if (old) {
            if (_InterlockedDecrement((long*)&old->refs) == 0) {
                void** vt = *(void***)old;
                ((void (__fastcall *)(T*, int))vt[0])(old, 1);
            }
        }
        return *this;
    }
};

typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> SmartPtr;
struct FindTriangleForLocationFilter { char pad[0x20]; };
class BSNavmeshInfo { public: char pad[0x40]; void* x; bool GetNavMesh(SmartPtr& out) const throw(); };
class BSPathingCell;
extern unsigned char* DAT_1458ceb18;
extern float DAT_142c48d68;
class BSPathingLocation {
public:
    NiPoint3 Location; int pad; const BSNavmeshInfo* pNavMesh; const void* pNavMeshes; void* spCell; unsigned short usTriangle;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter) throw();
    float GetNavMeshHeightOffset() throw();
};

float BSPathingLocation::GetNavMeshHeightOffset() {
    float fresult = DAT_142c48d68;
    SmartPtr spnavmesh; spnavmesh.p = 0;
    if (ResolveNavMeshInfo(*(FindTriangleForLocationFilter*)(DAT_1458ceb18 + 8)) && pNavMesh && pNavMesh->x && usTriangle != 0xffff) {
        if (spnavmesh) spnavmesh = (BSNavmesh*)0;
        if (pNavMesh) pNavMesh->GetNavMesh(spnavmesh);
        if (spnavmesh.p && spnavmesh.p->ComputeTriangleZForLocation(usTriangle, Location, fresult))
            fresult = Location.z - fresult;
    }
    __m128 resultVec = _mm_load_ss(&fresult);
    if (spnavmesh.p) {
        BSNavmesh* old = spnavmesh.p;
        if (_InterlockedDecrement((long*)&old->refs) == 0) {
            void** vt = *(void***)old;
            ((void (__fastcall *)(BSNavmesh*, int))vt[0])(old, 1);
        }
    }
    return _mm_cvtss_f32(resultVec);
}
}   // namespace f4m_14248ae60

// @f4 0x14248af70
// BSPathingLocation::IsCloseTo   bspathinglocation.cpp:1239
namespace f4m_14248af80 {
class DispatchInterface14248af80_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t, float) = 0;
};

extern uint64_t DAT_145a060e0;

uint64_t BSPathingLocation_IsCloseTo(uint64_t arg1, uint64_t arg2, float arg3)
{
    const uint64_t value1 = DAT_145a060e0;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14248af80_2a*>(value1)->Invoke(arg1, arg1 + 0x20, arg2, arg2 + 0x20, arg3);
    return callResult1;
}
}   // namespace f4m_14248af80

// @f4 0x14248afb0
// BSPathingLocation::IsWaterLocation   bspathinglocation.cpp:1248
namespace f4m_14248afc0 {
// The filter a triangle search passes through.  src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual bool Accept(const void* triangle);
};

// Accepts triangles within a height range.  src: RTTI
class FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
public:
    FindTriangleForLocationFilterCheckDeltaZ() : maxDeltaUp(3.402823466e+38F), maxDeltaDown(3.402823466e+38F) {}
    virtual bool Accept(const void* triangle);

    float maxDeltaUp;
    float maxDeltaDown;
};

class NavMesh;
class NavMeshInfo;

// A location on the navmesh: the mesh it is on and the triangle index.
struct NavMeshLocation {
    uint8_t unk00[0x10];
    NavMeshInfo* info;
    uint8_t unk18[0x10];
    uint16_t triangle;
};

bool BSPathingLocation_ResolveNavMeshInfo(NavMeshLocation* location, FindTriangleForLocationFilter* filter);
void BSNavmeshInfo_GetNavMesh_2(NavMeshInfo* info, NavMesh** mesh);
bool BSNavmesh_IsWaterTriangle(NavMesh* mesh, uint16_t triangle);

inline bool HasTriangle(const NavMeshLocation* location) {
    return location->info && location->triangle != 0xffff;
}

// True when the location's triangle is valid, looking it up first when search is set.
bool BSPathingLocation_IsWaterLocation(NavMeshLocation* location, bool search) {
    if (!HasTriangle(location)) {
        if (!search) {
            return false;
        }
        FindTriangleForLocationFilterCheckDeltaZ filter;
        if (!BSPathingLocation_ResolveNavMeshInfo(location, &filter) || !HasTriangle(location)) {
            return false;
        }
    }
    NavMesh* mesh;
    BSNavmeshInfo_GetNavMesh_2(location->info, &mesh);
    if (mesh && BSNavmesh_IsWaterTriangle(mesh, location->triangle)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14248afc0

// @f4 0x14248b060
// BSPathingLocation::IsTraversable   bspathinglocation.cpp:1277
namespace f4m_14248b070 {
struct Entry_14248b070
{
    char pad[0x14];
    uint8_t value;      // 0x14
    char pad15[3];
};

struct Table_14248b070
{
    char pad[0x28];
    Entry_14248b070* entries;   // 0x28 (stride 0x18)
    char pad30[8];
    uint32_t count;             // 0x38
    Entry_14248b070* Get(uint16_t i) { if (i >= count) return 0; return &entries[i]; }
};

struct Self_14248b070
{
    char pad00[0x10];
    void* source;               // 0x10
    char pad18[0x10];
    uint16_t index;             // 0x28

    Entry_14248b070* GetEntry();
    bool BSPathingLocation_IsTraversable(uint8_t flag);
};

struct Global_14248b070
{
    char pad[8];
};

extern Global_14248b070* DAT_1458ceb18;
bool BSPathingLocation_ResolveNavMeshInfo(Self_14248b070* self, void* arg);
bool BSNavmeshInfo_GetNavMesh_2(void* source, Table_14248b070** out);
bool TraversalFlagsAreCompatible(uint8_t flag, uint8_t value);

inline Entry_14248b070* Self_14248b070::GetEntry()
{
    Table_14248b070* table;
    if (!BSNavmeshInfo_GetNavMesh_2(source, &table))
        return 0;
    return table->Get(index);
}

bool Self_14248b070::BSPathingLocation_IsTraversable(uint8_t flag)
{
    if (!source || index == 0xffff)
    {
        if (!BSPathingLocation_ResolveNavMeshInfo(this, DAT_1458ceb18 + 1))
            return false;
        if (!source || index == 0xffff)
            return false;
    }
    Entry_14248b070* entry = GetEntry();
    if (!entry)
        return false;
    return TraversalFlagsAreCompatible(flag, entry->value);
}
}   // namespace f4m_14248b070

// @f4 0x14248b120
// BSPathingLocation::Read   bspathinglocation.cpp:1315
namespace f4m_14248b130 {
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& value);
    virtual bool ReadDouble(double& value);
    virtual bool ReadInt64(__int64& value);
    virtual bool ReadUInt(unsigned int& value);
    virtual bool ReadInt(int& value);
    virtual bool ReadUShort(unsigned short& value);
    virtual bool ReadShort(short& value);
    virtual bool ReadByte(unsigned char& value);
    virtual bool ReadChar(char& value);
    virtual bool ReadBool(bool& value);
    virtual bool DoReadNumericID(unsigned int& value, bool& resolved);
    virtual bool ReadNumericID(unsigned int& value);
};

class BSPathingStreamWrite;
class BSPathingSpace;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<T*>(this->data)[index]; }
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    void reset()
    {
        T* old = pointer;
        if (old) {
            pointer = 0;
            Policy::Release(old);
        }
    }

private:
    T* pointer;
};

class bhkWorld;
struct PathingCellHandle;

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
    virtual void ResolveFormIDs(BSPathingStreamRead& stream) = 0;
    virtual bool operator==(const PathingCellHandle& other) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& space) const = 0;
    virtual bhkWorld* GetHavokWorld() const = 0;
    virtual bool IsValid() const = 0;

    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

template <class T, class Policy, unsigned int MaxTypes> class BSTPathingFactoryManager {
public:
    static bool Read(BSPathingStreamRead& stream, BSTSmartPointer<T, Policy>& value);
};

class BSNavmeshInfo;
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
};

class BSPathing {
public:
    virtual ~BSPathing();
    virtual const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(const BSPathingCell* cell);
};

extern "C" BSNavmeshInfoMap* DAT_145a05f90;
extern "C" BSPathing* DAT_1458ceb18;

class BSPathingLocation {
public:
    void Read(BSPathingStreamRead& stream);

private:
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

// src: PC_PDB_2019 0x14248b130
void BSPathingLocation::Read(BSPathingStreamRead& stream)
{
    stream.ReadFloat(position.x);
    stream.ReadFloat(position.y);
    stream.ReadFloat(position.z);
    BSTPathingFactoryManager<BSPathingCell, BSTSmartPointerIntrusiveRefCount, 64>::Read(stream, cell);
    if (cell.get() && !cell->IsValid())
        cell.reset();

    unsigned int formID = 0;
    stream.ReadNumericID(formID);
    if (formID)
        navmeshInfo = DAT_145a05f90->GetNavMeshInfo(formID);
    else
        navmeshInfo = 0;
    stream.ReadUShort(triangleIndex);
    stream.ReadByte(flags);
    stream.ReadByte(userData);

    if (navmeshInfo) {
        navmeshInfos = 0;
    } else if (cell.get()) {
        navmeshInfos = DAT_1458ceb18->FindNavMeshInfoForCell(cell.get());
        if (navmeshInfos && navmeshInfos->size == 1) {
            navmeshInfo = (*navmeshInfos)[0];
            navmeshInfos = 0;
        } else {
            triangleIndex = 0xffff;
        }
    }
}
}   // namespace f4m_14248b130

// @f4 0x14248b250
// BSPathingLocation::Write   bspathinglocation.cpp:1357
namespace f4m_14248b260 {
struct Cls_14248b260 {
    float f00;
    float f04;
    float f08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    uint16_t unk28;
    uint8_t unk2a;
    uint8_t unk2b;
};

extern "C" void BSPathingLocation_Write(Cls_14248b260* self, void* writer)
{
    void** vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(writer, self->f00);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(writer, self->f04);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(writer, self->f08);

    void* p = self->unk20;
    if (p != nullptr) {
        void** pvtbl = *reinterpret_cast<void***>(p);
        uint32_t n = reinterpret_cast<uint32_t(*)(void*)>(pvtbl[1])(p);
        void** wvtbl = *reinterpret_cast<void***>(writer);
        reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[4])(writer, n);
        void* p2 = self->unk20;
        void** pvtbl2 = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, void*)>(pvtbl2[2])(p2, writer);
    } else {
        void** wvtbl = *reinterpret_cast<void***>(writer);
        reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[4])(writer, 0);
    }

    void* q = self->unk10;
    uint32_t v = 0;
    if (q != nullptr) {
        v = *reinterpret_cast<uint32_t*>(q);
    }
    void** wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[0xb])(writer, v);

    wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint16_t)>(wvtbl[6])(writer, self->unk28);

    wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint8_t)>(wvtbl[8])(writer, self->unk2a);

    wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint8_t)>(wvtbl[8])(writer, self->unk2b);
}
}   // namespace f4m_14248b260

// @f4 0x14248b310
// BSPathingLocation::SetupData   bspathinglocation.cpp:256
namespace f4m_14248b320 {
struct Cls_14248b320 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t unk2a;
};

struct RefCounted_14248b320 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSPathingLocation_SetupData_2(Cls_14248b320* self, const uint32_t* src, void** ref)
{
    self->unk00 = src[0];
    self->unk04 = src[1];
    self->unk08 = src[2];
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk2a = 0;

    void* rax = *ref;
    void* rcx = self->unk20;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14248b320*>(rax)->refCount);
        }
        self->unk20 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14248b320*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }

    if (self->unk10 != nullptr) {
        self->unk2a |= 1;
        self->unk18 = nullptr;
        self->unk28 = 0xffff;
        return;
    }

    void* rax2 = self->unk18;
    if (rax2 != nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10) == 1) {
        self->unk2a |= 1;
        void** p = *reinterpret_cast<void***>(rax2);
        void* rcx2 = p[0];
        self->unk18 = nullptr;
        self->unk10 = rcx2;
        self->unk28 = 0xffff;
        return;
    }

    self->unk2a &= 0xfe;
    self->unk10 = nullptr;
    self->unk28 = 0xffff;
}
}   // namespace f4m_14248b320

// @f4 0x14248b990
// BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>::CopyTo<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_14248b9a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14248b9a0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14248b9a0Functor {
    const void* const* vtable;
    Unknown14248b9a0Allocator* allocator;
};

class Unknown14248b9a0ScrapArray;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14248b9a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize(Unknown14248b9a0ScrapArray* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14248b9a0Iterator {
public:
    explicit Unknown14248b9a0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14248b9a0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14248b9a0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14248b9a0ScrapArray {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    void Push(void* const& item)
    {
        Unknown14248b9a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    Unknown14248b9a0Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray of pointers on the heap allocator.
class Unknown14248b9a0Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14248b9a0Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14248b9a0Iterator<void*>(first);
    }
    Unknown14248b9a0Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14248b9a0Iterator<void*>(last);
    }

    bool CopyTo(Unknown14248b9a0ScrapArray& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14248b9a0Array::CopyTo(Unknown14248b9a0ScrapArray& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14248b9a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14248b9a0

// @f4 0x14248bb20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingCell> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:342
namespace f4m_14248bb30 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14248bb30

// @f4 0x14248bb90
// BSPathingStreamRead::Read<BSNavmeshInfo const *>   bspathingstream.h:122
namespace f4m_14248bba0 {
class Registry_14248bba0
{
public:
    virtual void r0();
    virtual void r1();
    virtual void* Lookup(uint32_t id);      // 0x10
};

extern Registry_14248bba0* DAT_145a05f90;

class Object_14248bba0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool GetId(uint32_t* id);       // 0x60

    bool BSPathingStreamRead_Read(void** out);
};

bool Object_14248bba0::BSPathingStreamRead_Read(void** out)
{
    uint32_t id = 0;
    bool result = GetId(&id);
    if (id != 0)
        *out = DAT_145a05f90->Lookup(id);
    else
        *out = 0;
    return result;
}
}   // namespace f4m_14248bba0

// @f4 0x14248bc70
// BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14248bc80 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14248bc80

// @f4 0x14248bd00
// BSTCreateFactoryManager<unsigned int,BSPathingCell,64>::Create   bstcreatefactory.h:79
namespace f4m_14248bd10 {
class BSFixedString;
class FactoryManager_14248bd10;

class FactoryCreator_14248bd10
{
public:
    virtual ~FactoryCreator_14248bd10();
    virtual void* Create();
};

FactoryManager_14248bd10* BSTSingletonImplicit_QInstance();
FactoryCreator_14248bd10* BSTFactoryManager_GetFactory(FactoryManager_14248bd10* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_14248bd10(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_14248bd10* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_14248bd10

// @f4 0x14248bd60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingCell> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:301
namespace f4m_14248bd70 {
struct HashSetEntry {
    uint32_t key;
    uint64_t value;
    HashSetEntry* next;
};

struct HashSetHeader {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08;
    HashSetEntry* sentinel;
};

// src: reasoned name (BSTScatterTable-style lookup of a 32-bit key in its hash bucket chain)
HashSetEntry* FindHashEntry(HashSetHeader* table, HashSetEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashSetEntry* result = 0;
    if (entries) {
        HashSetEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14248bd70

// @f4 0x14248bdc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingCell> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1133
namespace f4m_14248bdd0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_14248bdd0

// @f4 0x14248be60
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingCell>,64,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_14248be70 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14248be70 { uint32_t key; void* value; ScatterEntry_14248be70* next; };

struct ScatterTable_14248be70 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14248be70* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14248be70* entries;

    __forceinline ScatterEntry_14248be70* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_14248be70* result = 0;
        if (entries) {
            ScatterEntry_14248be70* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14248be70 {
    uint8_t pad0[0x8];
    ScatterTable_14248be70 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14248be70(Owner_14248be70* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14248be70* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14248be70

// @f4 0x14248bf40
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14248bf50 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_14248bf50

// @f4 0x14248bfa0
// BSTPathingFactoryManager<BSPathingCell,BSTSmartPointerIntrusiveRefCount,64>::Read   bstpathingfactory.h:42
namespace f4m_14248bfb0 {
struct BSStream_14248bfb0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_14248bfb0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_14248bfb0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_14248bfb0* stream) {
        ((void (*)(PathingObj_14248bfb0*, BSStream_14248bfb0*))vtbl[3])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_14248bfb0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_14248bfb0 {
    void (**vtbl)(void);
    __forceinline PathingObj_14248bfb0* Create() {
        return ((PathingObj_14248bfb0* (*)(Creator_14248bfb0*))vtbl[1])(this);
    }
};

struct FactoryEntry_14248bfb0 {
    uint32_t key;
    uint32_t unk04;
    Creator_14248bfb0* creator;
    FactoryEntry_14248bfb0* next;
};

struct FactoryManager_14248bfb0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_14248bfb0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_14248bfb0* entries;

    __forceinline FactoryEntry_14248bfb0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_14248bfb0* found = 0;
        if (entries != 0) {
            FactoryEntry_14248bfb0* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_14248bfb0 {
    PathingObj_14248bfb0* ptr;

    __forceinline void Assign(PathingObj_14248bfb0* p) {
        PathingObj_14248bfb0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_14248bfb0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_14248bfb0& BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14248bfb0
bool Read_14248bfb0(BSStream_14248bfb0* stream, SmartPtr_14248bfb0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_14248bfb0* created = 0;
        FactoryManager_14248bfb0& mgr = BSTSingletonImplicit_QInstance();
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, typeId, 0);
        FactoryEntry_14248bfb0* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_14248bfb0

// @f4 0x14248c0c0
// BSPathingStream::Trait<BSNavmeshInfo const *>::Read   bspathingstreamhelper.h:111
namespace f4m_14248c0d0 {
struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void* unknown010(uint32_t value);
};

extern Manager* DAT_145a05f90;

uint8_t BSPathingStream_Trait_Read(Source* object, void** result)
{
    uint32_t value = 0;
    uint8_t success = object->unknown060(&value);
    if (value != 0)
    {
        *result = DAT_145a05f90->unknown010(value);
    }
    else
    {
        *result = NULL;
    }
    return success;
}
}   // namespace f4m_14248c0d0

// @f4 0x14248c130
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14248c140 {
void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_14248c140

// @f4 0x14248c1a0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14248c1b0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14248c1b0

// @f4 0x14248c1e0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14248c1f0 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshInfoPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(BSNavmeshInfo*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(BSNavmeshInfo*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14248c1f0

// @f4 0x14248c270
// BSTPathingFactoryManager<BSPathingCell,BSTSmartPointerIntrusiveRefCount,64>::Write   bstpathingfactory.h:67
namespace f4m_14248c280 {
struct Connection;

struct ConnectionSource {
    virtual void Release();
    virtual uint32_t GetFlags();
    virtual void Attach(Connection*);
};

struct Connection {
    virtual void Release();
    virtual void Enable();
    virtual void Disable();
    virtual uint32_t GetFlags();
    virtual void SetFlags(uint32_t);

    bool BSTPathingFactoryManager_Write(ConnectionSource* const& source);
};

bool Connection::BSTPathingFactoryManager_Write(ConnectionSource* const& source)
{
    if (source) {
        const uint32_t flags = source->GetFlags();
        SetFlags(flags);
        source->Attach(this);
    } else {
        SetFlags(0);
    }
    return true;
}
}   // namespace f4m_14248c280
