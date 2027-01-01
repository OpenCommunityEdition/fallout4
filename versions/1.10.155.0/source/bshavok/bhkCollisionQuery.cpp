#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <atomic>
#include <limits.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <new>

// @f4 0x141dbcb30
// bhkCollisionQuery::InitSDM   bhkcollisionquery.cpp:300
namespace f4m_141dbcb40 {
class DispatchInterface141dbcb40_9c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t hkSemaphore_ctor(uint64_t, uint32_t, uint32_t, uint32_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint64_t DAT_146544310;
extern uint64_t DAT_146544318;
extern uint64_t DAT_146544320;
extern uint64_t DAT_146544328;
extern uint64_t DAT_146544330;
extern uint64_t DAT_146544338;
extern uint64_t DAT_146544340;
extern uint64_t DAT_146544348;
extern uint64_t DAT_146544350;
extern uint64_t DAT_146544358;
extern uint64_t DAT_146544360;
extern uint64_t DAT_146544368;
extern uint64_t DAT_146544370;
extern uint64_t DAT_146544378;
extern uint64_t DAT_146544380;
extern uint64_t DAT_146544388;
extern uint64_t DAT_146544390;
extern uint64_t DAT_146544398;
extern uint64_t DAT_1465443a0;

void bhkCollisionQuery_InitSDM()
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    DAT_146544310 = static_cast<uint64_t>(0);
    DAT_146544318 = static_cast<uint64_t>(0);
    DAT_146544320 = static_cast<uint64_t>(0);
    DAT_146544328 = static_cast<uint64_t>(0);
    DAT_146544330 = static_cast<uint64_t>(0);
    DAT_146544338 = static_cast<uint64_t>(0);
    DAT_146544340 = static_cast<uint64_t>(0);
    DAT_146544348 = static_cast<uint64_t>(0);
    DAT_146544350 = static_cast<uint64_t>(0);
    DAT_146544358 = static_cast<uint64_t>(0);
    DAT_146544360 = static_cast<uint64_t>(0);
    DAT_146544368 = static_cast<uint64_t>(0);
    DAT_146544370 = static_cast<uint64_t>(0);
    DAT_146544378 = static_cast<uint64_t>(0);
    DAT_146544380 = static_cast<uint64_t>(0);
    DAT_146544388 = static_cast<uint64_t>(0);
    DAT_146544390 = static_cast<uint64_t>(0);
    DAT_146544398 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141dbcb40_9c*>(value21)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x8));
    if (!(callResult2 == 0)) {
        const uint64_t callResult3 = hkSemaphore_ctor(callResult2, 0, 0x3e8, 0);
        DAT_1465443a0 = callResult3;
        return;
    }
    DAT_1465443a0 = static_cast<uint64_t>(0);
    return;
}
}   // namespace f4m_141dbcb40

// @f4 0x141dbcc10
// bhkCollisionQuery::KillSDM   bhkcollisionquery.cpp:325
namespace f4m_141dbcc20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router
extern void* DAT_1465443a0;  // the current instance

struct Allocator_141dbcc20 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void BlockFree(void* block, int size);
};

void hkSemaphore_dtor(void* object);

// Destroys the current instance DAT_1465443a0 (hkSemaphore_dtor), returns its 8-byte block to the thread's heap and
// clears the pointer.
void bhkCollisionQuery_KillSDM()
{
    void* instance = DAT_1465443a0;
    if (instance) {
        hkSemaphore_dtor(instance);
        char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        (*reinterpret_cast<Allocator_141dbcc20**>(router + 0x58))->BlockFree(instance, 8);
    }
    DAT_1465443a0 = 0;
}
}   // namespace f4m_141dbcc20

// @f4 0x141dbcc60
// bhkCollisionQuery::RequestQuery   bhkcollisionquery.cpp:334
namespace f4m_141dbcc70 {
extern unsigned char DAT_1465443b0[];
extern uint64_t DAT_146544310;
extern uint64_t DAT_146544318;
extern uint64_t DAT_146544340;
extern uint64_t DAT_146544348;
extern uint64_t DAT_146544370;
extern uint64_t DAT_146544378;
extern unsigned char DAT_1465443c0[];
extern unsigned char DAT_14654f3c0[];
extern unsigned char DAT_14655a3c0[];
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
uint64_t* bhkCollisionQueryRequest_op_assign(void*, void*);

uint64_t* bhkCollisionQuery_RequestQuery(uint64_t* a1, int64_t a2)
{
  uint64_t u1;
  int i3;

  BSReadWriteLock_LockForWrite(DAT_1465443b0);
  i3 = 7;
  u1 = 0xffffffffffffffff;
  if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 0) && (DAT_146544318 - DAT_146544310 < 0x100)) {
    bhkCollisionQueryRequest_op_assign((uint8_t*)DAT_1465443c0 + (DAT_146544318 & 0xff) * 0x50, (void*)a2);
    u1 = DAT_146544318++;
    i3 = 0;
  }
  else if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 1) && (DAT_146544348 - DAT_146544340 < 0x100)) {
    bhkCollisionQueryRequest_op_assign((uint8_t*)DAT_14654f3c0 + (DAT_146544348 & 0xff) * 0x50, (void*)a2);
    u1 = DAT_146544348++;
    i3 = 1;
  }
  else if (((uint32_t)(*(uint32_t*)(a2 + 0x44) & 7) == 2) && (DAT_146544378 - DAT_146544370 < 0x100)) {
    bhkCollisionQueryRequest_op_assign((uint8_t*)DAT_14655a3c0 + (DAT_146544378 & 0xff) * 0x50, (void*)a2);
    u1 = DAT_146544378++;
    i3 = 2;
  }
  *a1 = (int64_t)i3 << 0x3d | u1 & 0x1fffffffffffffff;
  BSReadWriteLock_UnlockWrite(DAT_1465443b0);
  return a1;
}
}   // namespace f4m_141dbcc70

// @f4 0x141dbcdd0
// bhkCollisionQuery::CancelQuery   bhkcollisionquery.cpp:987
namespace f4m_141dbcde0 {
struct Handle_141dbcde0
{
    uint64_t value;  
};

extern uint64_t DAT_146544310;
extern uint64_t DAT_146544318;
extern uint8_t DAT_1465443c0;
extern uint64_t DAT_146544340;
extern uint64_t DAT_146544348;
extern uint8_t DAT_14654f3c0;

void bhkCollisionQueryRequest_Cancel(void* entry);

bool bhkCollisionQuery_CancelQuery(Handle_141dbcde0* handle)
{
    uint64_t value = handle->value;
    uint64_t index = value & 0x1fffffffffffffffULL;
    uint8_t type = (uint8_t)((value >> 0x3d) & 7);
    bool result = false;

    if (type == 0 && index >= DAT_146544310 && index <= DAT_146544318)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &DAT_1465443c0 + (uint64_t)low * 0x50;
        bhkCollisionQueryRequest_Cancel(entry);
        result = true;
    }

    uint64_t value2 = handle->value;
    uint8_t type2 = (uint8_t)((value2 >> 0x3d) & 7);
    if (type2 == 1 && index >= DAT_146544340 && index <= DAT_146544348)
    {
        uint8_t low = (uint8_t)index;
        void* entry = &DAT_14654f3c0 + (uint64_t)low * 0x50;
        bhkCollisionQueryRequest_Cancel(entry);
        return true;
    }

    return result;
}
}   // namespace f4m_141dbcde0

// @f4 0x141dbce90
// bhkCollisionQuery::GetResults   bhkcollisionquery.cpp:378
namespace f4m_141dbcea0 {
struct hknpShape;
struct hknpCollisionResult
{
    uint8_t unk00[0x60];
};

struct bhkCollisionQueryResultHandle
{
    unsigned __int64 ullData;
};

enum bhkCollisionQueryType : uint32_t
{
    BHK_QUERY_TYPE_RAYCAST = 0,
    BHK_QUERY_TYPE_SHAPECAST = 1,
    BHK_QUERY_TYPE_CLOSEST = 2
};

struct bhkCollisionQueryResult
{
    const hknpCollisionResult* pCollisionResultA;
    uint32_t uiResultSize;
    bhkCollisionQueryType eQueryType;
};

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    uint32_t uiFilter;
    uint8_t ucUnknown44;
    uint8_t ucResultSize;
    uint16_t usUnknown46;
    uint32_t uiResultIdx;
    uint32_t uiUnknown4c;

    bhkCollisionQueryRequest& operator=(const bhkCollisionQueryRequest& arOther);
};

struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock DAT_1465443b0;

extern unsigned __int64 DAT_146544310;
extern unsigned __int64 DAT_146544318;
extern unsigned __int64 DAT_146544320;
extern unsigned __int64 DAT_146544328;
extern unsigned __int64 DAT_146544340;
extern unsigned __int64 DAT_146544348;
extern unsigned __int64 DAT_146544350;
extern unsigned __int64 DAT_146544358;
extern unsigned __int64 DAT_146544370;
extern unsigned __int64 DAT_146544378;
extern unsigned __int64 DAT_146544380;
extern unsigned __int64 DAT_146544388;

extern bhkCollisionQueryRequest DAT_1465443c0[];
extern hknpCollisionResult DAT_1465493c0[];
extern bhkCollisionQueryRequest DAT_14654f3c0[];
extern hknpCollisionResult DAT_1465543c0[];
extern bhkCollisionQueryRequest DAT_14655a3c0[];
extern hknpCollisionResult DAT_14655f3c0[];

namespace bhkCollisionQuery
{
    enum ResultsState : uint32_t
    {
        RESULTS_NONE = 0,
        RESULTS_READY = 1,
        RESULTS_PENDING = 2,
        RESULTS_INVALID = 3
    };

    ResultsState GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                            bhkCollisionQueryResult& arResults,
                            bhkCollisionQueryRequest* apOriginalRequest);
}

typedef unsigned __int64 u64;

// src: PC_PDB_2019 0x141dbcea0
bhkCollisionQuery::ResultsState bhkCollisionQuery::GetResults(bhkCollisionQueryResultHandle const& arRequestHandle,
                                                             bhkCollisionQueryResult& arResults,
                                                             bhkCollisionQueryRequest* apOriginalRequest)
{
    if (arRequestHandle.ullData != 0xFFFFFFFFFFFFFFFFui64)
    {
        ResultsState eState = RESULTS_INVALID;

        DAT_1465443b0.LockForRead();

        const u64 ullHandle = arRequestHandle.ullData;
        const u64 ullIndex = ullHandle & 0x1FFFFFFFFFFFFFFFui64;
        const int iType = static_cast<int>((ullHandle >> 61) & 7);

        u64 ullLower;
        u64 ullUpper;
        u64 ullPendingLower;
        u64 ullPendingUpper;
        const hknpCollisionResult* pResults;
        const bhkCollisionQueryRequest* pSlots;

        switch (iType)
        {
        case 0:
            ullLower = DAT_146544320;
            ullUpper = DAT_146544328;
            ullPendingLower = DAT_146544310;
            ullPendingUpper = DAT_146544318;
            pResults = DAT_1465493c0;
            pSlots = DAT_1465443c0;
            break;
        case 1:
            ullLower = DAT_146544350;
            ullUpper = DAT_146544358;
            ullPendingLower = DAT_146544340;
            ullPendingUpper = DAT_146544348;
            pResults = DAT_1465543c0;
            pSlots = DAT_14654f3c0;
            break;
        case 2:
            ullLower = DAT_146544380;
            ullUpper = DAT_146544388;
            ullPendingLower = DAT_146544370;
            ullPendingUpper = DAT_146544378;
            pResults = DAT_14655f3c0;
            pSlots = DAT_14655a3c0;
            break;
        default:
            goto done;
        }

        if (ullIndex >= ullLower && ullIndex < ullUpper)
        {
            const bhkCollisionQueryRequest& kSlot = pSlots[static_cast<uint8_t>(ullIndex)];
            if (kSlot.uiResultIdx != 0xFFFFFFFFu)
            {
                arResults.pCollisionResultA = &pResults[kSlot.uiResultIdx];
                eState = RESULTS_READY;
                arResults.uiResultSize = kSlot.ucResultSize;
                arResults.eQueryType = static_cast<bhkCollisionQueryType>(iType);
                if (apOriginalRequest)
                    *apOriginalRequest = kSlot;
            }
        }
        else if (ullIndex >= ullPendingLower && ullIndex <= ullPendingUpper)
        {
            eState = RESULTS_PENDING;
        }

    done:
        DAT_1465443b0.UnlockRead();
        return eState;
    }

    return RESULTS_NONE;
}
}   // namespace f4m_141dbcea0

// @f4 0x141dbeda0
// bhkCollisionQueryRequest::bhkCollisionQueryRequest   bhkcollisionquery.cpp:45
namespace f4m_141dbedb0 {
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryRequest
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    uint8_t pad20[0x10];
    void* CustomCollideLayers; // +0x30
    void* m38; // +0x38
    unsigned int uiFilter; // +0x40
    unsigned int uiFlags; // +0x44
    unsigned int uiResultIdx; // +0x48
    bhkCollisionQueryRequest();
};


extern __m128 DAT_143828470;

bhkCollisionQueryRequest::bhkCollisionQueryRequest()
{
    this->m0 = DAT_143828470;
    (&this->m10)[0] = DAT_143828470;
    this->CustomCollideLayers = 0;
    this->m38 = 0;
    this->uiFilter = 0;
    this->uiResultIdx = 0xffffffff;
    this->uiFlags = 7;
}
}   // namespace f4m_141dbedb0

// @f4 0x141dbede0
// bhkCollisionQueryRequest::bhkCollisionQueryRequest   bhkcollisionquery.cpp:52
namespace f4m_141dbedf0 {
struct Object_141dbedf0
{
    uint8_t pad_00[0xC];
    uint32_t filterData;
    uint8_t pad_10[0x10];
    __m128 origin;
    __m128 direction;
};

inline __m128 SplatW_141dbedf0(__m128 v)
{
    return _mm_shuffle_ps(v, v, 0xFF);
}

class Object2_141dbedf0
{
public:
    Object2_141dbedf0(const Object_141dbedf0& arQuery, unsigned char aucResultCount);

    __m128 From;
    __m128 To;
    __m128 Vec;
    uint64_t CustomCollideLayers;
    void* spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;
};

// src: PC_PDB_2019 0x141dbedf0
Object2_141dbedf0::Object2_141dbedf0(const Object_141dbedf0& arQuery, unsigned char aucResultCount)
{
    From = arQuery.origin;
    CustomCollideLayers = 0;
    spShape = 0;
    (&uiFilter)[0] = arQuery.filterData;
    uiFlags = 0;
    reinterpret_cast<uint8_t*>(&uiFlags)[1] = 0;
    uiResultIdx = 0xFFFFFFFF;
    uiFlags |= aucResultCount << 8;
    To = _mm_add_ps(_mm_mul_ps(SplatW_141dbedf0(_mm_load_ps(reinterpret_cast<const float*>(&arQuery.direction))), arQuery.direction), arQuery.origin);
}
}   // namespace f4m_141dbedf0

// @f4 0x141dbee30
// bhkCollisionQueryRequest::bhkCollisionQueryRequest   bhkcollisionquery.cpp:62
namespace f4m_141dbee40 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

class hknpShape : public hkReferencedObject {};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(__m128 q) throw() : m_quad(q) {}
    template <int I>
    const hkSimdFloat32 getComponent() const throw()
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I));
        return r;
    }
    void setAddMul(const hkVector4f& a, const hkVector4f& b, const hkSimdFloat32& r) throw()
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(r.m_real, b.m_quad));
    }
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkQuaternionf
{
public:
    void set(const hkRotationf& r) throw();
    hkVector4f m_vec;
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* p) throw() { if (p) p->addReference(); m_pntr = p; }
    T* m_pntr;
};

struct hknpCollisionQuery
{
    char pad00[0x0c];
    uint32_t m_filterInfo;          // 0x0c
    char pad10[0x20 - 0x10];
};

struct hkcdRay
{
    hkVector4f m_origin;            // 0x00
    hkVector4f m_direction;         // 0x10  (w = length)
    hkVector4f m_invDirection;

    void getEndPoint(hkVector4f& endOut) const throw()
    {
        endOut.setAddMul(m_origin, m_direction, m_direction.getComponent<3>());
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;       // 0x20
    void* m_shapePad;
    hkcdRay m_ray;                  // 0x30
    char pad60[0x80 - 0x60];
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arShapeRotation, unsigned char aucResultCount) throw();

    hkVector4f From;                // 0x00
    hkVector4f To;                  // 0x10
    hkVector4f Vec;                 // 0x20
    unsigned __int64 CustomCollideLayers;   // 0x30
    hkRefPtr<hknpShape> spShape;    // 0x38
    uint32_t uiFilter;              // 0x40
    uint32_t uiFlags;               // 0x44
    uint32_t uiResultIdx;           // 0x48
};

// src: PC_PDB_2019 0x141dbee40
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arShapeRotation, unsigned char aucResultCount) throw()
    : From(arQuery.m_ray.m_origin.m_quad), CustomCollideLayers(0), spShape((hknpShape*)arQuery.m_shape)
{
    uiFilter = arQuery.m_filterInfo;
    uiFlags = 0;
    uiResultIdx = 0xffffffff;
    arQuery.m_ray.getEndPoint(To);
    uiFlags = 1;
    uiFlags &= 0xffff00ff;
    uiFlags |= aucResultCount << 8;
    hkQuaternionf rot;
    rot.set(arShapeRotation);
    Vec.m_quad = rot.m_vec.m_quad;
}
}   // namespace f4m_141dbee40

// @f4 0x141dbeef0
// bhkCollisionQueryRequest::bhkCollisionQueryRequest   bhkcollisionquery.cpp:73
namespace f4m_141dbef00 {
struct hknpShape;
struct hknpBody;

struct HkReferencedObject
{
    void* vtable;
    unsigned int m_memSizeAndRefCount;
};

struct hknpClosestPointsQuery
{
    unsigned char m_padding0[0x0c];
    unsigned int m_filterInfo;
    unsigned char m_padding1[0x10];
    hknpShape* m_shape;
    float m_maxDistance;
    hknpBody* m_body;
};

extern "C" __m128 DAT_143828470;
extern "C" void hkQuaternionf_set(hkQuaternionf* result, const hkRotationf& rotation);

class bhkCollisionQueryRequest
{
public:
    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    unsigned __int64 CustomCollideLayers;
    hknpShape* spShape;
    unsigned int uiFilter;
    union
    {
        unsigned int uiFlags;
        struct
        {
            unsigned int flagBits : 8;
            unsigned int resultCount : 8;
            unsigned int reservedBits : 16;
        };
        unsigned char uiFlagsBytes[4];
    };
    unsigned int uiResultIdx;

    // src: PC_PDB_2019 0x141dbef00
    bhkCollisionQueryRequest(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, unsigned char aucResultCount);
};

// src: PC_PDB_2019 0x141dbef00
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hknpClosestPointsQuery& arQuery, const hkTransformf& arTransform, unsigned char aucResultCount)
{
    From = arTransform.getTranslation();
    To.m_quad = DAT_143828470;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    CustomCollideLayers = 0;

    hknpShape* shape = arQuery.m_shape;
    HkReferencedObject* shapeObject = reinterpret_cast<HkReferencedObject*>(shape);
    if (shapeObject != nullptr && static_cast<unsigned short>(shapeObject->m_memSizeAndRefCount >> 16) != 0)
    {
        long* count = reinterpret_cast<long*>(&shapeObject->m_memSizeAndRefCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *count;
            newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
        } while (_InterlockedCompareExchange(count, newValue, oldValue) != oldValue);
    }
    spShape = shape;

    unsigned int filter = arQuery.m_filterInfo;
    unsigned int count = aucResultCount;
    uiFlags = 2;
    uiFilter = filter;
    resultCount = 0;
    uiFlags |= count << 8;
    uiResultIdx = 0xffffffff;

    hkQuaternionf rot;
    hkQuaternionf_set(&rot, arTransform.getRotation());
    Vec = rot.m_vec;

    __m128 distance = _mm_load_ss(&arQuery.m_maxDistance);
    To.m_quad = _mm_shuffle_ps(distance, distance, 0);
}
}   // namespace f4m_141dbef00

// @f4 0x141dbefb0
// bhkCollisionQueryRequest::bhkCollisionQueryRequest   bhkcollisionquery.cpp:86
namespace f4m_141dbefc0 {
extern __m128 DAT_143828470;

class bhkCollisionQueryRequest
{
public:
    __m128 From;
    __m128 To;
    __m128 Vec;
    uint64_t CustomCollideLayers;
    void* spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;
};

bhkCollisionQueryRequest* bhkCollisionQueryRequest_ctor(bhkCollisionQueryRequest* thisPtr, const __m128& arTranslWS, float afRadius, uint32_t auiFilter, uint8_t aucResultCount)
{
    thisPtr->From = arTranslWS;
    (&thisPtr->To)[0] = DAT_143828470;
    thisPtr->CustomCollideLayers = 0;
    (&thisPtr->spShape)[0] = nullptr;
    thisPtr->uiFlags = 2;
    *((uint8_t*)&thisPtr->uiFlags + 1) = 0;
    uint32_t flags = aucResultCount;
    flags |= 0x100;
    thisPtr->uiFilter = auiFilter;
    (&thisPtr->uiResultIdx)[0] = 0xffffffff;
    flags <<= 8;
    thisPtr->uiFlags |= flags;
    *((float*)&thisPtr->To + 0) = afRadius;
    return thisPtr;
}
}   // namespace f4m_141dbefc0

// @f4 0x141dbf000
// bhkCollisionQueryRequest::bhkCollisionQueryRequest   bhkcollisionquery.cpp:99
namespace f4m_141dbf010 {
class hkVector4f { public: __m128 m_quad; hkVector4f() {} hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {} };
class bhkCollisionQueryRequest {
public:
    hkVector4f From, To, Vec;
    unsigned __int64 CustomCollideLayers;
    const void* spShape;
    unsigned uiFilter, uiFlags, uiResultIdx;
    bhkCollisionQueryRequest(const hkVector4f&, const hkVector4f&, float, unsigned, unsigned char);
};
// src: PC_PDB_2019 0x141dbf010
bhkCollisionQueryRequest::bhkCollisionQueryRequest(const hkVector4f& start, const hkVector4f& end, float radius, unsigned filter, unsigned char resultCount)
    : From(start), To(end), CustomCollideLayers(0), spShape(0), uiFilter(filter), uiFlags(2), uiResultIdx(~0u)
{
    uiFlags &= ~0xff00u;
    uiFlags |= (unsigned(resultCount) | 0x100u) << 8;
    if (_mm_movemask_ps(_mm_cmpneq_ps(start.m_quad, end.m_quad)) & 7) {
        __m128 radii = _mm_set1_ps(radius);
        To.m_quad = _mm_shuffle_ps(To.m_quad, _mm_unpackhi_ps(To.m_quad, radii), 0xc4);
    } else {
        To.m_quad = _mm_set_ps(0, 0, 0, radius);
    }
}
}   // namespace f4m_141dbf010

// @f4 0x141dbf4f0
// bhkCollisionQueryResult::HasHit   bhkcollisionquery.cpp:181
namespace f4m_141dbf500 {
struct Item_141dbf500 {
    char unused0[0x58];
    uint32_t active;
    char unused5c[4];
};

struct Array_141dbf500 {
    Item_141dbf500* data;
    uint32_t count;
};

// Answers whether any item of the array is active (+0x58).
bool bhkCollisionQueryResult_HasHit(const Array_141dbf500* array)
{
    bool found = false;
    if (array->count && array->data) {
        for (uint32_t i = 0; i < array->count && !found; ++i) {
            found = array->data[i].active != 0;
        }
    }
    return found;
}
}   // namespace f4m_141dbf500

// @f4 0x141dbf530
// bhkCollisionQueryResult::GetHitCount   bhkcollisionquery.cpp:193
namespace f4m_141dbf540 {
struct CountedItem_141dbf540
{
    char pad00[0x58];
    uint32_t flag;              
    char pad5c[0x60 - 0x5c];
};

struct CountedArray_141dbf540
{
    CountedItem_141dbf540* items;
    uint32_t count;
};

int bhkCollisionQueryResult_GetHitCount(CountedArray_141dbf540* array)
{
    int result = 0;
    uint32_t count = array->count;
    if (count == 0)
        return result;
    CountedItem_141dbf540* item = array->items;
    if (item == 0)
        return result;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item->flag != 0)
            ++result;
        item = (CountedItem_141dbf540*)((char*)item + 0x60);
    }
    return result;
}
}   // namespace f4m_141dbf540

// @f4 0x141dbf570
// bhkCollisionQueryResult::FillCollector   bhkcollisionquery.cpp:216
namespace f4m_141dbf580 {
struct hknpCollisionResult
{
	char pad00[0x58];
	unsigned int uiHitBody;
	char pad5C[4];
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset();
	virtual void unk10();
	virtual void addHit(const hknpCollisionResult& arResult);
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
};

enum bhkCollisionQueryType {};

struct bhkCollisionQueryResult
{
	bool FillCollector(hknpAllHitsCollector& arHitCollector) const;

	const hknpCollisionResult* pCollisionResultA;
	unsigned int uiResultSize;
	bhkCollisionQueryType eQueryType;
};

// src: PC_PDB_2019 0x141dbf580
bool bhkCollisionQueryResult::FillCollector(hknpAllHitsCollector& arHitCollector) const
{
	bool bResult = false;
	if (pCollisionResultA)
	{
		unsigned int uiHits = 0;
		if (uiResultSize)
		{
			for (unsigned int i = 0; i < uiResultSize; ++i)
			{
				if (pCollisionResultA[i].uiHitBody != 0)
					++uiHits;
			}
		}
		for (unsigned int i = 0; i < uiHits; ++i)
			arHitCollector.addHit(pCollisionResultA[i]);
		bResult = true;
	}
	return bResult;
}
}   // namespace f4m_141dbf580

// @f4 0x141dbf610
// bhkCollisionQueryResult::FillCollector   bhkcollisionquery.cpp:204
namespace f4m_141dbf620 {
// src: PC_PDB_2019 0x141dbf620

struct hknpCollisionResult
{
    unsigned char   m_data[0x58];
    unsigned int    m_flags;
    unsigned char   m_tail[4];
};

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual int getNumHits() const;
    virtual void addHit(const hknpCollisionResult& arHit);
};

struct bhkCollisionQueryResult
{
    const hknpCollisionResult*  pCollisionResultA;
    unsigned int                uiResultSize;
    unsigned int                eQueryType;

    bool FillCollector(hknpClosestHitCollector& arHitCollector) const;
};

bool bhkCollisionQueryResult::FillCollector(hknpClosestHitCollector& arHitCollector) const
{
    if (pCollisionResultA)
    {
        unsigned int uiHits = 0;
        const hknpCollisionResult* pResult = pCollisionResultA;
        size_t i = uiResultSize;
        if (uiResultSize)
        {
            do
            {
                if (pResult->m_flags)
                    ++uiHits;
                ++pResult;
            } while (--i);
        }

        if (uiHits)
            arHitCollector.addHit(*pCollisionResultA);

        return true;
    }
    return false;
}
}   // namespace f4m_141dbf620

// @f4 0x141dbf670
// `anonymous namespace'::InitializeCollisionFilter   bhkcollisionquery.cpp:461
namespace f4m_141dbf680 {
// src: PC_PDB_2019 0x141dbf680
class hkMemoryAllocator {};

struct hknpCollisionFilter {
    void* vtable;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessScope {
    hknpThreadSafetyCheck* pCheck;
    explicit ReadAccessScope(hknpThreadSafetyCheck& check) : pCheck(&check) { pCheck->acquireReadAccess(); }
    ~ReadAccessScope() { pCheck->releaseReadAccess(); }
};

struct hknpWorld {
    uint64_t reserved0[0x5e8 / 8];
    hknpCollisionFilter* m_collisionFilter;
};

struct hknpBSWorld {
    uint64_t reserved0[0x150 / 8];
    hknpWorld* m_world;
    uint64_t reserved1[(0x690 - 0x158) / 8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct bhkWorld {
    uint64_t reserved0[0x60 / 8];
    hknpBSWorld* spWorldNP;
};

struct hknpQueryFilterData {
    uint32_t m_filterInfo;
    uint32_t m_extra;
    uint64_t m_rest;
};

struct hknpCollisionQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct bhkCollisionQueryRequest {
    uint64_t reserved0[6];
    uint64_t CustomCollideLayers;
};

struct hknpBSCustomCollisionFilter {
    volatile void* vtable;
    volatile uint32_t m_filterInfo;
    volatile uint32_t reserved0;
    volatile unsigned char m_queryType;
    volatile unsigned char reserved1[7];
    volatile uint64_t m_collideLayers;
    volatile uint32_t m_customFilterInfo;
    volatile unsigned char m_flag;
    volatile unsigned char reserved2[3];
};

template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacity;
    T* m_localMemory;
    int m_initialCapacity;
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

extern "C" {
extern char DAT_142c4cf58[];
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern uint32_t hknpBSCustomCollisionFilter_QueryFilterValueSC;
}

void InitializeCollisionFilter_f(hknpCollisionQuery& arCollisionQuery,
                   const bhkCollisionQueryRequest& arQueryRequest,
                   const bhkWorld& arWorld,
                   hkLocalArray<hknpBSCustomCollisionFilter>& arCustomCollisionFilterA)
{
    if (arQueryRequest.CustomCollideLayers == 0)
    {
        hknpBSWorld* pWorldNP = arWorld.spWorldNP;
        hknpCollisionFilter* pFilter;
        {
            ReadAccessScope scope(pWorldNP->m_threadSafetyCheck);
            pFilter = pWorldNP->m_world->m_collisionFilter;
        }
        arCollisionQuery.m_filter = pFilter;
        return;
    }

    if (arCustomCollisionFilterA.m_size == (arCustomCollisionFilterA.m_capacity & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &arCustomCollisionFilterA,
                                  sizeof(hknpBSCustomCollisionFilter));

    hknpBSCustomCollisionFilter* pDefault =
        &arCustomCollisionFilterA.m_data[arCustomCollisionFilterA.m_size];
    if (pDefault)
    {
        pDefault->m_filterInfo = 0xffff0001;
        pDefault->m_queryType = 4;
        pDefault->vtable = DAT_142c4cf58;
        pDefault->m_collideLayers = 0;
        pDefault->m_customFilterInfo = 0;
        pDefault->m_flag = 0;
    }

    hknpBSCustomCollisionFilter* pFilter =
        &arCustomCollisionFilterA.m_data[arCustomCollisionFilterA.m_size];
    arCustomCollisionFilterA.m_size = arCustomCollisionFilterA.m_size + 1;
    const uint64_t layers = arQueryRequest.CustomCollideLayers;
    pFilter->m_customFilterInfo = 0;
    pFilter->m_collideLayers = layers;
    pFilter->m_queryType = 4;
    pFilter->m_flag = 0;
    pFilter->m_customFilterInfo = arCollisionQuery.m_filterData.m_extra;
    uint32_t newExtra = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    arCollisionQuery.m_filter = reinterpret_cast<hknpCollisionFilter*>(pFilter);
    arCollisionQuery.m_filterData.m_extra = newExtra;
}
}   // namespace f4m_141dbf680

// @f4 0x141dbf9d0
// hkArrayUtil::destruct<hknpBSCustomCollisionFilter>   hkarrayutil.inl:66
namespace f4m_141dbf9e0 {
// Stand-in for hknpBSCustomCollisionFilter: a vtable pointer followed by the
// remaining fields of the 40-byte object.
struct CollisionFilter {
    virtual ~CollisionFilter() {}

    unsigned char data[32];
};

void hkArrayUtil_destruct(CollisionFilter* t, int n) {
    for (int i = n - 1; i >= 0; --i) {
        (t[i].~CollisionFilter)();
    }
}
}   // namespace f4m_141dbf9e0

// @f4 0x141dbfa50
// hkAllocateStack<hknpShape const *>   hkmemoryrouter.h:372
namespace f4m_141dbfa60 {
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

// src: RTTI (class key)
class hknpShape;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpShape** hkAllocateStack<hknpShape*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpShape*>(numElements);
}
}   // namespace f4m_141dbfa60

// @f4 0x141dbfaa0
// hkAllocateStack<hknpClosestPointsQuery>   hkmemoryrouter.h:372
namespace f4m_141dbfab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap_141dbfab0
{
    char pad00[0x10];
    int limit;              // 0x10
    char* cursor;           // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap_141dbfab0* heap, int size);

void* hkAllocateStack_f(int count)
{
    ScratchHeap_141dbfab0* heap = (ScratchHeap_141dbfab0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (count * 0x38 + 0x7f) & ~0x7f;
    char* mem = heap->cursor;
    char* newCursor = mem + bytes;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        heap->cursor = newCursor;
        return mem;
    }
    return hkLifoAllocator_allocateFromNewSlab(heap, bytes);
}
}   // namespace f4m_141dbfab0

// @f4 0x141dbfaf0
// hkAllocateStack<hknpRayCastQuery>   hkmemoryrouter.h:372
namespace f4m_141dbfb00 {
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
struct hknpRayCastQuery {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpRayCastQuery* hkAllocateStack<hknpRayCastQuery>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpRayCastQuery>(numElements);
}
}   // namespace f4m_141dbfb00

// @f4 0x141dbfb40
// hkAllocateStack<hknpShapeCastQuery>   hkmemoryrouter.h:372
namespace f4m_141dbfb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the size threshold, the bump pointer and the
// end of the current block.  src: reasoned name (ScrapHeap)
struct ScrapHeap
{
    uint8_t m_auGap00[0x10];  // 0x00
    int32_t m_iThreshold;     // 0x10
    uint8_t m_auGap14[4];     // 0x14
    char* m_pBump;            // 0x18
    char* m_pEnd;             // 0x20
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(ScrapHeap* heap, int32_t size);

// Allocates a run of 128-byte units from the thread's scrap heap; asks the
// heap to grow when the run is too large or does not fit.  src: reasoned name
void* ScrapHeap_Allocate(int32_t aCount)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);

    int32_t size = (aCount * 128 + 0x7f) & ~0x7f;

    char* pOld = heap->m_pBump;
    char* pNew = pOld + size;
    if (size > heap->m_iThreshold || pNew > heap->m_pEnd)
        return hkLifoAllocator_allocateFromNewSlab(heap, size);

    heap->m_pBump = pNew;
    return pOld;
}
}   // namespace f4m_141dbfb50

// @f4 0x141dbfb90
// hkAllocateStack<hkRotationf>   hkmemoryrouter.h:372
namespace f4m_141dbfba0 {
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
struct hkRotationf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkRotationf* hkAllocateStack<hkRotationf>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkRotationf>(numElements);
}
}   // namespace f4m_141dbfba0

// @f4 0x141dbfbe0
// hkAllocateStack<hkTransformf>   hkmemoryrouter.h:372
namespace f4m_141dbfbf0 {
// TLS index of the per-thread scratch arena.  src: shared symbol map (hkMemoryRouter_s_memoryRouter).
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Grows the thread-local arena when a request does not fit.  src: callee address.
void* hkLifoAllocator_allocateFromNewSlab(void* arena, int bytes);

// Per-thread scratch arena header.
struct ThreadScratchArena {
    uint64_t unk00;    // +0x00
    uint64_t unk08;    // +0x08
    int limit;         // +0x10  largest request served directly from the arena
    int unk14;         // +0x14
    char* cur;         // +0x18  next free address
    char* end;         // +0x20  end of the arena
};

// Allocates a scratch block from the caller's thread-local arena.  src: reasoned name.
void* hkAllocateStack_2(int count)
{
    ThreadScratchArena* arena = (ThreadScratchArena*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = count * 64;
    bytes += 0x7f;
    bytes &= ~0x7f;
    char* old = arena->cur;
    char* next = old + bytes;
    if (bytes > arena->limit || (uintptr_t)next > (uintptr_t)arena->end)
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    arena->cur = next;
    return old;
}
}   // namespace f4m_141dbfbf0

// @f4 0x141dbfc30
// hkAllocateStack<hknpBSCustomCollisionFilter>   hkmemoryrouter.h:372
namespace f4m_141dbfc40 {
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

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hknpBSCustomCollisionFilter* hkAllocateStack<hknpBSCustomCollisionFilter>(int numElements, const char* what)
{
    return hkAllocateStackInline<hknpBSCustomCollisionFilter>(numElements);
}
}   // namespace f4m_141dbfc40

// @f4 0x141dbfc80
// hkDeallocateStack<hknpShape const *>   hkmemoryrouter.h:385
namespace f4m_141dbfc90 {
extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hknpShape;

class hkLifoAllocator
{
public:
    void blockFree(void* p, int numBytes)
    {
        int aligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_current && m_first != p)
        {
            m_current = (char*)p;
        }
        else
        {
            slowBlockFree(p, aligned);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
    char* m_first;
};

// src: PC_PDB_2019 0x141dbfc90
template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
    int numBytes = (int(n * sizeof(T)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    allocator->blockFree(ptr, numBytes);
}

template void hkDeallocateStack<hknpShape const*>(hknpShape const**, int);
}   // namespace f4m_141dbfc90

// @f4 0x141dbfcf0
// hkDeallocateStack<hknpClosestPointsQuery>   hkmemoryrouter.h:385
namespace f4m_141dbfd00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpClosestPointsQuery {
    uint8_t data[56];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpClosestPointsQuery>(hknpClosestPointsQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpClosestPointsQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfd00

// @f4 0x141dbfd60
// hkDeallocateStack<hknpRayCastQuery>   hkmemoryrouter.h:385
namespace f4m_141dbfd70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpRayCastQuery {
    uint8_t data[96];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpRayCastQuery>(hknpRayCastQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpRayCastQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfd70

// @f4 0x141dbfdd0
// hkDeallocateStack<hknpShapeCastQuery>   hkmemoryrouter.h:385
namespace f4m_141dbfde0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpShapeCastQuery {
    uint8_t data[128];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpShapeCastQuery>(hknpShapeCastQuery* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpShapeCastQuery)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfde0

// @f4 0x141dbfe40
// hkDeallocateStack<hkRotationf>   hkmemoryrouter.h:385
namespace f4m_141dbfe50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkRotationf {
    uint8_t data[48];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkRotationf>(hkRotationf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkRotationf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfe50

// @f4 0x141dbfeb0
// hkDeallocateStack<hkTransformf>   hkmemoryrouter.h:385
namespace f4m_141dbfec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkTransformf {
    uint8_t data[64];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkTransformf>(hkTransformf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkTransformf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141dbfec0

// @f4 0x141dbff20
// hkDeallocateStack<hknpBSCustomCollisionFilter>   hkmemoryrouter.h:385
namespace f4m_141dbff30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

// The per-thread stack allocator, the first member of hkMemoryRouter.
struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: reasoned name (frees a stack block of 40-byte elements, rounded to 128 bytes, from the thread's LIFO allocator)
void hkDeallocateStack40(void* p, int numElements)
{
    int numBytes = (numElements * 40 + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && static_cast<char*>(p) + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != p) {
        lifo->m_cur = p;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, p, alignedBytes);
    }
}
}   // namespace f4m_141dbff30

// @f4 0x141dc0110
// hkLocalArray<hknpShape const *>::hkLocalArray<hknpShape const *>   hklocalarray.h:35
namespace f4m_141dc0120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Per-thread scrap heap cursor; only the fields the fast path reads are named.
struct ScrapHeapCursor {
    uint8_t reserved[0x10];
    int32_t limit;
    uint8_t* cursor;
    uint8_t* end;
};

// Array header written by this function: data pointer, element count, owner flag and capacity.
struct ScrapArrayHeader {
    void* data;
    uint32_t size;
    int32_t flags;
    void* block;
    int32_t capacity;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void* hkLifoAllocator_allocateFromNewSlab(ScrapHeapCursor* heap, int32_t bytes);

ScrapArrayHeader* hkLocalArray_ctor(ScrapArrayHeader* self, int32_t capacity)
{
    uint8_t* block = nullptr;
    self->flags = 0x80000000;
    self->capacity = capacity;
    self->data = block;
    self->size = 0;

    if (capacity != 0) {
        ScrapHeapCursor* heap = static_cast<ScrapHeapCursor*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (capacity * 8 + 0x7f) & -0x80;
        uint8_t* cursor = heap->cursor;
        uint8_t* next = cursor + bytes;
        if (bytes > heap->limit || next > heap->end) {
            block = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(heap, bytes));
        } else {
            heap->cursor = next;
            block = cursor;
        }
    }

    self->data = block;
    self->block = block;
    self->flags = capacity | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace f4m_141dc0120

// @f4 0x141dc01a0
// hkLocalArray<hknpClosestPointsQuery>::hkLocalArray<hknpClosestPointsQuery>   hklocalarray.h:35
namespace f4m_141dc01b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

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

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpClosestPointsQuery {
    uint8_t data[0x38];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpClosestPointsQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpClosestPointsQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc01b0

// @f4 0x141dc0220
// hkLocalArray<hknpRayCastQuery>::hkLocalArray<hknpRayCastQuery>   hklocalarray.h:35
namespace f4m_141dc0230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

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

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpRayCastQuery {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpRayCastQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpRayCastQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc0230

// @f4 0x141dc02a0
// hkLocalArray<hknpShapeCastQuery>::hkLocalArray<hknpShapeCastQuery>   hklocalarray.h:35
namespace f4m_141dc02b0 {
// hkLocalArray<hknpShapeCastQuery>::hkLocalArray(int capacity)  // src: PC_PDB_2019 0x141dc02b0

extern "C" unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter TLS slot index  // src: PDB 1.10.155
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad0[0x10];
    int m_slabSize;    // 0x10  // src: PDB 1.10.155
    char pad14[4];
    void* m_cur;       // 0x18  // src: PDB 1.10.155
    void* m_end;       // 0x20  // src: PDB 1.10.155
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // allocateFromNewSlab  // src: PDB 1.10.155
};

static void* allocateStack(int capacity)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int numBytes = (capacity * 128 + 127) & 0xFFFFFF80;
    void* cur = allocator->m_cur;
    void* next = (char*)cur + numBytes;
    if (numBytes > allocator->m_slabSize || next > allocator->m_end)
        return allocator->hkLifoAllocator_allocateFromNewSlab(numBytes);
    allocator->m_cur = next;
    return cur;
}

struct hkLocalArrayShapeCastQuery
{
    void* m_data;            // 0x0
    int m_size;              // 0x8
    int m_capacityAndFlags;  // 0xc
    void* m_localMemory;     // 0x10
    int m_initialCapacity;   // 0x18
};

hkLocalArrayShapeCastQuery* hkLocalArray_ctor_2(hkLocalArrayShapeCastQuery* self, int capacity)
{
    self->m_capacityAndFlags = 0x80000000;
    self->m_initialCapacity = capacity;
    self->m_data = nullptr;
    self->m_size = 0;

    void* data = capacity ? allocateStack(capacity) : nullptr;
    self->m_data = data;
    self->m_localMemory = data;
    self->m_capacityAndFlags = capacity | 0x80000000;
    return self;
}
}   // namespace f4m_141dc02b0

// @f4 0x141dc0320
// hkLocalArray<hkRotationf>::hkLocalArray<hkRotationf>   hklocalarray.h:35
namespace f4m_141dc0330 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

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

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkRotationf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkRotationf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkRotationf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc0330

// @f4 0x141dc03a0
// hkLocalArray<hkTransformf>::hkLocalArray<hkTransformf>   hklocalarray.h:35
namespace f4m_141dc03b0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    uint64_t backingState[2];
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

inline char* AllocateScratch(ScratchArena* arena, int32_t bytes)
{
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}

struct ScratchArray
{
    char* data;
    int32_t size;
    int32_t capacityAndFlags;
    char* initialStorage;
    int32_t initialCapacity;
};

ScratchArray* hkLocalArray_ctor_3(ScratchArray* array, int32_t capacity)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = INT_MIN;
    array->initialCapacity = capacity;

    char* storage = 0;
    if (capacity)
    {
        ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        storage = AllocateScratch(arena, (capacity * 64 + 127) & -128);
    }
    array->data = storage;
    array->initialStorage = storage;
    array->capacityAndFlags = capacity | INT_MIN;
    return array;
}
}   // namespace f4m_141dc03b0

// @f4 0x141dc0420
// hkLocalArray<hknpBSCustomCollisionFilter>::hkLocalArray<hknpBSCustomCollisionFilter>   hklocalarray.h:35
namespace f4m_141dc0430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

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

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBSCustomCollisionFilter>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBSCustomCollisionFilter>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc0430

// @f4 0x141dc0560
// hkArray<hknpShape const *,hkContainerHeapAllocator>::~hkArray<hknpShape const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dc0570 {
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
}   // namespace f4m_141dc0570

// @f4 0x141dc05c0
// hkArray<hknpClosestPointsQuery,hkContainerHeapAllocator>::~hkArray<hknpClosestPointsQuery,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dc05d0 {
struct _141dc05d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141dc05d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dc05d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dc05d0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x38);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141dc05d0

// @f4 0x141dc0620
// hkArray<hknpRayCastQuery,hkContainerHeapAllocator>::~hkArray<hknpRayCastQuery,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dc0630 {
struct SolverBlock
{
    float coefficients[24];
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

struct SolverArray
{
    SolverBlock* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_dtor_2();
};

void SolverArray::hkArray_dtor_2()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(entries, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dc0630

// @f4 0x141dc0680
// hkArray<hknpShapeCastQuery,hkContainerHeapAllocator>::~hkArray<hknpShapeCastQuery,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dc0690 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_3(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dc0690

// @f4 0x141dc06e0
// hkArray<hkRotationf,hkContainerHeapAllocator>::~hkArray<hkRotationf,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dc06f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dc06f0

// @f4 0x141dc0740
// hkArray<hknpBSCustomCollisionFilter,hkContainerHeapAllocator>::~hkArray<hknpBSCustomCollisionFilter,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dc0750 {
// src: PC_PDB_2019 0x141dc0750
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

struct Elem_141dc0750
{
	virtual ~Elem_141dc0750();

	char m_pad[32];
};

template <typename T, typename A>
class hkArray_141dc0750
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_141dc0750();
};

// src: PC_PDB_2019 0x141dc0750
template <typename T, typename A>
hkArray_141dc0750<T, A>::~hkArray_141dc0750()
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
template hkArray_141dc0750<Elem_141dc0750, hkContainerHeapAllocator>::~hkArray_141dc0750();
}   // namespace f4m_141dc0750

// @f4 0x141dc0840
// hkLocalArray<hknpShape const *>::~hkLocalArray<hknpShape const *>   hklocalarray.h:54
namespace f4m_141dc0850 {
struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct ScratchArray
{
    uint64_t* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    uint64_t* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_dtor();
};

void ScratchArray::hkLocalArray_dtor()
{
    uint64_t* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(uint64_t)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141dc0850

// @f4 0x141dc0cc0
// hkLocalArray<hknpBSCustomCollisionFilter>::~hkLocalArray<hknpBSCustomCollisionFilter>   hklocalarray.h:54
namespace f4m_141dc0cd0 {
struct hknpBSCustomCollisionFilter
{
    virtual ~hknpBSCustomCollisionFilter();
    unsigned char m_payload[32];
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray(); // src: PC_PDB_2019 0x141dc0cd0

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern "C" void* (*imp_TlsGetValue)(unsigned int index);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* block, int size);

struct LifoAccessor : hkLifoAllocator
{
    int slabSize() const { return m_slabSize; }
    void* cur() const { return m_cur; }
    void* firstNonLifoEnd() const { return m_firstNonLifoEnd; }
    void setCur(void* block) { m_cur = block; }
};

template <>
hkLocalArray<hknpBSCustomCollisionFilter>::~hkLocalArray()
{
    hknpBSCustomCollisionFilter* data = m_data;
    if (m_localMemory == data)
    {
        for (int i = m_size - 1; i >= 0; --i)
            data[i].~hknpBSCustomCollisionFilter();
        m_size = 0;
    }

    int initial = m_initialCapacity;
    char* local = (char*)m_localMemory;
    initial = initial + initial * 4;
    int bytes = initial * 8 + 127;
    bytes &= 0xffffff80;
    hkLifoAllocator* lifo = (hkLifoAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    LifoAccessor* stack = static_cast<LifoAccessor*>(lifo);
    if (bytes > stack->slabSize() || local + aligned != stack->cur() || stack->firstNonLifoEnd() == local)
        hkLifoAllocator_slowBlockFree(lifo, local, aligned);
    else
        stack->setCur(local);

    data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpBSCustomCollisionFilter();

    int capacity = m_capacityAndFlags;
    m_size = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = (hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
        heap->bufFree(m_data, 40 * (capacity & 0x3fffffff));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dc0cd0

// @f4 0x141dc0df0
// hknpFixedClosestHitCollector::~hknpFixedClosestHitCollector
namespace f4m_141dc0e00 {
class Allocator_141dc0e00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141dc0e00 hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct EntryBuffer_141dc0e00 {
    uint8_t unk00[32];
};

struct BufferEntry_141dc0e00 {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryBuffer_141dc0e00* entries;
    uint32_t unk28;
    int32_t count;
};

void hknpFixedClosestHitCollector_dtor(BufferEntry_141dc0e00* object)
{
    object->unk28 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 96;
        Allocator_141dc0e00* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141dc0e00

// @f4 0x141dc0e50
// hknpFixedClosestHitCollector::operator delete   hknpfixedclosesthitcollector.h:29
namespace f4m_141dc0e60 {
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
void hknpFixedClosestHitCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace f4m_141dc0e60

// @f4 0x141dc0e90
// bhkCollisionQueryRequest::operator=
namespace f4m_141dc0ea0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_141dc0ea0;
struct Object2_141dc0ea0;

struct Object_141dc0ea0
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};

struct Object2_141dc0ea0
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// bhkCollisionQueryRequest::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): bhkCollisionQueryRequest::operator=)
void* bhkCollisionQueryRequest_op_assign(Object2_141dc0ea0* apArg1, Object_141dc0ea0* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    if (apArg2->m38 != 0)
    {
        HkAddReference(apArg2->m38);
    }
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m44 = apArg2->m44;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace f4m_141dc0ea0

// @f4 0x141dc1050
// bhkCollisionQueryRequest::Cancel   bhkcollisionquery.h:174
namespace f4m_141dc1060 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x4];
    int m44;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void bhkCollisionQueryRequest_Cancel(Object* apArg1)
{
    int* pFlags = &apArg1->m44;
    *pFlags |= 7;
    void* p = apArg1->m38;
    if (p != 0)
    {
        HkRemoveReference(p);
    }
    apArg1->m38 = 0;
}
}   // namespace f4m_141dc1060

// @f4 0x141dc11b0
// hkArrayBase<hknpShape const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dc11c0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141dc11c0

// @f4 0x141dc1210
// hkArrayBase<hknpClosestPointsQuery>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dc1220 {
class Object_141dc1220 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_141dc1220 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(Object2_141dc1220* buffer, Object_141dc1220* allocator)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x38;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141dc1220

// @f4 0x141dc1270
// hkArrayBase<hknpRayCastQuery>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dc1280 {
// src: PC_PDB_2019 0x0x141dc1280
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

struct Elem_141dc1280
{
	char m_pad[96];
};

template <typename T>
class hkArrayBase_141dc1280
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase_141dc1280<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141dc1280<Elem_141dc1280>;
}   // namespace f4m_141dc1280

// @f4 0x141dc12c0
// hkArrayBase<hknpShapeCastQuery>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dc12d0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

struct hknpShapeCastQuery
{
public:
	uint8_t raw[128];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc12d0
template <>
void hkArrayBase<hknpShapeCastQuery>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hknpShapeCastQuery));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc12d0

// @f4 0x141dc1320
// hkArrayBase<hkRotationf>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dc1330 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkRotationf { public: __m128 m_col0, m_col1, m_col2; };
typedef hkRotationf DynNodeCtx;

// src: PC_PDB_2019 0x141dc1330
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dc1330

// @f4 0x141dc1370
// hkArrayBase<hknpBSCustomCollisionFilter>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dc1380 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141dc1380
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t unk18;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141dc1380

// @f4 0x141dc1420
// hkArrayBase<hknpBSCustomCollisionFilter>::_expandOne   hkarray.inl:361
namespace f4m_141dc1430 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};

extern unsigned char DAT_142c4cf58[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void* hkArrayBase_expandOne(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m8 = 0xffff0001;
        sub->m10 = 4;
        sub->m0 = DAT_142c4cf58;
        sub->m18 = 0;
        sub->m20 = 0;
        sub->m24 = 0;
    }
    void* value5 = (uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40;
    apArg1->m8 = apArg1->m8 + 1;
    return value5;
}
}   // namespace f4m_141dc1430

// @f4 0x141dc14a0
// hkArrayBase<hknpShape const *>::_pushBack   hkarray.inl:274
namespace f4m_141dc14b0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpShape;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141dc14b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hknpShape*>::_pushBack(hkMemoryAllocator& alloc, const hknpShape* const& t);
}   // namespace f4m_141dc14b0

// @f4 0x141dc14f0
// hkArrayBase<hknpClosestPointsQuery>::_pushBack   hkarray.inl:274
namespace f4m_141dc1500 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpClosestPointsQuery {
    hknpClosestPointsQuery();
    const void* m_shape;
    uint64_t m_filterData;
    const void* m_filter;
    uint64_t m_shapeTagCodec;
    uint64_t m_collisionFilterInfo;
    uint64_t m_userData;
    float m_maxDistance;
    uint32_t m_pad;
};

// src: PC_PDB_2019 0x141dc1500
template <>
void hkArrayBase<hknpClosestPointsQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpClosestPointsQuery& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpClosestPointsQuery));
    ::new (static_cast<void*>(m_data + m_size)) hknpClosestPointsQuery(t);
    m_size++;
}
}   // namespace f4m_141dc1500

// @f4 0x141dc1580
// hkArrayBase<hknpRayCastQuery>::_pushBack   hkarray.inl:274
namespace f4m_141dc1590 {
// src: PC_PDB_2019 0x141dc1590

class hkMemoryAllocator { public: uint8_t pad[8]; };
extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* self, int size);

struct Query {
    uint64_t a, b, c, d;
    __m128 e, f, g;
    uint32_t tail;
};

struct Array {
    void* data;
    uint32_t size;
    uint32_t flags;
};

void PushBack(Array* self, hkMemoryAllocator& alloc, const Query& value)
{
    uint32_t cap = self->flags & 0x3fffffff;
    if (self->size == cap) hkArrayUtil_reserveMore(alloc, self, 0x60);
    int32_t idx = (int32_t)self->size;
    Query* dst = (Query*)((uint8_t*)self->data + (int64_t)idx * 0x60);
    if (dst) {
        dst->a = value.a; dst->b = value.b; dst->c = value.c; dst->d = value.d;
        dst->e = value.e; dst->f = value.f; dst->g = value.g;
        dst->tail = value.tail;
    }
    ++self->size;
}
}   // namespace f4m_141dc1590

// @f4 0x141dc1610
// hkArrayBase<hknpShapeCastQuery>::_pushBack   hkarray.inl:274
namespace f4m_141dc1620 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    hkVector4f() throw() {}
    hkVector4f(const hkVector4f& rhs) throw() : m_quad(rhs.m_quad) {}
    __m128 m_quad;
};

class hkcdRay
{
public:
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <typename T>
class hkPadSpu
{
public:
    hkPadSpu() throw() {}
    hkPadSpu(const hkPadSpu& rhs) throw() : m_storage(rhs.m_storage) {}
    T m_storage;
};

class hknpShape;
class hknpBody;

struct hknpCollisionQuery
{
    uint64_t m_filter;
    uint64_t m_filterData;
    uint64_t m_userData;
    uint64_t m_flags;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dc1620
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    T* p = m_data;
    p += m_size;
    new (p) T(e);
    m_size++;
}

template void hkArrayBase<hknpShapeCastQuery>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeCastQuery& e);
}   // namespace f4m_141dc1620

// @f4 0x141dc16c0
// hkArrayBase<hkRotationf>::_pushBack   hkarray.inl:274
namespace f4m_141dc16d0 {
class Allocator_141dc0e00;

struct Object_141dc16d0
{
    __m128 unk00;   
    __m128 unk10;   
    __m128 unk20;   
};

struct EntryArray_141dc16d0
{
    Object_141dc16d0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern Allocator_141dc0e00 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArrayBase_pushBack(EntryArray_141dc16d0* array, void* allocator, const Object_141dc16d0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, 0x30);

    Object_141dc16d0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;

    ++array->size;
}
}   // namespace f4m_141dc16d0

// @f4 0x141dc1780
// hkArrayBase<hknpBSCustomCollisionFilter>::clear   hkarray.inl:90
namespace f4m_141dc1790 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141dc1790
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    unsigned char m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual ~hknpBSCustomCollisionFilter();

    uint64_t unk18;
    uint64_t unk20;
};

template void hkArrayBase<hknpBSCustomCollisionFilter>::clear();
}   // namespace f4m_141dc1790

// @f4 0x141dc17f0
// hkArray<hknpShape const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dc1800 {
// src: PC_PDB_2019 0x141dc1800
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

struct BodyIdPair_141dc1800
{
	char m_pad[8];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<BodyIdPair_141dc1800, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141dc1800

// @f4 0x141dc1850
// hkArray<hknpClosestPointsQuery,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dc1860 {
// src: PC_PDB_2019 0x141dc1860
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

struct Elem_141dc1860
{
	char m_pad[56];
};

template <typename T, typename A>
class hkArray_141dc1860
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_141dc1860<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_141dc1860<Elem_141dc1860, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141dc1860

// @f4 0x141dc18b0
// hkArray<hknpRayCastQuery,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dc18c0 {
// src: PC_PDB_2019 0x0x141dc18c0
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

struct Elem_141dc18c0
{
	char m_pad[96];
};

template <typename T, typename A>
class hkArray_141dc18c0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray_141dc18c0<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_141dc18c0<Elem_141dc18c0, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141dc18c0

// @f4 0x141dc1910
// hkArray<hknpShapeCastQuery,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dc1920 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArray_clearAndDeallocate(Object* apArg1)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) * 0x80);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace f4m_141dc1920

// @f4 0x141dc1970
// hkArray<hkRotationf,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dc1980 {
// Vftable of the Havok heap allocator. Slot 4 frees a previously allocated block.
struct hkContainerHeapAllocatorVtable {
    unsigned char reserved[0x20];
    void (*bufFree)(void* allocator, void* block, unsigned int byteCount);
};

struct hkContainerHeapAllocator {
    hkContainerHeapAllocatorVtable* vftable;
};

extern "C" hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkRotationf {
public:
    unsigned char storage[0x30];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    void clearAndDeallocate();
};

void hkArray<hkRotationf, hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x141dc1980
{
    int capacityAndFlags = this->m_capacityAndFlags;
    hkArray* self = this;
    this->m_size = 0;

    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vftable->bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data,
                                       48 * (capacityAndFlags & 0x3FFFFFFF));
        self->m_data = nullptr;
        self->m_capacityAndFlags = 0x80000000;
    } else {
        this->m_data = nullptr;
        this->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141dc1980

// @f4 0x141dc19d0
// hkArray<hknpBSCustomCollisionFilter,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dc19e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpBSCustomCollisionFilter {
public:
    virtual ~hknpBSCustomCollisionFilter();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 0x141dc19e0
template <>
void hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141dc19e0

// @f4 0x141dc1a70
// hkArray<hknpBSCustomCollisionFilter,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141dc1a80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// hknpBSCustomCollisionFilter's vtable
extern unsigned char DAT_142c4cf58[];
// the container heap allocator instance
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

class hknpBSCustomCollisionFilter
{
public:
    void* vtable;
    unsigned int m_memSizeAndRefCount;
    uint8_t padc[0x4];
    unsigned char m_type; // hknpCollisionFilter
    unsigned __int64 CollideAgainstLayers;
    int CustomFilter;
    bool IgnoreNoCollisionFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x141dc1a80
template <>
hknpBSCustomCollisionFilter& hkArray<hknpBSCustomCollisionFilter, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBSCustomCollisionFilter));
    }
    if (&m_data[m_size] != 0)
    {
        hknpBSCustomCollisionFilter* filter = &m_data[m_size];
        filter->m_memSizeAndRefCount = 0xffff0001;
        filter->m_type = 4;
        filter->vtable = DAT_142c4cf58;
        filter->CollideAgainstLayers = 0;
        filter->CustomFilter = 0;
        filter->IgnoreNoCollisionFlag = false;
    }
    hknpBSCustomCollisionFilter* added = &m_data[m_size];
    m_size = m_size + 1;
    return *added;
}
}   // namespace f4m_141dc1a80

// @f4 0x141dc1bc0
// hkArray<hknpShape const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dc1bd0 {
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
}   // namespace f4m_141dc1bd0

// @f4 0x141dc1c20
// hkArray<hknpClosestPointsQuery,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dc1c30 {
inline void* operator new(size_t, void* p) throw() { return p; }

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hknpClosestPointsQuery
{
    uint64_t q[7];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1c30
template <>
void hkArray<hknpClosestPointsQuery>::pushBack(const hknpClosestPointsQuery& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpClosestPointsQuery));
    new (&m_data[m_size]) hknpClosestPointsQuery(e);
    ++m_size;
}
}   // namespace f4m_141dc1c30

// @f4 0x141dc1cb0
// hkArray<hknpRayCastQuery,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dc1cc0 {
class Allocator_141dc0e00;

struct Object_141dc1cc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint64_t unk58;
};

struct EntryArray_141dc1cc0
{
    Object_141dc1cc0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator_141dc0e00 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack_2(EntryArray_141dc1cc0* array, const Object_141dc1cc0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    Object_141dc1cc0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
        slot->unk30 = entry->unk30;
        slot->unk40 = entry->unk40;
        slot->unk50 = entry->unk50;
    }

    array->size++;
}
}   // namespace f4m_141dc1cc0

// @f4 0x141dc1d40
// hkArray<hknpShapeCastQuery,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dc1d50 {
class Allocator_141dc0e00;

struct Object_141dc1d50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
};

struct EntryArray_141dc1d50
{
    Object_141dc1d50* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Allocator_141dc0e00 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack_3(EntryArray_141dc1d50* array, const Object_141dc1d50* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x80);

    Object_141dc1d50* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
        slot->unk18 = entry->unk18;
        slot->unk20 = entry->unk20;
        slot->unk30 = entry->unk30;
        slot->unk40 = entry->unk40;
        slot->unk50 = entry->unk50;
        slot->unk60 = entry->unk60;
        slot->unk64 = entry->unk64;
        slot->unk68 = entry->unk68;
        slot->unk70 = entry->unk70;
    }

    array->size++;
}
}   // namespace f4m_141dc1d50

// @f4 0x141dc1df0
// hkArray<hkRotationf,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141dc1e00 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void pushBackUnchecked(const T& e)
    {
        m_data[m_size] = e;
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141dc1e00
template <>
void hkArray<hkRotationf, hkContainerHeapAllocator>::pushBack(const hkRotationf& e)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkRotationf));
    pushBackUnchecked(e);
}
}   // namespace f4m_141dc1e00

// @f4 0x142af8670
// `anonymous namespace'::`dynamic initializer for 'ClosestRequestA''   bhkcollisionquery.cpp:285
namespace f4m_142af8680 {
// src: PC_PDB_2019 0x142af8680
// Dynamic initializer of the anonymous-namespace ClosestRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry DAT_14655a3c0[255];
extern __m128 DAT_143828470;

void destroy_ClosestRequestA();
void atexit_f(void (*callback)());

void init_ClosestRequestA()
{
    __m128 zero = DAT_143828470;
    RequestEntry* entry = DAT_14655a3c0;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_f(&destroy_ClosestRequestA);
}
}   // namespace f4m_142af8680

// @f4 0x142af86d0
// `anonymous namespace'::`dynamic initializer for 'ClosestResultA''   bhkcollisionquery.cpp:286
namespace f4m_142af86e0 {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult DAT_14655f3c0[256];

// src: PC_PDB_2019 0x142af86e0
void InitializeClosestResultA()
{
    ::new (DAT_14655f3c0) hknpCollisionResult[256];
}
}   // namespace f4m_142af86e0

// @f4 0x142af8790
// `anonymous namespace'::`dynamic initializer for 'RayCastRequestA''   bhkcollisionquery.cpp:249
namespace f4m_142af87a0 {
// src: PC_PDB_2019 0x142af87a0
// Dynamic initializer of the anonymous-namespace RayCastRequestA pool
// (BSHavok/bhkCollisionQuery.cpp).

struct RequestEntry
{
    __m128 from;          // +0x00
    __m128 to;            // +0x10
    __m128 unset;         // +0x20
    void* owner;          // +0x30
    void* filter;         // +0x38
    unsigned int state;   // +0x40
    unsigned int type;    // +0x44
    unsigned int handle;  // +0x48
    unsigned int pad;     // +0x4c
};

extern RequestEntry DAT_1465443c0[255];
extern __m128 DAT_143828470;

void destroy_RayCastRequestA();
void atexit_f(void (*callback)());

void init_RayCastRequestA()
{
    __m128 zero = DAT_143828470;
    RequestEntry* entry = DAT_1465443c0;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_f(&destroy_RayCastRequestA);
}
}   // namespace f4m_142af87a0

// @f4 0x142af87f0
// `anonymous namespace'::`dynamic initializer for 'RayCastResultA''   bhkcollisionquery.cpp:250
namespace f4m_142af8800 {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult DAT_1465493c0[256];

// src: PC_PDB_2019 0x142af86e0
void init_RayCastResultA()
{
    ::new (DAT_1465493c0) hknpCollisionResult[256];
}
}   // namespace f4m_142af8800

// @f4 0x142af88b0
// `anonymous namespace'::`dynamic initializer for 'RequestBufferALock''   bhkcollisionquery.cpp:34
namespace f4m_142af88c0 {
extern unsigned char DAT_1465443b0[];
void BSReadWriteLock_ctor(void*);

void init_RequestBufferALock()
{
    BSReadWriteLock_ctor(DAT_1465443b0);
}
}   // namespace f4m_142af88c0

// @f4 0x142af88c0
// `anonymous namespace'::`dynamic initializer for 'ShapeCastRequestA''   bhkcollisionquery.cpp:267
namespace f4m_142af88d0 {
// src: PC_PDB_2019 0x142af88d0
// Dynamic initializer of the 255-entry request pool in bhkCollisionQuery.cpp.

struct RequestEntry
{
    __m128 from;          // 0x00
    __m128 to;            // 0x10
    __m128 unset;         // 0x20
    void* owner;          // 0x30
    void* filter;         // 0x38
    unsigned int state;   // 0x40
    unsigned int type;    // 0x44
    unsigned int handle;  // 0x48
    unsigned int pad;     // 0x4c
};

extern RequestEntry DAT_14654f3c0[255];
extern __m128 DAT_143828470;

void destroy_ShapeCastRequestA();
void atexit_f(void (*callback)());

void init_ShapeCastRequestA()
{
    __m128 zero = DAT_143828470;
    RequestEntry* entry = DAT_14654f3c0;
    int remaining = 255;

    do
    {
        --remaining;
        entry->from = zero;
        entry->to = zero;
        entry->owner = 0;
        entry->filter = 0;
        entry->state = 0;
        entry->handle = 0xffffffff;
        entry->type = 7;
        ++entry;
    } while (remaining >= 0);

    atexit_f(&destroy_ShapeCastRequestA);
}
}   // namespace f4m_142af88d0

// @f4 0x142af8920
// `anonymous namespace'::`dynamic initializer for 'ShapeCastResultA''   bhkcollisionquery.cpp:268
namespace f4m_142af8930 {
// src: reasoned from the collision result's invalid body and material identifiers.
struct hknpBodyIdTag;
struct hknpMaterialIdTag;
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdTag> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdTag> hknpMaterialId;

// src: PC_PDB_2019, with field names inferred from the collision result layout.
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() throw();

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        uint32_t shapeKey;
        uint32_t collisionFilterInfo;
        uint64_t userData;
    };

    hknpCollisionResult() throw()
    {
        querySpecificData = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e+38f;
        queryBodyInfo.bodyId = hknpBodyId::invalid();
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.materialId = hknpMaterialId::invalid();
        queryBodyInfo.collisionFilterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId = hknpBodyId::invalid();
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.materialId = hknpMaterialId::invalid();
        hitBodyInfo.collisionFilterInfo = 0;
        hitBodyInfo.userData = 0;
    }

    hkVector4f position;
    hkVector4f normal;
    float fraction;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t querySpecificData;
};

extern hknpCollisionResult DAT_1465543c0[256];

// src: PC_PDB_2019 0x142af86e0
void init_ShapeCastResultA()
{
    ::new (DAT_1465543c0) hknpCollisionResult[256];
}
}   // namespace f4m_142af8930

// @f4 0x142af89e0
// `anonymous namespace'::`dynamic initializer for 'bDrawVDBClosestResults''   bhkcollisionquery.cpp:41
namespace f4m_142af89f0 {
// Static initializer: with the thread's context value temporarily set to 99, registers the setting at
// DAT_143854f60 with the INI setting collection, then queues its exit-time teardown.

extern __declspec(thread) int32_t etMemContextS;

struct SettingCollectionBase
{
	virtual void Unk00();
	virtual void AddSetting(void* a_setting);
};

extern SettingCollectionBase* SettingT_pCollection;

struct SettingData
{
	uint64_t unk00;  // 00
};

extern SettingData DAT_143854f60;

void SettingT_InitCollection();
void destroy_bDrawVDBClosestResults();
int atexit_f(void (*a_func)());

void init_bDrawVDBClosestResults()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->AddSetting(&DAT_143854f60);
	etMemContextS = saved;
	atexit_f(destroy_bDrawVDBClosestResults);
}
}   // namespace f4m_142af89f0

// @f4 0x142af8a40
// `anonymous namespace'::`dynamic initializer for 'bDrawVDBContactResults''   bhkcollisionquery.cpp:40
namespace f4m_142af8a50 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143854f48;   // INISetting "bDrawVDBContactResults:CollisionQuery"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDrawVDBContactResults();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBContactResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBContactResults:CollisionQuery" (the key of the setting at DAT_143854f48)
void InitINISetting_bDrawVDBContactResults_CollisionQuery()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143854f48);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDrawVDBContactResults);
}
}   // namespace f4m_142af8a50

// @f4 0x142af8aa0
// `anonymous namespace'::`dynamic initializer for 'bDrawVDBRaycastResults''   bhkcollisionquery.cpp:39
namespace f4m_142af8ab0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143854f30;   // INISetting "bDrawVDBRaycastResults:CollisionQuery"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bDrawVDBRaycastResults();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawVDBRaycastResults:CollisionQuery": registers it with the INISettingCollection.
// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at DAT_143854f30)
void InitINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143854f30);
    etMemContextS = uiSaved;
    atexit_f(destroy_bDrawVDBRaycastResults);
}
}   // namespace f4m_142af8ab0

// @f4 0x142af8b00
// `anonymous namespace'::`dynamic initializer for 'bForceToPPU''   bhkcollisionquery.cpp:37
namespace f4m_142af8b10 {
struct INISetting;

struct INISettings
{
    virtual void Destroy();
    virtual void Add(INISetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern INISettings* SettingT_pCollection;
extern INISetting DAT_143854f18;

void SettingT_InitCollection();
void destroy_bForceToPPU();
int atexit_f(void (*cleanup)());

int init_bForceToPPU()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143854f18);
    *context = previous;

    return atexit_f(destroy_bForceToPPU);
}
}   // namespace f4m_142af8b10

// @f4 0x142af8b60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af8b70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af8b70

// @f4 0x142af8b80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af8b90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465653c4;
extern float DAT_1465653c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465653c4 = fBS2HkScaleSC_f;
	DAT_1465653c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af8b90

// @f4 0x142c00470
// `anonymous namespace'::`dynamic atexit destructor for 'ClosestRequestA''
namespace f4m_142c00480 {
struct RefObject_142c00480
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot_142c00480
{
    RefObject_142c00480* object;
    uint8_t unk08[0x48];
};

extern Slot_142c00480 DAT_14655f3f8;

void destroy_ClosestRequestA()
{
    int remaining = 0xff;
    Slot_142c00480* slot = &DAT_14655f3f8;
    do
    {
        RefObject_142c00480* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace f4m_142c00480

// @f4 0x142c004f0
// `anonymous namespace'::`dynamic atexit destructor for 'RayCastRequestA''
namespace f4m_142c00500 {
struct RefObject_142c00500
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot_142c00500
{
    RefObject_142c00500* object;
    uint8_t unk08[0x48];
};

extern Slot_142c00500 DAT_1465493f8;

void destroy_RayCastRequestA()
{
    int remaining = 0xff;
    Slot_142c00500* slot = &DAT_1465493f8;
    do
    {
        RefObject_142c00500* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace f4m_142c00500

// @f4 0x142c00570
// `anonymous namespace'::`dynamic atexit destructor for 'ShapeCastRequestA''
namespace f4m_142c00580 {
struct RefObject_142c00580
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot_142c00580
{
    RefObject_142c00580* object;
    uint8_t unk08[0x48];
};

extern Slot_142c00580 DAT_1465543f8;

void destroy_ShapeCastRequestA()
{
    int remaining = 0xff;
    Slot_142c00580* slot = &DAT_1465543f8;
    do
    {
        RefObject_142c00580* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace f4m_142c00580

// @f4 0x142c005f0
// `anonymous namespace'::`dynamic atexit destructor for 'bDrawVDBClosestResults''
namespace f4m_142c00600 {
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
extern void* DAT_143854f60;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawVDBClosestResults:CollisionQuery" (the key of the setting at DAT_143854f60)
void DestroyINISetting_bDrawVDBClosestResults_CollisionQuery()
{
	DAT_143854f60 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143854f60));
	Setting_dtor(&DAT_143854f60);
}
}   // namespace f4m_142c00600

// @f4 0x142c00630
// `anonymous namespace'::`dynamic atexit destructor for 'bDrawVDBContactResults''
namespace f4m_142c00640 {
struct IniSetting
{
    const void* dispatch;
};

struct IniSettingCollection
{
    virtual void Destroy();
    virtual bool Register(IniSetting* setting);
    virtual bool Unregister(IniSetting* setting);
};

extern const void* DAT_142c4a930[];
extern IniSetting DAT_143854f48;
extern IniSettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(IniSetting* setting);

void destroy_bDrawVDBContactResults()
{
    DAT_143854f48.dispatch = DAT_142c4a930;
    SettingT_InitCollection();
    SettingT_pCollection->Unregister(&DAT_143854f48);
    return Setting_dtor(&DAT_143854f48);
}
}   // namespace f4m_142c00640

// @f4 0x142c00670
// `anonymous namespace'::`dynamic atexit destructor for 'bDrawVDBRaycastResults''
namespace f4m_142c00680 {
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
extern void* DAT_143854f30;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at DAT_143854f30)
void DestroyINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
	DAT_143854f30 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143854f30));
	Setting_dtor(&DAT_143854f30);
}
}   // namespace f4m_142c00680

// @f4 0x142c006b0
// `anonymous namespace'::`dynamic atexit destructor for 'bForceToPPU''
namespace f4m_142c006c0 {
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
extern void* DAT_143854f18;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bForceToPPU:CollisionQuery" (the key of the setting at DAT_143854f18)
void DestroyINISetting_bForceToPPU_CollisionQuery()
{
	DAT_143854f18 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143854f18));
	Setting_dtor(&DAT_143854f18);
}
}   // namespace f4m_142c006c0
