#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <windows.h>
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x140f8c8e0
// AnimationObject::~AnimationObject   animationobjects.cpp:77
namespace f4m_140f8c8f0 {
class TESObjectANIO;
class HandleManager;
class NiLight;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    unsigned int m_uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class NiAVObject : public NiRefObject
{
};

class ShadowSceneNode
{
public:
    void RemoveLight(NiLight* apLight);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +08 in a class with a vtable
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess

    BSTSmartPointer() : pPtr(0) {}
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

class BSAnimationGraphEvent;
class BSTAnimationGraphDataChannel;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot08();  // placeholder: not used here
    virtual void VirtualSlot10();  // placeholder: not used here
    virtual void VirtualSlot18();  // placeholder: not used here
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    virtual ~SimpleAnimationGraphManagerHolder();

    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;  // +08 guess
    unsigned __int64 uiUnknown10;                                       // +10 meaning unknown
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

// Only the bases up to the animation graph holder are needed here.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class QueuedAnimationObject
{
public:
    virtual ~QueuedAnimationObject();

    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    unsigned __int64 uiUnknown08;  // +08 meaning unknown
    unsigned __int64 uiUnknown10;  // +10 meaning unknown
    unsigned __int64 uiUnknown18;  // +18 meaning unknown
    unsigned __int64 uiUnknown20;  // +20 meaning unknown
    unsigned __int64 uiUnknown28;  // +28 meaning unknown
    unsigned int uiRefCount;       // +30
};

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode);
};

extern ShadowSceneNode* BSShaderManager_St;     // the main shadow scene node (guess)
extern TaskQueueInterface* TaskQueueInterface_pInstance;  // TaskQueueInterface singleton

// Stands in for the source's lambda (it captures the shadow scene node by reference): it removes every light
// in the scene graph from the shadow scene node.
struct RemoveSceneLights
{
    ShadowSceneNode*& rpShadowSceneNode;

    RemoveSceneLights(ShadowSceneNode*& arpShadowSceneNode) : rpShadowSceneNode(arpShadowSceneNode) {}
};

// BSVisit::TraverseScenegraphAVObjects instantiated for that lambda.
int BSVisit_TraverseScenegraphAVObjects(NiAVObject* apObject, const RemoveSceneLights& arFunctor);

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;           // +1C
    TESObjectANIO* pTESAnimObject;                 // +20
    NiPointer<NiAVObject> spLoaded3D;              // +28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;  // +30
    unsigned __int64 BackupCheckOnRelease;         // +38
    bool bAttachVisible;                           // +40
    bool bLoadOnFinishLoadSave;                    // +41
};

// src: PC_PDB_2019 0x140f8c8f0
AnimationObject::~AnimationObject()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);

    if (spLoaded3D)
    {
        ShadowSceneNode* pssn = BSShaderManager_St;
        if (pssn)
        {
            BSVisit_TraverseScenegraphAVObjects(spLoaded3D, RemoveSceneLights(pssn));
        }
        TaskQueueInterface_pInstance->QueueNodeDetach(spLoaded3D);
    }

    BSTSmartPointer<BSAnimationGraphManager> spobjectAnimGraph;
    if (spref && GetAnimationGraphManager(spobjectAnimGraph))
    {
        BSTSmartPointer<BSAnimationGraphManager> spactorAnimGraph;
        if (spref->GetAnimationGraphManager(spactorAnimGraph))
            spactorAnimGraph->RemoveDependentManager(spobjectAnimGraph);
    }

    spLoaded3D = 0;
}
}   // namespace f4m_140f8c8f0

// @f4 0x140f8caf0
// AnimationObject::BackgroundTaskFinishedLoading   animationobjects.cpp:133
namespace f4m_140f8cb00 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140f8cb00 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

class BSInputEnableLayer;
class HandleManager;
class QueuedAnimationObject;
class SimpleAnimationGraphManagerLoadingTask;
class TESObjectREFR;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (base, the copy constructor and the default constructor): a private stand-in
// because the shared header declares the layout only, with no constructors
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};
template <class T> class BSScrapArray;

// src: PDB 1.10.155 (member, the default and pointer constructors, the destructor, the assignment from
// a pointer, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template: member Flags, GetBit with its parameter aMask)
template <class TFlagsType, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned __int64 aMask) const { return (Flags & aMask) != 0; }

    TFlagsType Flags;
};

// src: PDB 1.10.155 (base, the app-culled mask and GetAppCulled, members at their offsets; the size, 0x120)
class NiAVObject : public NiRefObject
{
public:
    static const unsigned __int64 APP_CULLED_MASK = 1;

    bool GetAppCulled() const { return m_uFlags.GetBit(APP_CULLED_MASK); }

    uint8_t unknown010[0xf8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the
// dereference, GetPtr and the comparisons with a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (bases, AddDependentManager with its parameters; the size, 0xe0)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManager,
                             const bool abLinkChannelsC);

    uint8_t unknown010[0xd0];
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word; the bodies are the engine's spinlock form
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (struct templates: the singleton's storage operations, its traits and its base)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (base; the size, 0x40)
class BGSModelMaterialSwap
{
public:
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (bases, members, the size, 0x70)
class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    BSFixedString cFormEditorID;    // 60
    BSFixedString UnloadEventName;  // 68
};

// src: PDB 1.10.155 (class, virtual slots 0 to 15, the protected SetAnimationGraphTargets with its
// parameters; the size, 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<class BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                            const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

protected:
    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, const bool abMapBonesC);
};

// src: PDB 1.10.155 (base, members, the virtual functions that override or are new; the size, 0x18)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void BackgroundTaskFinishedLoading();

    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 08
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;                                     // 10
};

// src: PDB 1.10.155 (base, IncRefCount, DecRefCount and QHandleEntryIndex): a private stand-in
// because the shared header declares the layout only, without QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0) DeleteThis(); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (bases at their offsets; the remaining bases and members are one gap; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder
{
public:
    uint8_t unknown050[0xc0];
};

// src: PDB 1.10.155 (class template BSPointerHandleManager, its nested class Entry: size 0x10, iHandleEntryBits and spPointer at their offsets)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;  // 00
        unsigned int unknown004;
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one instance of a class-template
// static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// src: PDB 1.10.155 (the handle manager's interface: GetSmartPointer with its parameters, the
// non-const-reference overload this unit calls)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        const unsigned int uiHandleBits = aHandle.iBits;
        if (uiHandleBits)
        {
            const unsigned int uiIndex = uiHandleBits & 0x1FFFFF;
            const unsigned int uiGeneration = uiHandleBits & 0x3E00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = rEntry.spPointer.getPtr() ? static_cast<TESObjectREFR*>(rEntry.spPointer.getPtr()) : (TESObjectREFR*)0;
            if ((rEntry.iHandleEntryBits & 0x4000000) && (rEntry.iHandleEntryBits & 0x3E00000) == uiGeneration &&
                spSmartPointerOut.getPtr()->QHandleEntryIndex() == uiIndex)
            {
            }
            else
            {
                aHandle.iBits = 0;
                spSmartPointerOut = (TESObjectREFR*)0;
            }
        }
        else
        {
            spSmartPointerOut = (TESObjectREFR*)0;
        }
        return spSmartPointerOut.getPtr() != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle with its parameter)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (bases, members, the virtual BackgroundTaskFinishedLoading; the size, 0x48)
class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
private:
    virtual void BackgroundTaskFinishedLoading();

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 1c
    TESObjectANIO* pTESAnimObject;                                        // 20
    NiPointer<NiAVObject> spLoaded3D;                                     // 28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;                     // 30
    unsigned __int64 BackupCheckOnRelease;                                // 38
    bool bAttachVisible;                                                  // 40
    bool bLoadOnFinishLoadSave;                                           // 41
};

// src: PC_PDB_2019 0x140f8cb00
void AnimationObject::BackgroundTaskFinishedLoading()
{
    if (spLoaded3D)
    {
        SetAnimationGraphTargets(*spLoaded3D, true);
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(hRef);
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spobjectAnimGraph;
        if (spref)
        {
            if (GetAnimationGraphManagerImpl(spobjectAnimGraph))
            {
                BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spactorAnimGraph;
                if (spref->GetAnimationGraphManagerImpl(spactorAnimGraph))
                {
                    spactorAnimGraph->AddDependentManager(spobjectAnimGraph, true);
                }
            }
        }
    }
}
}   // namespace f4m_140f8cb00

// @f4 0x140f8ccd0
// AnimationObjects::QueueAnimationObject   animationobjects.cpp:227
namespace f4m_140f8cce0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the object.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// A lock that a thread may take only once.
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t uiSpins = 0;
        if (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            do
            {
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&iLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

template <class T>
class BSAutoLock
{
public:
    explicit BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSAutoLock()
    {
        if (pLock)
        {
            pLock->Unlock();
        }
    }

    T* pLock;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// Reference count whose low ten bits count the strong references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class TESModel
{
public:
    virtual ~TESModel();
};

class TESObjectANIO : public TESForm, public TESModel
{
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The player's handle.
extern BSPointerHandle<TESObjectREFR> hPlayer;

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
        pObject = arPointer.pObject;
    }
    ~BSTSmartPointer()
    {
        if (pObject)
        {
            pObject->DecRef();
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRef();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRef();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template <class U>
    void Add(const U& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        }
    }
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH
};

class QueuedFile
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~QueuedFile();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            delete this;
        }
    }
    void QueueMe();

    uint8_t pad08[0x28];
    volatile long iRefCount;
};

class QueuedAnimationObject : public QueuedFile
{
public:
    QueuedAnimationObject(TESModel* apModel, IO_TASK_PRIORITY aePriority);

    uint8_t pad38[0xA8];
};

class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();

public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    AnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO, const BSTSmartPointer<QueuedAnimationObject>& arspQueued)
        : hRef(ahRef), pANIO(apANIO), p3D(nullptr), spQueued(arspQueued), usFlags(0)
    {
    }
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pANIO;
    void* p3D;
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    void* pUnknown38;
    uint16_t usFlags;
};

class AnimationObjects
{
public:
    void QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO);

    void* pUnknown00;
    BSTArray<BSTSmartPointer<AnimationObject> > Objects;
    uint8_t pad20[0xC];
    BSNonReentrantSpinLock Lock;
};

// src: PC_PDB_2019 0x140f8cce0
void AnimationObjects::QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO)
{
    MemoryContextScope context(0x65);
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (spRef)
    {
        {
            BSAutoLock<BSNonReentrantSpinLock> locker(Lock);
            for (uint32_t i = 0; i < Objects.size; ++i)
            {
                AnimationObject* pObject = Objects[i];
                if (pObject && pObject->hRef == ahRef && pObject->pANIO == apANIO)
                {
                    return;
                }
            }
            spQueued = new QueuedAnimationObject(apANIO, (ahRef == hPlayer) ? IO_TASK_PRIORITY_CRITICAL : IO_TASK_PRIORITY_HIGH);
            AnimationObject* pObject = new AnimationObject(ahRef, apANIO, spQueued);
            Objects.Add(pObject);
        }
        if (spQueued)
        {
            spQueued->QueueMe();
        }
    }
}
}   // namespace f4m_140f8cce0

// @f4 0x140f8d1b0
// AnimationObjects::ReleaseAnimationObjectForRef   animationobjects.cpp:188
namespace f4m_140f8d1c0 {
extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t auiNewContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiNewContext;
    }

    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t uiSpinCount = 0;
        while (_InterlockedCompareExchange(
                   reinterpret_cast<long*>(&uiLock), 1, 0) != 0) {
            if (uiSpinCount < 10000) {
                ++uiSpinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    uint32_t uiLock;
};

template <int Bits, int GenerationBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : iHandle(arOther.iHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const {
        return iHandle == arOther.iHandle;
    }

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(
                 reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class NiAVObject;
class TESObjectANIO;
class QueuedAnimationObject;
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Predestroy();
    virtual void GetEditorLocation();
    virtual void GetEditorLocation1();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialogueWithPlayer();
    virtual void GetFullLODRef();
    virtual void GetFullLODRefConst();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void HasKeywordHelper();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void PauseCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void RemoveByType();
    virtual void EquipItem();
    virtual void UnequipItem();
    virtual void AddObjectToContainer();
    virtual void GetWornItem();
    virtual void GetInventoryItemCount();
    virtual void RemoveAllItems();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetWorldSpace();
    virtual void GetCurrentLocation();
    virtual void GetActorValueOwner();
    virtual void GetKeywordFormBase();
    virtual void IsCrimeToActivate();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetScale();
    virtual void SetScale();
    virtual void IsRefInWater();
    virtual void IsRefUnderwater();
    virtual void GetWaterLevel();
    virtual void GetSubmergedLevel();
    virtual void GetRef3DLoaded();
    virtual void SetRef3DLoaded();
    virtual void Load3D();
    virtual void Release3D();
    virtual void Set3D();
    virtual void Set3DUpdateFlag();
    virtual void Clear3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void Get3DUpdateFlag();
    virtual void Set3DPosition();
    virtual void Set3DRotation();
    virtual void Update3D();
    virtual void GetCurrent3D();
    virtual NiAVObject* Get3D() const;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T>& arHandle,
        NiPointer<T>& arspRef);
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            p->ReleaseRef();
        }
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class AnimationObject {
public:
    virtual ~AnimationObject();

    void ReleaseRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            delete this;
        }
    }

    void* pLoadCallback;
    void* pDrawCallback;
    uint32_t uiRefCount;
    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pAnio;
    QueuedAnimationObject* pQueuedObj;
    NiAVObject* pObject3D;
    NiAVObject* pAttachParent;
    bool bLoaded;
    bool bUnloaded;
};

class BSInputEnableLayer {
public:
    uint32_t DecRef();

    void ReleaseRef() {
        if (DecRef() == 0) {
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->data)[auiIndex];
    }

    uint32_t QSize() const { return this->size; }

    __forceinline void RemoveFast(uint32_t auiIndex) {
        uint32_t uiMoveCount = 1;
        uint32_t uiTailCount = this->size - auiIndex - 1;
        if (uiTailCount < uiMoveCount) {
            uiMoveCount = uiTailCount;
        }
        T* pElem = static_cast<T*>(this->data) + auiIndex;
        pElem->~T();
        MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, template <class> class Op>
class BSTSingletonSDM {
public:
    uint8_t cSingletonStorage;
};

class TESObjectList;
class TESRegionList;
class TESObjectCELL;
class BGSAddonNode;

class TESDataHandler {
public:
    uint8_t cSingletonBase;
    TESObjectList* pObjects;
    BSTArray<TESForm*> formArrays[159];
    TESRegionList* pRegionList;
    void* pInteriorCellsVtbl;
    TESObjectCELL** pInteriorCellsData;
    uint32_t uiInteriorCellsCapacity;
    uint32_t uiInteriorCellsSize;
    void* pAddonNodesVtbl;
    BGSAddonNode** pAddonNodesData;
    uint32_t uiAddonNodesCapacity;
    uint32_t uiAddonNodesSize;
    void* pBadFormsVtbl;
    void* pBadFormsHead;
    uint64_t uiBadFormsCount;
    uint32_t uiNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> Files;
    BSTArray<TESFile*> CompiledFiles;
    BSTArray<TESFile*> SmallCompiledFiles;
    BSTArray<uint32_t> ReleasedFormIDs;
    BSTArray<void*> ActivePlugins;
    BSTArray<void*> ReservedCollections[2];
    uint64_t uiLoadedFormCount;
    uint64_t uiLoadedModState;
    bool bMasterSave;
    bool bBlockSave;
    bool bSaveLoadGame;
    bool bAutoSaving;
    bool bExportingPlugin;
    bool bClearingData;
};

extern TESDataHandler* DAT_1458cf080;
extern uint32_t hPlayer;

class AnimationObjects
    : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void ReleaseAnimationObjectForRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    BSTArray<
        BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator>
        AnimObject;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>
        pInputEnableLayer;
    unsigned int iInputLayerID;
    BSNonReentrantSpinLock ObjectALock;
};

// src: PC_PDB_2019 0x140f8d1c0
void AnimationObjects::ReleaseAnimationObjectForRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    AutoMemContext kMemContext(101);
    BSAutoLock<BSNonReentrantSpinLock> kLock(ObjectALock);

    bool bRemoved = false;
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
        ahRef, sprefr);
    NiAVObject* p3D = sprefr ? sprefr->Get3D() : 0;

    for (uint32_t i = 0; i < AnimObject.QSize(); ++i) {
        BSTSmartPointer<AnimationObject>& rspObj = AnimObject[i];
        if (rspObj && (rspObj->hRef == ahRef || rspObj->pAttachParent == p3D) && !rspObj->bUnloaded) {
            AnimObject.RemoveFast(i);
            --i;
            bRemoved = true;
        }
    }

    if (!DAT_1458cf080->bClearingData && ahRef.iHandle == hPlayer && bRemoved) {
        BSInputEnableLayer* pLayer = pInputEnableLayer.pObject;
        if (pLayer) {
            pInputEnableLayer.pObject = 0;
            if (pLayer->DecRef() == 0) {
                MemoryManager::Instance().Deallocate(pLayer, false);
            }
        }
        iInputLayerID = 0x7FFFFFFFu;
    }
}
}   // namespace f4m_140f8d1c0

// @f4 0x140f8d400
// AnimationObjects::ReleaseAnimationObjects   animationobjects.cpp:217
namespace f4m_140f8d410 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140f8d410 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset; the guard local below is ours)

class BSAnimationGraphManager;
class BSInputEnableLayer;
class NiAVObject;
class QueuedAnimationObject;
class SimpleAnimationGraphManagerLoadingTask;
class TESObjectREFR;
struct BSAnimationGraphEvent;

// src: PDB 1.10.155 (base, the copy constructor and the default constructor): a private stand-in
// because the shared header declares the layout only, with no constructors
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};
template <class T> class BSScrapArray;

// src: PDB 1.10.155 (member, the default and pointer constructors, the destructor, the assignment from
// a pointer, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// etMemContextS (src: PDB 1.10.155): the thread-local memory context at TLS offset 0x9c0, which the
// shared map does not name here
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (AutoMemContext: saving and restoring the thread's memory context, with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

class TESObjectANIO;

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the
// dereference, GetPtr and the comparisons with a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template over the kit's allocator and base: operator[] and Clear with
// its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int QSize() const { return size; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word; the bodies are the engine's spinlock form
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (struct templates: the singleton's storage operations, its traits and its base)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (base; the size, 0x40)
class BGSModelMaterialSwap
{
public:
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (bases, members, the size, 0x70)
class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    BSFixedString cFormEditorID;    // 60
    BSFixedString UnloadEventName;  // 68
};

// src: PDB 1.10.155 (class, virtual slots 0 to 15, the protected SetAnimationGraphTargets with its
// parameters; the size, 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<class BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                            const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

protected:
    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, const bool abMapBonesC);
};

// src: PDB 1.10.155 (base, members, the virtual functions that override or are new; the size, 0x18)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void BackgroundTaskFinishedLoading();

    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 08
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;                                     // 10
};

// src: PDB 1.10.155 (bases, members, the virtual BackgroundTaskFinishedLoading; the size, 0x48)
class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual void BackgroundTaskFinishedLoading();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 1c
    TESObjectANIO* pTESAnimObject;                                        // 20
    NiPointer<NiAVObject> spLoaded3D;                                     // 28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;                     // 30
    unsigned __int64 BackupCheckOnRelease;                                // 38
    bool bAttachVisible;                                                  // 40
    bool bLoadOnFinishLoadSave;                                           // 41
};

// src: PDB 1.10.155 (base, members, the size, 0x30)
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ReleaseAnimationObjects();

    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;  // 08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                        // 20
    unsigned int iInputLayerID;                                                                                     // 28
    BSNonReentrantSpinLock ObjectALock;                                                                             // 2c
};

// src: PC_PDB_2019 0x140f8d410
void AnimationObjects::ReleaseAnimationObjects()
{
    AutoMemContext memContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);
    BSAutoLock<BSNonReentrantSpinLock> autoLock(ObjectALock);
    AnimObject.Clear(true);
}
}   // namespace f4m_140f8d410

// @f4 0x140f8de10
// AnimationObjects::ShowDebugText   animationobjects.cpp:515
namespace f4m_140f8de20 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x140f8de20 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset; the loop index and the local below are ours)

class BSAnimationGraphManager;
class BSInputEnableLayer;
class NiAVObject;
class QueuedAnimationObject;
class SimpleAnimationGraphManagerLoadingTask;
class TESObjectREFR;
struct BSAnimationGraphEvent;

// src: PDB 1.10.155 (base, the copy constructor and the default constructor): a private stand-in
// because the shared header declares the layout only, with no constructors
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};
template <class T> class BSScrapArray;

// src: PDB 1.10.155 (member, the default and pointer constructors, the destructor, the assignment from
// a pointer, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (enumeration)
enum DEBUGTEXT_LOCATION
{
    DTL_LEFT = 0,
    DTL_RIGHT = 1,
    DTL_CENTER = 2,
    DTL_COUNT = 3
};

// src: PDB 1.10.155 (enumeration)
enum DEBUGTEXT_JUSTIFY
{
    DTJ_LEFT = 1,
    DTJ_CENTER = 2,
    DTJ_RIGHT = 3,
    DTJ_COUNT = 4
};

class NiColorA;

// src: PDB 1.10.155 (class: virtual slots 0 to 15)
class IDebugText
{
public:
    virtual ~IDebugText();
    virtual void Reset() = 0;
    virtual void SkipLine(DEBUGTEXT_LOCATION, int) = 0;
    virtual int PrintX(int, const char*, ...) = 0;
    virtual int PrintX(int, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int VAPrintX(int, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, char*, const NiColorA*) = 0;
    virtual int PrintLine(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int VAPrintLine(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, char*, const NiColorA*) = 0;
    virtual int PrintXC(int, const NiColorA&, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int PrintXC(int, const NiColorA&, const char*, ...) = 0;
    virtual int PrintLineC(const NiColorA&, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, const char*, ...) = 0;
    virtual int GetCurrentLine(DEBUGTEXT_LOCATION) = 0;
    virtual void SetCurrentLine(DEBUGTEXT_LOCATION, int) = 0;
    virtual int GetLineHeight() const = 0;
    virtual const char* GetText(DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY, int) = 0;
    virtual bool ClearText(int, int, DEBUGTEXT_JUSTIFY) = 0;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the
// dereference, GetPtr and the comparisons with a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator==(T* apPtr) const { return pPtr == apPtr; }
    bool operator!=(T* apPtr) const { return pPtr != apPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template over the kit's allocator and base: operator[] and Clear with
// its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int QSize() const { return size; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word; the bodies are the engine's spinlock form
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (struct templates: the singleton's storage operations, its traits and its base)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef T ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

// src: PDB 1.10.155 (base; the size, 0x40)
class BGSModelMaterialSwap
{
public:
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (bases, members, the size, 0x70)
class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    BSFixedString cFormEditorID;    // 60
    BSFixedString UnloadEventName;  // 68
};

// src: PDB 1.10.155 (class, virtual slots 0 to 15, the protected SetAnimationGraphTargets with its
// parameters; the size, 0x8)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<class BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&,
                                            const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

protected:
    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, const bool abMapBonesC);
};

// src: PDB 1.10.155 (base, members, the virtual functions that override or are new; the size, 0x18)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<class BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void BackgroundTaskFinishedLoading();

    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 08
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;                                     // 10
};

// src: PDB 1.10.155 (bases, members, the virtual BackgroundTaskFinishedLoading; the size, 0x48)
class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual void BackgroundTaskFinishedLoading();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 1c
    TESObjectANIO* pTESAnimObject;                                        // 20
    NiPointer<NiAVObject> spLoaded3D;                                     // 28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;                     // 30
    unsigned __int64 BackupCheckOnRelease;                                // 38
    bool bAttachVisible;                                                  // 40
    bool bLoadOnFinishLoadSave;                                           // 41
};

// src: PDB 1.10.155 (base, members, the size, 0x30)
class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ReleaseAnimationObjects();
    void ShowDebugText(IDebugText* apDebugText, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SaveGame(class BGSSaveGameBuffer* apSaveGameBuffer);

    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;  // 08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                        // 20
    unsigned int iInputLayerID;                                                                                     // 28
    BSNonReentrantSpinLock ObjectALock;                                                                             // 2c
};

// src: PC_PDB_2019 0x140f8de20
void AnimationObjects::ShowDebugText(IDebugText* apDebugText, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BSAutoLock<BSNonReentrantSpinLock> autoLock(ObjectALock);
    for (unsigned int uiIndex = 0; uiIndex < AnimObject.size; ++uiIndex)
    {
        AnimationObject* pAnimObject = AnimObject[uiIndex].GetPtr();
        if (pAnimObject && pAnimObject->hRef.iBits == ahRef.iBits)
        {
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "AnimObj - '%s'", pAnimObject->pTESAnimObject->GetFormEditorID());
        }
    }
}
}   // namespace f4m_140f8de20

// @f4 0x140f8df10
// AnimationObjects::SaveGame   animationobjects.cpp:529
namespace f4m_140f8df20 {
class AnimationObject;
class BSInputEnableLayer;
class HandleManager;
class NiAVObject;
class NiNode;

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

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

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: whole-program knowledge that GetSmartPointer does not capture &arSmartPointer
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointer);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

class BGSSaveLoadBuffer
{
public:
    char* pBuffer;   // 0x00
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;      // 0x08
    unsigned int iBufferSize;      // 0x10
    unsigned int iBufferPosition;  // 0x14

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void SaveFormID(unsigned int auiFormID, unsigned int aUnusedMetaData = 0);
    void SaveFormID(const TESForm* apForm, unsigned int aUnusedMetaData = 0);

    template <class T>
    void SaveSimpleData(T aData)
    {
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        // Q14: local destination pointer keeps the game's SIB operand order at the second array reload
        char* pDst = Buffer.pBuffer + iBufferPosition;
        *reinterpret_cast<T*>(pDst) = aData;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aUnusedMetaData)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aUnusedMetaData);
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aUnusedMetaData)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

class NiAVObject : public NiRefObject
{
public:
    BSFixedString m_kName;         // 0x10
    void* m_spControllers;         // 0x18
    void* m_ppkExtra;              // 0x20
    NiNode* m_pkParent;            // 0x28
    NiTransform m_kLocal;          // 0x30
    NiTransform m_kWorld;          // 0x70
    NiPoint3 m_kWorldBoundCenter;  // 0xb0
    float m_fWorldBoundRadius;     // 0xbc
    NiTransform m_kPreviousWorld;  // 0xc0
    void* m_spCollisionObject;     // 0x100
    unsigned __int64 m_uFlags;     // 0x108

    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
};

class AnimationObject : public IAnimationGraphManagerHolder
{
public:
    void* spAnimationGraphManager;                                         // 0x08
    void* spLoadingTask;                                                   // 0x10
    unsigned int uiRefCount;                                               // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x1c
    TESForm* pTESAnimObject;                                               // 0x20
    NiPointer<NiAVObject> spLoaded3D;                                      // 0x28
    void* spQueuedAnimObj;                                                 // 0x30
    unsigned __int64 BackupCheckOnRelease;                                 // 0x38
    bool bAttachVisible;                                                   // 0x40
    bool bLoadOnFinishLoadSave;                                            // 0x41
};

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSTArray<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AnimObject;   // 0x08
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputEnableLayer;                          // 0x20
    unsigned int iInputLayerID;                                                                                       // 0x28
    BSNonReentrantSpinLock ObjectALock;                                                                               // 0x2c

    BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>& AnimAt(unsigned int i)
    {
        return static_cast<BSTSmartPointer<AnimationObject, BSTSmartPointerIntrusiveRefCount>*>(AnimObject.data)[i];
    }

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Saves the input-enable layer id and each animation object's reference form id, animation form id, and visibility.
void AnimationObjects::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)   // src: PC_PDB_2019 0x140f8df20
{
    apSaveGameBuffer->SaveData(&iInputLayerID, sizeof(iInputLayerID), 0);

    unsigned int icount = AnimObject.size;
    apSaveGameBuffer->SaveData(&icount, sizeof(icount), 0);

    for (unsigned int i = 0; i < icount; i++)
    {
        if (AnimAt(i))
        {
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = AnimAt(i)->hRef;
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                apSaveGameBuffer->SaveFormID(spRef.m_pObject, 0);
            }
            apSaveGameBuffer->SaveFormID(AnimAt(i)->pTESAnimObject->GetFormID(), 0);

            bool bvisible = AnimAt(i)->bAttachVisible;
            if (AnimAt(i)->spLoaded3D.m_pObject && !AnimAt(i)->spLoaded3D.m_pObject->GetAppCulled())
                bvisible = true;

            apSaveGameBuffer->SaveData(&bvisible, sizeof(bvisible), 0);
        }
        else
        {
            apSaveGameBuffer->SaveFormID(BSUntypedPointerHandle_hNull.iBits, 0);
            apSaveGameBuffer->SaveFormID(0U, 0);

            bool bvisible = false;
            apSaveGameBuffer->SaveData(&bvisible, sizeof(bvisible), 0);
        }
    }
}
}   // namespace f4m_140f8df20

// @f4 0x140f8e360
// AnimationObjects::SaveAnimation   animationobjects.cpp:608
namespace f4m_140f8e370 {
class HandleManager;

// src: PC_PDB_2019 (TESObjectANIO: an animation object form)
class TESObjectANIO : public TESForm
{
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer, 0x18 bytes)
class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);

    void* pVTable;                // 0x00
    void* pBuffer;                // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;     // 0x10
    unsigned int iBufferPosition; // 0x14
};

// src: PC_PDB_2019 (IAnimationStreamWrite: the writer the animation graphs save through)
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
    virtual bool WriteFloat(const float& arValue) = 0;
    virtual bool WriteInt(const int& arValue) = 0;
    virtual bool WriteString(const char* apValue) = 0;
    virtual bool WriteFixedString(const void* apValue) = 0;
    virtual bool WritePoint3(const void* apValue) = 0;
    virtual bool WriteQuaternion(const void* apValue) = 0;
    virtual bool WriteBool(const bool& arValue) = 0;
    virtual bool WriteChar(const char& arValue) = 0;
    virtual bool WriteUChar(const unsigned char& arValue) = 0;
    virtual bool WriteShort(const short& arValue) = 0;
    virtual bool WriteUShort(const unsigned short& arValue) = 0;
    virtual bool WriteUInt(const unsigned int& arValue) = 0;
};

// src: PC_PDB_2019 (AnimationStreamSaveGame: writes into a save game buffer)
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual ~AnimationStreamSaveGame();
    virtual bool WriteFloat(const float& arValue);
    virtual bool WriteInt(const int& arValue);
    virtual bool WriteString(const char* apValue);
    virtual bool WriteFixedString(const void* apValue);
    virtual bool WritePoint3(const void* apValue);
    virtual bool WriteQuaternion(const void* apValue);
    virtual bool WriteBool(const bool& arValue);
    virtual bool WriteChar(const char& arValue);
    virtual bool WriteUChar(const unsigned char& arValue);
    virtual bool WriteShort(const short& arValue);
    virtual bool WriteUShort(const unsigned short& arValue);
    virtual bool WriteUInt(const unsigned int& arValue);

    BGSSaveGameBuffer* pBuffer;   // 0x08
};

// src: PC_PDB_2019 (AnimationObject: an animation object held by a reference)
class AnimationObject
{
public:
    // IAnimationGraphManagerHolder::SaveAnimationGraphManager (AnimationObject derives from it first)
    bool IAnimationGraphManagerHolder_SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveGraph) const;

    void* pVTable;                // 0x00
    char cData08[0x1c - 0x08];
    ObjectRefHandle hRef;         // 0x1c
    TESObjectANIO* pAnimObject;   // 0x20
};

// src: PC_PDB_2019 (the save game version holder)
struct SaveGameVersion
{
    char cData00[0x18];
    unsigned int uiVersion;   // 0x18
};
extern SaveGameVersion* DAT_1459d75c0;

// src: PC_PDB_2019 (AnimationObjects, 0x30 bytes)
class AnimationObjects
{
public:
    // A position in the animation object array.
    class iterator
    {
    public:
        explicit iterator(AnimationObject** appItem) : ppItem(appItem) {}
        AnimationObject*& operator*() const { return *ppItem; }
        iterator& operator++() { ++ppItem; return *this; }
        bool operator!=(const iterator& arOther) const { return ppItem != arOther.ppItem; }

        AnimationObject** ppItem;
    };

    iterator begin()
    {
        AnimationObject** ppFirst = 0;
        if (uiSize)
            ppFirst = pData;
        return iterator(ppFirst);
    }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }

    void SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer);

    void* pVTable;                       // 0x00
    AnimationObject** pData;             // 0x08 (AnimObject: BSTArray<BSTSmartPointer<AnimationObject>>)
    unsigned int uiCapacity;             // 0x10
    unsigned int uiPad14;
    unsigned int uiSize;                 // 0x18
    unsigned int uiPad1c;
    void* pInputEnableLayer;             // 0x20
    unsigned int iInputLayerID;          // 0x28
    unsigned int ObjectALock;            // 0x2c
};

// Saves each animation object: the reference it plays on, its animation form and its graph, or empty entries.
// src: PC_PDB_2019 0x140f8e370
void AnimationObjects::SaveAnimation(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer)
    {
        AnimationStreamSaveGame saveStream(apSaveGameBuffer);
        const unsigned int uiVersion = DAT_1459d75c0->uiVersion;
        static_cast<IAnimationStreamWrite&>(saveStream).WriteUInt(uiVersion);
        BGSSaveGameBuffer*& rpBuffer = apSaveGameBuffer;   // Q14: the loop reaches the buffer through a reference
        iterator it = begin();
        iterator& rit = it;   // Q14: the loop steps through a reference to the iterator
        for (const iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (*rit && (*rit)->pAnimObject)
            {
                {
                    ObjectRefHandle hRef = (*rit)->hRef;
                    NiPointer<TESObjectREFR> spRef;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                    rpBuffer->SaveFormID(spRef, 0);
                }
                rpBuffer->SaveFormID((*rit)->pAnimObject->iFormID, 0);
                (*rit)->IAnimationGraphManagerHolder_SaveAnimationGraphManager(saveStream, true);
            }
            else
            {
                rpBuffer->SaveFormID(0u, 0);
                rpBuffer->SaveFormID(0u, 0);
                const bool bSaveGraph = false;
                static_cast<IAnimationStreamWrite&>(saveStream).WriteBool(bSaveGraph);
            }
        }
    }
}
}   // namespace f4m_140f8e370

// @f4 0x140f8e500
// AnimationObjects::LoadAnimation   animationobjects.cpp:632
namespace f4m_140f8e510 {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

extern uint32_t BSUntypedPointerHandle_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    char pad08[0x28 - 8];
    uint32_t uiRefCount;   // 28
};

class TESObjectANIO : public TESForm {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion() const;

    bool LoadFormID(unsigned int& arFormID);
};

struct IAnimationStreamRead_FUN_140f8f910 {
    virtual void Unk00();
    ~IAnimationStreamRead_FUN_140f8f910();
};

class IAnimationStreamRead : public IAnimationStreamRead_FUN_140f8f910 {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual bool ReadImpl(unsigned int& arValue) = 0;

    bool Read(unsigned int& arValue) { return ReadImpl(arValue); }
};

class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    AnimationStreamLoadGame(BGSLoadGameBuffer* apBuffer) : pBuffer(apBuffer) {}
    virtual bool ReadImpl(unsigned int& arValue);

    BGSLoadGameBuffer* pBuffer;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    long iRefCount;   // 08
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            p->DecRefCount();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool LoadAnimationGraphManager(IAnimationStreamRead& arStream);
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arManager);
};

class QueuedAnimationObject;

class AnimationObject : public IAnimationGraphManagerHolder {
public:
    char pad08[0x1c - 8];
    BSPointerHandle<TESObjectREFR> hRef;     // 1c
    TESObjectANIO* pANIO;                    // 20
    void* pLoaded;                           // 28
    QueuedAnimationObject* pQueued;          // 30
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

template <class T, class Buffer>
struct BSTSingletonSDM {
    uint8_t unk00;
};

struct BSTSingletonSDMOpStaticBuffer;
class BSInputEnableLayer;

class AnimationObjects : public BSTSingletonSDM<AnimationObjects, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer);
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    bool Loaded(QueuedAnimationObject* apQueued, bool abForce);

    BSTArray<BSTSmartPointer<AnimationObject>, BSTArrayHeapAllocator> AnimObject;   // 08
    BSTSmartPointer<BSInputEnableLayer> pInputEnableLayer;                          // 20
    unsigned int iInputLayerID;                                                     // 28
    uint32_t ObjectALock;                                                           // 2c
};

// src: PC_PDB_2019 0x140f8e510
void AnimationObjects::LoadAnimation(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer && apLoadGameBuffer->GetVersion() >= 0x11) {
        AnimationStreamLoadGame loadStream(apLoadGameBuffer);
        unsigned int count = 0;
        loadStream.Read(count);
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int refID = 0;
            apLoadGameBuffer->LoadFormID(refID);
            BSPointerHandle<TESObjectREFR> href;
            href = GetHandle(dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(refID)));
            unsigned int anioID = 0;
            apLoadGameBuffer->LoadFormID(anioID);
            TESObjectANIO* panio = dynamic_cast<TESObjectANIO*>(TESForm::GetFormByNumericID(anioID));
            for (unsigned int j = 0; j < AnimObject.size; ++j) {
                AnimationObject* pobject = AnimObject[j];
                if (pobject && pobject->hRef == href && pobject->pANIO == panio && !pobject->pLoaded)
                    Loaded(pobject->pQueued, false);
            }
            bool bfound = false;
            bool* apfound[1] = { &bfound };
            for (BSTSmartPointer<AnimationObject>& spobject : AnimObject) {
                if (spobject && spobject->hRef == href && spobject->pANIO) {
                    spobject->LoadAnimationGraphManager(loadStream);
                    *apfound[0] = true;
                    break;
                }
            }
            if (!bfound) {
                BSTSmartPointer<BSAnimationGraphManager> spmanager;
                IAnimationGraphManagerHolder::LoadAnimationGraphManager(loadStream, spmanager);
            }
        }
    } else {
        LoadGame(apLoadGameBuffer);
    }
}
}   // namespace f4m_140f8e510
