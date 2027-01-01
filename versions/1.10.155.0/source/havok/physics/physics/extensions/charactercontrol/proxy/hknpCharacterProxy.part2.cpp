#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141a6c300
// hknpCharacterProxy::hknpCharacterProxy   hknpcharacterproxy.cpp:104
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_141a6c310 {
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
class hknpShape;
class hknpWorld;
class hknpCharacterProxy;
template <class T> class hkSignal1 {
public:
  struct Slot;
  template <class C, class F> Slot *subscribe(C *, F, const char *);
};
class hknpWorld : public hkReferencedObject {
public:
  char worldData[0x590 - 16];
  hkSignal1<hknpWorld *> postSolve;
};
class hknpCharacterProxyInternals {
public:
  void addPhantom();
};
struct hknpCharacterProxyCinfo : hkReferencedObject {
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkVector4f m_velocity;
  float m_dynamicFriction, m_staticFriction, m_keepContactTolerance;
  hkVector4f m_up;
  const hknpShape *m_shape;
  hkUlong m_userData;
  hknpWorld *m_world;
  unsigned m_collisionFilterInfo;
  float m_keepDistance, m_contactAngleSensitivity;
  unsigned m_userPlanes;
  float m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
  float m_maxSlope, m_penetrationRecoverySpeed;
  int m_maxCastIterations;
  hkBool m_refreshManifoldInCheckSupport, m_presenceInWorld;
};
class hknpCharacterProxy : public hkReferencedObject {
public:
  struct Contact {
    hkVector4f m_position, m_normal;
    float m_distance, m_fraction;
    unsigned m_bodyB, m_shapeKeyB;
    unsigned m_shapeKeyA, m_collisionFilterInfoB;
    hkDebugOnlyMember<hkBool> m_debugWasBodyBRemoved;
  };
  struct TriggerShape {
    unsigned m_bodyId, m_shapeKey;
    hkBool m_isOverlapping;
  };
  hkArray<Contact> m_manifold;
  const hknpShape *m_shape;
  hkUlong m_userData;
  unsigned m_bodyId, m_collisionFilterInfo;
  hknpWorld *m_world;
  hkTransformf m_transform;
  hkAabb m_aabb;
  hkVector4f m_velocity, m_lastDisplacement;
  float m_dynamicFriction, m_staticFriction;
  hkVector4f m_up;
  float m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
  int m_userPlanes;
  float m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
  hkArray<class hknpCharacterProxyListener *> m_listeners;
  hkArray<TriggerShape> m_overlappingTriggers;
  float m_maxSlopeCosine, m_penetrationRecoverySpeed;
  int m_maxCastIterations;
  hkBool m_refreshManifoldInCheckSupport;
  hknpCharacterProxy(const hknpCharacterProxyCinfo &);
  virtual ~hknpCharacterProxy();
  void onPostSolveSignal(hknpWorld *);
  void setShape(const hknpShape *);

protected:
  static hknpCharacterProxyInternals *getInternals(hknpCharacterProxy *);
};
// src: PC_PDB_2019 0x141a6c310
hknpCharacterProxy::hknpCharacterProxy(const hknpCharacterProxyCinfo &info)
    : m_shape(0), m_bodyId(0x7fffffff) {
  m_world = 0;
  if (info.m_world) {
    m_world = info.m_world;
    m_world->addReference();
    m_world->postSolve.subscribe(this, &hknpCharacterProxy::onPostSolveSignal,
                                 "hknpCharacterProxy");
  }
  m_userData = info.m_userData;
  m_collisionFilterInfo = info.m_collisionFilterInfo;
  m_transform.setRotation(info.m_orientation);
  m_transform.setTranslation(info.m_position);
  m_velocity = info.m_velocity;
  m_dynamicFriction = info.m_dynamicFriction;
  m_staticFriction = info.m_staticFriction;
  m_keepContactTolerance = info.m_keepContactTolerance;
  m_keepDistance = info.m_keepDistance;
  m_contactAngleSensitivity = info.m_contactAngleSensitivity;
  m_userPlanes = info.m_userPlanes;
  m_maxCharacterSpeedForSolver = info.m_maxCharacterSpeedForSolver;
  m_characterStrength = info.m_characterStrength;
  m_characterMass = info.m_characterMass;
  m_maxSlopeCosine = hkMath::cos(info.m_maxSlope);
  m_penetrationRecoverySpeed = info.m_penetrationRecoverySpeed;
  m_maxCastIterations = info.m_maxCastIterations;
  m_refreshManifoldInCheckSupport = info.m_refreshManifoldInCheckSupport;
  m_up = info.m_up;
  m_up.normalize<3>();
  m_lastDisplacement.setZero();
  setShape(info.m_shape);
  if (info.m_presenceInWorld && m_world)
    getInternals(this)->addPhantom();
}
}   // namespace f4m_141a6c310
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x141a6c660
// hknpCharacterProxy::~hknpCharacterProxy   hknpcharacterproxy.cpp:154
namespace f4m_141a6c670 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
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

class hkSignal {
public:
    void unsubscribeAll(void* object);
};

class hknpWorld : public hkReferencedObject {
public:
    uint8_t unk10[0x580];
    hkSignal m_signal;
};

class hknpCharacterProxyInternals {
public:
    void removePhantom();
};

struct hkManifold64 {
    uint8_t unk00[0x40];
};

struct hkBody12 {
    uint32_t unk00[3];
};

class hknpCharacterProxy : public hkReferencedObject {
protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);
public:
    virtual ~hknpCharacterProxy();

    hkPodArray<hkManifold64> m_manifold;
    hkReferencedObject* m_shape;
    uint8_t unk28[0x10];
    hknpWorld* m_world;
    uint8_t unk40[0xc0];
    hkPodArray<hkReferencedObject*> m_listeners;
    hkPodArray<hkBody12> m_bodies;
};

// src: PC_PDB_2019 0x141a6c670
hknpCharacterProxy::~hknpCharacterProxy() {
    if (m_world) {
        m_world->m_signal.unsubscribeAll(this);
    }
    for (int i = 0; i < m_listeners.m_size; ++i) {
        m_listeners.m_data[i]->removeReference();
    }
    getInternals(this)->removePhantom();
    m_shape->removeReference();
    if (m_world) {
        m_world->removeReference();
    }
}
}   // namespace f4m_141a6c670

// @f4 0x141a6f0c0
// hknpWorld::getBodyProperty<hknpCharacterProxyProperty>   hknpworld.inl:441
namespace f4m_141a6f0d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
    T* getBodyProperty_141a6f0d0(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x141a6f0d0
template <>
hkLocalFrame** hknpWorld::getBodyProperty_141a6f0d0<hkLocalFrame*>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkLocalFrame*>(bodyId, key);
}
}   // namespace f4m_141a6f0d0

// @f4 0x141a6fe00
// hkLocalArray<hkSurfaceConstraintInfo>::~hkLocalArray<hkSurfaceConstraintInfo>   hklocalarray.h:54
namespace f4m_141a6fe10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkSurfaceConstraintInfo>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141a6fe10

// @f4 0x141a6fec0
// hkLocalArray<hkSurfaceConstraintInteraction>::~hkLocalArray<hkSurfaceConstraintInteraction>   hklocalarray.h:54
namespace f4m_141a6fed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hkSurfaceConstraintInteraction {
    uint8_t data[0x10];  // src: reasoned (the size the code uses)
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkSurfaceConstraintInteraction>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_141a6fed0

// @f4 0x141a701e0
// hknpCharacterProxyInternals::QueryCollector::`scalar deleting destructor'
namespace f4m_141a701f0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkMemoryRouterAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryRouterAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

namespace hknpCharacterProxyInternals
{
	struct Hit { uint8_t raw[0x10]; };

	class __declspec(novtable) QueryCollectorBase : public hkBaseObject
	{
	public:
		virtual ~QueryCollectorBase() {}
		uint8_t unk08[0x18];
		hkArray<Hit> m_hits;  // 20
		uint8_t unk30[0x60];
	};

	// Stand-in carrying the QueryCollector vtable so its scalar deleting destructor is emitted here.
	// src: PC_PDB_2019 0x141a701f0 (hknpCharacterProxyInternals::QueryCollector::`scalar deleting destructor')
	template <int N>
	class QueryCollector : public QueryCollectorBase
	{
	public:
		QueryCollector() {}
		static void operator delete(void* p, size_t)
		{
			hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
			router->heap->blockFree(p, 0x90);
		}
	};

	template QueryCollector<0>::QueryCollector();
}
}   // namespace f4m_141a701f0
