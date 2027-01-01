#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x141dc46b0
// bhkCharProxyController::BeforeWholePhysicsUpdate_UpdateTriggersSeen   bhkcharproxycontroller.cpp:1436
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141dc46c0 {
#define BSTARRAY_SPECIAL_MEMBERS

class hkStepInfo {
public:
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    struct ObjectInteraction {
        hkVector4f data[3];
    };
    char pad10[0x34 - 0x10];
    hkUint32 m_collisionFilterInfo;
    char pad38[0xa0 - 0x38];
    hkVector4f m_velocity;
};

class bhkCharacterProxy {
public:
    void Integrate(hkStepInfo &arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *apObjectInteractionsOut);
    hknpCharacterProxy *GetProxy() const {
        return static_cast<hknpCharacterProxy *>(spProxyNP.val());
    }

    char niObject[0x10];
    hkRefPtr<hkReferencedObject> spProxyNP;
    char pad18[8];
    char m_ignoredCollisionStartCollector[0x440 - 0x20];
};

extern const void *DAT_142c6b140[];   // BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor vtable
extern const void *DAT_142c496c8[];   // BSTArrayBase::IAllocatorFunctor vtable
struct AlignedAllocatorFunctor {
    const void *const *vtable;
    BSTAlignedHeapArrayAllocatorBase *allocator;
};

template <class T> class BSTAlignedArray : public BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, public BSTArrayBase {
public:
    T *data() { return static_cast<T *>(pBuffer); }
    __forceinline unsigned Add(const T &arItem) {
        AlignedAllocatorFunctor functor;
        functor.vtable = DAT_142c6b140;
        functor.allocator = this;
        unsigned index = AddUninitialized(
            reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor), iAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (data() + index) T(arItem);
        return index;
    }
};

class bhkCharProxyManager {
public:
    struct DeferredHkObjectInteractionsCmd {
        DeferredHkObjectInteractionsCmd() {}
        DeferredHkObjectInteractionsCmd(const DeferredHkObjectInteractionsCmd &);
        hknpCharacterProxy *pProxy;
        hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> ObjectInteractions;
    };
    struct ThreadLocalCharRBDeferredCmds {
        char pad00[0x48];
        BSTAlignedArray<DeferredHkObjectInteractionsCmd> DeferredHkObjectInteractionsCmdA;
    };
};

extern unsigned int bhkWorld_uiNumPhysicsStepsS;
extern float bhkWorld_fStepTimeS;
extern const hkVector4f DAT_143828470;   // g_vectorfConstants[HK_QUADREAL_0]

class hknpCharacterProxyListener {
public:
    virtual ~hknpCharacterProxyListener();
    void *pad08;
};

class bhkCharacterController {
public:
    virtual ~bhkCharacterController();
    char pad08[0x150 - 0x8];
    hkStepInfo StepInfo;
    char pad160[0x450 - 0x160];
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
    void BeforeWholePhysicsUpdate_UpdateTriggersSeen();
    hkVector4f CachedPredictedPosition;
    bhkCharacterProxy Proxy;
    unsigned int NoSupportShapeKey;
    bool bNoStairFixup;
    bhkCharProxyManager::ThreadLocalCharRBDeferredCmds *pDeferredCommands;
};

// src: PC_PDB_2019 0x141dc46c0
void bhkCharProxyController::BeforeWholePhysicsUpdate_UpdateTriggersSeen()
{
    float fDeltaTime = static_cast<float>(bhkWorld_uiNumPhysicsStepsS) * bhkWorld_fStepTimeS;
    if (!(fDeltaTime > 0.0f))
        fDeltaTime = bhkWorld_fStepTimeS;
    StepInfo.m_deltaTime = fDeltaTime;
    StepInfo.m_invDeltaTime = fDeltaTime > 0.0f ? 1.0f / fDeltaTime : 0.0f;

    hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator> *pInteractions = 0;
    if (pDeferredCommands) {
        bhkCharProxyManager::DeferredHkObjectInteractionsCmd cmd;
        cmd.pProxy = Proxy.GetProxy();
        unsigned index = pDeferredCommands->DeferredHkObjectInteractionsCmdA.Add(cmd);
        pInteractions = &pDeferredCommands->DeferredHkObjectInteractionsCmdA.data()[index].ObjectInteractions;
    }

    const hkVector4f savedVelocity = Proxy.GetProxy()->m_velocity;
    Proxy.GetProxy()->m_velocity = DAT_143828470;

    struct CollisionFilterInfo {
        hkUint32 bits;
        hkUint32 layer() const { return bits & 0x7f; }
    };
    const CollisionFilterInfo savedFilterInfo = { Proxy.GetProxy()->m_collisionFilterInfo };
    CollisionFilterInfo filterInfo = savedFilterInfo;
    if (savedFilterInfo.layer() == 0x1e)
        filterInfo.bits |= 0x8000;
    Proxy.GetProxy()->m_collisionFilterInfo = filterInfo.bits;

    Proxy.Integrate(StepInfo, pInteractions);

    Proxy.GetProxy()->m_velocity = savedVelocity;
    Proxy.GetProxy()->m_collisionFilterInfo = savedFilterInfo.bits;
}
}   // namespace f4m_141dc46c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141dc5ee0
// bhkCharProxyController::GetCurrentCollisionsImpl   bhkcharproxycontroller.cpp:1067
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141dc5ef0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }

    // Makes room for auiCount elements in all.
    void Reserve(uint32_t auiCount)
    {
        if (auiCount > this->capacity)
            SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
    }

    // Appends a copy of arItem.
    void Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray: a BSTArray on the scrap heap)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// src: Havok SDK (hknpBody, 0x90 bytes)
class hknpBody
{
public:
    char cData[0x90];
};

// src: Havok SDK (hknpWorld)
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: Havok SDK (hknpCharacterProxy contact, 0x40 bytes)
struct hknpCharacterProxyContact
{
    char cData00[0x28];
    hknpBodyId m_bodyId;   // 0x28
    char cData2C[0x40 - 0x2c];
};

// src: Havok SDK (hknpCharacterProxy)
class hknpCharacterProxy
{
public:
    char cData00[0x10];
    hknpCharacterProxyContact* m_manifold;   // 0x10
    int m_manifoldSize;                      // 0x18
};

// src: PC_PDB_2019 (bhkWorld: the game's wrapper of the Havok world)
class bhkWorld
{
public:
    char cData00[0x60];
    hknpWorld* pWorld;   // 0x60
};

// src: Havok SDK (hknpCharacterProxyListener: the proxy's callback interface, 0x10 bytes)
class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener();

    unsigned __int64 uiMemSizeAndRefCount;
};

// src: PC_PDB_2019 (bhkCharacterProxy: the game's holder of the Havok character proxy)
class bhkCharacterProxy
{
public:
    virtual ~bhkCharacterProxy();

    unsigned __int64 uiRefCount;            // 0x08
    hknpCharacterProxy* pCharacterProxy;    // 0x10
};

// src: PC_PDB_2019 (bhkCharacterController; vtable slots from the image: 63 SetWorldImpl, 69 GetCurrentCollisionsImpl)
class bhkCharacterController
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void SetWorldImpl(bhkWorld* apWorld);
    virtual bhkWorld* GetWorldImpl();   // the counterpart of SetWorldImpl
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();

private:
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA) = 0;

protected:
    char cData008[0x450 - 0x8];
};

// src: PC_PDB_2019 (bhkCharProxyController, 0x8c0 bytes)
class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
private:
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA);

    char cData460[0x470 - 0x460];
    bhkCharacterProxy Proxy;   // 0x470
};

// src: PC_PDB_2019 0x141dc5ef0
bool bhkCharProxyController::GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>& arColA)
{
    hknpCharacterProxy* pProxy = Proxy.pCharacterProxy;
    hknpWorld* pHavokWorld = GetWorldImpl() ? GetWorldImpl()->pWorld : 0;
    arColA.Reserve(arColA.QSize() + pProxy->m_manifoldSize);
    if (pHavokWorld)
    {
        for (int i = 0; i < pProxy->m_manifoldSize; ++i)
        {
            hknpBodyId kBodyId = pProxy->m_manifold[i].m_bodyId;
            const hknpBody* pBody;
            {
                hknpReadLock kLock(pHavokWorld->m_threadSafetyCheck);
                pBody = &pHavokWorld->m_bodies[kBodyId.m_serialAndIndex];
            }
            arColA.Add(pBody);
        }
    }
    return true;
}
}   // namespace f4m_141dc5ef0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
