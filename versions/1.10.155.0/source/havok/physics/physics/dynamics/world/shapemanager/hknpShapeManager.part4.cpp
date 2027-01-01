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
