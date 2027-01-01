#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "havok_base.h"
#include <new>

// @f4 0x141dd8230
// hknpWorldSnapshot::save   hknpworldsnapshot.cpp:271
namespace f4m_141dd8240 {
extern void hkOstream_ctor(uint64_t, uint64_t);
extern void hkOstream_dtor(uint64_t);
extern void hknpWorldSnapshot_save(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hknpWorldSnapshot_save_2(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer28 [24];

  hkOstream_ctor((uint64_t)(buffer28), (uint64_t)(argument3));
  hknpWorldSnapshot_save((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)&buffer28[16]), (uint64_t)(0));
  hkOstream_dtor((uint64_t)(buffer28));
  return argument2;
}
}   // namespace f4m_141dd8240

// @f4 0x141dd8280
// hknpWorldSnapshot::save   hknpworldsnapshot.cpp:277
namespace f4m_141dd8290 {
// src: PC_PDB_2019 0x141dd8290 (hknpWorldSnapshot::save)

class hkStreamWriter;
class hkClass;
class hkVtableClassRegistry;

// src: Havok (hkBuiltinTypeRegistry; getVtableClassRegistry is virtual slot 6)
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual void* getTypeInfoRegistry() = 0;
    virtual void* getClassNameRegistry() = 0;
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

extern hkBuiltinTypeRegistry* hkSingleton_s_instance;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance
extern const hkClass hknpWorldSnapshotClass_f;            // hknpWorldSnapshotClass

namespace hkSerializeUtil
{
    struct SaveOptions : public hkFlags<int, int>
    {
    };
}

// src: Havok (hkPackfileWriter::AddObjectListener)
class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    };
};

namespace hkSerializeUtil
{
    hkResult __cdecl saveTagfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
                                 hkPackfileWriter::AddObjectListener* listener, SaveOptions options);
}

// src: Havok (hkArray storage: data, size, capacity and flags)
struct ConverterArray
{
    ConverterArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void* m_data;               // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

extern const void* const DAT_142e45830[];   // `anonymous namespace'::ObjectConverter::`vftable'
void ObjectConverter_dtor(void* converter);          // `anonymous namespace'::ObjectConverter::~ObjectConverter

// src: PC_PDB_2019 (`anonymous namespace'::ObjectConverter in hknpWorldSnapshot.cpp; its vtable and
// destructor live in an anonymous namespace, so they are reached through their addresses)
struct ObjectConverter
{
    ObjectConverter(hkVtableClassRegistry* registry)
        : m_vftable(DAT_142e45830), m_memSizeAndRefCount(0xFFFF0001), m_registry(registry)
    {
    }
    ~ObjectConverter() { ObjectConverter_dtor(this); }

    hkPackfileWriter::AddObjectListener* asListener() { return reinterpret_cast<hkPackfileWriter::AddObjectListener*>(this); }

    const void* const* m_vftable;            // 00
    hkUint32 m_memSizeAndRefCount;           // 08
    ConverterArray m_objects;                // 10
    ConverterArray m_classes;                // 20
    hkVtableClassRegistry* m_registry;       // 30
};

class hknpWorldSnapshot : public hkReferencedObject
{
public:
    hkResult save(hkStreamWriter* writer, hkSerializeUtil::SaveOptions options) const throw();
};

hkResult hknpWorldSnapshot::save(hkStreamWriter* writer, hkSerializeUtil::SaveOptions options) const throw()
{
    ObjectConverter converter(hkSingleton_s_instance->getVtableClassRegistry());
    return hkSerializeUtil::saveTagfile(this, hknpWorldSnapshotClass_f, writer, converter.asListener(), options);
}
}   // namespace f4m_141dd8290

// @f4 0x141dd86d0
// `anonymous namespace'::synchronizeBody   hknpworldsnapshot.cpp:26
namespace f4m_141dd86e0 {
// Set when Havok reference counting is active; the game's addReference/removeReference test it first.
extern bool hknpBody_s_isShapeReferenceCountingEnabled;

// src: PC_PDB_2019 (hknpShape)
class hknpShape : public hkReferencedObject
{
public:
    virtual void Unk04();
    virtual int calcSize() const;   // slot 5

    // The game's hkReferencedObject::addReference/removeReference, which also test the global switch above
    // (the shared header has the SDK form without it). The reference count is the low half of the word at +8.
    static __forceinline long changeCount(volatile long* countAndSize, long delta)
    {
        long oldValue;
        long newValue;
        do
        {
            oldValue = *countAndSize;
            newValue = ((oldValue + delta) ^ oldValue) & 0xffff ^ oldValue;
        } while (_InterlockedCompareExchange(countAndSize, newValue, oldValue) != oldValue);
        return newValue;
    }

    __forceinline long* countWord() const
    {
        return reinterpret_cast<long*>(reinterpret_cast<char*>(const_cast<hknpShape*>(this)) + 8);
    }

    __forceinline void addShapeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && getMemorySizeAndFlags() != 0)
            changeCount(countWord(), 1);
    }

    __forceinline void removeShapeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && getMemorySizeAndFlags() != 0)
        {
            if ((short)changeCount(countWord(), -1) == 0)
                deleteThisReferencedObject();
        }
    }

    unsigned short m_flags;         // 10
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 1
    };

    hkTransformf m_transform;               // 00
    unsigned int m_flags;                   // 40
    unsigned int m_collisionFilterInfo;     // 44
    const hknpShape* m_shape;               // 48
    __m128i m_aabb;                         // 50 hkAabb16
    unsigned int m_id;                      // 60
    unsigned int m_nextAttachedBodyId;      // 64
    unsigned int m_motionId;                // 68
    unsigned int m_broadPhaseId;            // 6c
    unsigned short m_materialId;            // 70
    unsigned char m_qualityId;              // 72
    unsigned char m_timAngle;               // 73
    unsigned short m_maxTimDistance;        // 74
    unsigned short m_maxContactDistance;    // 76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // 7c
    unsigned char m_spuFlags;               // 7e
    unsigned char m_shapeSizeDiv16;         // 7f
    unsigned long long m_motionToBodyRotation;   // 80 hkPackedUnitVector<4>
    unsigned long long m_userData;          // 88
};

namespace
{
    // src: PC_PDB_2019 0x141dd86e0 (Havok/Physics/Physics/Extensions/WorldSnapshot/hknpWorldSnapshot.cpp)
    // Copies the state of a snapshot body onto a live body.
    void synchronizeBody(const hknpBody& sourceBody, hknpBody& destBody)
    {
        destBody.m_flags |= sourceBody.m_flags & 0xfffffff0;
        destBody.m_transform = sourceBody.m_transform;
        _mm_store_si128(&destBody.m_aabb, _mm_castps_si128(_mm_load_ps((const float*)&sourceBody.m_aabb)));
        destBody.m_collisionFilterInfo = sourceBody.m_collisionFilterInfo;
        destBody.m_qualityId = sourceBody.m_qualityId;
        destBody.m_radiusOfComCenteredBoundingSphere = sourceBody.m_radiusOfComCenteredBoundingSphere;
        destBody.m_maxTimDistance = sourceBody.m_maxTimDistance;
        destBody.m_timAngle = sourceBody.m_timAngle;
        destBody.m_maxContactDistance = sourceBody.m_maxContactDistance;
        destBody.m_motionToBodyRotation = sourceBody.m_motionToBodyRotation;
        destBody.m_userData = sourceBody.m_userData;
        const hknpShape* oldShape = destBody.m_shape;
        const hknpShape* shape = sourceBody.m_shape;
        destBody.m_shape = shape;
        if (shape)
        {
            shape->addShapeReference();
            int shapeSize = shape->calcSize();
            destBody.m_shapeSizeDiv16 = (unsigned char)(shapeSize >> 4);
            if (shapeSize > 0x800 || (shape->m_flags & 0x400))
                destBody.m_spuFlags |= hknpBody::FORCE_NARROW_PHASE_PPU;
        }
        else
        {
            destBody.m_shapeSizeDiv16 = 0;
        }
        if (oldShape)
            oldShape->removeShapeReference();
        destBody.m_materialId = sourceBody.m_materialId;
    }
}
}   // namespace f4m_141dd86e0

// @f4 0x141dd8ab0
// `anonymous namespace'::ObjectConverter::~ObjectConverter   hknpworldsnapshot.cpp:65
namespace f4m_141dd8ac0 {
extern unsigned char DAT_142e45830[];
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkReferencedObject_removeReferences(void*, int, int);

struct Object
{
    void* vfptr;
    uint8_t pad8[0x8];
    hkReferencedObject** m10;
    int m18;
    int m1c;
    void* m20;
    int m28;
    int m2c;
};

void ObjectConverter_dtor(Object* apArg1)
{
    int i = 0;
    int count = 0;
    hkReferencedObject* ref;

    apArg1->vfptr = DAT_142e45830;
    hkReferencedObject_removeReferences(apArg1->m20, apArg1->m28, 8);

    count = 0;
    if (apArg1->m18 > count)
    {
        int index = 0;
        while (true)
        {
            ref = *(hkReferencedObject**)((uint8_t*)apArg1->m10 + (uint64_t)index * 0x10 + 8);
            ref->removeReference();
            index = index + 1;
            count = count + 1;
            if (count >= apArg1->m18)
                break;
        }
    }

    int count2 = apArg1->m2c;
    (&apArg1->m28)[0] = 0;
    if (count2 >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(apArg1->m20, (count2 & 0x3fffffff) * 8);
    }
    (&apArg1->m20)[0] = 0;
    (&apArg1->m2c)[0] = 0x80000000;

    count2 = apArg1->m1c;
    (&apArg1->m18)[0] = 0;
    if (count2 >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(apArg1->m10, (count2 & 0x3fffffff) * 16);
    }
    (&apArg1->m10)[0] = 0;
    (&apArg1->m1c)[0] = 0x80000000;

    apArg1->vfptr = DAT_142c4a7c0;
}
}   // namespace f4m_141dd8ac0

// @f4 0x141dd8e50
// hknpWorldSnapshot::`scalar deleting destructor'
namespace f4m_141dd8e60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpWorldSnapshot_dtor(void* self);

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

hkObj* target_141dd8e60(hkObj* self, uint32_t flags) {
    hknpWorldSnapshot_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x150 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141dd8e60
