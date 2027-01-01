#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x141db5320
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_141db5330 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141db5330

// @f4 0x141db5340
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141db5350 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141db5350

// @f4 0x141db5f60
// bhkRagdollPenetrationUtil::ResetSystems   bhkragdollpenetrationutil.cpp:496
namespace f4m_141db5f70 {
extern const float DAT_142c54438;
extern float BSPrecisionTimer_fFrequencyMS;
extern float DAT_143853b50;

// src: PDB 1.10.155
struct RagdollDetector;

// src: PDB 1.10.155
struct RagdollConstrainedSystem {
    void* pRoot3d;
    void* spRagdollSystem;
    RagdollDetector* pDetectionUtil;
    char PenetratedBones[0x10];
    bool bPenetrating;
};

// Layout of the ActiveSystems member: src: PDB 1.10.155
struct ActiveSystemArray : BSTArrayHeapAllocator, BSTArrayBase {
};

extern void hkaNpRagdollPenetrationDetector_resetBoneStates(RagdollDetector* detector);
extern int64_t BSPrecisionTimer_GetTimer();

// src: PDB 1.10.155
struct RagdollPenetrationUtil {
    char BaseSubobjects[0x10];
    ActiveSystemArray ActiveSystems;
    const void* pWorld;
    int64_t iStartTime;
    int64_t iTargetTime;

    // bhkRagdollPenetrationUtil::ResetSystems  // src: PDB 1.10.155
    void bhkRagdollPenetrationUtil_ResetSystems();
};

void RagdollPenetrationUtil::bhkRagdollPenetrationUtil_ResetSystems()
{
    for (uint32_t i = 0; i < ActiveSystems.size; ++i) {
        ((RagdollConstrainedSystem**)ActiveSystems.data)[i]->bPenetrating = true;
        hkaNpRagdollPenetrationDetector_resetBoneStates(((RagdollConstrainedSystem**)ActiveSystems.data)[i]->pDetectionUtil);
    }

    float scaledUpdateTime = DAT_142c54438 * DAT_143853b50;
    iStartTime = BSPrecisionTimer_GetTimer();
    iTargetTime = (int64_t)(BSPrecisionTimer_fFrequencyMS * scaledUpdateTime);
}
}   // namespace f4m_141db5f70

// @f4 0x141db5ff0
// bhkRagdollPenetrationUtil::castRay   bhkragdollpenetrationutil.cpp:451
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141db6000 {
// Bind the reciprocal constant to the copy used by this unit.
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo


class hknpCollisionFilter;

// src: reasoned from the world collision-filter lookup
class hknpModifierManager {
public:
    std::aligned_storage<0x5e8, 8>::type modifierState;
    const hknpCollisionFilter* m_collisionFilter;
};

// src: PC_PDB_2019
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        __forceinline explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        __forceinline ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: RTTI
class hknpBSWorld {
public:
    std::aligned_storage<0x150, 8>::type worldState;
    hknpModifierManager* m_modifierManager;
    std::aligned_storage<0x538, 8>::type simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpCollisionFilter* getCollisionFilter() const
    {
        hknpThreadSafetyCheck::ScopedReadAccess access(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }
};

// src: PC_PDB_2019
class hkaNpRagdollRaycastInterface {
public:
    virtual ~hkaNpRagdollRaycastInterface();
    virtual hkBool castRay(const hkVector4f&, const hkVector4f&, hkVector4f&, hkVector4f&) = 0;
};

// src: PC_PDB_2019 (base and active systems field types)
class BSIntrusiveRefCounted {
    uint32_t refCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: PC_PDB_2019 (owner layout)
class BSPrecisionTimer {
    int64_t startTime;
    int64_t elapsedTime;
};

extern const hkVector4f DAT_143828480;

// src: reasoned from the material, collision filter and user-data fields
struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0)
    {}
};

// src: reasoned from the ray origin, direction and cached reciprocal
struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline hkcdRay() {}

    __forceinline hkcdRay(const hkVector4f& from, const hkVector4f& to)
    {
        setEndPoints(from, to);
    }

    __forceinline void setEndPoints(const hkVector4f& from, const hkVector4f& to)
    {
        hkVector4f direction;
        direction.setSub(to, from);
        direction.setW(DAT_143828480);
        m_origin = from;
        direction.zeroIfTrue(direction.equalZero());
        m_direction = direction;

        hkVector4f inverse;
        inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        const unsigned int positiveAxes =
            direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
        inverse.m_quad.m128_u32[3] = 0x3f000000 | positiveAxes;
        m_invDirection = inverse;
    }
};

// src: PC_PDB_2019 (query type)
struct hknpCollisionQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;

    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
    }
};

struct hknpRayCastQuery : hknpCollisionQuery {
    uint8_t m_flags;
    hkcdRay m_ray;
    uint32_t m_rayCastFlags;

    __forceinline hknpRayCastQuery(const hkVector4f& from, const hkVector4f& to)
        : m_flags(0)
    {
        m_ray = hkcdRay(from, to);
        m_rayCastFlags = 0;
    }
};

bool CastRay(const hknpBSWorld*, const hknpRayCastQuery&, hkVector4f&, hkVector4f&);

// src: PC_PDB_2019 0x141db6000
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted {
public:
    virtual hkBool castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS,
                           hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS);

private:
    struct ConstrainedSystem;
    BSTArray<ConstrainedSystem*, BSTArrayHeapAllocator> ActiveSystems;
    const hknpBSWorld* pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

// src: PC_PDB_2019 0x141db6000
hkBool bhkRagdollPenetrationUtil::castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS,
                                      hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS)
{
    bool hit = false;
    if (pWorld && arToWS.equal(arFromWS).getMask<hkVector4ComparisonMask::MASK_XYZ>() !=
                      hkVector4ComparisonMask::MASK_XYZ) {
        hknpRayCastQuery query(arFromWS, arToWS);
        query.m_filter = pWorld->getCollisionFilter();
        const uint32_t ragdollRayLayer = 0x20;
        query.m_filterData.m_collisionFilterInfo = (static_cast<uint32_t>(iGroup) << 16) | ragdollRayLayer;

        hit = CastRay(pWorld, query, arHitPointWS, arHitNormalWS);
        if (!hit) {
            query.m_ray = hkcdRay(arToWS, arFromWS);
            hit = CastRay(pWorld, query, arHitPointWS, arHitNormalWS);
        }
    }
    return hit;
}
}   // namespace f4m_141db6000
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141db64a0
// <lambda_0feebe270b86495fafa6d7500372c9c3>::operator()   bhkragdollpenetrationutil.cpp:83
namespace f4m_141db64b0 {
struct Result0;
struct Local18;
struct Result1;

struct Result0
{
	char pad00[0x40];
	unsigned int u40;
};

struct Local18
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

Result0* bhkNPCollisionObject_GetBody(unsigned __int64);
Result1* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
unsigned __int64 bhkNPCollisionObject_AccessWorld(unsigned __int64);
void hknpWorld_disableBodyFlags(unsigned __int64, unsigned int, unsigned int, unsigned int);

unsigned int lambda_0feebe27_op_call(void*, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	Result0* r0 = bhkNPCollisionObject_GetBody(auiArg1);
	if ((r0->u40 & 0x100))
	{
	Result1* r1 = bhkNPCollisionObject_GetBodyId(auiArg1, &kLocal18);
	unsigned __int64 r2 = bhkNPCollisionObject_AccessWorld(auiArg1);
	hknpWorld_disableBodyFlags(r2, r1->u0, 0x100, 0);
	}
	return 1;
}
}   // namespace f4m_141db64b0

// @f4 0x141db6500
// <lambda_0feebe270b86495fafa6d7500372c9c3>::<helper_func_cdecl>   bhkragdollpenetrationutil.cpp:87
namespace f4m_141db6510 {
struct Result0;
struct Local10;
struct Result1;

struct Result0
{
	char pad00[0x40];
	unsigned int u40;
};

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

Result0* bhkNPCollisionObject_GetBody();
Result1* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
unsigned __int64 bhkNPCollisionObject_AccessWorld(unsigned __int64);
void hknpWorld_disableBodyFlags(unsigned __int64, unsigned int, unsigned int, unsigned int);

unsigned int lambda_0feebe27(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	Result0* r0 = bhkNPCollisionObject_GetBody();
	if ((r0->u40 & 0x100))
	{
	Result1* r1 = bhkNPCollisionObject_GetBodyId(auiArg0, &kLocal10);
	unsigned __int64 r2 = bhkNPCollisionObject_AccessWorld(auiArg0);
	hknpWorld_disableBodyFlags(r2, r1->u0, 0x100, 0);
	}
	return 1;
}
}   // namespace f4m_141db6510

// @f4 0x141db6580
// <lambda_f184a03619ba8abd1016234310da0ec3>::operator()   bhkragdollpenetrationutil.cpp:128
namespace f4m_141db6590 {
uint8_t bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* source);

// Stores bhkNPCollisionObject_IsBodyStaticOrKeyframed's byte for the source into the byte the holder points to; answers whether it is 0.
bool lambda_f184a036_op_call(uint8_t** holder, void* source)
{
    **holder = bhkNPCollisionObject_IsBodyStaticOrKeyframed(source);
    return **holder == 0;
}
}   // namespace f4m_141db6590

// @f4 0x141db65d0
// <lambda_b0ca7cc44a17c1db6a9cd99c15074018>::operator()   bhkragdollpenetrationutil.cpp:151
namespace f4m_141db65e0 {
__int64 hkaPose_accessUnsyncedPoseModelSpace(__int64);
__int64 bhkNPCollisionObject_GetCollisionFilterInfo(__int64, __int64);
unsigned char bhkNPCollisionObject_IsAddedToWorld(__int64);

int lambda_b0ca7cc4_op_call(__int64 obj, int value, __int64 value2)
{
    short idx;
    __int64 i;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value6;
    __m128 v;
    __int64 ptr4;
    __int64 value8;
    if (bhkNPCollisionObject_IsAddedToWorld(value2) != 0) {
        if (((unsigned char)((unsigned int)*(int*)bhkNPCollisionObject_GetCollisionFilterInfo(value2, (__int64)&value8) >> 14) & 1) == 0) goto done;
    }
    idx = *(short*)((char*)*(__int64*)((char*)*(__int64*)*(__int64*)obj + 0x18) + (__int64)value * 2);
    if (idx != -1) {
        i = idx;
        ptr = hkaPose_accessUnsyncedPoseModelSpace(*(__int64*)((char*)obj + 8));
        ptr2 = ((i + (i << 1)) << 4) + *(__int64*)ptr;
        ptr3 = hkaPose_accessUnsyncedPoseModelSpace(*(__int64*)((char*)obj + 8));
        value6 = (__int64)value + ((__int64)value << 1);
        v = *(__m128*)ptr2;
        ptr4 = (value6 << 4) + *(__int64*)ptr3;
        *(__m128*)ptr4 = v;
        *(__m128*)((char*)ptr4 + 0x10) = *(__m128*)((char*)ptr2 + 0x10);
        *(__m128*)((char*)ptr4 + 0x20) = *(__m128*)((char*)ptr2 + 0x20);
    }
done:
    return 1;
}
}   // namespace f4m_141db65e0

// @f4 0x141db6a50
// <lambda_831599da86f72e53b4a865b0c3cf2806>::operator()   bhkragdollpenetrationutil.cpp:311
namespace f4m_141db6a60 {
// src: PC_PDB_2019 0x141db6a60

class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

class NiAVObject;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unk1();
    virtual const NiRTTI* GetRTTI() const;
};

extern const NiRTTI bhkRagdollSystem_ms_RTTI;

static __forceinline bool IsKindOf(const NiRTTI& arRTTI, const NiObject* apObject)
{
    if (apObject)
    {
        for (const NiRTTI* pRTTI = apObject->GetRTTI(); pRTTI; pRTTI = pRTTI->pBaseRTTI)
        {
            if (pRTTI == &arRTTI)
                return true;
        }
    }
    return false;
}

class bhkPhysicsSystem : public NiObject
{
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
};

class bhkNPCollisionObject
{
public:
    char m_pad0[0x10];
    NiAVObject* m_pSceneObject;
    char m_pad18[0x8];
    bhkPhysicsSystem* spSystem;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue = 0,
        Stop = 1
    };
}

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail) {
            if (p >= pTail->aItems + N && pTail->pNext)
                p = pTail->pNext->aItems;
        }
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

    __forceinline void Add(T aItem)
    {
        new (Reserve()) T(aItem);
    }

    __forceinline int Find(const T& arItem) const
    {
        int iIndex = 0;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++iIndex, ++it) {
            if (*it == arItem)
                return iIndex;
        }
        return -1;
    }

    Page* pHead;        // +08
    Page** ppTail;      // +10
    Page* pTail;        // +18
    Page* pFree;        // +20
    T* pEnd;            // +28
    T* pBegin;          // +30
    unsigned int uiSize; // +38

private:
    void* Reserve();
};

class lambda_831599da86f72e53b4a865b0c3cf2806
{
public:
    BSContainer::ForEachResult operator()(bhkNPCollisionObject* apColObj) const;

    BSTObjectArena<bhkRagdollSystem*, BSTObjectArenaScrapAlloc, 32>& rRagdollSystems;
    BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& rRootObjects;
};

BSContainer::ForEachResult lambda_831599da86f72e53b4a865b0c3cf2806::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj->m_pSceneObject && apColObj->spSystem)
    {
        bhkRagdollSystem* pRagdoll = static_cast<bhkRagdollSystem*>(apColObj->spSystem);
        if (rRagdollSystems.Find(pRagdoll) == -1 && IsKindOf(bhkRagdollSystem_ms_RTTI, apColObj->spSystem))
        {
            rRagdollSystems.Add(static_cast<bhkRagdollSystem*>(apColObj->spSystem));
            rRootObjects.Add(apColObj->m_pSceneObject);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_141db6a60

// @f4 0x141db6d40
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTArrayHeapAllocator>   bstobjectarena.h:259
namespace f4m_141db6d50 {
namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141db6d50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown141db6d50Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>.
class Unknown141db6d50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_SetSize(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const& item)
    {
        Unknown141db6d50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(bhkRagdollPenetrationUtil::ConstrainedSystem*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            bhkRagdollPenetrationUtil::ConstrainedSystem** pSlot = static_cast<bhkRagdollPenetrationUtil::ConstrainedSystem**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown141db6d50Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(bhkRagdollPenetrationUtil::ConstrainedSystem*));
        }
        return true;
    }
    bhkRagdollPenetrationUtil::ConstrainedSystem*& operator[](uint32_t auiIndex) { return static_cast<bhkRagdollPenetrationUtil::ConstrainedSystem**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x141db6d50
class Unknown141db6d50Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkRagdollPenetrationUtil::ConstrainedSystem* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(bhkRagdollPenetrationUtil::ConstrainedSystem** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bhkRagdollPenetrationUtil::ConstrainedSystem* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            bhkRagdollPenetrationUtil::ConstrainedSystem** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        bhkRagdollPenetrationUtil::ConstrainedSystem** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        bhkRagdollPenetrationUtil::ConstrainedSystem** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo(Unknown141db6d50Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkRagdollPenetrationUtil::ConstrainedSystem** pCurrAddPos;
    bhkRagdollPenetrationUtil::ConstrainedSystem** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown141db6d50Arena::BSTObjectArena_CopyTo(Unknown141db6d50Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_SetSize(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141db6d50

// @f4 0x141db6fc0
// Find<bhkRagdollPenetrationUtil::ConstrainedSystem *,ArrayEqualFunctor<bhkRagdollPenetrationUtil::ConstrainedSystem *,bhkRagdollPenetrationUtil::ConstrainedSystem *>,BSTObjectArenaScrapAlloc,bhkRagdoll   bstarrayalg.h:226
namespace f4m_141db6fd0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock141db6fd0 {
    void* items[32];
    PointerBlock141db6fd0* next;
};

struct SegmentIterator141db6fd0 {
    void** current;
    PointerBlock141db6fd0* block;

    SegmentIterator141db6fd0(void** position, PointerBlock141db6fd0* owner) : current(position), block(owner) {}
    SegmentIterator141db6fd0(const SegmentIterator141db6fd0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray141db6fd0 {
    void* unk00;
    PointerBlock141db6fd0* readBlock;
    void* unk10;
    PointerBlock141db6fd0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock141db6fd0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator141db6fd0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator141db6fd0(Normalize(writeCursor), 0)
                                         : SegmentIterator141db6fd0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_141db6fd0(SegmentedPointerArray141db6fd0* array, void* const* value)
{
    int index = 0;
    SegmentIterator141db6fd0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock141db6fd0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_141db6fd0

// @f4 0x141db70a0
// Find<bhkRagdollSystem *,ArrayEqualFunctor<bhkRagdollSystem *,bhkPhysicsSystem *>,BSTObjectArenaScrapAlloc,bhkPhysicsSystem *,32>   bstarrayalg.h:226
namespace f4m_141db70b0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock141db70b0 {
    void* items[32];
    PointerBlock141db70b0* next;
};

struct SegmentIterator141db70b0 {
    void** current;
    PointerBlock141db70b0* block;

    SegmentIterator141db70b0(void** position, PointerBlock141db70b0* owner) : current(position), block(owner) {}
    SegmentIterator141db70b0(const SegmentIterator141db70b0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray141db70b0 {
    void* unk00;
    PointerBlock141db70b0* readBlock;
    void* unk10;
    PointerBlock141db70b0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock141db70b0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator141db70b0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator141db70b0(Normalize(writeCursor), 0)
                                         : SegmentIterator141db70b0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_141db70b0(SegmentedPointerArray141db70b0* array, void* const* value)
{
    int index = 0;
    SegmentIterator141db70b0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock141db70b0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_141db70b0

// @f4 0x141db7180
// bhkPhysicsSystem::ForEachBody<<lambda_0feebe270b86495fafa6d7500372c9c3> >   bhkphysicssystem.h:124
namespace f4m_141db7190 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern void hknpWorld_disableBodyFlags(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_Getbhk(uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_GetBody(uint64_t);
extern uint64_t bhkNPCollisionObject_GetBodyId(uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);

void bhkPhysicsSystem_ForEachBody(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;
  uint32_t * value4;
  uint64_t value5;
  int value6;
  uint8_t buffer8 [8];

  value1 = *(int64_t *)(argument1 + 0x18);
  int64_t value1_copy = value1;
  if ((value1) && (value6 = 0, 0 < *(int *)(value1 + 0x28))) {
    do {
      uint64_t arg2 = (uint64_t)(*(int64_t *)(value1 + 0x20) + (int64_t)value6 * 4);
      uint64_t arg1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x18) + 0x18);
      value2 = bhkNPCollisionObject_Getbhk(arg1, arg2);
      if ((0 != value2) && (value3 = bhkNPCollisionObject_GetBody((uint64_t)(value2)), (*(uint32_t *)(value3 + 0x40) & 0x100) != 0)) {
        value4 = (uint32_t *)bhkNPCollisionObject_GetBodyId((uint64_t)(value2), (uint64_t)(buffer8));
        value5 = bhkNPCollisionObject_AccessWorld((uint64_t)(value2));
        hknpWorld_disableBodyFlags((uint64_t)(value5), (uint64_t)(*value4), (uint64_t)(0x100), (uint64_t)(0));
      }
      value6 = value6 + 1;
    } while (value6 < *(int *)(value1 + 0x28));
  }
  return;
}
}   // namespace f4m_141db7190

// @f4 0x141db7230
// bhkPhysicsSystem::ForEachBody<<lambda_f184a03619ba8abd1016234310da0ec3> >   bhkphysicssystem.h:124
namespace f4m_141db7240 {
struct Container_141db7240 {
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* lookup;                    
    uint32_t* elements;              
    int count;                       
};

struct Self_141db7240 {
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    Container_141db7240* container;  
};

struct Result_141db7240 {
    bool* value;                     
};

void* bhkNPCollisionObject_Getbhk(void* lookup, uint32_t* element);
bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* item);

void bhkPhysicsSystem_ForEachBody_2(Self_141db7240* self, Result_141db7240* result)
{
    Container_141db7240* container = self->container;
    if (!container)
        return;

    int proceed = 1;
    for (int index = 0; index < container->count && proceed == 1; ++index)
    {
        uint32_t* element = &container->elements[index];
        void* lookup = self->container->lookup;
        void* item = bhkNPCollisionObject_Getbhk(lookup, element);
        if (item)
        {
            *result->value = bhkNPCollisionObject_IsBodyStaticOrKeyframed(item);
            bool value = *result->value;
            proceed = value == 0;
        }
    }
}
}   // namespace f4m_141db7240

// @f4 0x141db72d0
// bhkRagdollSystem::ForEachBoneIdxAndBody<<lambda_058319d3136ae36fa1da7d13a3c16fd8> >   bhkphysicssystem.h:195
namespace f4m_141db72e0 {
struct hknpBSWorld;

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId
    : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId();
    explicit hknpBodyId(int value);
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle);
};

class bhkNPCollisionObject;

struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* bhkNPCollisionObject_Getbhk(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int lambda_058319d3_op_call(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct RagdollView
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
};

// src: PC_PDB_2019 0x141db72e0
void bhkRagdollSystem_ForEachBoneIdxAndBody(
    RagdollView* this_,
    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = this_->spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = bhkNPCollisionObject_Getbhk(
                    this_->spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = lambda_058319d3_op_call(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace f4m_141db72e0

// @f4 0x141db73f0
// bhkRagdollSystem::ForEachBoneIdxAndBody<<lambda_b0ca7cc44a17c1db6a9cd99c15074018> >   bhkphysicssystem.h:195
namespace f4m_141db7400 {
// twin propagate: copied from matched 0x141db72e0 (byte-identical normalised body), references renamed positionally

struct hknpBSWorld;

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId
    : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId();
    explicit hknpBodyId(int value);
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle);
};

class bhkNPCollisionObject;

struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* bhkNPCollisionObject_Getbhk(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int lambda_b0ca7cc4_op_call(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct RagdollView
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
};

// src: PC_PDB_2019 0x141db72e0
void bhkRagdollSystem_ForEachBoneIdxAndBody_2(
    RagdollView* this_,
    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = this_->spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = bhkNPCollisionObject_Getbhk(
                    this_->spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = lambda_b0ca7cc4_op_call(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace f4m_141db7400

// @f4 0x141db7510
// BSVisit::TraverseScenegraphNPCollision<<lambda_831599da86f72e53b4a865b0c3cf2806> >   bsnodevisitation.h:241
namespace f4m_141db7520 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_831599da_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_831599da_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141db7520

// @f4 0x141db75f0
// hkArrayUtil::destruct<hkaNpRagdollPenetrationDetector::BonePenetration>   hkarrayutil.inl:66
namespace f4m_141db7600 {
// src: PC_PDB_2019 0x0x141db7600
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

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

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x141db7600
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

struct Elem_141db7600
{
	hkaNpRagdollPenetrationDetector::BonePenetration m_data;
};

template void hkArrayUtil::destruct<Elem_141db7600>(Elem_141db7600* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141db7600

// @f4 0x141db7640
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141db7650 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141db7650

// @f4 0x141db7660
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141db7670 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141db7670

// @f4 0x141db76a0
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141db76b0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141db76b0

// @f4 0x141db78f0
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::~BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141db7900 {
struct BhkRagdollPenetrationUtil_ConstrainedSystem;  // bhkRagdollPenetrationUtil::ConstrainedSystem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>
struct BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141db7900

// @f4 0x141db7930
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141db7940 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_141db7940

// @f4 0x141db7a50
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141db7a60 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_2(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_141db7a60

// @f4 0x141db7b90
// hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>::~hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141db7ba0 {
// src: PC_PDB_2019 0x141db7ba0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut_141db7ba0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141db7ba0();
};

// src: PC_PDB_2019 0x141db7ba0
template <typename T, typename A>
hkArrayOut_141db7ba0<T, A>::~hkArrayOut_141db7ba0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141db7ba0<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut_141db7ba0();
}   // namespace f4m_141db7ba0

// @f4 0x141db7c30
// hkaNpRagdollPenetrationDetector::Output::~Output
namespace f4m_141db7c40 {
// src: reasoned name unknown; kept as the placeholder.

struct Elem141db7c40;
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor(Elem141db7c40* elem);

// Element of 0x30 bytes whose destructor is hkaNpRagdollPenetrationDetector_BonePenetration_dtor.
struct Elem141db7c40 {
    uint8_t unk00[0x30];

    ~Elem141db7c40() { hkaNpRagdollPenetrationDetector_BonePenetration_dtor(this); }
};

// Global heap allocator; the fifth virtual frees a buffer of a given byte size.
struct Allocator141db7c40 {
    virtual ~Allocator141db7c40();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* p, int32_t numBytes);
    virtual void* BufAlloc(int32_t& reqNumBytes);
    virtual void BufFree(void* p, int32_t numBytes);
};

extern Allocator141db7c40 hkContainerHeapAllocator_s_alloc;

// Runs the destructors of count elements, last first.
template <typename T>
inline void DestructRange(T* t, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; i--) {
        t[i].~T();
    }
}

// Array with data pointer, signed count and capacity; the capacity's top bit marks memory it does not own.
struct Array141db7c40 {
    Elem141db7c40* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Clear()
    {
        DestructRange(data, size);
        size = 0;
    }

    int32_t GetCapacity() const { return capacityAndFlags & 0x3fffffff; }

    void ClearAndDeallocate(Allocator141db7c40& alloc)
    {
        Clear();
        if ((capacityAndFlags & 0x80000000) == 0) {
            alloc.BufFree(data, GetCapacity() * (int32_t)sizeof(Elem141db7c40));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void hkaNpRagdollPenetrationDetector_Output_dtor();
};

void Array141db7c40::hkaNpRagdollPenetrationDetector_Output_dtor()
{
    ClearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace f4m_141db7c40

// @f4 0x141db7ce0
// hkaNpRagdollPenetrationDetector::operator new   hkanpragdollpenetrationdetector.h:40
namespace f4m_141db7cf0 {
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
void* hkaNpRagdollPenetrationDetector_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141db7cf0

// @f4 0x141db7d10
// hkaNpRagdollPenetrationDetector::BonePenetration::operator delete   hkanpragdollpenetrationdetector.h:64
namespace f4m_141db7d20 {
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
void hkaNpRagdollPenetrationDetector_BonePenetration_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace f4m_141db7d20

// @f4 0x141db7d50
// bhkRagdollPenetrationUtil::operator delete   bhkragdollpenetrationutil.h:56
namespace f4m_141db7d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkRagdollPenetrationUtil_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141db7d60

// @f4 0x141db7d90
// hkaNpRagdollRaycastInterface::operator delete   hkanpragdollpenetrationdetector.h:18
namespace f4m_141db7da0 {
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
void hkaNpRagdollRaycastInterface_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_141db7da0

// @f4 0x141db7dd0
// `anonymous namespace'::hknpRagdollPenetrationHitCollector::operator delete   bhkragdollpenetrationutil.cpp:392
namespace f4m_141db7de0 {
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
void hknpRagdollPenetrationHitCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace f4m_141db7de0

// @f4 0x141db7e10
// NiPointer<bhkRagdollSystem>::operator=   nismartpointer.h:155
namespace f4m_141db7e20 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141db7e20

// @f4 0x141db7f80
// hkaNpRagdollPenetrationDetector::BonePenetration::`scalar deleting destructor'
namespace f4m_141db7f90 {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_destructor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0x30);
	}
	}
	return auiArg0;
}
}   // namespace f4m_141db7f90

// @f4 0x141db7fd0
// bhkRagdollPenetrationUtil::ConstrainedSystem::`scalar deleting destructor'
namespace f4m_141db7fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkRagdollPenetrationUtil_ConstrainedSystem_dtor(void*, int);

void* bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkRagdollPenetrationUtil_ConstrainedSystem_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141db7fe0

// @f4 0x141db8030
// bhkRagdollPenetrationUtil::`scalar deleting destructor'
namespace f4m_141db8040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e43548[];
extern unsigned char DAT_142e43560[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* bhkRagdollPenetrationUtil_Clear(Object*, int);

void* bhkRagdollPenetrationUtil_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e43560;
    bhkRagdollPenetrationUtil_Clear(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142e43548;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141db8040

// @f4 0x141db80d0
// hkaNpRagdollRaycastInterface::`scalar deleting destructor'
namespace f4m_141db80e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142e43548[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkaNpRagdollRaycastInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142e43548);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141db80e0

// @f4 0x141db8110
// `anonymous namespace'::hknpRagdollPenetrationHitCollector::`scalar deleting destructor'
namespace f4m_141db8120 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpRagdollPenetrationHitCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace f4m_141db8120

// @f4 0x141db8160
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141db8170 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace bhkRagdollPenetrationUtil {
    struct ConstrainedSystem;
}

// src: PC_PDB_2019 0x141db8170
template uint32_t BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>::Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const&);
}   // namespace f4m_141db8170

// @f4 0x141db81c0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141db81d0 {
extern uint64_t BSTObjectArena_Reserve(void);

int BSTObjectArena_Add(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141db81d0

// @f4 0x141db81f0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_141db8200 {
extern uint64_t BSTObjectArena_Reserve_2(void);

int BSTObjectArena_Add_2(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve_2();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141db8200

// @f4 0x141db8220
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_141db8230 {
extern uint64_t BSTObjectArena_Reserve_3(void);

int BSTObjectArena_Add_3(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve_3();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141db8230

// @f4 0x141db8250
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141db8260 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_141db8260

// @f4 0x141db8290
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141db82a0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141db82a0

// @f4 0x141db8300
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141db8310 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_2() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_2() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141db8310

// @f4 0x141db8370
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141db8380 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_141db8380

// @f4 0x141db83a0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_141db83b0 {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    void* unk00;
};

namespace bhkRagdollPenetrationUtil
{
    struct ConstrainedSystem;
}

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db83b0
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace f4m_141db83b0

// @f4 0x141db84f0
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_141db8500 {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    void* unk00;
};

class bhkRagdollSystem;

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

private:
    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

public:
    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db8500
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace f4m_141db8500

// @f4 0x141db8640
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_141db8650 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141db8650

// @f4 0x141db86d0
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_141db86e0 {
// BSTObjectArena_ClearFront_2: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_2(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_2(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141db86e0

// @f4 0x141db88b0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141db88c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* pointer) const;
};

struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage(Arena* arena, bool removeNow)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (removeNow)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace f4m_141db88c0

// @f4 0x141db8930
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141db8940 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* pointer) const;
};

struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage_2(Arena* arena, bool removeNow)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (removeNow)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace f4m_141db8940

// @f4 0x141db89b0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141db89c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace f4m_141db89c0

// @f4 0x141db8a40
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141db8a50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve_3(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace f4m_141db8a50

// @f4 0x141db8ad0
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141db8ae0 {
// src: PC_PDB_2019 0x141db8ae0

namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}

bool BSTArrayBase_SetAllocSize(void* self, BSTArrayBase::IAllocatorFunctor const& functor,
                   uint32_t capacity, uint32_t allocSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(uint32_t aiAllocSize);
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetAllocSize(uint32_t aiAllocSize) {
    Allocator* allocator = this;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(allocator);
    return BSTArrayBase_SetAllocSize((char*)this + 0x10, functor, capacity, aiAllocSize, sizeof(T*));
}

template class BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>;
}   // namespace f4m_141db8ae0

// @f4 0x141db8b10
// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141db8b20 {
class hkbVariableValue;

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141722490
template <>
bool BSTArray<hkbVariableValue*, BSTArrayHeapAllocator>::BSTArray_SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(hkbVariableValue*));
            else
                success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(hkbVariableValue*));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace f4m_141db8b20

// @f4 0x141db8ba0
// hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141db8bb0 {
// src: PC_PDB_2019 0x141db8bb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T>
class hkArrayBase_141db8bb0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141db8bb0
template <typename T>
void hkArrayBase_141db8bb0<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141db8bb0<hkaNpRagdollPenetrationDetector::BonePenetration>;
}   // namespace f4m_141db8bb0

// @f4 0x141db8c30
// `anonymous namespace'::hknpRagdollPenetrationHitCollector::addHit   bhkragdollpenetrationutil.cpp:395
namespace f4m_141db8c40 {
class hknpBSWorld;
struct hknpBodyId { uint32_t m_serialAndIndex; };

struct hknpCollisionFilterInfo
{
    uint32_t m_value;
    uint32_t getLayer() const { return m_value & 0x7f; }
    uint32_t getGroup() const { return m_value >> 16; }
};

struct hknpCollisionResult
{
    char pad00[0x40];
    hknpBodyId m_hitBodyId;         // 0x40
    char pad44[8];
    hknpCollisionFilterInfo m_hitFilterInfo;       // 0x4c
    char pad50[0x10];
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsTrigger() const;
};

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void v2();
    virtual void addHit(const hknpCollisionResult& hit);
    char data[0x80];
};

namespace {
class hknpRagdollPenetrationHitCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
    char pad88[8];
    hknpBSWorld* m_pWorld;          // 0x90
};
}

// src: PC_PDB_2019 0x141db8c40
void hknpRagdollPenetrationHitCollector::addHit(const hknpCollisionResult& hit)
{
    hknpCollisionFilterInfo info = hit.m_hitFilterInfo;
    if (info.getLayer() == 8 || info.getLayer() - 0x20 <= 1 || info.getGroup() == 5 || info.getGroup() == 2)
        return;
    bhkNPCollisionObject* obj = bhkNPCollisionObject::Getbhk(m_pWorld, hit.m_hitBodyId);
    if (obj && obj->IsTrigger())
        return;
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace f4m_141db8c40

// @f4 0x141db8ca0
// BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141db8cb0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141db8cb0

// @f4 0x141db8d10
// BSTObjectArena<bhkRagdollSystem *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_141db8d20 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_2(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141db8d20

// @f4 0x141db8d80
// hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear   hkarray.inl:90
namespace f4m_141db8d90 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141db8d90
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaNpRagdollPenetrationDetector { struct BonePenetration
{
    ~BonePenetration();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear();
}   // namespace f4m_141db8d90

// @f4 0x141db8de0
// hkArray<hkaNpRagdollPenetrationDetector::BonePenetration,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141db8df0 {
// src: PC_PDB_2019 0x141db8df0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut_141db8df0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141db8df0();
};

// src: PC_PDB_2019 0x141db8df0
template <typename T, typename A>
hkArrayOut_141db8df0<T, A>::~hkArrayOut_141db8df0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141db8df0<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut_141db8df0();
}   // namespace f4m_141db8df0

// @f4 0x142af8580
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af8590 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af8590

// @f4 0x142af85a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af85b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465442b4;
extern float DAT_1465442b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465442b4 = fBS2HkScaleSC_f;
	DAT_1465442b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af85b0

// @f4 0x142c00360
// `dynamic atexit destructor for 'bhkRagdollPenetrationUtil::fDesiredVel''
namespace f4m_142c00370 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkRagdollPenetrationUtil_fDesiredVel;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDesiredVel:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fDesiredVel)
void DestroyINISetting_fDesiredVel_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fDesiredVel = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fDesiredVel));
	Setting_dtor(&bhkRagdollPenetrationUtil_fDesiredVel);
}
}   // namespace f4m_142c00370

// @f4 0x142c003a0
// `dynamic atexit destructor for 'bhkRagdollPenetrationUtil::fDetectionUpdateTimeSec''
namespace f4m_142c003b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDetectionUpdateTimeSec:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec)
void DestroyINISetting_fDetectionUpdateTimeSec_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec));
	Setting_dtor(&bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec);
}
}   // namespace f4m_142c003b0

// @f4 0x142c003e0
// `dynamic atexit destructor for 'bhkRagdollPenetrationUtil::fImpulseLimit''
namespace f4m_142c003f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkRagdollPenetrationUtil_fImpulseLimit;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fImpulseLimit:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fImpulseLimit)
void DestroyINISetting_fImpulseLimit_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fImpulseLimit = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fImpulseLimit));
	Setting_dtor(&bhkRagdollPenetrationUtil_fImpulseLimit);
}
}   // namespace f4m_142c003f0
