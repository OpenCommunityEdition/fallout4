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
