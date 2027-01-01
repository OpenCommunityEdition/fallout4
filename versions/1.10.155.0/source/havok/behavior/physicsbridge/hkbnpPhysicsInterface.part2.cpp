#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"

// @f4 0x1418d42b0
// hkbnpPhysicsInterface::hkbnpPhysicsInterface   hkbnpphysicsinterface.cpp:177
namespace f4m_1418d42c0 {
class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class hkCriticalSection;
struct hkMultiThreadCheck {
  unsigned m_threadId;
  int m_stackTraceId;
  unsigned short m_markCount, m_markBitStack;
  hkMultiThreadCheck() : m_threadId(-15), m_markCount(0x8000) {}
};
class hknpCollisionFilter : public hkReferencedObject {
protected:
  unsigned char m_type;
};
namespace hknpGroupCollisionFilterTypes {
template <int, int, int, int> struct Config {};
} // namespace hknpGroupCollisionFilterTypes
template <class Config>
class hknpGroupCollisionFilterBase : public hknpCollisionFilter {
  __declspec(align(16)) int m_nextFreeSystemGroup;
  unsigned m_collisionLookupTable[32];

public:
  hknpGroupCollisionFilterBase();
};
class hknpGroupCollisionFilter
    : public hknpGroupCollisionFilterBase<
          hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>> {
public:
  hknpGroupCollisionFilter() { m_type = 2; }
};
struct hknpWorldCinfo {
  char m_worldConfiguration[168];
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[0x6d0 - sizeof(hkReferencedObject)];

public:
  hknpWorld(const hknpWorldCinfo &);
};
class hkbSpatialQueryInterface {
public:
  virtual ~hkbSpatialQueryInterface();
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  hkMultiThreadCheck m_multiThreadCheck;
  hkCriticalSection *m_criticalSection;
  hkArray<void *> m_newRbHandles, m_newConstraintHandles, m_referencedRbHandles,
      m_referencedConstraintHandles;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedBodiesLocalFrames;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  hkbnpPhysicsInterface(hknpWorldCinfo &, hkTaskQueue *, hkThreadPool *,
                        hkBlockStreamAllocator *);
};
// src: PC_PDB_2019 0x1418d42c0
hkbnpPhysicsInterface::hkbnpPhysicsInterface(
    hknpWorldCinfo &cinfo, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  hkRefPtr<hknpGroupCollisionFilter> filter;
  filter.setAndDontIncrementRefCount(new hknpGroupCollisionFilter);
  if (!cinfo.m_collisionFilter)
    cinfo.m_collisionFilter = filter.val();
  hknpWorld *world = new hknpWorld(cinfo);
  init(world, taskQueue, threadPool, stepLocalStreamAllocator);
  world->removeReference();
}
}   // namespace f4m_1418d42c0

// @f4 0x1418d4500
// hkbnpPhysicsInterface::~hkbnpPhysicsInterface   hkbnpphysicsinterface.cpp:269
namespace f4m_1418d4510 {
extern "C" {
    __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkCriticalSection {
public:
    uint8_t m_section[0x28];

    __forceinline ~hkCriticalSection() {
        DeleteCriticalSection(m_section);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkCriticalSection)));
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline T* val() const { return m_pntr; }
    __forceinline T* operator->() const { return m_pntr; }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkSignal {
public:
    void unsubscribeAll(void* object);
    uint8_t m_slots[0x18];
};

class hknpWorld : public hkReferencedObject {
public:
    uint8_t m_state[0x4c0];
    hkSignal m_sig4d0;
    hkSignal m_sig4e8;
    uint8_t m_mid[0x58];
    hkSignal m_sig558;
};

class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};

class hkaRaycastInterface {
public:
    virtual ~hkaRaycastInterface() {}
};

class hkbSpatialQueryInterface : public hkaRaycastInterface {
public:
    virtual ~hkbSpatialQueryInterface() {}
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual ~hkbPhysicsInterface() {}
};

// src: PC_PDB_2019 0x1418d4510
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    virtual ~hkbnpPhysicsInterface();

protected:
    void cleanUpHandles();

    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    uint8_t m_multiThreadCheck[0x10];
    hkCriticalSection* m_criticalSection;
    hkPodArray<void*> m_newRbHandles;
    hkPodArray<void*> m_newConstraintHandles;
    hkPodArray<void*> m_referencedRbHandles;
    hkPodArray<void*> m_referencedConstraintHandles;
    hkObjectArray<hkRefPtr<hkReferencedObject> > m_referencedBodiesLocalFrames;
};

// src: PC_PDB_2019 0x1418d4510
hkbnpPhysicsInterface::~hkbnpPhysicsInterface() {
    if (m_world.val()) {
        m_world->m_sig4e8.unsubscribeAll(this);
        m_world->m_sig558.unsubscribeAll(this);
        m_world->m_sig4d0.unsubscribeAll(this);
        delete m_criticalSection;
    }
    cleanUpHandles();
}
}   // namespace f4m_1418d4510

// @f4 0x1418d4b50
// hkbnpPhysicsInterface::onBodyCreatedSignal   hkbnpphysicsinterface.cpp:349
namespace f4m_1418d4b60 {
class hkStreamReader;
class hkStreamWriter;
class hkTaskQueue;
class hkThreadPool;
class hkBlockStreamAllocator;
class hkCriticalSection;
class hknpMotionManager;
class hknpShape;
class hknpWorld;
struct hknpConstraintIdDiscriminant;
template <class TReferencedHandle> struct hkbnpRefCountedId;

// src: PDB 1.10.155 (the nested enumeration)
class hknpBody
{
public:
    enum SpuFlagsEnum;
};

// src: PDB 1.10.155 (base, size 0x10; the virtual functions are not written)
class hkLocalFrame : public hkReferencedObject
{
};

// src: PDB 1.10.155 (base, the constructors with their parameter names, the destructor, getStreamWriter, members at their offsets, size 0x20)
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkArray<char>& arr, hkBool bs);
    hkOArchive(void* mem, int memSize, hkBool bs);
    hkOArchive(const char* filename, hkBool bs);
    hkOArchive(hkStreamWriter* sw, hkBool bs);
    virtual ~hkOArchive();
    hkStreamWriter* getStreamWriter();

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PDB 1.10.155 (base, the constructors with their parameter names, the destructor, getStreamReader, members at their offsets, size 0x20)
class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(const void* mem, int memSize, hkBool byteswap);
    hkIArchive(const char* filename, hkBool bs);
    hkIArchive(hkStreamReader* sb, hkBool bs);
    virtual ~hkIArchive();
    hkStreamReader* getStreamReader();

private:
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

namespace hkSerializeUtil
{
    // src: PDB 1.10.155 (the enumerators and their values)
    enum SaveOptionBits
    {
        SAVE_DEFAULT = 0,
        SAVE_TEXT_FORMAT = 1,
        SAVE_SERIALIZE_IGNORED_MEMBERS = 2,
        SAVE_WRITE_ATTRIBUTES = 4,
        SAVE_CONCISE = 8
    };

    // src: PDB 1.10.155 (the constructors, the flag storage at offset 0, size 0x4; the flags base is written as the flags member)
    struct SaveOptions
    {
        SaveOptions(SaveOptionBits b) : m_flags(static_cast<int>(b)) {}
        SaveOptions& useText(unsigned int);
        SaveOptions& useBinary(unsigned int);
        SaveOptions& useConcise(unsigned int);
        hkFlags<SaveOptionBits, int> m_flags;
    };

    struct ErrorDetails;

    hkResult save(const void* object, const hkClass& klass, hkStreamWriter* writer, SaveOptions options = SaveOptions(SAVE_DEFAULT));
    template <class TLoadedObject>
    TLoadedObject* loadObject(hkStreamReader* reader, ErrorDetails* errorOut);
}

extern "C" const hkClass hkLocalFrameClass; // the hkLocalFrame class

// src: PDB 1.10.155 (base and size 0x4)
struct hknpBodyIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x4)
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x4)
struct hknpMotionIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x4)
struct hknpMotionId : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x1)
struct hknpBodyQualityIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x1)
struct hknpBodyQualityId : hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x2)
struct hknpMaterialIdBaseDiscriminant
{
};
// src: PDB 1.10.155 (base and size 0x2)
struct hknpMaterialId : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (base and size 0x4)
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155 (accessWords, set, getSize, members at their offsets, size 0x18; the storage members are written flat)
class hkBitField
{
public:
    unsigned int* accessWords() { return m_words.begin(); }
    void set(int bit) { accessWords()[bit >> 5] |= 1u << (bit & 31); }
    int getSize() const { return m_numBits; }

private:
    hkArray<unsigned int> m_words;
    int m_numBits;
    int unknown014;
};

// src: PDB 1.10.155 (the nested struct and its members, setProperty with its parameter names and body, members at their offsets, size 0xc8)
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* source);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    struct ScheduledBodyChange;

    template <class TStoredProperty>
    void setProperty(hknpBodyId bodyId, unsigned short key, const TStoredProperty& value)
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer) {
            buffer = PropertyBuffer::construct(sizeof(TStoredProperty), m_bodies.getCapacity(), 0);
            m_propertyMap.insert(key, buffer);
        } else if (bodyId.value() >= static_cast<unsigned int>(buffer->m_occupancy.getSize())) {
            PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(TStoredProperty), m_bodies.getCapacity(), buffer);
            PropertyBuffer::destruct(buffer);
            buffer = newBuffer;
            m_propertyMap.insert(key, buffer);
        }
        buffer->m_occupancy.set(static_cast<int>(bodyId.value()));
        reinterpret_cast<TStoredProperty*>(buffer->m_properties)[bodyId.value()] = value;
    }

private:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    uint8_t unknown021[3];
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    uint8_t unknown064[4];
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;
};

// src: PDB 1.10.155 (base, m_bodyManager at its offset, size 0x6d0; the remaining members are not written)
class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyManager m_bodyManager;

private:
    uint8_t unknown0d8[0x6d0 - 0xd8];
};

// src: PDB 1.10.155 (members at their offsets, m_localFrame, size 0x60)
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<enum hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

// src: PDB 1.10.155 (members at their offsets, size 0x10; the static members are not written)
class hkMultiThreadCheck
{
public:
    unsigned int m_threadId;
    int m_stackTraceId;
    unsigned short m_markCount;
    unsigned short m_markBitStack;

private:
    uint8_t unknown00c[4];
};

// src: PDB 1.10.155 (onBodyCreatedSignal, members at their offsets, size 0xa0; the base class members before offset 0x18 are not written)
class hkbnpPhysicsInterface
{
public:
    void onBodyCreatedSignal(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId);

private:
    uint8_t unknown000[0x18];
    hkRefPtr<hknpWorld> m_world;
    hkRefPtr<hkTaskQueue> m_taskQueue;
    hkRefPtr<hkThreadPool> m_threadPool;
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
    hkMultiThreadCheck m_multiThreadCheck;
    hkCriticalSection* m_criticalSection;
    hkArray<hkbnpRefCountedId<hknpBodyId>*> m_newRbHandles;
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >*> m_newConstraintHandles;
    hkArray<hkbnpRefCountedId<hknpBodyId>*> m_referencedRbHandles;
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >*> m_referencedConstraintHandles;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedBodiesLocalFrames;
};

// src: PC_PDB_2019 0x1418d4b60
void hkbnpPhysicsInterface::onBodyCreatedSignal(hknpWorld* world, const hknpBodyCinfo* cinfo, hknpBodyId bodyId)
{
    if (cinfo->m_localFrame.val()) {
        hkArray<char> buffer;
        hkSerializeUtil::save(cinfo->m_localFrame.val(), hkLocalFrameClass, hkOArchive(buffer, false).getStreamWriter());

        hkLocalFrame* localFrame = hkSerializeUtil::loadObject<hkLocalFrame>(
            hkIArchive(buffer.begin(), buffer.getSize(), false).getStreamReader(), 0);

        world->m_bodyManager.setProperty(bodyId, static_cast<unsigned short>(0x1404), localFrame);
        m_referencedBodiesLocalFrames.pushBack(localFrame);
        localFrame->removeReference();
    }
}
}   // namespace f4m_1418d4b60

// @f4 0x1418d5820
// hkbnpPhysicsInterface::getNearbyRigidBodies   hkbnpphysicsinterface.cpp:659
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418d5830 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal = m_position;
    m_hitResult = 0;
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
class hknpSphereShape : public hkReferencedObject {
public:
  static hknpSphereShape *createSphereShape(const hkVector4f &, float);
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
  hknpSphereShape *m_shape;
  float m_maxDistance;
  void *m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
struct hknpModifierManager {
  char m_modifiers[1512];
  hknpCollisionFilter *m_collisionFilter;
};
struct hknpBodyId {
  unsigned m_value;
};
struct hknpBody {
  char transformAndFlags[96];
  hknpBodyId m_id;
  char motionState[12];
  unsigned short m_materialId;
  char m_properties[30];
};
struct hknpMaterial {
  char m_flags[16];
  unsigned char m_triggerType;
  char m_properties[63];
};
struct hknpMaterialLibrary {
  char m_header[40];
  hknpMaterial *m_entries;
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managers[296];
  hknpModifierManager *m_modifierManager;
  char m_simulation[1136];
  hknpMaterialLibrary *m_materialLibrary;
  char m_threadState[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpCollisionFilter *getCollisionFilter() const {
    ReadAccess lock(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;
    return filter;
  }
  const hknpBody &getBody(const hknpBodyId bodyId) const {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[(int)bodyId.m_value];
    return body;
  }
  const hknpMaterialLibrary &getMaterialLibrary() const {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMaterialLibrary *lib = m_materialLibrary;
    return *lib;
  }
  void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &,
                        hknpCollisionQueryCollector *) const;
};
class hkbSpatialQueryInterface {
public:
  virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned,
                                    hkArray<hkReferencedObject *> &) const = 0;
};
template <class Id> struct hkbnpRefCountedId : hkReferencedObject {
  Id m_id;
};
class hkbnpPhysicsInterface : public hkReferencedObject,
                              public hkbSpatialQueryInterface {
public:
  hkRefPtr<hknpWorld> m_world;
  hkbnpRefCountedId<hknpBodyId> *createHandle(hknpBodyId) const;
  virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned,
                                    hkArray<hkReferencedObject *> &) const;
};
// src: PC_PDB_2019 0x1418d5830
void hkbnpPhysicsInterface::getNearbyRigidBodies(
    const hkVector4f &sensorPosWS, float maxDistance,
    unsigned collisionFilterInfo, hkArray<hkReferencedObject *> &rbsOut) const {
  rbsOut.clear();
  if (!m_world.val())
    return;
  hkMonitorStream::getInstance().timer("Ttget nearby bodies");
  hknpAllHitsCollector collector;
  collector.reset();
  hkTransformf sphereTransform;
  hknpClosestPointsQuery query;
  sphereTransform.setIdentity();
  sphereTransform.setTranslation(sensorPosWS);
  query.m_shape =
      hknpSphereShape::createSphereShape(hkVector4f::getZero(), 0.001f);
  query.m_filter = m_world->getCollisionFilter();
  query.m_filterData.m_collisionFilterInfo = collisionFilterInfo;
  query.m_maxDistance = maxDistance - 0.001f;
  m_world->getClosestPoints(query, sphereTransform, &collector);
  delete query.m_shape;
  const int count = collector.m_hits.getSize();
  const hknpCollisionResult *hits = collector.m_hits.begin();
  for (int i = 0; i < count; ++i) {
    const hknpCollisionResult &hit = hits[i];
    hknpBodyId bodyId = {hit.m_hitBodyInfo.m_bodyId.value()};
    const hknpBody &body = m_world->getBody(bodyId);
    if (!m_world->getMaterialLibrary()
             .m_entries[body.m_materialId]
             .m_triggerType)
      rbsOut.pushBack(createHandle(body.m_id));
  }
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_1418d5830
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d5ba0
// hkbnpPhysicsInterface::isRigidBodyInWorld   hkbnpphysicsinterface.cpp:717
namespace f4m_1418d5bb0 {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpWorld : public hkReferencedObject
{
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return isBodyValid(bodyId) && (m_bodyManager.m_bodies[bodyId.value()].m_broadPhaseId + 1) != 0;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};


namespace hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
}

class hkaRaycastInterface { public: virtual ~hkaRaycastInterface(); };
class hkbSpatialQueryInterface : public hkaRaycastInterface {};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

template <class ID>
struct hkbnpRefCountedId : public hkReferencedObject { ID m_id; };

extern "C" int hkString_memCmp(const void*, const void*, int);

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* handle) const;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d5bb0
hkBool hkbnpPhysicsInterface::isRigidBodyInWorld(hkReferencedObject* handle) const
{
    hknpWorld* world = m_world;
    hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (world && bodyId.isValid() && world->isBodyAdded(bodyId))
        return true;
    return false;
}
}   // namespace f4m_1418d5bb0

// @f4 0x1418d61d0
// hkbnpPhysicsInterface::getRigidBodyTransformImpl   hkbnpphysicsinterface.cpp:861
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418d61e0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject {
    Id m_id;
};

class hknpBody {
public:
    enum Flag {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
            (m_bodyManager.m_bodies[bodyId.value()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC));
    }

    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hkTransformf& getBodyTransform(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return getBody(bodyId).m_transform;
    }

private:
    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeThreadSafetyCheck[0x5b8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
protected:
    virtual void getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const;

private:
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d61e0
void hkbnpPhysicsInterface::getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const
{
    transform.setIdentity();
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(rigidBody)->m_id;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            transform.setFromTransformNoScale(m_world->getBodyTransform(bodyId));
    }
}
}   // namespace f4m_1418d61e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d6e50
// hkbnpPhysicsInterface::disableRigidBodyCollisionImpl   hkbnpphysicsinterface.cpp:1160
namespace f4m_1418d6e60 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
template <class Id> class hkbnpRefCountedId : public hkReferencedObject {
public:
  Id m_id;
};
class hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
  hknpBodyId m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUint64 m_userData;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
public:
  char m_worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char m_simulationState[0x660];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  enum RebuildCachesMode { RebuildCaches = 0 };
  void setBodyCollisionFilterInfo(hknpBodyId, unsigned, RebuildCachesMode);
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hkRefPtr<hknpWorld> m_world;

protected:
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *, int) const;
};
extern int hkError_messageWarning(int, const char *, const char *, int);

static __forceinline int layerFromInfo(unsigned info) { return info & 31; }
static __forceinline int groupFromInfo(unsigned info) {
  return (info >> 15) & 65535;
}
static __forceinline int subSystemFromInfo(unsigned info) {
  return (info >> 5) & 31;
}
static __forceinline int excludedSubSystemFromInfo(unsigned info) {
  return (info >> 10) & 31;
}
static __forceinline unsigned calcFilterInfo(int layer, int systemGroup,
                                             int subSystemId,
                                             int dontCollideWith) {
  return (((systemGroup << 5 | dontCollideWith) << 5 | subSystemId) << 5) |
         layer;
}

// src: PC_PDB_2019 0x1418d6e60
void hkbnpPhysicsInterface::disableRigidBodyCollisionImpl(
    hkReferencedObject *attachee, hkReferencedObject *attacher,
    int attacheeLayer) const {
  if (!m_world)
    return;
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(attachee)->m_id;
  if (!id.isValid()) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Stored rigid body is no longer valid.";
    hkError_messageWarning(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1171);
    return;
  }
  const hknpBody &body = m_world->getBody(id);
  const hknpBody *other = 0;
  if (attacher) {
    hknpBodyId otherId =
        static_cast<hkbnpRefCountedId<hknpBodyId> *>(attacher)->m_id;
    if (!otherId.isValid()) {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Stored rigid body is no longer valid.";
      hkError_messageWarning(0x22440081, assertBuf, "hkbnpPhysicsInterface.cpp", 1183);
      return;
    }
    other = &m_world->getBody(otherId);
  }
  unsigned filterInfo = body.m_collisionFilterInfo;
  hknpBodyId updatedId;
  if (attacheeLayer == -1) {
    if (!other)
      return;
    updatedId = body.m_id;
    unsigned attacherInfo = other->m_collisionFilterInfo;
    filterInfo = calcFilterInfo(
        layerFromInfo(filterInfo), groupFromInfo(attacherInfo),
        subSystemFromInfo(attacherInfo), subSystemFromInfo(attacherInfo));
  } else {
    updatedId = body.m_id;
    filterInfo = calcFilterInfo(attacheeLayer, groupFromInfo(filterInfo),
                                subSystemFromInfo(filterInfo),
                                excludedSubSystemFromInfo(filterInfo));
  }
  m_world->setBodyCollisionFilterInfo(updatedId, filterInfo,
                                      hknpWorld::RebuildCaches);
}
}   // namespace f4m_1418d6e60

// @f4 0x1418d7050
// hkbnpPhysicsInterface::getRigidBodyPropertyImpl   hkbnpphysicsinterface.cpp:1226
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418d7060 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  char transform[64];
  unsigned m_flags;
  char bodyState[36];
  hknpMotionId m_motionId;
  char motionState[36];
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  char solverState[23];
  unsigned char m_spaceSplitterWeight;
  hkVector4f m_velocities[4];
};
struct hkSimplePropertyValue {
  hkUint64 m_data;
  hkSimplePropertyValue() {}
  hkSimplePropertyValue(hkUint64 value) : m_data(value) {}
  void setReal(float value) {
    m_data = *reinterpret_cast<const unsigned *>(&value);
  }
};
class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize, m_propertySize;
    unsigned *bits;
    char occupancyState[8];
    unsigned m_numBits;
    hkUint64 *m_properties;
  };
};
extern void *hkMapBase_getWithDefault(void *, unsigned short, void *);
struct ReadAccess {
  hknpThreadSafetyCheck &owner;
  ReadAccess(hknpThreadSafetyCheck &c) : owner(c) { owner.acquireReadAccess(); }
  ~ReadAccess() { owner.releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char bodyManager[40];
  char m_propertyMap[136];
  hkArray<hknpMotion> m_motions;
  char motionAllocation[20];
  unsigned m_peakMotionIndex;
  char simulationState[1416];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline hkBool32 valid(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    hkBool32 result = id.value() < unsigned(m_bodies.getCapacity()) &&
                      (m_bodies[int(id.value())].m_flags & 3) != 0;

    return result;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];

    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];

    return motion;
  }
  template <class T>
  __forceinline const T *getProperty(hknpBodyId id, unsigned short key) {
    ReadAccess lock(m_threadSafetyCheck);
    hknpBodyManager::PropertyBuffer *p =
        static_cast<hknpBodyManager::PropertyBuffer *>(
            hkMapBase_getWithDefault(m_propertyMap, key, 0));
    const T *result;
    if (p && p->m_numBits > id.value() &&
        ((p->bits[int(id.value()) >> 5] >> (id.value() & 31)) & 1))
      result = reinterpret_cast<const T *>(p->m_properties) + id.value();
    else
      result = 0;

    return result;
  }
};
template <class Id> class hkbnpRefCountedId : public hkReferencedObject {
public:
  Id m_id;
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hknpWorld *m_world;

protected:
  virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *,
                                                         unsigned short) const;
};
// src: PC_PDB_2019 0x1418d7060
hkSimplePropertyValue
hkbnpPhysicsInterface::getRigidBodyPropertyImpl(hkReferencedObject *handle,
                                                unsigned short key) const {
  if (!m_world)
    return hkSimplePropertyValue(0);
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(handle)->m_id;
  if (id.value() == 0x7fffffff || !m_world->valid(id))
    return hkSimplePropertyValue(0);
  if (key == 0x1403) {
    hknpMotionId motionId = m_world->getBody(id).m_motionId;
    if (motionId.value() <= m_world->m_peakMotionIndex &&
        m_world->m_motions[int(motionId.value())].m_spaceSplitterWeight) {
      hkVector4f inertia;
      inertia.load<4>(m_world->getMotion(motionId).m_inverseInertia);
      hkSimdFloat32 mass;
      mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(
          inertia.getComponent<3>());
      hkSimplePropertyValue result;
      result.setReal(mass.getReal());
      return result;
    }
  } else if (key == 0x1404) {
    const hkUint64 *value = m_world->getProperty<hkUint64>(id, key);
    return hkSimplePropertyValue(value ? *value : 0);
  }
  const hkSimplePropertyValue *value =
      m_world->getProperty<hkSimplePropertyValue>(id, key);
  return (!value ? hkSimplePropertyValue(0)
                 : hkSimplePropertyValue(value->m_data));
}
}   // namespace f4m_1418d7060
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d72f0
// hkbnpPhysicsInterface::setRigidBodyPropertyImpl   hkbnpphysicsinterface.cpp:1265
namespace f4m_1418d7300 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteAccessScope {
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hkSimplePropertyValue {
    hkUint64 m_data;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    template <typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    __forceinline void setBodyProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        hknpWriteAccessScope scope(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(bodyId, key, value);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7300
void hkbnpPhysicsInterface::setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyProperty(bodyId, key, value);
    }
}
}   // namespace f4m_1418d7300

// @f4 0x1418d73c0
// hkbnpPhysicsInterface::createConstraintImpl   hkbnpphysicsinterface.cpp:1284
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418d73d0 {
#define g_vectorfConstants g_vectorfConstants_f

typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
template<class Id> struct hkbnpRefCountedId : hkReferencedObject { Id m_id; };
class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf&) const;
    void getPositionInRoot(hkVector4f&) const;
};
struct hkbConstraintSetup {
    enum Type { BALL_AND_SOCKET, RAGDOLL };
    hkEnum<Type, hkInt8> m_type;
};
struct hkbConstraintInstanceSetup {
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyB;
    const hkLocalFrame* m_frame;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char m_shapeProperties[40];
    unsigned m_addedToWorldFlags;
    char m_motionProperties[32];
};
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& check;
    ReadAccess(hknpThreadSafetyCheck& check) : check(check) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned char m_flags;
    hknpConstraintCinfo() : m_flags(0) {}
};
class hknpWorld {
public:
    char m_header[32];
    hkArray<hknpBody> m_bodies;
    char m_simulationState[0x690-0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 valid = id.isValid() && id.m_value < unsigned(m_bodies.getCapacity()) &&
                     (m_bodies[int(id.m_value)].m_flags & 3);
        return valid;
    }
    __forceinline hkBool32 isBodyAdded(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 added = isBodyValid(id) && m_bodies[int(id.m_value)].m_addedToWorldFlags + 1u;
        return added;
    }
    hknpConstraintId createConstraint(const hknpConstraintCinfo&);
};
class hkpRagdollConstraintData : public hkReferencedObject {
public:
    hkpRagdollConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&);
    char m_localAtoms[0x138-16];
    float m_twistMin, m_twistMax;
    char m_coneAtom[0x15c-0x140];
    float m_coneMax;
    char m_planeAtom[0x178-0x160];
    float m_planeMin, m_planeMax;
    char m_ballSocketAtom[0x20];
};
class hkpBallAndSocketConstraintData : public hkReferencedObject {
public:
    hkpBallAndSocketConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&);
    char m_atoms[0x60];
};
class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    void* m_spatialInterface;
    hknpWorld* m_world;
    hkbnpRefCountedId<hknpConstraintId>* createHandle(hknpConstraintId) const;
protected:
    virtual hkReferencedObject* createConstraintImpl(const hkbConstraintSetup&, const hkbConstraintInstanceSetup&);
};
extern int hkError_messageWarning(int, const char*, const char*, int);
extern void hkReferencedObject_removeReference(const hkReferencedObject*);
extern const hkVector4f DAT_142c68f30;
extern const hkVector4f DAT_142c66a90;

// src: PC_PDB_2019 0x1418d73d0
hkReferencedObject* hkbnpPhysicsInterface::createConstraintImpl(const hkbConstraintSetup& setup, const hkbConstraintInstanceSetup& instanceSetup) {
    hkbnpRefCountedId<hknpBodyId>* bodyA = instanceSetup.m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* bodyB = instanceSetup.m_rigidBodyB;
    if (!m_world || !bodyA->m_id.isValid() || !bodyB->m_id.isValid() ||
        !m_world->isBodyAdded(bodyA->m_id) || !m_world->isBodyAdded(bodyB->m_id)) {
        char buffer[512];
        hkErrStream message(buffer, sizeof(buffer));
        message << "Stored rigid body is no longer valid.";
        hkError_messageWarning(0x22440081, buffer, "hkbnpPhysicsInterface.cpp", 1296);
        return 0;
    }
    hkReferencedObject* data;
    switch (setup.m_type) {
    case hkbConstraintSetup::RAGDOLL: {
        hkTransformf a, b;
        if (!instanceSetup.m_frame) a.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(a);
        if (!instanceSetup.m_frame) b.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(b);
        hkVector4f twist = DAT_142c68f30, plane = DAT_142c66a90;
        hkVector4f twistA, twistB, planeA, planeB;
        twistA.setRotatedDir(a.getRotation(), twist);
        twistB.setRotatedDir(b.getRotation(), twist);
        planeA.setRotatedDir(a.getRotation(), plane);
        planeB.setRotatedDir(b.getRotation(), plane);
        hkVector4f pivotA = a.getTranslation(), pivotB = b.getTranslation();
        hkpRagdollConstraintData* ragdoll = new hkpRagdollConstraintData;
        ragdoll->setInBodySpace(pivotA, pivotB, planeA, planeB, twistA, twistB);
        ragdoll->m_twistMin = ragdoll->m_twistMax = 0;
        ragdoll->m_planeMin = ragdoll->m_planeMax = 0;
        ragdoll->m_coneMax = 0;
        data = ragdoll;
        break;
    }
    case hkbConstraintSetup::BALL_AND_SOCKET: {
        hkVector4f pivotA, pivotB;
        if (!instanceSetup.m_frame) pivotA.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotA);
        if (!instanceSetup.m_frame) pivotB.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotB);
        hkpBallAndSocketConstraintData* ball = new hkpBallAndSocketConstraintData;
        ball->setInBodySpace(pivotA, pivotB);
        data = ball;
        break;
    }
    default:
        return 0;
    }
    hknpConstraintCinfo info;
    info.m_constraintData = data;
    info.m_bodyA = bodyA->m_id;
    info.m_bodyB = bodyB->m_id;
    hknpConstraintId constraint = m_world->createConstraint(info);
    hkReferencedObject_removeReference(data);
    return createHandle(constraint);
}
}   // namespace f4m_1418d73d0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d7ba0
// hkbnpPhysicsInterface::init   hkbnpphysicsinterface.cpp:209
namespace f4m_1418d7bb0 {
class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator {
  char m_blockStorage[96];

public:
  hkFixedBlockStreamAllocator(int);
};
class hkCriticalSection {
  void *m_section[5];

public:
  hkCriticalSection(int);
  void *operator new(hk_size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  void operator delete(void *p, hk_size_t n) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
  }
};
class hknpWorld;
struct hknpBodyId {
  unsigned m_value;
};
struct hknpBodyCinfo;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
template <class A, class B> struct hkSignal2 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
template <class A, class B, class D> struct hkSignal3 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
struct hknpWorldSignals {
  void *m_worldSignals[4];
  hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId> m_bodyCreated;
  void *m_bodySignals[2];
  hkSignal2<hknpWorld *, hknpBodyId> m_bodyDestroyed;
  void *m_motionAndConstraintSignals[13];
  hkSignal2<hknpWorld *, hknpConstraintId> m_constraintDestroyed;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[1184];

public:
  hknpWorldSignals m_signals;
};
class hkbSpatialQueryInterface {
public:
  virtual ~hkbSpatialQueryInterface();
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  char m_multiThreadCheck[16];
  hkCriticalSection *m_criticalSection;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  void hkbnpPhysicsInterface_onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
  void hkbnpPhysicsInterface_onConstraintDestroyedSignal(hknpWorld *, hknpConstraintId);
  void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
};
// src: PC_PDB_2019 0x1418d7bb0
void hkbnpPhysicsInterface::init(
    hknpWorld *world, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  m_world = world;
  m_taskQueue = taskQueue;
  m_threadPool = threadPool;
  m_criticalSection = 0;
  if (m_world) {
    m_criticalSection = new hkCriticalSection(0);
    if (!stepLocalStreamAllocator)
      m_stepLocalAllocator.setAndDontIncrementRefCount(
          new hkFixedBlockStreamAllocator(2 * 1024 * 1024));
    else
      m_stepLocalAllocator = stepLocalStreamAllocator;
    m_world->m_signals.m_bodyDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::hkbnpPhysicsInterface_onBodyDestroyedSignal, "hkbnpPhysicsInterface");
    m_world->m_signals.m_constraintDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::hkbnpPhysicsInterface_onConstraintDestroyedSignal, "hkbnpPhysicsInterface");
    m_world->m_signals.m_bodyCreated.subscribe(
        this, &hkbnpPhysicsInterface::onBodyCreatedSignal,
        "hkbnpPhysicsInterface");
  }
}
}   // namespace f4m_1418d7bb0

// @f4 0x1418d8600
// hknpWorld::getBodyProperty<hkLocalFrame *>   hknpworld.inl:441
namespace f4m_1418d8610 {
class hkLocalFrame;

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d8610
template <>
hkLocalFrame** hknpWorld::getBodyProperty<hkLocalFrame*>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkLocalFrame*>(bodyId, key);
}
}   // namespace f4m_1418d8610

// @f4 0x1418d86a0
// hknpWorld::getBodyProperty<hkSimplePropertyValue>   hknpworld.inl:441
namespace f4m_1418d86b0 {
class hkSimplePropertyValue {
public:
    hkUint64 m_data;
};

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d86b0
template <>
hkSimplePropertyValue* hknpWorld::getBodyProperty<hkSimplePropertyValue>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkSimplePropertyValue>(bodyId, key);
}
}   // namespace f4m_1418d86b0

// @f4 0x1418d8740
// hknpWorld::getBodyProperty<`anonymous namespace'::hkbnpStoredMotionInfo>   hknpworld.inl:441
namespace f4m_1418d8750 {
namespace {
    // 12 bytes per body; contents not read here.
    struct hkbnpStoredMotionInfo {
        hkUint32 m_data[3];
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1418d8750
template <>
hkbnpStoredMotionInfo* hknpWorld::getBodyProperty<hkbnpStoredMotionInfo>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkbnpStoredMotionInfo>(bodyId, key);
}
}   // namespace f4m_1418d8750

// @f4 0x1418da8a0
// hknpWorld::clearBodyProperty   hknpworld.inl:450
namespace f4m_1418da8b0 {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};

struct hknpBodyId
{
    unsigned int m_value;
};

class hknpBodyManager
{
public:
    void clearProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[0x010];                        // +0x000
    hknpBodyManager m_bodyManager;                          // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    hknpThreadSafetyCheck m_threadSafetyCheck;              // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x1418da8b0
void hknpWorld::clearBodyProperty(hknpBodyId bodyId, unsigned short key)
{
    WriteAccess kAccess(m_threadSafetyCheck);

    m_bodyManager.clearProperty(bodyId, key);
}
}   // namespace f4m_1418da8b0
