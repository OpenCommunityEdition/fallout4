#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1410c95e0
// CombatBehaviorTree::CreateLink   combatbehaviortree.cpp:77
namespace f4m_1410c95f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSFixedString
{
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class CombatBehaviorTreeLinkNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeLinkNode(const BSFixedString& linkName) : name(linkName) {}
    virtual ~CombatBehaviorTreeLinkNode();

    BSFixedString name;     // 0x28
};

CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* CombatBehaviorTree_CreateLink(const char* name)
{
    return new CombatBehaviorTreeLinkNode(BSFixedString(name));
}
}   // namespace f4m_1410c95f0

// @f4 0x1410c9790
// CombatBehaviorTree::CombatBehaviorAttacker::operator Actor *   combatbehaviortree.cpp:145
namespace f4m_1410c97a0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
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
        if (m_pObject != apObject) {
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
    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(hAttacker, pAttacker);
    }
    uint8_t pad00[0x68];
    BSPointerHandle<Actor> hAttacker;   // 68
    uint8_t pad6c[0x10c];
    Actor* pAttacker;                   // 178
};

class CombatBehaviorController
{
public:
    static Actor* GetCurrentAttacker(__int64 unusedArg1);
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410c0ca0
Actor* CombatBehaviorController::GetCurrentAttacker(__int64 unusedArg1)
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
}
}   // namespace f4m_1410c97a0

// @f4 0x1410c9850
// CombatBehaviorTree::CombatBehaviorTarget::operator Actor *   combatbehaviortree.cpp:153
namespace f4m_1410c9860 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}
    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class TESForm
{
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};
class Actor : public TESObjectREFR
{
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
        if (m_pObject != apObject) {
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
    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

template class BSPointerHandleManagerInterface<Actor, HandleManager>;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T> ahObject, T* apObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}
    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(hTarget, pTarget);
    }
    uint8_t unknown00[0x40];
    class CombatGroup* pCombatGroup;
    uint8_t unknown48[0x20];
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;     // 6c
    uint8_t unknown70[0x108];
    Actor* pCachedAttacker;
    Actor* pTarget;                     // 180
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;    // 68
};

class CombatBehaviorThread
{
public:
    uint8_t pad00[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTree
{
public:
    class CombatBehaviorTarget
    {
    public:
        operator Actor*() const;
    };
};

// src: PC_PDB_2019 0x1410c9860
CombatBehaviorTree::CombatBehaviorTarget::operator Actor*() const
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget();
}
}   // namespace f4m_1410c9860
