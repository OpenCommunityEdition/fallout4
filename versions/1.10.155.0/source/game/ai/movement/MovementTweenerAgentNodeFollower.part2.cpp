#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiObject.h"
#include <new>

// @f4 0x140f3eed0
// MovementTweenerAgentNodeFollower::MovementTweenerAgentNodeFollower   movementtweeneragentnodefollower.cpp:41
namespace f4m_140f3eee0 {
extern const uint32_t BSUntypedPointerHandle_hNull;

class MovementAgent {
public:
    virtual ~MovementAgent();

private:
    void* controller;
    void* agentData;
};

struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;

struct IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&) = 0;
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent();
    virtual ~MovementTweenerAgent();
};

class NodeFollowerSetupSource;

class ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();

protected:
    ITweenerNodeFollowerSetup() : setupSource(nullptr) {}

private:
    NodeFollowerSetupSource* setupSource;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

class NiNode;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : bits(BSUntypedPointerHandle_hNull) {}

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    ~NiPointer();

private:
    T* pointer;
};

class TESObjectREFR;

class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
public:
    MovementTweenerAgentNodeFollower();
    virtual ~MovementTweenerAgentNodeFollower();
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&);

private:
    uint32_t followerFlags;
    BSPointerHandle<TESObjectREFR> targetHandle;
    NiPointer<NiNode> targetNode;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140f3eee0
MovementTweenerAgentNodeFollower::MovementTweenerAgentNodeFollower()
    : followerFlags(0), targetHandle(), targetNode(), lock(BSReadWriteLock()) {}
}   // namespace f4m_140f3eee0

// @f4 0x140f3f190
// MovementTweenerAgentNodeFollower::Update   movementtweeneragentnodefollower.cpp:144
namespace f4m_140f3f1a0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

// The engine read/write lock (8 bytes); only the two calls are used here.
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;       // meaning reasoned
    volatile uint32_t uiLockCount; // meaning reasoned
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& arPoint)
    {
        x -= arPoint.x;
        y -= arPoint.y;
        z -= arPoint.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;   // a zero vector (name reasoned; unbound in the symbol map)

class NiMatrix3
{
public:
    float m_pEntry[3][4];   // three rows of four floats
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void GetTransform(NiTransform& arTransform) const;
};

class Actor : public TESObjectREFR {};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

struct MovementData
{
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
};

struct MovementTweenerAgentOutputData
{
    NiPoint3 DeltaVector;
    NiPoint3 DeltaRotation;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

struct IMovementTweenerAgent
{
    virtual ~IMovementTweenerAgent();
    virtual void UnknownVirtual08();   // placeholder, not used here
    virtual void Update(const MovementHandlerOutputDataSmallDelta& arData, MovementTweenerAgentOutputData& arRetData) = 0;
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {};

class ITweenerNodeFollowerSetup
{
public:
    virtual ~ITweenerNodeFollowerSetup();
};

class IMovementControllerRegisterInterface;

class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup
{
public:
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData& arRetData);

    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned int MyID;
    BSPointerHandle<Actor> hActor;
    NiPointer<NiAVObject> spNodeToFollow;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x140f3f1a0
void MovementTweenerAgentNodeFollower::Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData& arRetData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);

    arRetData.DeltaVector = NiPoint3_ZERO;
    arRetData.DeltaRotation = NiPoint3_ZERO;

    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor && spNodeToFollow)
    {
        NiTransform actorTransform;
        spactor->GetTransform(actorTransform);
        arRetData.DeltaVector = spNodeToFollow->m_kWorld.m_Translate;
        arRetData.DeltaVector -= actorTransform.m_Translate;
    }
}
}   // namespace f4m_140f3f1a0
