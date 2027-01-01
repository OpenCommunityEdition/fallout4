#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x14174fb00
// hknpShapeManager::hknpShapeManager   hknpshapemanager.cpp:63
namespace f4m_14174fb10 {
template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpShapeManager {
public:
    struct MutableShapeInfo;
    struct ShapeInfo;
    hknpShapeManager();
    hkArray<MutableShapeInfo*> m_mutableShapeInfos;   // 00
    hkArray<ShapeInfo*> m_freeShapeInfos;             // 10
    bool m_isAnyShapeMutated;                         // 20
};

// src: PC_PDB_2019 0x14174fb10
hknpShapeManager::hknpShapeManager() : m_isAnyShapeMutated(false) {
}
}   // namespace f4m_14174fb10

// @f4 0x14174fe00
// hknpShapeManager::deregisterBodyWithMutableShape   hknpshapemanager.cpp:117
namespace f4m_14174fe10 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpShape;
class hknpBody
{
public:
    const hknpShape* getShape() const { return m_shape; }
    const hknpBodyId& getId() const { return m_id; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_shapeState[0x10];
    hknpBodyId m_id;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpShapeManager
{
public:
    void deregisterBodyWithMutableShape(hknpBody& body);

private:
    struct MutableShapeInfo {
        int findBody(const hknpBody& body) const
        {
            int bodyIndex = -1;
            for (int index = 0; index < m_bodyIds.getSize(); ++index) {
                if (m_bodyIds[index] == body.getId()) {
                    bodyIndex = index;
                    break;
                }
            }
            return bodyIndex;
        }
        void deinit();

        hknpShapeManager* m_manager;
        const hknpShape* m_shape;
        hkArray<hknpBodyId> m_bodyIds;
    };

    int findMutableShape(const hknpBody& body) const
    {
        int shapeIndex = -1;
        for (int index = 0; index < m_mutableShapes.getSize(); ++index) {
            if (m_mutableShapes[index]->m_shape == body.getShape()) {
                shapeIndex = index;
                break;
            }
        }
        return shapeIndex;
    }

    hkArray<MutableShapeInfo*> m_mutableShapes;
    hkArray<MutableShapeInfo*> m_freeMutableShapes;
};

// src: PC_PDB_2019 0x14174fe10
void hknpShapeManager::deregisterBodyWithMutableShape(hknpBody& body)
{
    const int shapeIndex = findMutableShape(body);
    MutableShapeInfo* shapeInfo = m_mutableShapes[shapeIndex];
    const int bodyIndex = shapeInfo->findBody(body);
    shapeInfo->m_bodyIds.removeAt(bodyIndex);
    if (shapeInfo->m_bodyIds.isEmpty()) {
        shapeInfo->deinit();
        m_mutableShapes.removeAt(shapeIndex);
        m_freeMutableShapes._pushBack(hkContainerHeapAllocator_s_alloc, shapeInfo);
    }
}
}   // namespace f4m_14174fe10

// @f4 0x141750180
// hknpShapeManager::MutableShapeInfo::MutableShapeInfo   hknpshapemanager.cpp:14
namespace f4m_141750190 {
uint64_t * hknpShapeManager_MutableShapeInfo_ctor(uint64_t *argument1,uint64_t argument2)
{
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  argument1[1] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  *argument1 = argument2;
  return argument1;
}
}   // namespace f4m_141750190

// @f4 0x1417501b0
// hknpShapeManager::MutableShapeInfo::~MutableShapeInfo   hknpshapemanager.cpp:21
namespace f4m_1417501c0 {
struct Owner_141750290;

class Allocator_1417501c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBufferOwner_1417501c0 {
    void* unk00;                 
    void* unk08;                 
    void* data;                  
    uint32_t unk18;              
    int32_t count;               
};
void hknpShapeManager_MutableShapeInfo_deinit(Owner_141750290*);

void hknpShapeManager_MutableShapeInfo_dtor(ValueBufferOwner_1417501c0* buffer)
{
    if (buffer->unk08 != 0)
        hknpShapeManager_MutableShapeInfo_deinit(reinterpret_cast<Owner_141750290*>(buffer));

    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_1417501c0* allocator = reinterpret_cast<Allocator_1417501c0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417501c0

// @f4 0x141750210
// hknpShapeManager::MutableShapeInfo::init   hknpshapemanager.cpp:29
namespace f4m_141750220 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual Object3* vf7(Object2*);
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hknpShapeManager_MutableShapeInfo_onShapeMutated();
void hknpShapeManager_MutableShapeInfo_onShapeDestroyed();
void hkSignal1_subscribe(Object3*, Object*, void (*)(), const char*);
void hkSignal0_subscribe(void*, Object*, void (*)(), const char*);

void hknpShapeManager_MutableShapeInfo_init(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m20 = 0;
    Object3* result = (Object3*)apArg2->vf7(apArg2);
    hkSignal1_subscribe(result, apArg1, hknpShapeManager_MutableShapeInfo_onShapeMutated, "hknpShapeManager");
    hkSignal0_subscribe(&result->m8, apArg1, hknpShapeManager_MutableShapeInfo_onShapeDestroyed, "hknpShapeManager");
}
}   // namespace f4m_141750220

// @f4 0x141750280
// hknpShapeManager::MutableShapeInfo::deinit   hknpshapemanager.cpp:40
namespace f4m_141750290 {
struct Owner_141750290
{
    uint64_t unk00;
    void* unk08;
};

struct Target_141750290
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
};

extern uint8_t hknpShapeManager_MutableShapeInfo_onShapeMutated_2;
extern uint8_t hknpShapeManager_MutableShapeInfo_onShapeDestroyed;

void hkSignal1_unsubscribe(void* target, void* out, void* owner, void* callback);
void hkSignal0_unsubscribe(void* target, void* out, void* owner, void* callback);

void hknpShapeManager_MutableShapeInfo_deinit(Owner_141750290* owner)
{
    Target_141750290* target = (Target_141750290*)owner->unk08;
    void* result = target->unk38();
    uint8_t local[8];
    hkSignal1_unsubscribe(result, local, owner, &hknpShapeManager_MutableShapeInfo_onShapeMutated_2);
    hkSignal0_unsubscribe((uint8_t*)result + 8, local, owner, &hknpShapeManager_MutableShapeInfo_onShapeDestroyed);
    owner->unk08 = 0;
}
}   // namespace f4m_141750290

// @f4 0x1417502f0
// hknpShapeManager::MutableShapeInfo::onShapeMutated   hknpshapemanager.cpp:49
namespace f4m_141750300 {
class hknpShapeManager
{
public:
    enum ChangeFlags { SHAPE_CHANGED = 1 };
    struct MutableShapeInfo
    {
        void hknpShapeManager_MutableShapeInfo_onShapeMutated(unsigned char changedFlags);

        hknpShapeManager* m_manager;        // 0x00
        uint64_t unk08, unk10, unk18;
        hkFlags<ChangeFlags, hkUint8> m_changedFlags;       // 0x20
    };

    uint64_t unk00, unk08, unk10, unk18;
    bool m_shapesChanged;                 // 0x20
};

// Subscribed to the change signal of the shape by init: collects the changes and tells the manager.
void hknpShapeManager::MutableShapeInfo::hknpShapeManager_MutableShapeInfo_onShapeMutated(unsigned char changedFlags)
{
    m_changedFlags.orWith(changedFlags);
    m_manager->m_shapesChanged = true;
}
}   // namespace f4m_141750300

// @f4 0x141750310
// hknpShapeManager::MutableShapeInfo::onShapeDestroyed   hknpshapemanager.cpp:55
namespace f4m_141750320 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hknpShapeManager_MutableShapeInfo_deinit(void*);

void* hknpShapeManager_MutableShapeInfo_onShapeDestroyed(Object* apArg1)
{
    hknpShapeManager_MutableShapeInfo_deinit(apArg1);
    void* value = apArg1->m0;
    apArg1->m0->m20 = 1;
    return value;
}
}   // namespace f4m_141750320

// @f4 0x1417503f0
// hkSignal1<unsigned char>::subscribe<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>   hksignalslots.hxx:97
namespace f4m_141750400 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dc40e0[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dc40e0);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141750400

// @f4 0x141750480
// hkSignal0::subscribe<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>   hksignalslots.hxx:98
namespace f4m_141750490 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dc4100[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal0_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dc4100);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_141750490

// @f4 0x141750510
// hkSignal1<unsigned char>::unsubscribe<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>   hksignalslots.hxx:110
namespace f4m_141750520 {
class Signal_141750520 {
};

class Info_141750520 {
};

struct BoolResult_141750520 {
    unsigned char value;
};

extern "C" void hkSignal_unsubscribeInternal(Signal_141750520* self, Info_141750520* object,
                              void* method, BoolResult_141750520* out, int flags);

// src: PC_PDB_2019 0x141750520 (hkSignal0::unsubscribe; name template-bound)
Info_141750520* hkSignal1_unsubscribe(Signal_141750520* self, Info_141750520* object,
                              void* method, unsigned __int64 extra)
{
    hkSignal_unsubscribeInternal(self, object, method, (BoolResult_141750520*)&extra, 8);
    return object;
}
}   // namespace f4m_141750520

// @f4 0x141750540
// hkSignal0::unsubscribe<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>   hksignalslots.hxx:110
namespace f4m_141750550 {
class Signal_141750550 {
};

class Info_141750550 {
};

struct BoolResult_141750550 {
    unsigned char value;
};

extern "C" void hkSignal_unsubscribeInternal(Signal_141750550* self, Info_141750550* object,
                              void* method, BoolResult_141750550* out, int flags);

// src: PC_PDB_2019 0x141750550 (hkSignal0::unsubscribe; name template-bound)
Info_141750550* hkSignal0_unsubscribe(Signal_141750550* self, Info_141750550* object,
                              void* method, unsigned __int64 extra)
{
    hkSignal_unsubscribeInternal(self, object, method, (BoolResult_141750550*)&extra, 8);
    return object;
}
}   // namespace f4m_141750550

// @f4 0x141750660
// hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator>::~hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141750670 {
// src: PC_PDB_2019 0x140060630 (twin 0x141750670)

struct hkMemoryAllocator_141750670 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141750670 {
    uint64_t f;
};

template <typename T>
struct hkArray_141750670 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141750670*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141750670<Elem_141750670>;
}   // namespace f4m_141750670

// @f4 0x1417506f0
// hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::operator new   hksignalslots.hxx:51
namespace f4m_141750700 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal1_MemberSlot_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141750700

// @f4 0x141750720
// hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>::operator new   hksignalslots.hxx:51
namespace f4m_141750730 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal0_MemberSlot_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_141750730

// @f4 0x141750750
// hknpShapeManager::MutableShapeInfo::operator new   hknpshapemanager.h:46
namespace f4m_141750760 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpShapeManager_MutableShapeInfo_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_141750760

// @f4 0x141750780
// hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::operator delete   hksignalslots.hxx:51
namespace f4m_141750790 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal1_MemberSlot_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_141750790

// @f4 0x1417507c0
// hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>::operator delete   hksignalslots.hxx:51
namespace f4m_1417507d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal0_MemberSlot_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1417507d0

// @f4 0x141750800
// hknpShapeManager::MutableShapeInfo::operator delete   hknpshapemanager.h:46
namespace f4m_141750810 {
extern int hkMemoryRouter_s_memoryRouter;

struct ThreadData_141750810
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_141750810
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpShapeManager_MutableShapeInfo_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_141750810* threadData = (ThreadData_141750810*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_141750810*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_141750810

// @f4 0x141750840
// hkSignal1<unsigned char>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141750850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSignal1_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141750850

// @f4 0x141750880
// hkSignal0::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_141750890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSignal0_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141750890

// @f4 0x1417508d0
// hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::`scalar deleting destructor'
namespace f4m_1417508e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSignal1_MemberSlot_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace f4m_1417508e0

// @f4 0x141750910
// hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>::`scalar deleting destructor'
namespace f4m_141750920 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSignal0_MemberSlot_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace f4m_141750920

// @f4 0x141750950
// hknpShapeManager::MutableShapeInfo::`scalar deleting destructor'
namespace f4m_141750960 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShapeManager_MutableShapeInfo_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hknpShapeManager_MutableShapeInfo_scalar_deleting_destructor(void* p, uint32_t flags) {
    hknpShapeManager_MutableShapeInfo_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace f4m_141750960

// @f4 0x1417509a0
// hkSignal1<unsigned char>::Slot::`scalar deleting destructor'
namespace f4m_1417509b0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1UnsignedCharSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1UnsignedCharSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1417509b0

// @f4 0x1417509e0
// hkSignal0::Slot::`scalar deleting destructor'
namespace f4m_1417509f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSignal0_Slot_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_1417509f0

// @f4 0x141750a20
// hkArrayBase<hknpShapeManager::MutableShapeInfo *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141750a30 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141750a30

// @f4 0x141750a80
// hkArrayBase<hknpShapeManager::MutableShapeInfo *>::_pushBack   hkarray.inl:274
namespace f4m_141750a90 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hknpShapeManager { struct MutableShapeInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141750a90
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpShapeManager::MutableShapeInfo*>::_pushBack(hkMemoryAllocator& alloc, hknpShapeManager::MutableShapeInfo* const& t);
}   // namespace f4m_141750a90

// @f4 0x141750af0
// hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::call   hksignalslots.hxx:58
namespace f4m_141750b00 {
// src: PC_PDB_2019 0x141750b00

namespace hknpShapeManager
{

// One entry of the shape manager's mutable-shape table; only its method pointer type matters here.
class MutableShapeInfo
{
public:
    void Update();
};

}  // namespace hknpShapeManager

// A signal slot that binds an object and one of its methods.
class hkSignal0
{
public:
    template <typename T, typename Method>
    class MemberSlot
    {
    public:
        virtual void hkSignal1_MemberSlot_call();

        unsigned char m_unk008[0x8];  // 0x08
        T* m_object;                  // 0x10
        Method m_method;              // 0x18
    };
};

template <typename T, typename Method>
void hkSignal0::MemberSlot<T, Method>::hkSignal1_MemberSlot_call()
{
    (m_object->*m_method)();
}

template class hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,
                                     void (hknpShapeManager::MutableShapeInfo::*)()>;
}   // namespace f4m_141750b00

// @f4 0x141750b00
// hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>::call   hksignalslots.hxx:58
namespace f4m_141750b10 {
namespace hknpShapeManager {

class MutableShapeInfo;

}

namespace hkSignal0 {

template <class Obj, class MemFn>
class MemberSlot {
public:
    virtual void call();
};

}

// src: PC_PDB_2019 0x141750b10
template <class Obj, class MemFn>
void hkSignal0::MemberSlot<Obj, MemFn>::call()
{
    typedef void (*Thunk)(void*);
    char* self = reinterpret_cast<char*>(this);
    void* object = *reinterpret_cast<void**>(self + 0x10);
    Thunk fn = *reinterpret_cast<Thunk*>(self + 0x18);
    return fn(object);
}

template class hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,
                                     void (hknpShapeManager::MutableShapeInfo::*)(void)>;
}   // namespace f4m_141750b10

// @f4 0x141750b10
// hkArrayBase<hknpShapeManager::MutableShapeInfo *>::clear   hkarray.inl:90
namespace f4m_141750b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141750b20

// @f4 0x141750b20
// hkFlags<enum hknpShapeSignals::MutationFlagsEnum,unsigned char>::clear   hkbasetypes.h:795
namespace f4m_141750b30 {
// src: PC_PDB_2019 0x141750b30  hkFlags<hknpShapeSignals::MutationFlagsEnum,unsigned char>::clear
struct hkFlags
{
    uint8_t flags;            // 0x00
    void clear();
};

void hkFlags::clear()
{
    flags = 0;
}
}   // namespace f4m_141750b30

// @f4 0x141750b30
// hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141750b40 {
// src: PC_PDB_2019 0x140060630 (twin 0x141750b40)

struct hkMemoryAllocator_141750b40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141750b40 {
    uint64_t f;
};

template <typename T>
struct hkArray_141750b40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141750b40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141750b40<Elem_141750b40>;
}   // namespace f4m_141750b40

// @f4 0x141750bc0
// hkSignal1<unsigned char>::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(unsigned char)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141750bd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};


int hkSignal1_MemberSlot_matchMethod(Object* apArg1, Object2* apArg2, int apArg3)
{
    if (apArg3 == 8)
    {
        if (apArg2->m0 == apArg1->m18)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141750bd0

// @f4 0x141750be0
// hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,void (__cdecl hknpShapeManager::MutableShapeInfo::*)(void)>::matchMethod   hksignalslots.hxx:61
namespace f4m_141750bf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};


int hkSignal0_MemberSlot_matchMethod(Object* apArg1, Object2* apArg2, int apArg3)
{
    if (apArg3 == 8)
    {
        if (apArg2->m0 == apArg1->m18)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141750bf0

// @f4 0x141750c00
// hkArrayBase<hknpShapeManager::MutableShapeInfo *>::popBack   hkarray.inl:266
namespace f4m_141750c10 {
// src: PC_PDB_2019 0x141750c10  void hkArrayBase<hknpShapeManager::MutableShapeInfo*>::hkArrayBase_popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void hkArrayBase_popBack(int numToRemove);
};

void hkArrayBase::hkArrayBase_popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_141750c10

// @f4 0x141750c10
// hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141750c20 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141750c20
