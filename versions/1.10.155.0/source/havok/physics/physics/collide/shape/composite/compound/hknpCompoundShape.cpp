#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <new>
#include <string.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141659f70
// hknpCompoundShapeCinfo::hknpCompoundShapeCinfo   hknpcompoundshape.cpp:25
namespace f4m_141659f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object* hknpCompoundShapeCinfo_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace f4m_141659f80

// @f4 0x141659f90
// hknpCompoundShapeCinfo::hknpCompoundShapeCinfo   hknpcompoundshape.cpp:36
namespace f4m_141659fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object* hknpCompoundShapeCinfo_ctor_2(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m18 = apArg4;
    return apArg1;
}
}   // namespace f4m_141659fa0

// @f4 0x141659fc0
// hknpCompoundShape::setInstanceEnabled   hknpcompoundshape.cpp:696
namespace f4m_141659fd0 {
typedef uint64_t vfunc_t(...);

void hkSignal1_fire(uint8_t *, uint8_t);

void hknpCompoundShape_setInstanceEnabled(uint8_t *self,short a2,uint8_t a3)
{
    char v1;
    struct { uint8_t v; } w_v2;
    uint32_t v3;
    int64_t v4;

    v4 = (int64_t)a2 * 0x80 + *(int64_t *)(self + 0x60);
    v3 = *(uint32_t *)(v4 + 0xc);
    if (((uint8_t)(v3 >> 6) & 1) != a3) {
        if (a3 != 0) {
            v3 = v3 & 0xc0ffffff | 0x40;
        }
        else {
            v3 = v3 & 0xc0ffffbf;
        }
        *(uint32_t *)(v4 + 0xc) = v3 | 0x3f000000;
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0xf0)))(self));
        w_v2.v = '\x02';
        if (v1 != '\0') {
            w_v2.v = '\x03';
        }
        hkSignal1_fire((uint8_t *)(self + 0xa8),w_v2.v);
    }
    return;
}
}   // namespace f4m_141659fd0

// @f4 0x14165a040
// hknpCompoundShape::setInstanceShapeTag   hknpcompoundshape.cpp:716
namespace f4m_14165a050 {
// src: PC_PDB_2019 0x14165a050

struct hknpShapeInstanceIdDiscriminant
{
};

template <typename T, int MAXIMUM, typename DISCRIMINANT>
struct hkHandle
{
    T m_value;
};

struct hkVector4
{
    float m_quad[4];
};

struct hkAabb
{
    hkVector4 m_min;
    hkVector4 m_max;
};

struct hkBool
{
    char m_value;
};

template <typename T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;
    int m_size;
    int m_capacity;
};

class hknpShapeInstance
{
public:
    unsigned char m_padding0[88];
    unsigned short m_shapeTag;
    unsigned char m_padding1[38];
};

struct hkFreeListArray
{
    hknpShapeInstance* m_data;
    int m_size;
    int m_capacityAllocated;
    long long m_freeList[2];
};

class hknpCompositeShape
{
public:
    unsigned char m_compositeShapeData[96];
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    void setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag);

    hkFreeListArray m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hkSignal1<unsigned char> m_mutationSignals;
};

void hknpCompoundShape::setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag)
{
    hknpShapeInstance& instance = m_instances.m_data[instanceId.m_value];
    if (instance.m_shapeTag != tag)
    {
        instance.m_shapeTag = tag;
        m_mutationSignals.fire(4);
    }
}
}   // namespace f4m_14165a050

// @f4 0x14165a2f0
// hknpCompoundShape::postFinish   hknpcompoundshape.cpp:102
namespace f4m_14165a300 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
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
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void hknpCompoundShape_postFinish(Object* apArg1)
{
    apArg1->vf30();
}
}   // namespace f4m_14165a300

// @f4 0x14165a300
// hknpCompoundShape::calcAabb   hknpcompoundshape.cpp:119
namespace f4m_14165a310 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void hkAabbUtil_calcAabb(void*, void*);

void hknpCompoundShape_calcAabb(Object* apArg1, void* apArg2)
{
    hkAabbUtil_calcAabb(apArg2, &apArg1->m80);
}
}   // namespace f4m_14165a310

// @f4 0x14165a6b0
// hknpCompoundShape::getMutationSignals   hknpcompoundshape.cpp:127
namespace f4m_14165a6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
};


void* hknpCompoundShape_getMutationSignals(Object* apArg1)
{
    if (apArg1->ma0 != 0)
    {
        return &apArg1->ma8;
    }
    return 0;
}
}   // namespace f4m_14165a6c0

// @f4 0x14165a6d0
// hknpCompoundShape::getShapeKeys   hknpcompoundshape.cpp:189
#pragma push_macro("g_vectorfConstants")
namespace f4m_14165a6e0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};

struct hknpShapeKeyMask : hkBaseObject {
    virtual void setShapeKeyEnabled(unsigned, bool);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned) const;
    virtual int calcSize() const;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {
    virtual unsigned isInstanceEnabled(hknpShapeInstanceId) const;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    void append(unsigned key, int bits) {
        unsigned suffix = ((key + 1) << (hkUlong(32) - (m_size + bits))) - 1;
        m_key = (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | suffix;
        m_size += bits;
    }
};
struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
};
class hknpCompoundShape : public hknpCompositeShape {
    struct Instances {
        hkArray<hknpShapeInstance> m_elements;
        int m_firstFree;
        int getSize() const { return m_elements.getSize(); }
        const hknpShapeInstance &operator[](short id) const { return m_elements[id]; }
    } m_instances;
public:
    virtual int getShapeKeys(unsigned *, int, unsigned, const GetShapeKeysConfig &) const;
};

// src: 0x14165a6e0 compound shape virtual method symbol
int hknpCompoundShape::getShapeKeys(unsigned *keys, int maxKeys, unsigned previousKey,
                                    const GetShapeKeysConfig &config) const {
    GetShapeKeysConfig child = config;
    int numKeys = 0;
    int i;
    if (previousKey == ~0u) {
        i = 0;
    } else {
        i = previousKey >> (hkUlong(32) - m_numShapeKeyBits);
        previousKey <<= m_numShapeKeyBits;
    }
    const int count = m_instances.getSize();
    for (; i < count; ++i, previousKey = ~0u) {
        hknpShapeInstanceId id(i);
        if (m_instances[id.m_value].m_padding[4])
            continue;
        const hknpShapeInstance &instance = m_instances[id.m_value];
        if (!(instance.m_transform.getColumn<0>().getInt16W() & 64))
            continue;
        if (config.m_mask && !static_cast<const hknpCompoundShapeKeyMask *>(config.m_mask)->isInstanceEnabled(id))
            continue;
        child.m_parentShapeKeyPath = config.m_parentShapeKeyPath;
        child.m_parentShapeKeyPath.append(i, m_numShapeKeyBits);
        child.m_mask = 0;
        numKeys += instance.m_shape->getShapeKeys(keys + numKeys, maxKeys - numKeys, previousKey, child);
        if (numKeys == maxKeys)
            return maxKeys;
    }
    return numKeys;
}
}   // namespace f4m_14165a6e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ae60
// hknpCompoundShape::checkConsistency   hknpcompoundshape.cpp:734
namespace f4m_14165ae70 {
// src: PC_PDB_2019 (hknpCompoundShape), 192 bytes
class hknpCompoundShape {
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x14165ae70
void hknpCompoundShape::checkConsistency() const
{
}
}   // namespace f4m_14165ae70

// @f4 0x14165ae70
// hknpCompoundShape::getClassType   hknpcompoundshape.cpp:136
namespace f4m_14165ae80 {
extern unsigned char hknpCompoundShapeClass[];

void* hknpCompoundShape_getClassType()
{
    return hknpCompoundShapeClass;
}
}   // namespace f4m_14165ae80

// @f4 0x14165b080
// hknpCompoundShape::hknpCompoundShape   hknpcompoundshape.cpp:98
namespace f4m_14165b090 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x10 - 0x08];
    unsigned short m_flags;
    unsigned char m_padding12_60[0x60 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompositeShape();
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 4;
}

struct hknpShapeSignals
{
    void* m_a;
    void* m_b;

    hknpShapeSignals()
        : m_a(nullptr)
        , m_b(nullptr)
    {
    }
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hknpCompoundShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding60_A8[0xa8 - 0x60];
    hknpShapeSignals m_mutationSignals;
};

// src: PC_PDB_2019 0x14165b090
hknpCompoundShape::hknpCompoundShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace f4m_14165b090

// @f4 0x14165b0d0
// hknpCompoundShape::selectLevelOfDetail   hknpcompoundshape.cpp:671
namespace f4m_14165b0e0 {
struct hkSimdFloat32
{
    __m128 m_real;
};

struct hknpSolverInfo
{
    char pad00[0x70];
    hkSimdFloat32 m_linearTimToDistance;
};

struct hknpShapeHeader
{
    char pad00[0x76];
    uint16_t m_value;
};

struct hknpCdBody
{
    const hknpShapeHeader* m_shape;
};

extern const hkSimdFloat32 DAT_143828570;

class hknpCompoundShape
{
public:
    virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
};

// src: PC_PDB_2019 0x14165b0e0
int hknpCompoundShape::selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const
{
    hkSimdFloat32 factor;
    factor.m_real = _mm_setzero_ps();

    hkSimdFloat32 threshold;
    threshold.m_real = _mm_load_ss((const float*)&(const float&)0.3f);
    threshold.m_real = _mm_shuffle_ps(threshold.m_real, threshold.m_real, 0);

    hkSimdFloat32 comparison;
    comparison.m_real = _mm_load_ss((const float*)&(const float&)0.3f);
    comparison.m_real = _mm_shuffle_ps(comparison.m_real, comparison.m_real, 0);

    factor.m_real = _mm_cvtsi32_ss(factor.m_real, (int)partner.m_shape->m_value);
    factor.m_real = _mm_shuffle_ps(factor.m_real, factor.m_real, 0);
    factor.m_real = _mm_mul_ps(factor.m_real, si.m_linearTimToDistance.m_real);
    factor.m_real = _mm_mul_ps(factor.m_real, threshold.m_real);

    if (previousLevelOfDetail == 1)
        comparison.m_real = _mm_mul_ps(comparison.m_real, DAT_143828570.m_real);

    return _mm_ucomilt_ss(comparison.m_real, factor.m_real) != 0;
}
}   // namespace f4m_14165b0e0

// @f4 0x14165b2a0
// hkAllocateStack<hkMassElement>   hkmemoryrouter.h:372
namespace f4m_14165b2b0 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    void* allocateStack(int numBytes)
    {
        int bytes = (numBytes + 127) & ~127;
        char* p = cur;
        char* next = p + bytes;
        if (bytes > slabSize || next > end)
            return allocateFromNewSlab(bytes);
        cur = next;
        return p;
    }

protected:
    void* allocateFromNewSlab(int size);

    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

struct hkMassElement
{
    char data[144];
};

template <typename T>
T* hkAllocateStack(int n, const char* what);

// src: PC_PDB_2019 0x14165b2b0
template <>
hkMassElement* hkAllocateStack<hkMassElement>(int n, const char* what)
{
    hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (hkMassElement*)a->allocateStack(n * (int)sizeof(hkMassElement));
}
}   // namespace f4m_14165b2b0

// @f4 0x14165b2f0
// hkDeallocateStack<hkMassElement>   hkmemoryrouter.h:385
namespace f4m_14165b300 {
struct hkLifoAllocator_14165b300;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14165b300* self, void* p, int numBytes);

struct hkLifoAllocator_14165b300 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        hkLifoAllocator_slowBlockFree(this, p, rounded);
    }
};

struct hkLifoAllocator_14165b300;
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14165b300* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned

struct hkbGeneratorOutput_14165b300 { char d[144]; };

// src: PC_PDB_2019 0x14165b300
void hkDeallocateStack_f(hkbGeneratorOutput_14165b300* ptr, int n) {
    int bytes = (n * 144 + 127) & ~127;
    hkLifoAllocator_14165b300* stack = (hkLifoAllocator_14165b300*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_14165b300

// @f4 0x14165b520
// hknpShapeInstance::hknpShapeInstance
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14165b530 {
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
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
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

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
class hknpShape : public hkReferencedObject {
};

// A shape placed with a transform and a scale.  src: PC_PDB_2019 (class name, field names and types of 0x14165b530)
class hknpShapeInstance {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x14165b530
    hknpShapeInstance(const hknpShapeInstance& other);

    hkTransformf m_transform;             // +00
    hkVector4f m_scale;                   // +40
    hkRefPtr<const hknpShape> m_shape;    // +50
    unsigned short m_shapeTag;            // +58
    unsigned short m_destructionTag;      // +5A
    unsigned char m_padding[30];          // +5C
};

// src: PC_PDB_2019 0x14165b530
hknpShapeInstance::hknpShapeInstance(const hknpShapeInstance& other) :
    m_transform(other.m_transform), m_scale(other.m_scale), m_shape(other.m_shape), m_shapeTag(other.m_shapeTag),
    m_destructionTag(other.m_destructionTag)
{
    memcpy(m_padding, other.m_padding, sizeof(m_padding));
}
}   // namespace f4m_14165b530
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165b5d0
// hknpShapeSignals::hknpShapeSignals
namespace f4m_14165b5e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hknpShapeSignals_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_14165b5e0

// @f4 0x14165b5e0
// hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>::~hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14165b5f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14165b5f0)

struct hkMemoryAllocator_14165b5f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14165b5f0 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14165b5f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14165b5f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14165b5f0<Elem_14165b5f0>;
}   // namespace f4m_14165b5f0

// @f4 0x14165b650
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::~hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8   hkfreelistarray.inl:24
namespace f4m_14165b660 {
struct HkAllocator_14165b660
{
    void** m_vtbl;
};

extern HkAllocator_14165b660 hkContainerHeapAllocator_s_alloc;

struct hkReferencedObject_14165b660
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void Release();
    uint32_t m_memSizeAndRefCount;
};

struct hkFreeListArray_14165b660
{
    uint8_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    int m_firstFree;
};

static inline void HkRemoveReference_14165b660(hkReferencedObject_14165b660* object)
{
    if (((object->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&object->m_memSizeAndRefCount;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            uint32_t oldBits = (uint32_t)oldValue;
            uint32_t newBits = (oldBits & 0xffff0000) | (((oldBits - 1) & 0xffff));
            newValue = (long)newBits;
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            object->Release();
        }
    }
}

// src: PC_PDB_2019 0x14165b660
void hkFreeListArray_dtor(hkFreeListArray_14165b660* array)
{
    int index = 0;
    if (array->m_size > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint8_t* element = array->m_data + offset;
            if (element[0x60] == 0)
            {
                hkReferencedObject_14165b660* object = *(hkReferencedObject_14165b660**)(element + 0x50);
                if (object != 0)
                {
                    HkRemoveReference_14165b660(object);
                }
                *(void**)(element + 0x50) = 0;
            }
            ++index;
            offset += 0x80;
        } while (index < array->m_size);
    }
    array->m_size = 0;
    uint32_t& capacity = array->m_capacityAndFlags;
    if ((int)capacity >= 0)
    {
        uint32_t byteCount = (capacity & 0x3fffffffu) * 128u;
        void** vtbl = hkContainerHeapAllocator_s_alloc.m_vtbl;
        ((void (__fastcall*)(HkAllocator_14165b660*, void*, uint32_t))vtbl[4])(
            &hkContainerHeapAllocator_s_alloc, array->m_data, byteCount);
    }
    (&array->m_capacityAndFlags)[0] = 0x80000000;
    array->m_data = 0;
}
}   // namespace f4m_14165b660

// @f4 0x14165b830
// hknpShapeSignals::~hknpShapeSignals
namespace f4m_14165b840 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkSignal_destroy(void*);

void hknpShapeSignals_dtor(Object* apArg1)
{
    hkSignal_destroy(&apArg1->m8);
    hkSignal_destroy(apArg1);
}
}   // namespace f4m_14165b840

// @f4 0x14165b860
// hknpCompoundShape::operator delete   hknpcompoundshape.h:75
namespace f4m_14165b870 {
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

void hknpCompoundShape_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14165b870

// @f4 0x14165b8d0
// hknpCompoundShape::`scalar deleting destructor'
namespace f4m_14165b8e0 {
// src: PC_PDB_2019 0x14165b8e0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

struct hknpShapeInstance;
struct hkAabb { float m_min[4]; float m_max[4]; };
struct hknpShapeSignals { void* m_slots[3]; };

// src: PC_PDB_2019 (hknpCompoundShape: hknpCompositeShape plus the instance array, bounds,
// a mutability flag and the mutation signals; 192 bytes)
class hknpCompoundShape;

// Releases a shape the way the deleting destructor does: tear the object down, then give its
// memory back to the heap allocator of the threading router.
void* hknpCompoundShape_scalar_deleting_destructor(hknpCompoundShape* self, unsigned int flags);

class hknpCompoundShape
{
    friend void* hknpCompoundShape_scalar_deleting_destructor(hknpCompoundShape* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a

protected:
    virtual ~hknpCompoundShape();

    char m_baseTail[0x54];
    hknpShapeInstance* m_instances[4];   // +0x60
    hkAabb m_aabb;                       // +0x80
    bool m_isMutable;                    // +0xa0
    char m_mutablePad[7];
    hknpShapeSignals m_mutationSignals;  // +0xa8
};

void* hknpCompoundShape_scalar_deleting_destructor(hknpCompoundShape* self, unsigned int flags)
{
    self->hknpCompoundShape::~hknpCompoundShape();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hknpCompoundShape);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace f4m_14165b8e0

// @f4 0x14165b930
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::_clear   hkfreelistarray.inl:71
namespace f4m_14165b940 {
// src: PC_PDB_2019 0x14165b940
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct ShapeEntry
{
	char m_pad0[0x50];
	hkReferencedObject* m_pShape;
	char m_pad1[8];
	bool m_bOwnedShape;
	char m_pad2[0x1f];
};

class ShapeList_14165b940
{
public:
	ShapeEntry* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clear();
};

// src: PC_PDB_2019 0x14165b940
void ShapeList_14165b940::_clear()
{
	for (int i = 0; i < m_size; ++i)
	{
		ShapeEntry& entry = m_data[i];
		if (!entry.m_bOwnedShape)
		{
			if (entry.m_pShape != 0)
				entry.m_pShape->removeReference();
			entry.m_pShape = 0;
		}
	}
	m_size = 0;
}
}   // namespace f4m_14165b940

// @f4 0x14165b9f0
// hkArrayBase<hkFreeListArrayElement<hknpShapeInstance> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14165ba00 {
// src: PC_PDB_2019 0x0x14165ba00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_14165ba00
{
	char m_pad[128];
};

template <typename T>
class hkArrayBase_14165ba00
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_14165ba00<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14165ba00<Elem_14165ba00>;
}   // namespace f4m_14165ba00

// @f4 0x14165ba50
// hkSignal1<unsigned char>::_fire   hksignalslots.hxx:124
namespace f4m_14165ba60 {
class hkSlot {
public:
    enum { FLAGS_MASK = 3 };
    virtual ~hkSlot();
    virtual void v1();
    bool hasFlags() const { return (*reinterpret_cast<const uint8_t*>(&m_next) & FLAGS_MASK) != 0; }
    uintptr_t m_next;   // 08: next slot | flags
};

template <typename P0>
class hkSlot1 : public hkSlot {
public:
    virtual void call(P0 p0) = 0;   // 10 (vslot 2)
};

class hkSignal {
public:
    enum { FIRING = 1, DIRTY = 2, FLAGS_MASK = 3 };
    uintptr_t m_slots;   // slot list | flags
};

template <typename P0>
class hkSignal1 : public hkSignal {
public:
    void _fire(P0 p0);
};

// src: PC_PDB_2019 0x14165ba60
template <>
void hkSignal1<unsigned char>::_fire(unsigned char p0) {
    m_slots &= ~static_cast<uintptr_t>(DIRTY);
    m_slots |= FIRING;
    uintptr_t* prevLink = &m_slots;
    hkSlot1<unsigned char>* slot = reinterpret_cast<hkSlot1<unsigned char>*>(m_slots & ~static_cast<uintptr_t>(FLAGS_MASK));
    while (slot) {
        hkSlot1<unsigned char>* next = reinterpret_cast<hkSlot1<unsigned char>*>(slot->m_next & ~static_cast<uintptr_t>(hkSlot::FLAGS_MASK));
        if (slot->hasFlags()) {
            delete slot;
            *prevLink = (*prevLink & FLAGS_MASK) | reinterpret_cast<uintptr_t>(next);
        } else {
            slot->call(p0);
            if (slot->hasFlags()) {
                delete slot;
                *prevLink = (*prevLink & FLAGS_MASK) | reinterpret_cast<uintptr_t>(next);
            } else {
                prevLink = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~static_cast<uintptr_t>(FLAGS_MASK);
}
}   // namespace f4m_14165ba60

// @f4 0x14165bb20
// hkSignal0::_fire   hksignalslots.hxx:124
namespace f4m_14165bb30 {
struct ListNode_14165bb30;

struct ListNodeVtbl_14165bb30 {
    void* (*unk00)(ListNode_14165bb30* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_14165bb30* self);
};

struct ListNode_14165bb30 {
    ListNodeVtbl_14165bb30* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal0_fire(uint64_t* head)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_14165bb30* node = (ListNode_14165bb30*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_14165bb30*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_14165bb30

// @f4 0x14165bbf0
// hkArrayBase<hkFreeListArrayElement<hknpShapeInstance> >::_reserveExactly   hkarray.inl:65
namespace f4m_14165bc00 {
struct HashSlot_14165bc00
{
    uint32_t value;
};

struct HashTable_14165bc00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14165bc00* slot, void* key, HashTable_14165bc00* table, int capacity, int mode);

HashSlot_14165bc00* hkArrayBase_reserveExactly(HashTable_14165bc00* table, HashSlot_14165bc00* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14165bc00

// @f4 0x14165bc40
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::allocate   hkfreelistarray.inl:121
namespace f4m_14165bc50 {
struct Node_14165bc50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    int32_t nextFree;          
};

struct Pool_14165bc50
{
    Node_14165bc50* nodes;     
    uint64_t unk08;
    int32_t freeHead;          
};

void hkFreeListArray_grow(Pool_14165bc50* pool, int32_t size);
void hknpShapeInstance_ctor(Node_14165bc50* node, void* arg);

uint16_t* hkFreeListArray_allocate(Pool_14165bc50* pool, uint16_t* outIndex, void* arg)
{
    if (pool->freeHead < 0)
        hkFreeListArray_grow(pool, 8);

    int32_t index = pool->freeHead;
    Node_14165bc50* node = (Node_14165bc50*)((char*)pool->nodes + ((int64_t)(int16_t)index << 7));
    pool->freeHead = node->nextFree;
    hknpShapeInstance_ctor(node, arg);
    *outIndex = (uint16_t)index;
    return outIndex;
}
}   // namespace f4m_14165bc50

// @f4 0x14165bcb0
// hkGeometry::appendGeometry   hkgeometry.inl:19
namespace f4m_14165bcc0 {
struct hkGeometry
{
    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);
    hkResult appendGeometry(const hkGeometry& geometry, const hkTransformf& transform);
};
// src: PC_PDB_2019 0x14165bcc0
hkResult hkGeometry::appendGeometry(const hkGeometry& geometry, const hkTransformf& transform)
{
    hkMatrix4f transformMatrix;
    transformMatrix.set(transform);
    return appendGeometry(geometry, &transformMatrix);
}
}   // namespace f4m_14165bcc0

// @f4 0x14165bd60
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::clear   hkfreelistarray.inl:41
namespace f4m_14165bd70 {
// src: PC_PDB_2019 0x14165bd70
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct ShapeEntry
{
	char m_pad0[0x50];
	hkReferencedObject* m_pShape;
	char m_pad1[8];
	bool m_bOwnedShape;
	char m_pad2[0x1f];
};

class ShapeList_14165bd70
{
public:
	ShapeEntry* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14165bd70
void ShapeList_14165bd70::clear()
{
	for (int i = 0; i < m_size; ++i)
	{
		ShapeEntry& entry = m_data[i];
		if (!entry.m_bOwnedShape)
		{
			if (entry.m_pShape != 0)
				entry.m_pShape->removeReference();
			entry.m_pShape = 0;
		}
	}
	m_size = 0;
}
}   // namespace f4m_14165bd70

// @f4 0x14165be20
// hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14165be30 {
// src: PC_PDB_2019 0x140060630 (twin 0x14165be30)

struct hkMemoryAllocator_14165be30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14165be30 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14165be30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14165be30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14165be30<Elem_14165be30>;
}   // namespace f4m_14165be30

// @f4 0x14165be80
// hknpScaledConvexShapeBase::createInPlace   hknpscaledconvexshape.inl:62
namespace f4m_14165be90 {
struct Object_14165be90 {
    uint8_t unk00[8];              
    uint32_t unk08;                
};

Object_14165be90* hknpScaledConvexShapeBase_ctor(void* first, void* second, void* third, uint32_t fourth);

Object_14165be90* hknpScaledConvexShapeBase_createInPlace(void* arg1, void* arg2, uint32_t arg3, void* arg4)
{
    Object_14165be90* obj;
    if (arg4 != 0)
        obj = hknpScaledConvexShapeBase_ctor(arg4, arg1, arg2, arg3);
    else
        obj = 0;

    uint32_t oldValue;
    do {
        oldValue = obj->unk08;
    } while (_InterlockedCompareExchange((long*)&obj->unk08, (uint16_t)oldValue, oldValue) != oldValue);

    return obj;
}
}   // namespace f4m_14165be90

// @f4 0x14165bf10
// hkSignal1<unsigned char>::fire   hksignalslots.hxx:120
namespace f4m_14165bf20 {
struct SignalSlot_14165bf20 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_14165bf20() {}
    virtual void pad1() = 0;
    virtual void Call(bool arg) = 0;
};

struct Signal_14165bf20 {
    uintptr_t slots;

    void Fire(bool arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x14165bf20
void Signal_14165bf20::Fire(bool arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_14165bf20* cur = reinterpret_cast<SignalSlot_14165bf20*>(slots & ~3ull);
    while (cur) {
        SignalSlot_14165bf20* next = reinterpret_cast<SignalSlot_14165bf20*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_14165bf20

// @f4 0x14165bfe0
// hkSignal0::fire   hksignalslots.hxx:120
namespace f4m_14165bff0 {
struct ListNode_14165bff0;

struct ListNodeVtbl_14165bff0 {
    void* (*unk00)(ListNode_14165bff0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_14165bff0* self);
};

struct ListNode_14165bff0 {
    ListNodeVtbl_14165bff0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal0_fire_2(uint64_t* head)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_14165bff0* node = (ListNode_14165bff0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_14165bff0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_14165bff0

// @f4 0x14165c230
// hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_14165c240 {
struct HashSlot_14165bc00;
struct HashTable_14165bc00;

struct SourceStruct_14165c240
{
    uint64_t unk00;      
    uint32_t unk08;      
    int field;           
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14165bc00*,void*,HashTable_14165bc00*,int,int);

uint32_t* hkArray_reserveExactly(SourceStruct_14165c240* src, uint32_t* out, int value)
{
    if ((src->field & 0x3fffffff) < value)
        hkArrayUtil_reserve((HashSlot_14165bc00*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_14165bc00*)src, value, 0x80);
    else
        *out = 0;
    return out;
}
}   // namespace f4m_14165c240

// @f4 0x14165c350
// hknpShapeInstance::setEmpty   hknpshapeinstance.inl:114
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14165c360 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setEmpty@hknpShapeInstance@@SAXAEAU1@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Compound/hknpCompoundShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
struct hknpCollisionDispatchType;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstance
{
	static void setEmpty(hknpShapeInstance & shapeInstance, unsigned int next);
	hkTransformf m_transform;
	hkVector4f m_scale;
	hkRefPtr<hknpShape const > m_shape;
	unsigned short m_shapeTag;
	unsigned short m_destructionTag;
	unsigned char m_padding[30];
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
extern "C" int hkString_memSet(void const * buf1, void const * buf2, int n);
extern __declspec(align(16)) const hkVector4f DAT_143828620;
extern __declspec(align(16)) const hkVector4f DAT_143828630;
extern __declspec(align(16)) const hkVector4f DAT_143828640;
extern __declspec(align(16)) const hkVector4f DAT_143828650;
extern __declspec(align(16)) const hkVector4f DAT_143828480;

void hknpShapeInstance::setEmpty(hknpShapeInstance& shapeInstance, unsigned int next)
{
    hknpShapeInstance* p = &shapeInstance;
    if (p)
    {
        _mm_storeu_ps((float*)p, DAT_143828620.m_quad);
        _mm_storeu_ps((float*)p + 4, DAT_143828630.m_quad);
        _mm_storeu_ps((float*)p + 8, DAT_143828640.m_quad);
        _mm_storeu_ps((float*)p + 12, DAT_143828650.m_quad);
        _mm_storeu_ps((float*)p + 16, DAT_143828480.m_quad);
        *(void**)&p->m_shape = 0;
        p->m_shapeTag = 0xffff;
        p->m_destructionTag = 0xffff;
        ((hkVector4f*)p)->m_quad.m128_u32[3] = 0x3f000040;
        hkString_memSet(p->m_padding, 0, 30);
    }
    p->m_padding[4] = 0xff;
    *(unsigned int*)p->m_padding = next;
}
}   // namespace f4m_14165c360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
