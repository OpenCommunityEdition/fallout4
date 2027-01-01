#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1428f6030
// ??$allocThrowAligned@VUserCallbackAllocator@Umbra@@@Umbra@@YAPEAXPEAVUserCallbackAllocator@0@_KIPEBD@Z
namespace f4m_1428f6040 {
extern "C" void* Umbra_allocThrowAligned(void* self, uint64_t offset, uint32_t align, void* arg)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint64_t, void*)>(vtable[1])(self, offset + 4 + align, arg);
    if (result == nullptr) {
        return nullptr;
    }
    uint64_t aligned = (reinterpret_cast<uint64_t>(result) + align + 3) & ~(static_cast<uint64_t>(align) - 1);
    *reinterpret_cast<uint32_t*>(aligned - 4) = static_cast<uint32_t>(aligned - reinterpret_cast<uint64_t>(result));
    return reinterpret_cast<void*>(aligned);
}
}   // namespace f4m_1428f6040

// @f4 0x1428f61b0
// ??_GRuntimeTomeGenerator@Umbra@@QEAAPEAXI@Z
namespace f4m_1428f61c0 {
void Umbra_RuntimeTomeGenerator_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428f61b0(void* apArg1, int apArg2)
{
    Umbra_RuntimeTomeGenerator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428f61c0

// @f4 0x1428f61f0
// ?build@ImpTomeCollection@Umbra@@QEAA?AW4ErrorCode@TomeCollection@2@PEAPEBVImpTome@2@HAEBVAABB@2@PEAVAllocator@2@PEBV12@@Z
namespace f4m_1428f6200 {
namespace Umbra {

class Allocator {
  public:
    virtual ~Allocator() {}
    virtual void *allocate(size_t size, const char *info) = 0;
    virtual void deallocate(void *ptr) = 0;
};

class OutOfMemoryException {};

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(const Vector3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct AABB {
    Vector3 mn;
    Vector3 mx;
    __forceinline bool isOK() const { return mn.x <= mx.x && mn.y <= mx.y && mn.z <= mx.z; }
    __forceinline bool contains(const AABB &o) const {
        return o.mn.x >= mn.x && mx.x >= o.mx.x && o.mn.y >= mn.y && mx.y >= o.mx.y && o.mn.z >= mn.z &&
               mx.z >= o.mx.z;
    }
};

class TomeCollection {
  public:
    enum ErrorCode { Success = 0, OutOfMemory = 1, InvalidParam = 2, CorruptTome = 4 };
};

struct ImpTome {
    unsigned char pad_00[0x14];
    AABB aabb; // 0x14
};

struct CollectionData {
    Allocator *allocator; // 0x38 in the collection
    const void *data;     // 0x40
    unsigned indexOffset, objectOffset;
    int tomeCount;
};

struct TomeCollectionContext {
    void *owner;    // 0x10
    void *id;       // 0x18
    void *buffer;   // 0x20
    void *reserved; // 0x28
};

// The adapter forwards allocation requests to the caller.
extern const void *const DAT_14309b3e8[];
class __declspec(novtable) UserAllocator : public Allocator {
  public:
    Allocator *m_user;
    UserAllocator(Allocator *user) {
        *reinterpret_cast<const void *const **>(this) = DAT_14309b3e8;
        m_user = user;
    }
    void *allocate(size_t size, const char *info);
    void deallocate(void *ptr);
};

// Only the constructor has this address. The other methods have separate bindings.
class CollectionBuilder_FUN_1428e5840 {
  public:
    CollectionBuilder_FUN_1428e5840(Allocator *allocator, void *context, void *scratch, const ImpTome **tomes,
                                    int numTomes, const AABB &bounds);
};
typedef CollectionBuilder_FUN_1428e5840 CollectionBuilder;
extern TomeCollection::ErrorCode Umbra_RuntimeTomeGenerator_buildTome(CollectionBuilder *self, CollectionData *out,
                                               const CollectionData *prev,
                                               void *buffer); // CollectionBuilder::build
extern void Umbra_RuntimeTomeGenerator_dtor(CollectionBuilder *self);           // CollectionBuilder::~CollectionBuilder
extern void RuntimeTomeGenerator_Result_clear(CollectionData *data, bool owns);
extern int Umbra_Tome_getStatus(const ImpTome *tome);

class ImpTomeCollection : public Allocator {
  public:
    Allocator *m_allocator;          // 0x08
    TomeCollectionContext m_context; // 0x10
    bool m_ownsData;                 // 0x30
    CollectionData m_collection;     // 0x38

    void clear() {
        RuntimeTomeGenerator_Result_clear(&m_collection, m_ownsData);
        m_ownsData = false;
    }
    TomeCollection::ErrorCode build(const ImpTome **tomes, int numTomes, const AABB &aabb,
                                    Allocator *allocator, const ImpTomeCollection *previous);
};

// src: Inferred from the collection data and the deserialization routine.
TomeCollection::ErrorCode ImpTomeCollection::build(const ImpTome **tomes, int numTomes, const AABB &aabb,
                                                   Allocator *allocator, const ImpTomeCollection *previous) {
    CollectionBuilder *builder = NULL;
    UserAllocator userAllocator(allocator);
    if (!allocator) {
        if (!m_allocator)
            return TomeCollection::InvalidParam;
        allocator = this;
    } else {
        allocator = &userAllocator;
    }
    try {
        clear();
        if (numTomes <= 0)
            return TomeCollection::Success;
        if (numTomes == 1) {
            if (!tomes[0])
                return TomeCollection::InvalidParam;
            int status = Umbra_Tome_getStatus(tomes[0]);
            if (status == 2)
                return TomeCollection::CorruptTome;
            if (status != 0)
                return TomeCollection::InvalidParam;
            AABB tomeBounds = tomes[0]->aabb;
            if (!aabb.isOK() || tomeBounds.contains(aabb)) {
                m_collection.data = tomes[0];
                return TomeCollection::Success;
            }
        }
        const CollectionData *prevCollection = NULL;
        if (previous && previous->m_collection.data && previous->m_ownsData)
            prevCollection = &previous->m_collection;
        m_ownsData = true;
        void *ctx = this;
        if (m_context.buffer) {
            ctx = &m_context;
            if (previous) {
                void *priorID = previous->m_context.id;
                if (priorID == m_context.id)
                    return TomeCollection::InvalidParam;
            }
        }
        void *mem = allocator->allocate(0x270, NULL);
        builder = mem ? new (mem) CollectionBuilder(allocator, ctx, NULL, tomes, numTomes, aabb) : NULL;
        if (!builder)
            return TomeCollection::OutOfMemory;
        TomeCollection::ErrorCode err =
            Umbra_RuntimeTomeGenerator_buildTome(builder, &m_collection, prevCollection, m_context.buffer);
        Umbra_RuntimeTomeGenerator_dtor(builder);
        allocator->deallocate(builder);
        return err;
    } catch (const OutOfMemoryException &) {
        if (builder) {
            Umbra_RuntimeTomeGenerator_dtor(builder);
            allocator->deallocate(builder);
        }
        return TomeCollection::OutOfMemory;
    }
}

} // namespace Umbra
}   // namespace f4m_1428f6200
