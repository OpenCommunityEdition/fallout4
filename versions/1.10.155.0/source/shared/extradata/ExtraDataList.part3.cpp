#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140092240
// ExtraDataList::SetLightFOV   extradatalist.cpp:15528
namespace f4m_140092240 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = ExtraLightDataStruct_fDefaultFOV;
        fFade = ExtraLightDataStruct_fDefaultFade;
        fEndDistanceCap = ExtraLightDataStruct_fDefaultEndDistanceCap;
        fShadowDepthBias = ExtraLightDataStruct_fDefaultShadowDepthBias;
        fNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
        fVolumetricIntensity = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    __forceinline bool IsDefault() const throw()
    {
        return fFOV == ExtraLightDataStruct_fDefaultFOV && ExtraLightDataStruct_fDefaultFade == fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias && ExtraLightDataStruct_fDefaultSpotNearClip == fNearClip &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fVolumetricIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightFOV(float afFOV);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x140092240
void ExtraDataList::SetLightFOV(float afFOV)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fFOV = afFOV;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afFOV != 0.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fFOV = afFOV;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace f4m_140092240

// @f4 0x140092460
// ExtraDataList::SetLightFade   extradatalist.cpp:15557
namespace f4m_140092460 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = etMemContextS;
        etMemContextS = aContext;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
}

extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock)
    {
        pLock = &arLock;
        pLock->LockForWrite();
    }

    void Leave()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
};

class BSExtraData
{
public:
    BSExtraData(uint8_t acType)
        : pNext(0)
        , usFlags(0)
        , cType(acType)
    {
    }

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData()
        : BSExtraData(0x91)
        , fFOV(ExtraLightDataStruct_fDefaultFOV)
        , fFade(ExtraLightDataStruct_fDefaultFade)
        , fEndDistanceCap(ExtraLightDataStruct_fDefaultEndDistanceCap)
        , fShadowDepthBias(ExtraLightDataStruct_fDefaultShadowDepthBias)
        , fRadius(ExtraLightDataStruct_fDefaultSpotNearClip)
        , fNearClip(ExtraLightDataStruct_fDefaultVolumetricLightIntensity)
    {
    }

    virtual ~ExtraLightData();

    void* operator new(size_t auiSize)
    {
        return AllocateMemory(auiSize);
    }

    bool IsDefault() const
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV &&
               ExtraLightDataStruct_fDefaultFade == fFade &&
               ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias &&
               ExtraLightDataStruct_fDefaultSpotNearClip == fRadius &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fNearClip;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fRadius;
    float fNearClip;
};

class BaseExtraList
{
public:
    BSExtraData* UnlinkExtra(uint8_t acType);

    void* pHead;
    void* pPresenceBitfield;
    uint64_t unk10;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* ExtraDataList_GetExtraData(uint8_t acType);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetLightFade(float afFade);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140092460
void ExtraDataList::SetLightFade(float afFade)
{
    AllocationContextScope kContext;
    kContext.Enter(0x5e);

    ExtraLightData* pLightData = static_cast<ExtraLightData*>(ExtraDataList_GetExtraData(0x91));
    if (pLightData)
    {
        pLightData->fFade = afFade;
        if (pLightData->IsDefault())
        {
            BSAutoWriteLock kLock;
            kLock.Enter(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pLightData->cType);
            if (pRemoved)
                delete pRemoved;
            kLock.Leave();
        }
    }
    else if (afFade != 0.0f)
    {
        ExtraLightData* pCreated = new ExtraLightData();
        pCreated->fFade = afFade;
        AddExtra(pCreated);
    }

    kContext.Leave();
}
}   // namespace f4m_140092460

// @f4 0x1400928c0
// ExtraDataList::SetLightShadowDepthBias   extradatalist.cpp:15615
namespace f4m_1400928c0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct BSExtraData
{
    explicit BSExtraData(uint8_t aucType) throw() : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData() throw();
    void DeleteThis() throw() { delete this; }
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

extern float ExtraLightDataStruct_fDefaultFOV, ExtraLightDataStruct_fDefaultFade, ExtraLightDataStruct_fDefaultEndDistanceCap, ExtraLightDataStruct_fDefaultShadowDepthBias, ExtraLightDataStruct_fDefaultSpotNearClip, ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() throw() : BSExtraData(0x91)
    {
        fFOV = ExtraLightDataStruct_fDefaultFOV;
        fFade = ExtraLightDataStruct_fDefaultFade;
        fEndDistanceCap = ExtraLightDataStruct_fDefaultEndDistanceCap;
        fShadowDepthBias = ExtraLightDataStruct_fDefaultShadowDepthBias;
        fNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
        fVolumetricIntensity = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }
    virtual ~ExtraLightData() throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    __forceinline bool IsDefault() const throw()
    {
        return ExtraLightDataStruct_fDefaultFOV == fFOV && ExtraLightDataStruct_fDefaultFade == fFade && ExtraLightDataStruct_fDefaultEndDistanceCap == fEndDistanceCap &&
               ExtraLightDataStruct_fDefaultShadowDepthBias == fShadowDepthBias && ExtraLightDataStruct_fDefaultSpotNearClip == fNearClip &&
               ExtraLightDataStruct_fDefaultVolumetricLightIntensity == fVolumetricIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fNearClip;
    float fVolumetricIntensity;
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    void* pTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    void SetLightShadowDepthBias(float afShadowDepthBias);

    void* vfptr;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

extern BSExtraData* BaseExtraList_UnlinkExtra(BaseExtraList* self, uint8_t acType) throw();  // BaseExtraList::UnlinkExtra
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

// src: PC_PDB_2019 0x1400928c0
void ExtraDataList::SetLightShadowDepthBias(float afShadowDepthBias)
{
    ScopedMemoryContext scope(0x5e);
    ExtraLightData* pExtra = (ExtraLightData*)GetByType(0x91);
    if (pExtra)
    {
        pExtra->fShadowDepthBias = afShadowDepthBias;
        if (pExtra->IsDefault())
        {
            BSAutoWriteLock lock(&kExtraRWLock);
            BSExtraData* pOld = BaseExtraList_UnlinkExtra(&kExtraData, pExtra->ucType);
            if (pOld)
                pOld->DeleteThis();
        }
    }
    else if (afShadowDepthBias != 1.0f)
    {
        pExtra = new ExtraLightData;
        pExtra->fShadowDepthBias = afShadowDepthBias;
        ExtraDataList_AddExtra(this, pExtra);
    }
}
}   // namespace f4m_1400928c0

// @f4 0x140092af0
// ExtraDataList::SetLightSpotNearClip   extradatalist.cpp:15648
namespace f4m_140092af0 {
extern __declspec(thread) int32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);

struct ThreadMemoryContextScope {
    int32_t previousContext;

    void Enter(int32_t context) {
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previousContext;
    }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockWord;
};

struct WriteLockGuard {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& lock) {
        pLock = &lock;
        pLock->LockForWrite();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }
};

class BSExtraData {
public:
    virtual void Release(uint32_t flags);

    BSExtraData(uint8_t type) : pNext(0), usPad10(0), cType(type) {}

    BSExtraData* pNext;
    uint16_t usPad10;
    uint8_t cType;
    uint8_t cPad13;
    uint32_t uiPad14;
};

class ExtraLightData : public BSExtraData {
public:
    virtual void Release(uint32_t flags);

    ExtraLightData() : BSExtraData(0x91) {}

    float fField18;
    float fField1C;
    float fField20;
    float fField24;
    float fSpotNearClip;
    float fField2C;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    void SetLightSpotNearClip(float afSpotNearClip);

    uint64_t refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* list, uint8_t type);

// src: PC_PDB_2019 0x140092af0
void ExtraDataList::SetLightSpotNearClip(float afSpotNearClip) {
    ThreadMemoryContextScope memScope;
    memScope.Enter(0x5e);

    ExtraLightData* pExtra = static_cast<ExtraLightData*>(ExtraDataList_GetExtraData(this, 0x91));
    if (pExtra) {
        pExtra->fSpotNearClip = afSpotNearClip;
        if (ExtraLightDataStruct_fDefaultFOV == pExtra->fField18 &&
            ExtraLightDataStruct_fDefaultFade == pExtra->fField1C &&
            ExtraLightDataStruct_fDefaultEndDistanceCap == pExtra->fField20 &&
            ExtraLightDataStruct_fDefaultShadowDepthBias == pExtra->fField24 &&
            ExtraLightDataStruct_fDefaultSpotNearClip == afSpotNearClip &&
            ExtraLightDataStruct_fDefaultVolumetricLightIntensity == pExtra->fField2C)
        {
            WriteLockGuard lockGuard;
            lockGuard.Enter(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->cType);
            if (pRemoved) {
                pRemoved->Release(1);
            }
            lockGuard.Leave();
        }
    } else if (afSpotNearClip != 0.0f) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* pMem = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(ExtraLightData), 0, false);
        ExtraLightData* pNew;
        if (pMem) {
            pNew = new (pMem) ExtraLightData();
            pNew->fField18 = ExtraLightDataStruct_fDefaultFOV;
            pNew->fField1C = ExtraLightDataStruct_fDefaultFade;
            pNew->fField20 = ExtraLightDataStruct_fDefaultEndDistanceCap;
            pNew->fField24 = ExtraLightDataStruct_fDefaultShadowDepthBias;
            pNew->fSpotNearClip = ExtraLightDataStruct_fDefaultSpotNearClip;
            pNew->fField2C = ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
        } else {
            pNew = 0;
        }
        pNew->fSpotNearClip = afSpotNearClip;
        AddExtra(pNew);
    }

    memScope.Leave();
}
}   // namespace f4m_140092af0

// @f4 0x140099ec0
// ExtraDataList::SetWaterCurrentLinearVelocity   extradatalist.cpp:16545
namespace f4m_140099ec0 {
// src: PC_PDB_2019 0x140099ec0
// ExtraDataList::SetWaterCurrentLinearVelocity: stores a water current's linear velocity in the reference's current
// action array, creating the array only for a non-zero velocity, and adding a new action if there is none yet.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    bool operator==(const NiPoint3& arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }

    float x;    // 00
    float y;    // 04
    float z;    // 08
};

// NiPoint3::ZERO (not in the shared symbol map yet)
extern const NiPoint3 NiPoint3_ZERO;

namespace BSCurrent {

    // src: PC_PDB_2019 (BSCurrent::Velocities)
    class Velocities
    {
    protected:
        static void SetVel(const __m128& arIn, __m128& arOut);

        __m128 vLinear;     // 00
    };

    // src: PC_PDB_2019 (BSCurrent::Action)
    class Action : public Velocities
    {
    public:
        enum TYPE
        {
            LINEAR = 0
        };

        void SetLinearVelocity(const __m128& arVel) { SetVel(arVel, vLinear); }
    };

    // src: PC_PDB_2019 (BSCurrent::ActionArray)
    class ActionArray
    {
    public:
        Action* GetFirstActionOfType(Action::TYPE aeType, Action* apAfter) const;
        Action* Add(const __m128& arLinear, const __m128& arAngular);
    };
}

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool abCreate, unsigned int auiFlags);
    void SetWaterCurrentLinearVelocity(const NiPoint3& arVelocity);
};

void ExtraDataList::SetWaterCurrentLinearVelocity(const NiPoint3& arVelocity)
{
    BSCurrent::ActionArray* pArray = GetWaterCurrentActionArray(!(NiPoint3_ZERO == arVelocity), 0x400);
    if (pArray)
    {
        BSCurrent::Action* pAction = pArray->GetFirstActionOfType(BSCurrent::Action::LINEAR, 0);
        __m128 vel;
        vel.m128_f32[0] = arVelocity.x;
        vel.m128_f32[1] = arVelocity.y;
        vel.m128_f32[2] = arVelocity.z;
        vel.m128_f32[3] = 0.0f;
        if (!pAction)
        {
            __m128 zero = _mm_setzero_ps();
            pArray->Add(vel, zero);
        }
        else
        {
            pAction->SetLinearVelocity(vel);
        }
    }
}
}   // namespace f4m_140099ec0

// @f4 0x14009a330
// ExtraDataList::SetWaterCurrentZoneLinearVelocity   extradatalist.cpp:16725
namespace f4m_14009a330 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Vec3_14009a330
{
    float x, y, z;
};

class Node_FUN_1400aa320
{
public:
    Node_FUN_1400aa320() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    char pad[0x64];
    float x, y, z;
};

class Owner_14009a330
{
public:
    Node_FUN_1400aa320* ExtraDataList_GetExtraData(uint8_t type);
    void ExtraDataList_AddExtra(Node_FUN_1400aa320* node);
    void ExtraDataList_SetWaterCurrentZoneLinearVelocity(const Vec3_14009a330* v);
};

void Owner_14009a330::ExtraDataList_SetWaterCurrentZoneLinearVelocity(const Vec3_14009a330* v)
{
    Node_FUN_1400aa320* node = ExtraDataList_GetExtraData(0xab);
    if (!node)
    {
        if (v->x == NiPoint3_ZERO && v->y == DAT_145c08da4 && v->z == DAT_145c08da8)
            return;
        node = new Node_FUN_1400aa320();
        ExtraDataList_AddExtra(node);
        if (!node)
            return;
    }
    node->x = v->x;
    node->y = v->y;
    node->z = v->z;
}
}   // namespace f4m_14009a330

// @f4 0x14009af60
// ExtraDataList::SetProjectedDecalWidthScale   extradatalist.cpp:17243
namespace f4m_14009af60 {
// src: PC_PDB_2019 0x14009af60
// ExtraDataList::SetProjectedDecalWidthScale(float afScale)

extern "C" {
    void* ExtraDataList_GetExtraData(void*, unsigned char) throw();
    void* BaseExtraList_UnlinkExtra(void*, unsigned char) throw();
    void  BSReadWriteLock_LockForWrite(void*) throw();
    void  BSReadWriteLock_UnlockWrite(void*) throw();
    void  MemoryManager_UpdateInitState(char*, unsigned int*) throw();
    void* MemoryManager_Allocate(void*, unsigned long long, unsigned int, bool) throw();
    void* ExtraDataList_AddExtra(void*, void*) throw();
    char  DAT_142c52908[];
}
extern float DAT_142c48d60;
extern char  DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct ExtraProjectedDecalData {
    void**        vtbl;
    unsigned long long refCount;
    unsigned short flags;
    unsigned char  type;
    unsigned char  pad13;
    unsigned int   pad14;
    float          width;
    float          height;
};

struct WriteGuard {
    void* p;
    WriteGuard(void* p) : p(p) { BSReadWriteLock_LockForWrite(p); }
    ~WriteGuard() throw() { if (p) BSReadWriteLock_UnlockWrite(p); }
};

class ExtraDataList {
public:
    void SetProjectedDecalWidthScale(float afScale) throw();
private:
    char pad0[8];
    char extraData[0x18];
    char lock[8];
};

void ExtraDataList::SetProjectedDecalWidthScale(float afScale) throw()
{
    ExtraProjectedDecalData* d = (ExtraProjectedDecalData*)ExtraDataList_GetExtraData(this, 0xbe);
    if (d) {
        float one = DAT_142c48d60;
        d->width = afScale;
        if (afScale == one && d->height == one) {
            WriteGuard guard(&this->lock);
            void* unlinked = BaseExtraList_UnlinkExtra(&this->extraData, d->type);
            if (unlinked) {
                void** vt = *(void***)unlinked;
                ((void (*)(void*, int))vt[0])(unlinked, 1);
            }
        }
        return;
    }
    if (afScale == DAT_142c48d60)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* p = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    ExtraProjectedDecalData* nd;
    if (p) {
        nd = (ExtraProjectedDecalData*)p;
        nd->refCount = 0;
        nd->flags = 0;
        unsigned char* ptype = &nd->type;
        *ptype = 0xbe;
        void*** pvt = &nd->vtbl;
        *pvt = (void**)DAT_142c52908;
        nd->height = 1.0f;
        nd->width = 1.0f;
    } else {
        nd = 0;
    }
    nd->width = afScale;
    ExtraDataList_AddExtra(this, nd);
}
}   // namespace f4m_14009af60

// @f4 0x14009b080
// ExtraDataList::SetProjectedDecalHeightScale   extradatalist.cpp:17262
namespace f4m_14009b080 {
// src: PC_PDB_2019 0x14009b080
// A scale of one means the extra data is not needed; the constant lives in the game's data segment.
extern "C" float DAT_142c48d60;
extern "C" unsigned int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c52908[];

struct BSIntrusiveRefCounted {
    void* refCount;
};

struct BSExtraData {
    void* volatile vftable;
    BSExtraData* volatile next;
    volatile unsigned short field10;
    volatile unsigned char type;
};

struct Deletable {
    virtual ~Deletable();
};

struct ExtraProjectedDecalData : BSExtraData {
    volatile float width;
    volatile float height;
};

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct BaseExtraList {
    void* BaseExtraList_UnlinkExtra(unsigned char type);
    unsigned char pad[0x18];
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetByType(unsigned char type);
    void ExtraDataList_AddExtra(void* extra);
    void SetProjectedDecalHeightScale(float afScale); // src: PC_PDB_2019 0x14009b080
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Keeps the lock pointer for the write-unlock after the extra has been removed.
struct LockHolder {
    explicit LockHolder(BSReadWriteLock* lock) : ptr(lock) {}
    void Lock() { ptr->LockForWrite(); }
    void Unlock() { if (ptr) ptr->UnlockWrite(); }
    BSReadWriteLock* ptr;
};

void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);

void ExtraDataList::SetProjectedDecalHeightScale(float afScale)
{
    BSExtraData* existing = GetByType(0xbe);
    if (existing) {
        ExtraProjectedDecalData* decal = static_cast<ExtraProjectedDecalData*>(existing);
        float defaultScale = DAT_142c48d60;
        decal->height = afScale;
        if (defaultScale != *(float*)&decal->width || defaultScale != afScale)
            return;
        LockHolder holder(&ExtraRWLock);
        holder.Lock();
        void* removed = ExtraData.BaseExtraList_UnlinkExtra(existing->type);
        if (removed)
            delete static_cast<Deletable*>(removed);
        holder.Unlock();
    } else {
        if (afScale == DAT_142c48d60)
            return;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(0x20, 0, false);
        ExtraProjectedDecalData* decal = memory
            ? (static_cast<ExtraProjectedDecalData*>(memory)->next = nullptr,
               static_cast<ExtraProjectedDecalData*>(memory)->field10 = 0,
               static_cast<ExtraProjectedDecalData*>(memory)->type = 0xbe,
               static_cast<ExtraProjectedDecalData*>(memory)->vftable = &DAT_142c52908,
               static_cast<ExtraProjectedDecalData*>(memory)->height = 1.0f,
               static_cast<ExtraProjectedDecalData*>(memory)->width = 1.0f,
               static_cast<ExtraProjectedDecalData*>(memory))
            : nullptr;
        decal->height = afScale;
        ExtraDataList_AddExtra(decal);
    }
}
}   // namespace f4m_14009b080

// @f4 0x1400b3300
// ExtraLightData::IsDefault   extradataobjects.h:2796
namespace f4m_1400b3300 {
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

struct ExtraLightDataStruct // src: PDB 1.10.155
{
	float fFOV;
	float fFade;
	float fEndDistanceCap;
	float fShadowDepthBias;
	float fSpotNearClip;
	float fVolumetricLightIntensity;
};

struct ExtraLightData // src: PDB 1.10.155
{
	void* vtable;
	void* pNext;
	unsigned short usFlags;
	unsigned char cEtype;
	unsigned char pad[5];
	ExtraLightDataStruct Data;
};

// src: PDB 1.10.155 - ExtraLightData::IsDefault
bool ExtraLightData_IsDefault(ExtraLightData* p)
{
	return ExtraLightDataStruct_fDefaultFOV == p->Data.fFOV
	    && ExtraLightDataStruct_fDefaultFade == p->Data.fFade
	    && ExtraLightDataStruct_fDefaultEndDistanceCap == p->Data.fEndDistanceCap
	    && ExtraLightDataStruct_fDefaultShadowDepthBias == p->Data.fShadowDepthBias
	    && ExtraLightDataStruct_fDefaultSpotNearClip == p->Data.fSpotNearClip
	    && ExtraLightDataStruct_fDefaultVolumetricLightIntensity == p->Data.fVolumetricLightIntensity;
}
}   // namespace f4m_1400b3300
