#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include <atomic>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141e1abf0
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141e1ac00 {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141e1ac00

// @f4 0x141e1ad20
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141e1ad30 {
struct VectorConstant_141e1ad30
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant_141e1ad30 hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant_141e1ad30 hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant_141e1ad30 hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant_141e1ad30 hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant_141e1ad30 hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant_141e1ad30 hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant_141e1ad30 hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant_141e1ad30 hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant_141e1ad30 hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant_141e1ad30 hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant_141e1ad30 hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant_141e1ad30 hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant_141e1ad30 hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos(float angle)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141e1ad30

// @f4 0x141e1b0c0
// bhkCharacterPointCollector::addHit   bhkcharacterpointcollector.cpp:69
namespace f4m_141e1b0d0 {
void bhkCharacterPointCollector_addHit(void*, void*, unsigned char);

void bhkCharacterPointCollector_addHit_2(void* apArg1, void* apArg2)
{
    bhkCharacterPointCollector_addHit(apArg1, apArg2, 1);
}
}   // namespace f4m_141e1b0d0

// @f4 0x141e1b8f0
// bhkCharacterPointCollector::reset   bhkcharacterpointcollector.cpp:51
namespace f4m_141e1b900 {
extern "C" __m128 DAT_143828670;

struct Cls_141e1b900 {
    uint8_t unk00[0x10];
    __m128 field_10;
    uint8_t unk20[8];
    uint32_t field_28;
};

extern "C" void bhkCharacterPointCollector_reset(Cls_141e1b900* self)
{
    __m128 v = DAT_143828670;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->field_10 = v;
    self->field_28 = 0;
}
}   // namespace f4m_141e1b900

// @f4 0x141e1bad0
// bhkCharacterPointCollector::GatherCollisionObjects   bhkcharacterpointcollector.cpp:333
namespace f4m_141e1bae0 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x408.  src: reasoned name
struct Owner {
    char unknown000[0x408];
    Member member;

    void bhkCharacterPointCollector_GatherCollisionObjects(Arg* arg);
};

void BSTArray_ForEach(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::bhkCharacterPointCollector_GatherCollisionObjects(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach(&member, &copy);
}
}   // namespace f4m_141e1bae0

// @f4 0x141e1bb00
// bhkCharacterPointCollector::ClearCollisionData   bhkcharacterpointcollector.cpp:346
namespace f4m_141e1bb10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x408];
    unsigned char m408; // +0x408
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object2*);

void bhkCharacterPointCollector_ClearCollisionData(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m408;
    Object4* value8 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value7 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m70;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(sub);
        sub->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_141e1bb10

// @f4 0x141e1be30
// bhkCharacterPointCollector::CollisionHandlerFunc::operator()   bhkcharacterpointcollector.cpp:247
namespace f4m_141e1be40 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1  // src: reasoned from the collision visitor's return value
};
}

template <class T>
class NiPointer  // src: PC_PDB_2019 0x141e1be40
{
public:
    T* object;  // src: reasoned intrusive pointer storage
};

struct __declspec(align(16)) hknpCollisionResult  // src: PC_PDB_2019 0x141e1be40
{
    std::aligned_storage<0x60, 16>::type resultData;
};

class CFilter  // src: PC_PDB_2019 0x141d80640
{
public:
    unsigned int collisionLayerAndFlags;  // src: reasoned from the layer mask
};

class bhkNPCollisionObject  // src: PC_PDB_2019 0x141d80640
{
public:
    CFilter GetCollisionFilterInfo() const;  // src: PC_PDB_2019 0x141d80640
};

class bhkTrapListener  // src: PC_PDB_2019 0x141d6e910
{
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& point);    // src: derived callbacks at 0x1406412a0
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& point);  // src: derived callbacks at 0x140641380
};

class bhkWorld  // src: PC_PDB_2019 0x141d6e910
{
public:
    std::aligned_storage<0x160, 16>::type worldData;
    bhkTrapListener* trapListener;  // src: reasoned from the contact callbacks
};

class hknpBSWorld  // src: PC_PDB_2019 0x141d83d90
{
public:
    std::aligned_storage<0x6d0, 16>::type physicsWorldData;
    bhkWorld* world;  // src: reasoned back pointer to the owning world
};

hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* collisionObject);

class bhkCharacterPointCollector  // src: PC_PDB_2019 0x141e1be40
{
public:
    enum bhkCollisionObjectState
    {
        kContactAdded,
        kContactRemoved
    };  // src: reasoned from the contact callbacks

    struct CollisionData
    {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiPointer<bhkNPCollisionObject> spColObj;
    };

    struct CollisionHandlerFunc
    {
        BSContainer::ForEachResult operator()(CollisionData& arData);
    };
};

// Q14: Keep each address comparison local to the lookup that needs it.
template <class T>
inline bool HasAddress(T* pointer)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
    const uintptr_t nullAddress = 0;
    return memcmp(&address, &nullAddress, sizeof(address)) != 0;
}

// src: PC_PDB_2019 0x141e1be40
BSContainer::ForEachResult bhkCharacterPointCollector::CollisionHandlerFunc::operator()(CollisionData& arData)
{
    hknpBSWorld* physicsWorld = bhkNPCollisionObject_GetWorld(arData.spColObj.object);
    bhkWorld* missingWorld;
    // Q14: Share the null representation between the world and listener lookups.
    memset(&missingWorld, 0, sizeof(missingWorld));
    bhkTrapListener* listener = reinterpret_cast<bhkTrapListener*>(missingWorld);
    bhkWorld* world = physicsWorld ? physicsWorld->world : missingWorld;

    if (HasAddress(world)) {
        const CFilter filter = arData.spColObj.object->GetCollisionFilterInfo();
        const unsigned int layer = filter.collisionLayerAndFlags & 0x7f;
        // src: modding community collision layer names
        const unsigned int trapLayer = 14;
        const unsigned int cloudTrapLayer = 16;
        if (layer == trapLayer || layer == cloudTrapLayer) {
            listener = world->trapListener;
        }

        if (HasAddress(listener)) {
            if (arData.eColState == kContactAdded) {
                listener->contactPointAddedCallback(arData.Point);
            } else if (arData.eColState == kContactRemoved) {
                listener->contactPointRemovedCallback(arData.Point);
            }
        }
    } else if (HasAddress(physicsWorld)) {
        arData.eColState = kContactRemoved;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141e1be40

// @f4 0x141e1bfa0
// <lambda_3bb9f513901ec27d12d1835b6abb285a>::operator()   bhkcharacterpointcollector.cpp:335
namespace f4m_141e1bfb0 {
extern unsigned char DAT_142c4a948[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int lambda_3bb9f513_op_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr = *(__int64*)obj;
    unsigned int value = *(int*)((char*)ptr + 8);
    __int64 value2 = (__int64)&locals;
    __int64 value3 = ptr + 16;
    locals.first = (__int64)DAT_142c4a948;
    locals.second = ptr;
    unsigned int value4 = BSTArrayBase_AddUninitialized(value3, value2, value, 8);
    if (value4 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value4 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)((char*)obj2 + 0x70);
            ptr3 = *(__int64*)((char*)obj2 + 0x70);
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)((char*)ptr3 + 8));
            }
            *(__int64*)ptr2 = ptr3;
        }
    }
    return 1;
}
}   // namespace f4m_141e1bfb0

// @f4 0x141e1c180
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharacterPointCollector::CollisionData const &>   bstarray.inl:1352
namespace f4m_141e1c190 {
typedef __m128 Vector4;

enum bhkCollisionObjectState : uint32_t
{
    kCollisionStateNone = 0
};

struct hknpCollisionResult
{
    Vector4 Position;
    Vector4 Normal;
    uint32_t uiField20;
    uint64_t uiKey0;
    uint64_t uiKey1;
    uint64_t uiKey2;
    uint64_t uiKey3;
    uint64_t uiKey4;
    uint64_t uiKey5;
    uint32_t uiField58;
    uint32_t uiField5c;
};

struct bhkNPCollisionObject
{
    void* vtable;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    bhkNPCollisionObject* m_pObject;
};

struct CollisionData
{
    uint32_t eColState;
    hknpCollisionResult Point;
    NiPointer spColObj;
};

void BSTArray_ConstructItems(BSTArrayHeapAllocator* array, unsigned int aiStartIndex,
                   unsigned int aiCount, const CollisionData& aP0)
{
    bhkCollisionObjectState* state =
        (bhkCollisionObjectState*)((char*)array->data + (size_t)aiStartIndex * sizeof(CollisionData));
    if (aiCount != 0)
    {
        bhkCollisionObjectState* fields = state + 12;
        for (__int64 i = aiCount; i != 0; --i)
        {
            if (state != nullptr)
            {
                *state = (bhkCollisionObjectState)aP0.eColState;
                *(Vector4*)(fields - 8) = aP0.Point.Position;
                *(Vector4*)(fields - 4) = aP0.Point.Normal;
                *(uint32_t*)(fields + 0) = aP0.Point.uiField20;
                *(uint64_t*)(fields + 2) = aP0.Point.uiKey0;
                *(uint64_t*)(fields + 4) = aP0.Point.uiKey1;
                *(uint64_t*)(fields + 6) = aP0.Point.uiKey2;
                *(uint64_t*)(fields + 8) = aP0.Point.uiKey3;
                *(uint64_t*)(fields + 10) = aP0.Point.uiKey4;
                *(uint64_t*)(fields + 12) = aP0.Point.uiKey5;
                *(uint32_t*)(fields + 14) = aP0.Point.uiField58;
                *(uint32_t*)(fields + 15) = aP0.Point.uiField5c;
                *(bhkNPCollisionObject**)(fields + 16) = aP0.spColObj.m_pObject;
                bhkNPCollisionObject* object = aP0.spColObj.m_pObject;
                if (object != nullptr)
                    _InterlockedIncrement(&object->m_uiRefCount);
                *(bhkNPCollisionObject**)(fields + 16) = object;
            }
            state += 32;
            fields += 32;
        }
    }
}
}   // namespace f4m_141e1c190

// @f4 0x141e1c230
// Find<bhkCharacterPointCollector::CollisionData,bhkCharacterPointCollector::FindBodyIdCollisionFunc,BSTAlignedHeapArrayAllocator<16>::Allocator,hknpBodyId>   bstarrayalg.h:197
namespace f4m_141e1c240 {
struct Entry_141e1c240 {
    char unused0[0x50];
    uint32_t id;
    char unused54[0x2C];
};

struct Array_141e1c240 {
    Entry_141e1c240* data;
    void* unused8;
    uint32_t count;
};

// Returns the index of the first entry from `start` on whose id (+0x50) is the key, or -1.
int Find_f(const Array_141e1c240* array, const uint32_t* key, uint32_t start)
{
    int found = -1;
    for (uint32_t i = start; i < array->count && found == -1; ++i) {
        if (array->data[i].id == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_141e1c240

// @f4 0x141e1c280
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ForEach<bhkCharacterPointCollector::CollisionHandlerFunc>   bstarray.h:676
namespace f4m_141e1c290 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

namespace bhkCharacterPointCollector
{
    struct CollisionData
    {
        uint8_t unknown000[0x80];
    };

    class CollisionHandlerFunc
    {
    public:
        BSContainer::ForEachResult operator()(CollisionData& data);
    };
}

class BSTArray
{
public:
    BSContainer::ForEachResult BSTArray_ForEach_2(bhkCharacterPointCollector::CollisionHandlerFunc& functor);

    bhkCharacterPointCollector::CollisionData* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::BSTArray_ForEach_2(bhkCharacterPointCollector::CollisionHandlerFunc& functor)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    bhkCharacterPointCollector::CollisionData* begin = count == 0 ? 0 : data;
    bhkCharacterPointCollector::CollisionData* end = count == 0 ? 0 : data + count;
    for (bhkCharacterPointCollector::CollisionData* element = begin; element != end; ++element)
    {
        result = functor(*element);
        if (result != BSContainer::ForEachResult_Continue)
            break;
    }
    return result;
}
}   // namespace f4m_141e1c290

// @f4 0x141e1c2f0
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::ForEach<<lambda_3bb9f513901ec27d12d1835b6abb285a> >   bstarray.h:712
namespace f4m_141e1c300 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141e1c300Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted collision object.  src: PC_PDB_2019 bhkNPCollisionObject (NiRefObject count at 0x08)
class bhkNPCollisionObject {
public:
    virtual ~bhkNPCollisionObject();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer<bhkNPCollisionObject>
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        T* object = other.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }

    T* m_pObject;
};

// One body of a collision result.  src: PC_PDB_2019 hknpCollisionResult::BodyInfo
struct Unknown141e1c300BodyInfo {
    uint32_t m_bodyId;
    uint16_t m_shapeMaterialId;
    uint32_t m_shapeKey;
    uint32_t m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
};

// A collision query result.  src: PC_PDB_2019 hknpCollisionResult
struct Unknown141e1c300CollisionResult {
    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    Unknown141e1c300BodyInfo m_queryBodyInfo;
    Unknown141e1c300BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    uint32_t m_hitResult;
};

// One collected collision.  src: PC_PDB_2019 bhkCharacterPointCollector::CollisionData
struct Unknown141e1c300CollisionData {
    uint32_t eColState;
    Unknown141e1c300CollisionResult Point;
    NiPointer<bhkNPCollisionObject> spColObj;
};

// A BSTArray<NiPointer<bhkNPCollisionObject> > on the heap allocator.
class Unknown141e1c300ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef NiPointer<bhkNPCollisionObject> Item;

    void Add(const Item& item)
    {
        Unknown141e1c300Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Item));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Item*>(data) + index) Item(item);
        }
    }
};

// The lambda: collects the collision object of every collision.
struct Unknown141e1c300Lambda {
    Unknown141e1c300ObjectArray& rObjects;

    BSContainer::ForEachResult operator()(const Unknown141e1c300CollisionData& data) const
    {
        rObjects.Add(data.spColObj);
        return BSContainer::kContinue;
    }
};

// A position in the array.
template <class T>
class Unknown141e1c300Iterator {
public:
    explicit Unknown141e1c300Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown141e1c300Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141e1c300Iterator& other) const { return item != other.item; }

    T* item;
};

// The 16-byte aligned heap block of a BSTArray.  src: PC_PDB_2019 BSTAlignedHeapArrayAllocator<16>::Allocator
class Unknown141e1c300Allocator {
public:
    void* data;
    uint32_t capacity;
};

// A BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>.
class Unknown141e1c300Array : public Unknown141e1c300Allocator, public BSTArrayBase {
public:
    typedef Unknown141e1c300CollisionData Item;

    Unknown141e1c300Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = static_cast<const Item*>(data);
        }
        return Unknown141e1c300Iterator<const Item>(first);
    }
    Unknown141e1c300Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Item*>(data) + size;
        }
        return Unknown141e1c300Iterator<const Item>(last);
    }

    // Calls the lambda on every item until it asks to stop.
    // src: PC_PDB_2019 0x141e1c300 (BSTArray<bhkCharacterPointCollector::CollisionData>::ForEach<lambda>)
    BSContainer::ForEachResult BSTArray_ForEach(const Unknown141e1c300Lambda& functor) const;
};

BSContainer::ForEachResult Unknown141e1c300Array::BSTArray_ForEach(const Unknown141e1c300Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const Item& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_141e1c300

// @f4 0x141e1c430
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141e1c440 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141e1c440

// @f4 0x141e1c570
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:155
namespace f4m_141e1c580 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object*);
void BSTAlignedHeapArrayAllocatorBase_dtor(Object*);

void BSTArray_dtor(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value6 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m70;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace f4m_141e1c580

// @f4 0x141e1c6b0
// bhkCharacterPointCollector::CollisionData::`scalar deleting destructor'
namespace f4m_141e1c6c0 {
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
	char pad00[0x70];
	NiRefObject* p70;
};


Object* bhkCharacterPointCollector_CollisionData_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p70 = apThis->p70)
	{
		if (_InterlockedDecrement(&p70->m_uiRefCount) == 0)
			p70->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141e1c6c0

// @f4 0x141e1c720
// bhkCharacterPointCollector::`scalar deleting destructor'
namespace f4m_141e1c730 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void bhkCharacterPointCollector_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* bhkCharacterPointCollector_scalar_deleting_destructor(void* p, uint32_t flags) {
    bhkCharacterPointCollector_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x3f0);
    }
    return p;
}
}   // namespace f4m_141e1c730

// @f4 0x141e1c770
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_141e1c780 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);
extern const void* const DAT_142c6b140[];

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertAlignedArrayValueOfSize80(uint8_t* fields, const void* value) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_141e1c780

// @f4 0x141e1c7e0
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141e1c7f0 {
extern const void* const DAT_142c6b140[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize80(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {DAT_142c6b140, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x80);
}
}   // namespace f4m_141e1c7f0

// @f4 0x141e1c820
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear   bstarray.inl:1188
namespace f4m_141e1c830 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class bhkCharacterPointCollector
{
public:
    // An element of the array; its fields are not identified yet.
    struct CollisionData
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
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        NiPointer<NiRefObject> unk70;
        uint64_t unk78;
    };
};

// The block of a BSTArray with aligned elements.  src: PC_PDB_2019 (class name)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator : public BSTAlignedHeapArrayAllocatorBase
    {
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141e1c830
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<bhkCharacterPointCollector::CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
}   // namespace f4m_141e1c830

// @f4 0x141e1c8a0
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems   bstarray.inl:1452
namespace f4m_141e1c8b0 {
struct RefObj_141e1c8b0 {
    virtual ~RefObj_141e1c8b0();
    virtual void DeleteThis();
    long refCount;
};

struct Elem_141e1c8b0 {
    uint64_t head[14];
    RefObj_141e1c8b0* ptr;
    uint64_t tail;
    ~Elem_141e1c8b0() {
        RefObj_141e1c8b0* o = ptr;
        if (o && _InterlockedDecrement(&o->refCount) == 0) {
            o->DeleteThis();
        }
    }
};

struct Arr_141e1c8b0 {
    Elem_141e1c8b0* data;
    uint32_t cap;
    uint32_t extra;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x141e1c8b0
void Arr_141e1c8b0::DestructItems(uint32_t idx, uint32_t count) {
    Elem_141e1c8b0* p = &data[idx];
    for (uint32_t i = 0; i < count; ++i) {
        p->~Elem_141e1c8b0();
        ++p;
    }
}
}   // namespace f4m_141e1c8b0

// @f4 0x141e1c900
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::MoveItems   bstarray.inl:1478
namespace f4m_141e1c910 {
// A 128-byte element.
struct Item141e1c910 {
    char bytes[0x80];
};

// A BSTArray of 128-byte items: the heap block, then the element count.
struct ItemArray141e1c910 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void BSTArray_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// BSTArray<T>::MoveItems for 128-byte items: move `count` items from `srcIndex` to `destIndex`.
void ItemArray141e1c910::BSTArray_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    base.MoveItems(allocator.data, destIndex, srcIndex, count, sizeof(Item141e1c910));
}
}   // namespace f4m_141e1c910

// @f4 0x141e1c930
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::Remove   bstarray.inl:1040
namespace f4m_141e1c940 {
// The base of intrusively reference-counted scene objects.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    // Whether a reference count has run out.
    static bool IsZero(const long& count) { return count == 0; }

    volatile long refCount;
};

// A counted reference to a scene object.  src: modding community
template <class Type>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    Type* object;
};

// A 0x80-byte element that holds a counted reference at 0x70.
struct Element {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    NiPointer<NiRefObject> object;
    uint64_t unk78;
};

// An array of such elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    Element* Elements() { return static_cast<Element*>(data); }

    // Destroys `count` elements starting at index `start`.
    void DestroyItems(uint32_t start, uint32_t count)
    {
        Element* items = Elements() + start;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Element();
        }
    }

    void BSTArray_Remove(uint32_t index, uint32_t count);
};

// Removes `count` elements starting at `index`: destroys them and closes the gap. Removing every element just
// empties the array.
void ElementArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            DestroyItems(0, size);
            size = 0;
        }
    } else {
        DestroyItems(index, count);
        MoveItems(data, index, index + count, size - index - count, sizeof(Element));
        size -= count;
    }
}
}   // namespace f4m_141e1c940

// @f4 0x141e1ca20
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141e1ca30 {
typedef uint64_t code_t(...);


void* BSTArray_Remove(int64_t *a1,uint32_t a2,uint32_t a3);

int64_t * BSTArray_RemoveAt(int64_t *a1,int64_t *a2,int64_t *a3)
{
  
  union { uint64_t u1; unsigned char pad_1[8]; };
  
    u1 = (*a3 - *a1) >> 7;
    BSTArray_Remove(a1,0xffffffff & u1,1);
    int64_t * ret_p2;
    if ((int)a1[2] == 0) {
      *a2 = 0;
      { ret_p2 = a2; goto exit_p2; }
    }
    *a2 = (u1 & 0xffffffff) * 0x80 + *a1;
  ret_p2 = a2;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_141e1ca30

// @f4 0x141e1ca90
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::RemoveFast   bstarray.inl:1121
namespace f4m_141e1caa0 {
typedef uint64_t code_t(...);


void* BSTArray_RemoveFast(int64_t *a1,uint32_t a2,uint32_t a3);

int64_t * BSTArray_RemoveFast_2(int64_t *a1,int64_t *a2,int64_t *a3)
{
  
  union { uint64_t u1; unsigned char pad_1[8]; };
  
    u1 = (*a3 - *a1) >> 7;
    BSTArray_RemoveFast(a1,0xffffffff & u1,1);
    int64_t * ret_p2;
    if ((int)a1[2] == 0) {
      *a2 = 0;
      { ret_p2 = a2; goto exit_p2; }
    }
    *a2 = (u1 & 0xffffffff) * 0x80 + *a1;
  ret_p2 = a2;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_141e1caa0

// @f4 0x141e1cb00
// BSTArray<bhkCharacterPointCollector::CollisionData,BSTAlignedHeapArrayAllocator<16>::Allocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141e1cb10 {
struct RefObject
{
    virtual void vf0();
    virtual void vf1();
    long refcount;
};

struct CollisionData
{
    uint8_t pad0[0x70];
    RefObject* pntr;
    uint8_t pad78[8];
};

class CollisionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany);
};

void CollisionArray::RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t rest = size - aiIndex - aiHowMany;
    uint32_t count = (rest < aiHowMany) ? rest : aiHowMany;

    CollisionData* pItem = (CollisionData*)data + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i)
    {
        RefObject* obj = pItem[i].pntr;
        if (obj)
        {
            long refs = _InterlockedDecrement(&obj->refcount);
            if (refs == 0)
                obj->vf1();
        }
    }

    MoveItems(data, aiIndex, size - count, count, 0x80);
    size -= aiHowMany;
}
}   // namespace f4m_141e1cb10

// @f4 0x141e1cbb0
// hkArrayBase<hknpCollisionResult>::_expandOne   hkarray.inl:361
namespace f4m_141e1cbc0 {
struct Sub_141e1cbc0
{
    uint32_t unk00;
    uint16_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

struct Entry_141e1cbc0
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    Sub_141e1cbc0 unk28;
    Sub_141e1cbc0 unk40;
    uint64_t unk58;
};

struct EntryArray_141e1cbc0
{
    Entry_141e1cbc0* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void hkArrayUtil_reserveMore(void* lock, EntryArray_141e1cbc0* array, uint32_t count);

static inline void InitSubHead_141e1cbc0(Sub_141e1cbc0* sub)
{
    sub->unk00 = 0x7fffffff;
    sub->unk08 = 0xffffffffu;
}

static inline void InitSubTail_141e1cbc0(Sub_141e1cbc0* sub)
{
    sub->unk04 = 0xffff;
    sub->unk0c = 0;
    sub->unk10 = 0;
}

Entry_141e1cbc0* hkArrayBase_expandOne(EntryArray_141e1cbc0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x60);

    Entry_141e1cbc0* entry = array->data + array->size;
    if (entry != 0)
    {
        uint64_t zero = 0;
        entry->unk20 = 0x7f7fffee;
        entry->unk58 = zero;
        uint16_t ones = 0xffff;
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = _mm_setzero_ps();
        InitSubHead_141e1cbc0(&entry->unk28);
        entry->unk28.unk04 = ones;
        entry->unk28.unk0c = 0;
        entry->unk28.unk10 = zero;
        InitSubHead_141e1cbc0(&entry->unk40);
        entry->unk40.unk04 = ones;
        entry->unk40.unk0c = 0;
        entry->unk40.unk10 = zero;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141e1cbc0

// @f4 0x141e1cce0
// hkArray<hknpCollisionResult,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141e1ccf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    int m20;
    uint8_t pad24[0x4];
    int m28;
    unsigned short m2c;
    uint8_t pad2e[0x2];
    unsigned int m30;
    int m34;
    void* m38;
    int m40;
    unsigned short m44;
    uint8_t pad46[0x2];
    unsigned int m48;
    int m4c;
    void* m50;
    void* m58;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void* hkArray_expandOne(Object* apArg1)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x60);
    }
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 96));
    if (sub != 0)
    {
        sub->m20 = 0x7f7fffee;
        (&sub->m58)[0] = 0;
        (&sub->m0)[0] = _mm_setzero_ps();
        sub->m10 = _mm_setzero_ps();
        (&sub->m28)[0] = 0x7fffffff;
        sub->m30 = 0xffffffff;
        sub->m2c = 0xffff;
        sub->m34 = 0;
        sub->m38 = 0;
        sub->m40 = 0x7fffffff;
        sub->m48 = 0xffffffff;
        sub->m44 = 0xffff;
        sub->m4c = 0;
        sub->m50 = 0;
    }
    void* value4 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 96);
    apArg1->m8 = apArg1->m8 + 1;
    return value4;
}
}   // namespace f4m_141e1ccf0

// @f4 0x142b14b40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142b14b50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142b14b50

// @f4 0x142b14b60
// `anonymous namespace'::`dynamic initializer for 'fCosAngleToleranceG''   bhkcharacterpointcollector.cpp:22
namespace f4m_142b14b70 {
extern float DAT_142e9aef0;
extern float fCosAngleToleranceG_f;
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128i hkMath_hkSse_intOne;

void init_fCosAngleToleranceG()
{
    float degValue = DAT_142e9aef0;
    __m128 deg = _mm_load_ss(&degValue);
    __m128 c0 = hkMath_hkSse_signMask;
    __m128 c1 = hkMath_hkSse_fourOverPi;
    __m128 c2 = hkMath_hkSse_DP1;
    __m128i magic = hkMath_hkSse_intOne;
    __m128 v0 = _mm_andnot_ps(c0, deg);
    __m128 v1 = _mm_mul_ps(c1, v0);
    __m128i q = _mm_add_epi32(_mm_cvttps_epi32(v1), magic);
    __m128 c4 = hkMath_hkSse_DP2;
    __m128i magic2 = _mm_add_epi32(magic, magic);
    __m128i part = _mm_andnot_si128(magic, q);
    __m128 c5 = hkMath_hkSse_DP3;
    __m128 f = _mm_cvtepi32_ps(part);
    __m128i part2 = _mm_sub_epi32(part, magic2);
    __m128i part3 = _mm_and_si128(part2, magic2);
    __m128i magic4 = _mm_add_epi32(magic2, magic2);
    __m128 acc0 = _mm_mul_ps(c4, f);
    __m128 acc1 = _mm_mul_ps(c5, f);
    __m128 angle = _mm_mul_ps(c2, f);
    angle = _mm_add_ps(angle, v0);
    __m128i sign = _mm_andnot_si128(part2, magic4);
    angle = _mm_add_ps(angle, acc0);
    __m128 zero = _mm_setzero_ps();
    sign = _mm_slli_epi32(sign, 29);
    angle = _mm_add_ps(angle, acc1);
    __m128i eq = _mm_cmpeq_epi32(part3, _mm_castps_si128(zero));
    __m128 mask = _mm_castsi128_ps(eq);
    __m128 sq = _mm_mul_ps(angle, angle);
    __m128 polyB = _mm_mul_ps(sq, hkMath_hkSse_floatHalf);
    __m128 polyC = _mm_mul_ps(sq, hkMath_hkSse_cosCoeff0);
    polyC = _mm_add_ps(polyC, hkMath_hkSse_cosCoeff1);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_add_ps(polyC, hkMath_hkSse_cosCoeff2);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_sub_ps(polyC, polyB);
    __m128 polyD = _mm_mul_ps(sq, hkMath_hkSse_sinCoeff0);
    polyC = _mm_add_ps(polyC, hkMath_hkSse_floatOne);
    polyD = _mm_add_ps(polyD, hkMath_hkSse_sinCoeff1);
    mask = _mm_andnot_ps(mask, polyC);
    polyD = _mm_mul_ps(polyD, sq);
    polyD = _mm_add_ps(polyD, hkMath_hkSse_sinCoeff2);
    polyD = _mm_mul_ps(polyD, sq);
    polyD = _mm_mul_ps(polyD, angle);
    polyD = _mm_add_ps(polyD, angle);
    polyD = _mm_and_ps(polyD, _mm_castsi128_ps(eq));
    mask = _mm_or_ps(mask, polyD);
    mask = _mm_min_ps(mask, hkMath_hkSse_floatOne);
    mask = _mm_xor_ps(mask, _mm_castsi128_ps(sign));
    _mm_store_ss(&fCosAngleToleranceG_f, mask);
}
}   // namespace f4m_142b14b70

// @f4 0x142b14ca0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142b14cb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146577324;
extern float DAT_146577328;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146577324 = fBS2HkScaleSC_f;
	DAT_146577328 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142b14cb0
