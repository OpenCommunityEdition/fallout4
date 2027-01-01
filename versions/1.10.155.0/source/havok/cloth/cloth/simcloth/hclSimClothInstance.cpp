#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141dda800
// hclSimClothInstance::createCurrentPositionsPlug   hclsimclothinstance.cpp:151
namespace f4m_141dda810 {
// Havok cloth setup: allocates a 0x110-byte buffer set from the thread block allocator,
// points its buffers at the source data and resets its two transforms to identity.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;

struct Matrix4 {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

struct ClothSetup {
    uint8_t unk00[0x58];
    void* triangles;        // +0x58
    int32_t indexCount;     // +0x60
    uint8_t unk64[0xe8];
    bool hasNormals;        // +0x14c
};

struct ClothSource {
    uint8_t unk00[0x10];
    ClothSetup* setup;      // +0x10
    void* positions;        // +0x18
    int32_t stride;         // +0x20
    uint8_t unk24[0x14];
    void* normals;          // +0x38
};

struct ClothBuffers {
    uint8_t unk00[0x10];
    void* positions;        // +0x10
    int32_t positionStride; // +0x18
    uint8_t positionType;   // +0x1c
    int32_t positionFlag;   // +0x20
    void* triangles;        // +0x28
    int32_t triangleCount;  // +0x30
    uint8_t triangleType;   // +0x34
    uint8_t triangleFlags;  // +0x35
    void* normals;          // +0x38
    int32_t normalStride;   // +0x40
    uint8_t normalType;     // +0x44
    int32_t normalFlag;     // +0x48
    uint8_t unk4c[0x34];
    Matrix4 transform0;     // +0x80
    Matrix4 transform1;     // +0xc0
};

ClothBuffers* hclBuffer_ctor(void* mem);

ClothBuffers* hclSimClothInstance_createCurrentPositionsPlug(ClothSource* src)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = tm->allocator->BlockAlloc(0x110);
    ClothBuffers* b = mem ? hclBuffer_ctor(mem) : 0;
    b->positions = src->positions;
    b->positionStride = src->stride;
    b->positionType = 0x10;
    b->positionFlag = 1;
    if (src->setup->hasNormals) {
        b->normals = src->normals;
        b->normalStride = src->stride;
        b->normalType = 0x10;
        b->normalFlag = 1;
    } else {
        b->normals = 0;
        b->normalStride = 0;
        b->normalType = 0;
    }
    if (src->setup->indexCount > 0) {
        b->triangles = src->setup->triangles;
        b->triangleCount = src->setup->indexCount / 3;
        b->triangleType = 6;
        b->triangleFlags = 1;
    } else {
        b->triangles = 0;
        b->triangleCount = 0;
        b->triangleType = 0;
        b->triangleFlags = 0;
    }
    b->transform0.col0 = DAT_143828620;
    b->transform0.col1 = DAT_143828630;
    b->transform0.col2 = DAT_143828640;
    b->transform0.col3 = DAT_143828650;
    b->transform1.col0 = DAT_143828620;
    b->transform1.col1 = DAT_143828630;
    b->transform1.col2 = DAT_143828640;
    b->transform1.col3 = DAT_143828650;
    return b;
}
}   // namespace f4m_141dda810

// @f4 0x141dda960
// hclSimClothInstance::createPreviousPositionsPlug   hclsimclothinstance.cpp:200
namespace f4m_141dda970 {
char* hclSimClothInstance_createCurrentPositionsPlug(void* object);

// Creates the object's entry with hclSimClothInstance_createCurrentPositionsPlug and initialises it: the owner pointer (from +0x28) and cleared state;
// returns the entry.
char* hclSimClothInstance_createPreviousPositionsPlug(char* object)
{
    char* entry = hclSimClothInstance_createCurrentPositionsPlug(object);
    *reinterpret_cast<void**>(entry + 0x10) = *reinterpret_cast<void**>(object + 0x28);
    *reinterpret_cast<void**>(entry + 0x38) = 0;
    *reinterpret_cast<uint32_t*>(entry + 0x40) = 0;
    entry[0x44] = 0;
    return entry;
}
}   // namespace f4m_141dda970

// @f4 0x141dda990
// hclSimClothInstance::addAction   hclsimclothinstance.cpp:216
namespace f4m_141dda9a0 {
struct ArrayAllocator;
struct ReferencedObject;

struct ReferencedObject
{
    void* vtable;

    union ReferenceState
    {
        long word;
        struct
        {
            uint32_t references : 16;
            uint32_t ownership : 16;
        };
    } state;

    void AddReference()
    {
        if (state.ownership == 0)
            return;

        long expected;
        long desired;
        do
        {
            expected = state.word;
            desired = (expected & ~0xffff) | ((expected + 1) & 0xffff);
        } while (_InterlockedCompareExchange(&state.word, desired, expected) != expected);
    }
};
struct ObjectArray;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, ObjectArray* array, int32_t elementSize);

struct ObjectArray
{
    ReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Append(ReferencedObject* object)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(ReferencedObject*));
        }
        entries[count] = object;
        ++count;
    }
};

struct Container
{
    uint8_t reserved[0x110];
    ObjectArray objects;

    void hclSimClothInstance_addAction(ReferencedObject* object);
};

// Takes a reference to the object and appends it to the container's object array.
void Container::hclSimClothInstance_addAction(ReferencedObject* object)
{
    object->AddReference();
    objects.Append(object);
}
}   // namespace f4m_141dda9a0

// @f4 0x141ddaac0
// hclSimClothInstance::updateParticlesAabb   hclsimclothinstance.cpp:463
namespace f4m_141ddaad0 {
// One timer mark in a thread's monitor stream.
struct hkMonitorTimerCommand
{
    const char* m_commandAndMonitor;
    hkUint32 m_time0;

    void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
};

// The per-thread stream the profiling marks are written to.
struct hkMonitorStreamData
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* apEnd) { m_end = apEnd; }

    void mark(const char* apCommandAndMonitor)
    {
        if (memoryAvailable())
        {
            hkMonitorTimerCommand* pCommand = reinterpret_cast<hkMonitorTimerCommand*>(getEnd());
            pCommand->m_commandAndMonitor = apCommandAndMonitor;
            pCommand->setTime();
            setEnd(reinterpret_cast<char*>(pCommand + 1));
        }
    }
};

extern hkThreadLocalData<hkMonitorStreamData*> hkMonitorStream_m_instance; // the calling thread's monitor stream
extern const char DAT_142c630d0[];                             // the timer end command

class hclSimClothData;

class hclSimClothInstance : public hkReferencedObject
{
public:
    void updateParticlesAabb();

    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f> m_particlePositions;
    hkArray<hkVector4f> m_particlePositionsPrevious;
    hkArray<hkVector4f> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
};

// src: PC_PDB_2019 0x141ddaad0
void hclSimClothInstance::updateParticlesAabb()
{
    hkMonitorStreamData& rStream = *hkMonitorStream_m_instance.getData();
    rStream.mark("TtUpdate Particles AABB");

    hkAabb aabb;
    aabb.setEmpty();
    const int numParticles = m_particlePositions.getSize();
    const hkVector4f* position = m_particlePositions.begin();
    for (int i = 0; i < numParticles; ++i, ++position)
    {
        aabb.includePoint(*position);
    }
    m_particlesAabb = aabb;

    rStream.mark(DAT_142c630d0);
}
}   // namespace f4m_141ddaad0

// @f4 0x141ddaf20
// hclSimClothInstance::getSimulationInfo   hclsimclothinstance.cpp:541
namespace f4m_141ddaf30 {
// Returns the object's override at +0x1D8, or else the part at +0x10 of the object its +0x10 points to.
char* hclSimClothInstance_getSimulationInfo(const char* object)
{
    char* found = *reinterpret_cast<char* const*>(object + 0x1D8);
    if (!found) {
        found = *reinterpret_cast<char* const*>(object + 0x10) + 0x10;
    }
    return found;
}
}   // namespace f4m_141ddaf30

// @f4 0x141ddb030
// hclSimClothInstance::enableCollisionAabbsUpdate   hclsimclothinstance.cpp:231
namespace f4m_141ddb040 {
struct Obj {
    char m_pad[0x1c8];
    unsigned char m_value;
};

void hclSimClothInstance_enableCollisionAabbsUpdate(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_141ddb040

// @f4 0x141ddb040
// hclSimClothInstance::getRuntimeCollidable   hclsimclothinstance.cpp:236
namespace f4m_141ddb050 {
// src: PC_PDB_2019 0x141ddb050
class hclCollidable;
namespace hkString { int strCmp(const char* a, const char* b); }
class hkStringPtr { public: const char* cString() const { return (const char*)((unsigned __int64)m_s & ~1ULL); } const char* m_s; };
class hclCollidable { public: char pad0[0x10]; hkStringPtr m_name; char pad1[0x78]; };
class hclSimClothData { public: char pad[0xb0]; unsigned int m_numCollidables; };
class hclSimClothInstance {
public:
    const hclCollidable* getRuntimeCollidable(const char* collidableName) const;
    char pad0[0x10];
    const hclSimClothData* m_simClothData;
    char pad1[0xe8 - 0x18];
    unsigned int m_nWorld;
    char pad2[0x1b8 - 0xec];
    int m_runtimeCollidablesSize;
    int m_runtimeCollidablesCapacity;
    hclCollidable* m_runtimeCollidables;
};
const hclCollidable* hclSimClothInstance::getRuntimeCollidable(const char* collidableName) const
{
    if (!m_runtimeCollidables) return 0;
    unsigned int n0 = m_simClothData->m_numCollidables;
    unsigned int n1 = m_nWorld;
    for (unsigned int i = 0; i < n0; i++) {
        const hclCollidable* c = &m_runtimeCollidables[i];
        const char* nm = c->m_name.cString();
        int r;
        if (nm) { r = collidableName ? hkString::strCmp(nm, collidableName) : 1; }
        else r = collidableName ? -1 : 0;
        if (r == 0) return c;
    }
    for (unsigned int i = 0; i < n1; i++) {
        const hclCollidable* c = &m_runtimeCollidables[n0 + i];
        const char* nm = c->m_name.cString();
        int r;
        if (nm) { r = collidableName ? hkString::strCmp(nm, collidableName) : 1; }
        else r = collidableName ? -1 : 0;
        if (r == 0) return c;
    }
    return 0;
}
}   // namespace f4m_141ddb050

// @f4 0x141ddb230
// hclSimClothInstance::isPinchDetectionRequired   hclsimclothinstance.cpp:295
namespace f4m_141ddb240 {
template <class T>
struct ObjectArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct SlotState
{
    bool enabled;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
};

// Owner of the slot table: slot states at +0x118, slot count at +0x148.
struct SlotOwner
{
    SlotState* GetSlots() const { return *reinterpret_cast<SlotState* const*>(reinterpret_cast<const uint8_t*>(this) + 0x118); }
    uint32_t GetSlotCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x148); }
};

struct Member
{
    uint8_t IsActive() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x80); }
};

struct Group
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t count;
};

// Settings block returned by the controller; flag byte at +0x1d.
struct Settings
{
    uint8_t IsEnabled() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1d); }
};

struct Controller
{
    void* vtable;
    void* unk08;
    SlotOwner* owner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    ObjectArray<void*> slotObjects;
    ObjectArray<Member*> members;
    void* target;
    Group* first;
    Group* second;

    Settings* hclSimClothInstance_getSimulationInfo();
    bool hclSimClothInstance_isPinchDetectionRequired();
};

// Returns whether more than one participant is active.
bool Controller::hclSimClothInstance_isPinchDetectionRequired()
{
    int count = 0;
    for (int i = 0; i < slotObjects.size; ++i)
    {
        if (slotObjects.data[i] && owner->GetSlots()[i].enabled)
            ++count;
    }
    for (int i = 0; i < members.size; ++i)
    {
        Member* member = members.data[i];
        if (member && member->IsActive())
            ++count;
    }
    if (hclSimClothInstance_getSimulationInfo()->IsEnabled())
    {
        if ((first && first->count) || (second && second->count))
        {
            if (owner->GetSlotCount() > 0 && target)
                ++count;
        }
    }
    return count > 1;
}
}   // namespace f4m_141ddb240

// @f4 0x141ddb470
// hclSimClothInstance::removeLandscapeCollision   hclsimclothinstance.cpp:350
namespace f4m_141ddb480 {
struct SpinLockedResource_141ddb480 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
};

struct SpinGuardedBlock_141ddb480 {
    uint8_t unk00[0x08];
    union {
        uint32_t lockWord;
        struct {
            uint16_t lockCount;
            uint16_t waiterCount;
        };
    };
};

struct ResourceOwner_141ddb480 {
    uint8_t unk00[0xf0];
    SpinGuardedBlock_141ddb480* guard;
    void* slotF8;
    void* slot100;
};

void hclSimClothInstance_enableCollisionAabbsUpdate(ResourceOwner_141ddb480* owner, uint32_t mode);

void hclSimClothInstance_removeLandscapeCollision(ResourceOwner_141ddb480* owner)
{
    SpinGuardedBlock_141ddb480* guard = owner->guard;
    if (guard->waiterCount != 0) {
        uint32_t observed;
        uint32_t desired;
        do {
            observed = guard->lockWord;
            desired = (observed - 1) ^ observed;
            desired = (desired & 0xffff) ^ observed;
        } while (_InterlockedCompareExchange((long*)&guard->lockWord, desired, observed) != observed);
        if ((uint16_t)desired == 0) {
            ((SpinLockedResource_141ddb480*)guard)->unk18();
        }
    }

    owner->guard = nullptr;
    owner->slotF8 = nullptr;
    owner->slot100 = nullptr;
    hclSimClothInstance_enableCollisionAabbsUpdate(owner, 0);
}
}   // namespace f4m_141ddb480

// @f4 0x141ddb550
// hkDeallocate<hclCollidable>   hkmemoryrouter.h:296
namespace f4m_141ddb560 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkDeallocate_f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, p);
}
}   // namespace f4m_141ddb560

// @f4 0x141ddb700
// hkArray<hclCollidable *,hkContainerHeapAllocator>::~hkArray<hclCollidable *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddb710 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddb710

// @f4 0x141ddb760
// hkArray<hclSimClothInstance::ConstraintInstanceData,hkContainerHeapAllocator>::~hkArray<hclSimClothInstance::ConstraintInstanceData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddb770 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141ddb770 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141ddb770 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141ddb770 {
    Item141ddb770* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_2();
};

// hkArray::clearAndDeallocate.
void HavokArray141ddb770::hkArray_dtor_2()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141ddb770*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141ddb770)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141ddb770

// @f4 0x141ddb7c0
// hkArray<enum hclActionSpuDispatchId,hkContainerHeapAllocator>::~hkArray<enum hclActionSpuDispatchId,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddb7d0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_3(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ddb7d0

// @f4 0x141ddb850
// hclCollidable::~hclCollidable   hclcollidable.inl:26
namespace f4m_141ddb860 {
extern "C" void hkStringPtr_dtor(void* self);
extern "C" void* DAT_142e45bb8;
extern "C" void* DAT_142c4a7c0;

struct Cls_141ddb860 {
    void* vtable;
    uint8_t unk08[0x80];
    void* unk88;
};

struct RefCounted_141ddb860 {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
};

extern "C" void hclCollidable_dtor(Cls_141ddb860* self)
{
    self->vtable = &DAT_142e45bb8;
    RefCounted_141ddb860* rc = static_cast<RefCounted_141ddb860*>(self->unk88);
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rc) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = rc->refCount;
            val = old - 1;
            val ^= old;
            val = (val & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&rc->refCount, val, old) != old);
        if ((val & 0xffff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[3])(rc);
        }
    }
    hkStringPtr_dtor(&self->unk08[8]);
    self->vtable = &DAT_142c4a7c0;
}
}   // namespace f4m_141ddb860

// @f4 0x141ddb8c0
// hclSimClothData::OverridableSimulationInfo::operator new   hclsimclothdata.h:147
namespace f4m_141ddb8d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hclSimClothData_OverridableSimulationInfo_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141ddb8d0

// @f4 0x141ddb8f0
// hclCollidable::operator new   hclcollidable.h:29
namespace f4m_141ddb900 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclCollidable_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ddb900

// @f4 0x141ddb920
// hclPointContactPlanesShape::operator new   hclpointcontactplanesshape.h:20
namespace f4m_141ddb930 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclPointContactPlanesShape_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ddb930

// @f4 0x141ddb950
// hclSimClothData::OverridableSimulationInfo::operator delete   hclsimclothdata.h:147
namespace f4m_141ddb960 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclSimClothData_OverridableSimulationInfo_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141ddb960

// @f4 0x141ddb990
// hclCollidable::operator delete   hclcollidable.h:29
namespace f4m_141ddb9a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclCollidable_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddb9a0

// @f4 0x141ddb9e0
// hclSimClothInstance::operator delete   hclsimclothinstance.h:34
namespace f4m_141ddb9f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclSimClothInstance_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ddb9f0

// @f4 0x141ddba80
// hclCollidable::`scalar deleting destructor'
namespace f4m_141ddba90 {
void hclCollidable_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCollidable; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCollidable(void* object, uint32_t flags) {
    hclCollidable_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141ddba90

// @f4 0x141ddbae0
// hclSimClothInstance::`scalar deleting destructor'
namespace f4m_141ddbaf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// Stand-in for hclSimClothInstance (src: RTTI); its destructor is hclSimClothInstance_dtor.
class hclSimClothInstance_FUN_141dda250
{
public:
    virtual ~hclSimClothInstance_FUN_141dda250();

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hclSimClothInstance_FUN_141dda250* object = static_cast<hclSimClothInstance_FUN_141dda250*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hclSimClothInstance_scalar_deleting_destructor(uint32_t flags);

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x1E0 - 0xC];
};

// Deleting destructor.

void* hclSimClothInstance_FUN_141dda250::hclSimClothInstance_scalar_deleting_destructor(uint32_t flags)
{
    this->hclSimClothInstance_FUN_141dda250::~hclSimClothInstance_FUN_141dda250();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141ddbaf0

// @f4 0x141ddbb40
// hkArrayBase<hclCollidable *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddbb50 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddbb50

// @f4 0x141ddbba0
// hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddbbb0 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddbbb0

// @f4 0x141ddbc00
// hkArrayBase<enum hclActionSpuDispatchId>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ddbc10 {
typedef float Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141ddbc10

// @f4 0x141ddbc60
// hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::_expandOne   hkarray.inl:361
namespace f4m_141ddbc70 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141ddbc70

// @f4 0x141ddbcb0
// hkArrayBase<hclCollidable *>::_pushBack   hkarray.inl:274
namespace f4m_141ddbcc0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141ddbcc0

// @f4 0x141ddbd40
// hkArray<hclCollidable *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ddbd50 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddbd50

// @f4 0x141ddbda0
// hkArray<hclSimClothInstance::ConstraintInstanceData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ddbdb0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141ddbdb0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141ddbdb0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141ddbdb0 {
    Item141ddbdb0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_2();
};

// hkArray::clearAndDeallocate.
void HavokArray141ddbdb0::hkArray_clearAndDeallocate_2()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141ddbdb0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141ddbdb0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141ddbdb0

// @f4 0x141ddbe00
// hkArray<enum hclActionSpuDispatchId,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ddbe10 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141ddbe10

// @f4 0x141ddbe60
// hkArray<hclSimClothInstance::ConstraintInstanceData,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141ddbe70 {
struct Element
{
    uint64_t first;
    uint64_t second;
};

struct Array
{
    Element *data;
    int32_t size;
    uint32_t capacity;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void *allocator, Array *array, unsigned int elementSize);

Element *hkArray_expandOne(Array *array)
{
    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 16);
    return &array->data[array->size++];
}
}   // namespace f4m_141ddbe70

// @f4 0x141ddbf50
// hclSimClothInstance::isLandscapeCollisionEnabled   hclsimclothinstance.inl:66
namespace f4m_141ddbf60 {
// src: PC_PDB_2019 0x141ddbf60
struct hclSimClothData
{
    struct OverridableSimulationInfo
    {
        char pad[0x1d];
        bool m_landscapeCollision; // 0x1d
    };
    char pad[0x148];
    unsigned int m_numLandscapeParticles; // 0x148
};

struct hclCollidableList_x
{
    char pad[0x18];
    int m_size; // 0x18
};

class hclSimClothInstance
{
public:
    bool isLandscapeCollisionEnabled() const;
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    char pad[0x10];
    const hclSimClothData* m_simClothData;  // 0x10
    char pad18[0xd8];
    void* m_landscapeCollidable;            // 0xf0
    hclCollidableList_x* m_collidablesA;    // 0xf8
    hclCollidableList_x* m_collidablesB;    // 0x100
};

bool hclSimClothInstance::isLandscapeCollisionEnabled() const
{
    if (!getSimulationInfo().m_landscapeCollision)
        return false;
    return ((m_collidablesA && m_collidablesA->m_size) || (m_collidablesB && m_collidablesB->m_size))
        && m_simClothData->m_numLandscapeParticles > 0 && m_landscapeCollidable != 0;
}
}   // namespace f4m_141ddbf60

// @f4 0x141ddbfc0
// hkArray<hclCollidable *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141ddbfd0 {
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
}   // namespace f4m_141ddbfd0
