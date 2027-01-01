#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141cd4c80
// BSSubIndexTriShape::CopyMembers   bssubindextrishape.cpp:177
namespace f4m_141cd4c90 {
uint64_t BSTriShape_CopyMembers();
uint64_t NiObject_Clone(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd4c90_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSSubIndexTriShape_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    BSTriShape_CopyMembers();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    const uint64_t callResult281 = NiObject_Clone(value211);
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    if (!(value331 == callResult281)) {
        if (!(callResult281 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult281)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x170) = callResult281;
        if (!(value331 == 0)) {
            const uint32_t atomicValue661 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value331)->value));
            if (!(atomicValue661 != 0)) {
                const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value331);
                const uint64_t callResult751 = reinterpret_cast<DispatchInterface141cd4c90_4b*>(value331)->Invoke();
                return callResult751;
            } else {
                return callResult281;
            }
        } else {
            return callResult281;
        }
    } else {
        return callResult281;
    }
}
}   // namespace f4m_141cd4c90

// @f4 0x141cd4ce0
// BSSubIndexTriShape::LoadBinary   bssubindextrishape.cpp:131
namespace f4m_141cd4cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x15f];
    Object3* m170; // +0x170
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void* vf27(void*);
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    unsigned char m208; // +0x208
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometrySegmentSharedData_LoadSSF(void*, void*, void*);
Object2* BSGeometrySegmentData_ctor(void*);
void BSGeometrySegmentData_EnableAllSegments(void*);
void* BSTriShape_LoadBinary(void*, void*);

void BSSubIndexTriShape_LoadBinary(Object* apArg1, Object4* apArg2)
{
    BSTriShape_LoadBinary(apArg1, apArg2);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0);
    Object2* value5 = (Object2*)result3;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)BSGeometrySegmentData_ctor(result3);
        value5 = result4;
    }
    if ((void*)apArg1->m170 != (void*)value5)
    {
        Object3* value7 = apArg1->m170;
        if (value5 != 0)
        {
            void* value6 = apArg1->m170;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object3*)value6;
        }
        apArg1->m170 = (Object3*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m8);
            if (count0 == 0)
            {
                value7->vf1();
            }
        }
    }
    apArg1->m170->vf27(apArg2);
    if (apArg1->m170->m10 != 0)
    {
        BSGeometrySegmentSharedData_LoadSSF(apArg1->m170->m10, &apArg1->m10, &apArg2->m208);
    }
    BSGeometrySegmentData_EnableAllSegments(apArg1->m170);
}
}   // namespace f4m_141cd4cf0

// @f4 0x141cd4db0
// BSSubIndexTriShape::LinkObject   bssubindextrishape.cpp:145
namespace f4m_141cd4dc0 {
struct Object;

struct Object
{
	char pad00[0x160];
	unsigned int u160;
	char pad164[0xc];
	unsigned __int64 u170;
};

void BSTriShape_LinkObject();
void BSGeometrySegmentData_ClampTotalNumPrimitives(unsigned __int64, unsigned int);

void BSSubIndexTriShape_LinkObject(Object* apThis)
{
	BSTriShape_LinkObject();
	BSGeometrySegmentData_ClampTotalNumPrimitives(apThis->u170, apThis->u160);
}
}   // namespace f4m_141cd4dc0

// @f4 0x141cd4de0
// BSSubIndexTriShape::RegisterStreamables   bssubindextrishape.cpp:156
namespace f4m_141cd4df0 {
void BSTriShape_RegisterStreamables();

void BSSubIndexTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace f4m_141cd4df0

// @f4 0x141cd4df0
// BSSubIndexTriShape::SaveBinary   bssubindextrishape.cpp:162
namespace f4m_141cd4e00 {
struct Object;
class Type1_170;

struct Object
{
	char pad00[0x170];
	Type1_170* p170;
};

class Type1_170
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30(unsigned __int64);
};

void BSTriShape_SaveBinary();

void BSSubIndexTriShape_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	BSTriShape_SaveBinary();
	apThis->p170->V30(auiArg1);
}
}   // namespace f4m_141cd4e00

// @f4 0x141cd4e30
// BSSubIndexTriShape::IsEqual   bssubindextrishape.cpp:169
namespace f4m_141cd4e40 {
void BSTriShape_IsEqual();

void BSSubIndexTriShape_IsEqual(void)
{
    BSTriShape_IsEqual();
    return;
}
}   // namespace f4m_141cd4e40

// @f4 0x141cd4e40
// BSSubIndexTriShape::CreateObject   bssubindextrishape.cpp:128
namespace f4m_141cd4e50 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticles = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BSGeometry : public NiObject
{
public:
    unsigned char m_pad[0xf8];
    unsigned __int64 m_flags;
    unsigned char m_pad2[0x48];
    volatile unsigned char m_flagByte;
    unsigned char m_pad3[7];
};

class BSTriShape : public BSGeometry
{
public:
    __declspec(nothrow) BSTriShape();

private:
    unsigned char triState[16];
};

static_assert(sizeof(BSTriShape) == 368, "layout");

class BSGeometrySegmentData;
class BSGraphicsIndexBuffer;

class BSSubIndexTriShape : public BSTriShape
{
public:
    static NiObject* CreateObject();

private:
    __forceinline BSSubIndexTriShape() : BSTriShape()
    {
        spSegmentData = nullptr;
        pCustomIndexBuffer = nullptr;
        uiNumCustomIndices = 0;
        m_flagByte = 8;
    }

    BSGeometrySegmentData* spSegmentData;
    BSGraphicsIndexBuffer* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char tail[12];
};

static_assert(sizeof(BSSubIndexTriShape) == 400, "layout");

// src: PC_PDB_2019 0x141cd4e50
NiObject* BSSubIndexTriShape::CreateObject()
{
    AutoMemContext context(kParticles);
    return new BSSubIndexTriShape;
}
}   // namespace f4m_141cd4e50

// @f4 0x141cd4fc0
// BSSubIndexTriShape::BSSubIndexTriShape   bssubindextrishape.cpp:44
namespace f4m_141cd4fd0 {
struct MemoryManager;
struct GeometryBuffers;
struct VertexDescription;
struct GeometryVTable;
struct SegmentReferenceVTable;
struct SegmentRange;

struct GeometrySegmentData
{
    const SegmentReferenceVTable* vtable;
    long referenceCount;
};

struct SubIndexShapeSegments
{
    GeometrySegmentData* data;
    SegmentRange* ranges;
    uint32_t rangeCount;
};

struct BSSubIndexTriShape
{
    const GeometryVTable* vtable;

    uint8_t& GeometryType()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x158);
    }

    SubIndexShapeSegments& Segments()
    {
        return *reinterpret_cast<SubIndexShapeSegments*>(reinterpret_cast<uint8_t*>(this) + 0x170);
    }
};

extern const GeometryVTable DAT_142e314e8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

BSSubIndexTriShape* BSTriShape_ctor(BSSubIndexTriShape* shape, GeometryBuffers* buffers,
    VertexDescription* description, uint32_t vertexCount, uint32_t triangleCount);
GeometrySegmentData* BSGeometrySegmentData_ctor_2(void* storage, uint32_t segmentCount, uint32_t triangleCount);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateSegments()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
}

BSSubIndexTriShape* BSSubIndexTriShape_ctor(BSSubIndexTriShape* shape, uint32_t triangleCount,
    uint32_t segmentCount, uint32_t vertexCount)
{
    BSTriShape_ctor(shape, 0, 0, vertexCount, triangleCount);
    shape->vtable = &DAT_142e314e8;

    void* storage = AllocateSegments();
    GeometrySegmentData* data = storage ? BSGeometrySegmentData_ctor_2(storage, segmentCount, triangleCount) : 0;
    shape->Segments().data = data;
    if (data)
        _InterlockedIncrement(&data->referenceCount);
    shape->Segments().ranges = 0;
    shape->Segments().rangeCount = 0;
    shape->GeometryType() = 8;
    return shape;
}
}   // namespace f4m_141cd4fd0

// @f4 0x141cd50f0
// BSSubIndexTriShape::KillCustomIndexBuffer   bssubindextrishape.cpp:89
namespace f4m_141cd5100 {
extern "C" void BSGraphics_Renderer_DecRef(void* self, void* ptr);
extern "C" void* BSGraphics_gRenderer;

struct FUN_141cd5100_Struct {
    uint8_t unk00[0x178];
    void* unk178;
    uint32_t unk180;
};

extern "C" void BSSubIndexTriShape_KillCustomIndexBuffer(FUN_141cd5100_Struct* self)
{
    void* ptr = self->unk178;
    if (ptr != nullptr) {
        BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, ptr);
        self->unk178 = nullptr;
        self->unk180 = 0;
    }
}
}   // namespace f4m_141cd5100

// @f4 0x141cd5130
// BSSubIndexTriShape::AdjustSegmentData   bssubindextrishape.cpp:107
namespace f4m_141cd5140 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x170];
    Object3* m170;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char BSSegmentDataStorage_TagS[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*, int, int);
Object2* BSGeometrySegmentData_ctor(Object2*);
void* BSGeometrySegmentData_CopyFrom(Object2*, void*);
void* BSGeometrySegmentData_AdjustSegmentData(Object2*, int, int, int, unsigned char);
void* NiObjectNET_GetOrCreateExtraData(Object*, void*, void*);

void BSSubIndexTriShape_AdjustSegmentData(Object* apArg1, int apArg2, int apArg3, int apArg4, unsigned char apArg5)
{
    Object2* value7;
    if (apArg1->m170 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00, apArg3, apArg4);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0));
        if (result2 != 0)
        {
            value7 = BSGeometrySegmentData_ctor(result2);
            if (value7 != 0)
            {
                _InterlockedIncrement((long*)&value7->m8);
            }
        }
        else
        {
            value7 = 0;
        }
        BSGeometrySegmentData_CopyFrom(value7, apArg1->m170);
        BSGeometrySegmentData_AdjustSegmentData(value7, apArg2, apArg3, apArg4, apArg5);
        void* tmp = apArg1;
        NiObjectNET_GetOrCreateExtraData(apArg1, BSSegmentDataStorage_TagS, &tmp);
        if ((void*)apArg1->m170 != (void*)value7)
        {
            Object3* value12 = apArg1->m170;
            if (value7 != 0)
            {
                void* value11 = apArg1->m170;
                _InterlockedIncrement((long*)&value7->m8);
                value12 = (Object3*)value11;
            }
            apArg1->m170 = (Object3*)value7;
            if (value12 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value12->m8);
                if (count0 == 0)
                {
                    value12->vf1();
                }
            }
        }
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                value7->vf1();
            }
        }
    }
}
}   // namespace f4m_141cd5140

// @f4 0x141cd5250
// BSSubIndexTriShape::CreateCustomIndexBuffer   bssubindextrishape.cpp:62
namespace f4m_141cd5260 {
// Global allocator/registry object used by both helpers below.
extern char BSGraphics_gRenderer;

// Releases the reference held on a previously installed block.
extern "C" void BSGraphics_Renderer_DecRef(void* allocator, void* block);
// Installs a block described by a count and a payload pointer; returns the block.
extern "C" void* BSGraphics_Renderer_CreateIndexBuffer(void* allocator, uint32_t count, void* payload);

struct Target {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
    void* block;
    uint32_t count;
};

struct Source {
    uint64_t unk00;
    void* payload;
    uint64_t unk10;
    uint32_t count;
};

void BSSubIndexTriShape_CreateCustomIndexBuffer(Target* target, Source* source) {
    if (target->block) {
        BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, target->block);
        target->block = 0;
        target->count = 0;
    }
    target->block = BSGraphics_Renderer_CreateIndexBuffer(&BSGraphics_gRenderer, source->count, source->payload);
    target->count = source->count;
}
}   // namespace f4m_141cd5260

// @f4 0x141cd52c0
// BSSubIndexTriShape::SetCustomIndexBuffer   bssubindextrishape.cpp:75
namespace f4m_141cd52d0 {
struct Object;

struct Object
{
	char pad00[0x178];
	unsigned __int64 u178;
	unsigned int u180;
};

extern char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef(void*, unsigned __int64);
unsigned __int64 BSGraphics_Renderer_IncRef(void*, unsigned __int64);

void BSSubIndexTriShape_SetCustomIndexBuffer(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = apThis->u178;
	if (v0)
	{
	BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, v0);
	apThis->u178 = 0;
	apThis->u180 = 0;
	}
	apThis->u178 = auiArg2;
	unsigned __int64 r1 = BSGraphics_Renderer_IncRef(BSGraphics_gRenderer, auiArg2);
	unsigned __int64 v1 = r1;
	apThis->u180 = (unsigned int)auiArg1;
}
}   // namespace f4m_141cd52d0

// @f4 0x141cd5330
// BSSubIndexTriShape::BSSubIndexTriShape   bssubindextrishape.cpp:34
namespace f4m_141cd5340 {
extern uint8_t DAT_142e314e8[];
void BSTriShape_ctor_2();

uint64_t * BSSubIndexTriShape_ctor_2(uint64_t *argument1)

{
  BSTriShape_ctor_2();
  *argument1 = (uint64_t)DAT_142e314e8;
  argument1[0x2e] = 0;
  argument1[0x2f] = 0;
  *(uint32_t *)(argument1 + 0x30) = 0;
  *(uint8_t *)(argument1 + 0x2b) = 8;
  return argument1;
}
}   // namespace f4m_141cd5340

// @f4 0x141cd5430
// CreateNS_BSSubIndexTriShape::Create   bssubindextrishape.cpp:128
namespace f4m_141cd5440 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSSubIndexTriShape_CreateObject();

void CreateNS_BSSubIndexTriShape_Create(void)
{
    BSSubIndexTriShape_CreateObject();
    return;
}
}   // namespace f4m_141cd5440

// @f4 0x141cd54d0
// NiObjectNET::GetOrCreateExtraData<<lambda_015c17859f0575e30197519f136997f7> >   niobjectnet.h:107
namespace f4m_141cd54e0 {
struct SubMap_141cd54e0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_141cd54e0* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_141cd54e0* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_141cd54e0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_141cd54e0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_141cd54e0 {
    void* lock;
    AutoWriteLock_141cd54e0(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_141cd54e0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_141cd54e0 {
    uint32_t prev;
    AutoTag_141cd54e0(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141cd54e0() {
        etMemContextS = prev;
    }
};

struct Handler_141cd54e0 {
    uint64_t unk00[4];
    SubMap_141cd54e0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_141cd54e0::Dispatch(void* a2, void* a3) {
    AutoTag_141cd54e0 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_141cd54e0(), sizeof(SubMap_141cd54e0), 0, false);
        SubMap_141cd54e0* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_141cd54e0 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_141cd54e0(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_141cd54e0

// @f4 0x141cd5610
// BSSegmentDataStorage::BSSegmentDataStorage   bssegmentdatastorage.h:55
namespace f4m_141cd5620 {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    volatile long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    NiPointer(T* pointer) : object(pointer)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    T* object;
};

struct BSFixedString;
class NiExtraData;
void NiExtraData_ctor(NiExtraData* data, const BSFixedString* name);

// The name segment data is stored under.
extern const BSFixedString BSSegmentDataStorage_TagS;

// Named data attached to a scene object.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiExtraData {
public:
    NiExtraData(const BSFixedString& name) { NiExtraData_ctor(this, &name); }
    virtual ~NiExtraData();

    uint64_t unk08;
    uint64_t unk10;
};

// Extra data that keeps a mesh's segment data alive.  src: RTTI
class BSSegmentDataStorage : public NiExtraData {
public:
    BSSegmentDataStorage(NiRefObject* data);
    virtual ~BSSegmentDataStorage();

    NiPointer<NiRefObject> segmentData;
};

// Takes a reference on the segment data and stores it under the fixed name.
BSSegmentDataStorage::BSSegmentDataStorage(NiRefObject* data) : NiExtraData(BSSegmentDataStorage_TagS), segmentData(data)
{
}
}   // namespace f4m_141cd5620

// @f4 0x141cd5660
// BSSegmentDataStorage::~BSSegmentDataStorage   bssegmentdatastorage.h:56
namespace f4m_141cd5670 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142e31708[];
void NiExtraData_dtor(Object* apThis);

void BSSegmentDataStorage_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e31708;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	NiExtraData_dtor(apThis);
}
}   // namespace f4m_141cd5670

// @f4 0x141cd56a0
// BSSegmentDataStorage::`scalar deleting destructor'
namespace f4m_141cd56b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142e31708[];
void NiExtraData_dtor(Object* apThis);

Object* BSSegmentDataStorage_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142e31708;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	NiExtraData_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141cd56b0

// @f4 0x141cd5720
// BSSubIndexTriShape::`scalar deleting destructor'
namespace f4m_141cd5730 {
struct FUN_141cd5730_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_141cd5730_Object {
    void** vtable;
    uint8_t base[0x168];
    FUN_141cd5730_RefObject* shared;
    void* segments;
    uint32_t segmentCount;
};

void BSGraphics_Renderer_DecRef(void* pool, void* segments);
void BSTriShape_dtor(FUN_141cd5730_Object* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

extern void* DAT_142e314e8[];
extern char BSGraphics_gRenderer;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor of the sub-index shape: frees its segment data and shared reference, then the base shape.
FUN_141cd5730_Object* BSSubIndexTriShape_scalar_deleting_destructor(FUN_141cd5730_Object* object, uint32_t flags)
{
    object->vtable = DAT_142e314e8;
    if (object->segments) {
        BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, object->segments);
        object->segments = 0;
        object->segmentCount = 0;
    }
    FUN_141cd5730_RefObject* shared = object->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->Destroy();
    }
    BSTriShape_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141cd5730

// @f4 0x141cd57d0
// BSGeometrySegmentData::ClampTotalNumPrimitives   bsgeometrysegmentdata.h:255
namespace f4m_141cd57e0 {
// src: PC_PDB_2019 0x141cd57e0 (BSMain/BSSubIndexTriShape.cpp)

template <class T>
inline T NiMin(T a, T b)
{
    return a < b ? a : b;
}

// src: PC_PDB_2019 (BSGeometrySegmentData, reduced)
class BSGeometrySegmentData
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;       // 00
        unsigned int uiNumPrimitives;    // 04
        unsigned int uiParentArrayIndex; // 08
        unsigned int uiNumSubSegments;   // 0c
        unsigned int uiFirstSubSegment;  // 10
    };

    bool ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives);

    char pad00[0x18];
    Segment* pSegments;                  // 18
    void* pSegmentDrawData;              // 20
    unsigned int uiNumDraws;             // 28
    unsigned int uiNumSegments;          // 2c
    unsigned int uiTotalNumSegments;     // 30
    unsigned int uiTotalNumPrimitives;   // 34
};

bool BSGeometrySegmentData::ClampTotalNumPrimitives(unsigned int auiTriShapePrimitives)
{
    bool bClamped = false;
    if (uiTotalNumPrimitives > auiTriShapePrimitives)
    {
        bClamped = true;
        uiTotalNumPrimitives = NiMin(uiTotalNumPrimitives, auiTriShapePrimitives);
    }
    for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
    {
        Segment& kSegment = pSegments[i];
        unsigned int uiEnd = kSegment.uiStartIndex + kSegment.uiNumPrimitives * 3;
        unsigned int uiMaxIndex = auiTriShapePrimitives * 3;
        if (uiEnd > uiMaxIndex)
        {
            bClamped = true;
            kSegment.uiNumPrimitives -= (uiEnd - uiMaxIndex) / 3;
        }
    }
    return bClamped;
}
}   // namespace f4m_141cd57e0

// @f4 0x141cd5850
// BSSubIndexTriShape::GetCustomIndexBuffer   bssubindextrishape.h:57
namespace f4m_141cd5860 {
struct Obj {
    char m_pad_0x0[0x178];
    void* m_value;
};

void* BSSubIndexTriShape_GetCustomIndexBuffer(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd5860

// @f4 0x141cd5860
// BSSegmentDataStorage::GetRTTI   bssegmentdatastorage.h:50
namespace f4m_141cd5870 {
struct NiRTTI;
extern const NiRTTI BSSegmentDataStorage_ms_RTTI;

class BSSegmentDataStorage {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSegmentDataStorage::GetRTTI() const
{
    return &BSSegmentDataStorage_ms_RTTI;
}
}   // namespace f4m_141cd5870

// @f4 0x141cd5870
// BSSubIndexTriShape::GetRTTI   bssubindextrishape.h:44
namespace f4m_141cd5880 {
struct NiRTTI;
extern const NiRTTI BSSubIndexTriShape_ms_RTTI;

class BSSubIndexTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSubIndexTriShape::GetRTTI() const
{
    return &BSSubIndexTriShape_ms_RTTI;
}
}   // namespace f4m_141cd5880

// @f4 0x141cd5880
// BSSubIndexTriShape::GetSegmentData   bssubindextrishape.h:61
namespace f4m_141cd5890 {
struct Obj {
    char m_pad_0x0[0x170];
    void* m_value;
};

void* BSSubIndexTriShape_GetSegmentData(Obj* self) { return self->m_value; }
}   // namespace f4m_141cd5890

// @f4 0x141cd5890
// BSSubIndexTriShape::IsSubIndexTriShape   bssubindextrishape.h:62
namespace f4m_141cd58a0 {
class BSSubIndexTriShape;

BSSubIndexTriShape* BSSubIndexTriShape_IsSubIndexTriShape(BSSubIndexTriShape* self)
{
    return self;
}
}   // namespace f4m_141cd58a0

// @f4 0x141cd58a0
// BSGeometrySegmentData::QSharedData   bsgeometrysegmentdata.h:318
namespace f4m_141cd58b0 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* BSGeometrySegmentData_QSharedData(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141cd58b0

// @f4 0x141cd58b0
// BSSubIndexTriShape::SetSegmentData   bssubindextrishape.h:63
namespace f4m_141cd58c0 {
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;
    
    void* unk168;
    void* next; 
};

extern "C" void FUN_140fce860_VirtualMethod(RefCountedObject* self);

extern "C" void BSSubIndexTriShape_SetSegmentData(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject**)((uint8_t*)self + 0x170);

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}
}   // namespace f4m_141cd58c0

// @f4 0x141cd58f0
// BSSegmentDataStorage::Tag   bssegmentdatastorage.h:66
namespace f4m_141cd5900 {
extern char BSSegmentDataStorage_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSSegmentDataStorage_Tag() const;
};

const void* BGSProcedureRangeExecState::BSSegmentDataStorage_Tag() const
{
    return &BSSegmentDataStorage_TagS;
}
}   // namespace f4m_141cd5900

// @f4 0x142af4cf0
// `dynamic initializer for 'BSSubIndexTriShape::ms_RTTI''   bssubindextrishape.cpp:17
namespace f4m_142af4d00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSubIndexTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSubIndexTriShape type by name.  src: STRING "BSSubIndexTriShape"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSSubIndexTriShape_ms_RTTI, "BSSubIndexTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace f4m_142af4d00
