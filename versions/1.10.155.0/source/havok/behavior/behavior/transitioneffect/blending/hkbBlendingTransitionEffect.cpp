#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141ecc4f0
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect   hkbblendingtransitioneffect.cpp:34
namespace f4m_141ecc500 {
// src: PC_PDB_2019 0x141ecc500
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect

enum hkbNodeType {
    HKB_NODE_TYPE_TRANSITION_EFFECT = 0x30
};

class hkbTransitionEffect {
public:
    virtual ~hkbTransitionEffect();
    hkbTransitionEffect(hkbNodeType type) throw();
    char m_pad[168 - 8];
};

__declspec(align(16)) struct hkVector4f {
    hkVector4f() {}
    float x, y, z, w;
};

struct hkQuaternionf {
    hkQuaternionf() {}
    hkVector4f m_vec;
};

struct hkQsTransformf;
struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkBool {
    char m_bool;
    hkBool() {}
    hkBool(bool b) throw() : m_bool(b ? 1 : 0) {}
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    hkbBlendingTransitionEffect() throw();

    float m_duration;
    float m_toGeneratorStartTimeFraction;
    uint16_t m_flags;
    int8_t m_endMode;
    int8_t m_blendCurve;
    int16_t m_alignmentBone;

    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;

    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;

    float m_timeRemaining;
    float m_timeInTransition;
    int8_t m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
};

// src: PC_PDB_2019 0x141ecc500
hkbBlendingTransitionEffect::hkbBlendingTransitionEffect() throw()
    : hkbTransitionEffect(static_cast<hkbNodeType>(0x30))
    , m_duration(0.0f)
    , m_toGeneratorStartTimeFraction(0.0f)
    , m_flags(0)
    , m_endMode(0)
    , m_blendCurve(0)
    , m_alignmentBone(-1)
    , m_characterPoseAtBeginningOfTransition()
    , m_timeRemaining(0.0f)
    , m_timeInTransition(0.0f)
    , m_toGeneratorSelfTranstitionMode(-1)
    , m_initializeCharacterPose(false)
    , m_alignThisFrame(false)
{
}
}   // namespace f4m_141ecc500

// @f4 0x141ecc570
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect   hkbblendingtransitioneffect.cpp:76
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141ecc580 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
class hkFlags {
public:
    STORAGE m_storage;
};
// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// Blends from one generator to the other over a time.  src: PC_PDB_2019 (class name, field names and types of 0x141ecc580)
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits { FLAG_NONE = 0, FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1, FLAG_SYNC = 2, FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4 };
    enum EndMode { END_MODE_NONE = 0, END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1, END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2 };

    // src: PC_PDB_2019 0x141ecc580
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte);

    float m_duration;                                                        // +A8
    float m_toGeneratorStartTimeFraction;                                    // +AC
    hkFlags<FlagBits, unsigned short> m_flags;                               // +B0
    hkEnum<EndMode, signed char> m_endMode;                                  // +B2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;        // +B3
    short m_alignmentBone;                                                   // +B4
    hkVector4f m_fromPos;                                                    // +C0
    hkQuaternionf m_fromRot;                                                 // +D0
    hkVector4f m_toPos;                                                      // +E0
    hkQuaternionf m_toRot;                                                   // +F0
    hkVector4f m_lastPos;                                                    // +100
    hkQuaternionf m_lastRot;                                                 // +110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // +120
    float m_timeRemaining;                                                   // +130
    float m_timeInTransition;                                                // +134
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // +138
    hkBool m_initializeCharacterPose;                                        // +139
    hkBool m_alignThisFrame;                                                 // +13A
    hkBool m_alignmentFinished;                                              // +13B
};

// src: PC_PDB_2019 0x141ecc580
hkbBlendingTransitionEffect::hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte) :
    hkbTransitionEffect(bte), m_duration(bte.m_duration), m_toGeneratorStartTimeFraction(bte.m_toGeneratorStartTimeFraction),
    m_flags(bte.m_flags), m_endMode(bte.m_endMode), m_blendCurve(bte.m_blendCurve), m_alignmentBone(bte.m_alignmentBone),
    m_timeRemaining(0.0f), m_timeInTransition(0.0f), m_toGeneratorSelfTranstitionMode(static_cast<SelfTransitionMode>(-1)),
    m_initializeCharacterPose(false), m_alignThisFrame(false)
{
}
}   // namespace f4m_141ecc580
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecc620
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect   hkbblendingtransitioneffect.cpp:50
namespace f4m_141ecc630 {
struct Object;

struct Object
{
    void* m0; // +0x0
    char pad8[0xa0];
    float ma8; // +0xa8
    int32_t mac; // +0xac
    short mb0; // +0xb0
    uint8_t mb2; // +0xb2
    unsigned char mb3; // +0xb3
    int16_t mb4; // +0xb4
    uint8_t padb6[0x6a];
    void* m120; // +0x120
    int m128; // +0x128
    unsigned int m12c; // +0x12c
    void* m130; // +0x130
    uint8_t m138;
    uint8_t m138_hi; // +0x138
    unsigned char m13a; // +0x13a
};

extern uint8_t DAT_142e9db18[];
void hkbTransitionEffect_ctor(void*, unsigned int, uint16_t, int) throw();
void* hkbBlendingTransitionEffect_ctor(Object* __restrict apArg1, float apArg2, short apArg3, int apArg4)
{
    hkbTransitionEffect_ctor(apArg1, 0x30, apArg3, apArg4);
    apArg1->ma8 = apArg2;
    apArg1->m0 = DAT_142e9db18;
    (&apArg1->mac)[0] = 0;
    apArg1->mb0 = apArg3;
    (&apArg1->mb2)[0] = apArg4;
    apArg1->mb3 = 0;
    (&apArg1->mb4)[0] = 0xffffu;
    apArg1->m120 = 0;
    apArg1->m128 = 0;
    apArg1->m12c = 0x80000000;
    (&apArg1->m130)[0] = 0;
    apArg1->m138 = 0xff; (&apArg1->m138_hi)[0] = 0x0;
    (&apArg1->m13a)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ecc630

// @f4 0x141ecc6d0
// hkbBlendingTransitionEffect::activate   hkbblendingtransitioneffect.cpp:80
namespace f4m_141ecc6e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8a];
    unsigned char m8a; // +0x8a
    uint8_t pad8b[0x15];
    void* ma0; // +0xa0
    int ma8; // +0xa8
    uint8_t padac[0x84];
    float m130; // +0x130
    int m134; // +0x134
    unsigned char m138; // +0x138
    uint8_t pad139[0x1];
    uint8_t m13a;
    uint8_t m13a_hi; // +0x13a
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x88];
    Object4* m88; // +0x88
};

struct Object4
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

unsigned char hkbTransitionEffect_computeSelfTransitionMode(float, void*, void*);

void hkbBlendingTransitionEffect_activate(Object* apArg1, Object2* apArg2)
{
    apArg1->m13a = 0x1; apArg1->m13a_hi = 0x0;
    if (1.1920929e-07f > (&apArg1->m130)[0])
    {
        int value = apArg1->ma8;
        void* value2 = apArg1->ma0;
        apArg1->m134 = 0;
        (*(int*)&apArg1->m130) = value;
        apArg1->m138 = hkbTransitionEffect_computeSelfTransitionMode(1.1920929e-07f, apArg2, value2);
    }
    apArg1->m8a = apArg2->m0->m88->m28;
}
}   // namespace f4m_141ecc6e0

// @f4 0x141ecc750
// hkbBlendingTransitionEffect::update   hkbblendingtransitioneffect.cpp:338
namespace f4m_141ecc760 {
void hkbBlendingTransitionEffect_update(void*, void*, void*, void*);

void hkbBlendingTransitionEffect_update_2(void* apArg1, void* apArg2, void* apArg3)
{
    hkbBlendingTransitionEffect_update(apArg1, apArg2, apArg3, apArg1);
}
}   // namespace f4m_141ecc760

// @f4 0x141ecc760
// hkbBlendingTransitionEffect::deactivate   hkbblendingtransitioneffect.cpp:380
namespace f4m_141ecc770 {
struct Object;

struct Object
{
    uint8_t pad0[0x128];
    int m128; // +0x128
    uint8_t pad12c[0x4];
    int m130; // +0x130
    uint8_t pad134[0x5];
    unsigned char m139; // +0x139
};


int hkbBlendingTransitionEffect_deactivate(Object* apArg1)
{
    apArg1->m130 = 0;
    apArg1->m128 = 0;
    apArg1->m139 = 0;
    return 0;
}
}   // namespace f4m_141ecc770

// @f4 0x141ecc780
// hkbBlendingTransitionEffect::getChildren   hkbblendingtransitioneffect.cpp:393
namespace f4m_141ecc790 {
struct hkbNodeChildInfo {
    void* m_node;
    void* m_syncInfo;
    bool m_ignoreEvents;
    bool m_isSync;
    bool m_isEcho;
    hkUint8 m_flags;

    __forceinline hkbNodeChildInfo()
        : m_node(0)
        , m_syncInfo(0)
        , m_ignoreEvents(false)
        , m_isSync(false)
        , m_isEcho(false)
        , m_flags(0)
    {}
};

class hkbTransitionEffect {
protected:
    int getEventMode();
public:
    hkUint8 m_header[0x98];
    void* m_fromGenerator;
    void* m_toGenerator;
    hkUint8 m_mid[0x8];
    hkUint8 m_flags;
    hkUint8 m_tail[0x87];
    hkUint8 m_selfTransitionMode;

    void getChildren(int flags, hkArray<hkbNodeChildInfo>** outPtr);
};

struct hkChildArray : public hkArray<hkbNodeChildInfo> {
    __forceinline void setSizeExact(int n) {
        if (this->getCapacity() < n) {
            int cap2 = 2 * this->getCapacity();
            int newCap = (cap2 > n) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator().get(this), this, newCap, (int)sizeof(hkbNodeChildInfo));
        }
        int curSize = this->m_size;
        hkbNodeChildInfo* p = this->m_data + curSize;
        int count = n - curSize;
        for (int i = 0; i < count; ++i) {
            new (p + i) hkbNodeChildInfo();
        }
        this->m_size = n;
    }
};

void hkbTransitionEffect::getChildren(int flags, hkArray<hkbNodeChildInfo>** outPtr) {
    if ((flags & 1) == 0) {
        return;
    }

    static_cast<hkChildArray*>(*outPtr)->setSizeExact(1);
    (**outPtr)[0].m_node = m_toGenerator;
    (**outPtr)[0].m_isSync = (m_selfTransitionMode == 2);

    if (m_fromGenerator != m_toGenerator) {
        static_cast<hkChildArray*>(*outPtr)->setSizeExact(2);
        (**outPtr)[1].m_node = m_fromGenerator;
        (**outPtr)[1].m_isSync = false;
        if (m_flags & 2) {
            (**outPtr)[0].m_isEcho = true;
            (**outPtr)[1].m_isEcho = true;
        }
    }

    int eventMode = getEventMode();
    bool ignoreFrom = (eventMode == 2);
    bool ignoreTo = (eventMode == 3);
    if (ignoreFrom || ignoreTo) {
        if (m_fromGenerator != m_toGenerator) {
            (**outPtr)[0].m_ignoreEvents = ignoreTo;
            (**outPtr)[1].m_ignoreEvents = ignoreFrom;
        } else {
            (**outPtr)[0].m_ignoreEvents = false;
        }
    }
}
}   // namespace f4m_141ecc790

// @f4 0x141ecc980
// hkbBlendingTransitionEffect::cloneNode   hkbblendingtransitioneffect.cpp:463
namespace f4m_141ecc990 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBlendingTransitionEffect_ctor_2(uint64_t, uint64_t);

void hkbBlendingTransitionEffect_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x140));
  if (value1 == 0) {
    return;
  }
  hkbBlendingTransitionEffect_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ecc990

// @f4 0x141ecca40
// hkbBlendingTransitionEffect::canRecycleOutput   hkbblendingtransitioneffect.cpp:119
namespace f4m_141ecca50 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
    void* ma0; // +0xa0
};


bool hkbBlendingTransitionEffect_canRecycleOutput(Object* apArg1)
{
    return (apArg1->m98 == apArg1->ma0);
}
}   // namespace f4m_141ecca50

// @f4 0x141ecca60
// hkbBlendingTransitionEffect::updateSync   hkbblendingtransitioneffect.cpp:125
namespace f4m_141ecca70 {
void hkbBlendingTransitionEffect_updateSync(void*, void*, void*);

void hkbBlendingTransitionEffect_updateSync_2(void* apArg1, void* apArg2)
{
    hkbBlendingTransitionEffect_updateSync(apArg1, apArg2, apArg1);
}
}   // namespace f4m_141ecca70

// @f4 0x141eccac0
// hkbBlendingTransitionEffect::getFromGeneratorBlendOutTime   hkbblendingtransitioneffect.cpp:468
namespace f4m_141eccad0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float hkbBlendingTransitionEffect_getFromGeneratorBlendOutTime(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141eccad0

// @f4 0x141eccad0
// hkbBlendingTransitionEffect::getToGeneratorBlendInTime   hkbblendingtransitioneffect.cpp:473
namespace f4m_141eccae0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float hkbBlendingTransitionEffect_getToGeneratorBlendInTime(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141eccae0

// @f4 0x141ecd820
// hkbBlendingTransitionEffect::useFromGeneratorToSyncOnly   hkbblendingtransitioneffect.cpp:282
namespace f4m_141ecd830 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hkbBlendingTransitionEffect_useFromGeneratorToSyncOnly()
{
    return false;
}
}   // namespace f4m_141ecd830

// @f4 0x141ecd830
// hkbBlendingTransitionEffect::getFromGeneratorSyncInfo   hkbblendingtransitioneffect.cpp:287
namespace f4m_141ecd840 {
// addr: 0x141ecd840
// src: reasoned

struct Item_141ecd840
{
    uint8_t pad00[0x43];
    uint8_t kind;
    uint8_t pad44[0x34];
    void* result;
};

struct Context_141ecd840
{
    uint8_t pad00[0x98];
    Item_141ecd840* item;
};

extern "C" void* hkbBehaviorGraph_getNodeClone(void* graph, void* node);

void* hkbBlendingTransitionEffect_getFromGeneratorSyncInfo(Context_141ecd840* context, void* graph)
{
    Item_141ecd840* item = context->item;
    uint8_t d = item->kind - 0x30;
    return d <= 0xf ? item->result : ((Item_141ecd840*)hkbBehaviorGraph_getNodeClone(graph, item))->result;
}
}   // namespace f4m_141ecd840

// @f4 0x141ecd870
// hkbBlendingTransitionEffect::getTransitionDuration   hkbblendingtransitioneffect.cpp:293
namespace f4m_141ecd880 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float hkbBlendingTransitionEffect_getTransitionDuration(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141ecd880

// @f4 0x141ecd880
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect   hkbblendingtransitioneffect.cpp:55
namespace f4m_141ecd890 {
struct Object_141ecd890
{
    void* vtable;                            
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint8_t unk40;                           
    uint8_t unk41;                           
    uint8_t unk42;                           
    uint8_t flagByte;                        
    uint32_t unk44;                          
    uint64_t unk48;                          
    uint64_t partitionInfo;                  
    uint64_t unk58;                          
    uint64_t unk60;                          
    uint64_t unk68;                          
    uint64_t unk70;                          
    uint64_t unk78;                          
    uint64_t unk80;                          
    uint64_t unk88;                          
    uint64_t unk90;                          
    uint64_t unk98;                          
    uint64_t unka0;                          
    uint64_t unka8;                          
    uint64_t unkb0;                          
    uint64_t unkb8;                          
    uint64_t unkc0;                          
    uint64_t unkc8;                          
    uint64_t unkd0;                          
    uint64_t unkd8;                          
    uint64_t unke0;                          
    uint64_t unke8;                          
    uint64_t unkf0;                          
    uint64_t unkf8;                          
    uint64_t unk100;                         
    uint64_t unk108;                         
    uint64_t unk110;                         
    uint64_t unk118;                         
    uint64_t arrayData;                      
    uint32_t arraySize;                      
    uint32_t arrayCapacity;                  
    uint64_t unk130;                         
    uint64_t unk138;                         
};

struct FinishLoadedFlag_141ecd890
{
    uint32_t value;                          
};

extern uint8_t DAT_142dc2218[];
extern uint8_t DAT_142e9db18[];

extern "C" void hkbNode_ctor(void* object, uint32_t flag);
extern "C" void hkbGeneratorPartitionInfo_ctor(void* partitionInfo);

// src: PC_PDB_2019 0x141ecd890
Object_141ecd890* hkbBlendingTransitionEffect_ctor_3(Object_141ecd890* self, FinishLoadedFlag_141ecd890 flag)
{
    hkbNode_ctor(self, flag.value);

    self->vtable = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&self->partitionInfo);

    self->unk90 = 0;
    (&self->vtable)[0] = DAT_142e9db18;
    self->arrayData = 0;
    self->arraySize = 0;
    self->arrayCapacity = 0x80000000;

    if (flag.value != 0)
        self->flagByte = 0x30;

    return self;
}
}   // namespace f4m_141ecd890

// @f4 0x141ecd940
// hkbBlendingTransitionEffect::operator new   hkbblendingtransitioneffect.h:25
namespace f4m_141ecd950 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbBlendingTransitionEffect_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ecd950

// @f4 0x141ecd970
// hkbBlendingTransitionEffect::operator delete   hkbblendingtransitioneffect.h:25
namespace f4m_141ecd980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbBlendingTransitionEffect_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ecd980

// @f4 0x141ecd9d0
// hkbBlendingTransitionEffect::`scalar deleting destructor'
namespace f4m_141ecd9e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlendingTransitionEffect_dtor(void* self);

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

hkObj* target_141ecd9e0(hkObj* self, uint32_t flags) {
    hkbBlendingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ecd9e0
