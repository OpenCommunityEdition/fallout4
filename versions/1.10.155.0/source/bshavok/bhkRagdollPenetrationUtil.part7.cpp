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
