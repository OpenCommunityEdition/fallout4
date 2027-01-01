#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x1403fbaf0
// TESObjectREFR::AddInventoryItem   tesobjectrefr.cpp:18652
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace f4m_1403fbb00 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class Actor;
class ActorEquipManager;
class BGSEquipSlot;
class BGSInventoryList;
class BGSKeyword;
class BSFixedString;
class ExtraDataList;
class TESAmmo;
class TESContainer;
class TESObjectREFR;
class UI;

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned int etMemContextS;
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSMemoryContextScope() { etMemContextS = uiPrevious; }
    unsigned int uiPrevious;
};

class TESBoundObject : public TESForm {
public:
    // form flag bit 22, read at two sites here (name by its use: such objects get a unique ID and never stack)
    bool IsUniqueItem() const { return (iFormFlags >> 22) & 1; }
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self); // BSReadWriteLock::LockForWrite (the kit class has no members)
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self); // BSReadWriteLock::UnlockWrite
struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    BSReadWriteLock* pLock;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern ObjectRefHandle BSUntypedPointerHandle_hNull; // the null handle
extern ObjectRefHandle hPlayer_f; // the player's handle

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char acType);
    void* pHead;
    void* pTail;
    void* pFlags;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

extern void ExtraDataList_dtor(ExtraDataList* self); // the body of ExtraDataList's destructor (not in the PDB mapping)
extern bool ExtraDataList_RemoveOwnership(ExtraDataList* self); // ExtraDataList::RemoveOwnership
// ExtraDataList::SetContainerReferenceHandle. The PDB passes the handle by value; the listing passes the address of a
// temporary, which the kit handle (no copy constructor) gives only through a reference.
extern void ExtraDataList_SetContainerReferenceHandle(ExtraDataList* self, const ObjectRefHandle& ahContRef);

class ExtraDataList {
public:
    ExtraDataList();
    ~ExtraDataList() { ExtraDataList_dtor(this); }
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    void GetUniqueID(unsigned short& ausOutUniqueID, unsigned int& auiOutBaseID) const;
    void SetUniqueID(unsigned short ausUniqueID, unsigned int auiBaseID);
    void CopyList(const ExtraDataList* apCopy);
    TESForm* GetOwner() const;
    ObjectRefHandle GetOriginalReferenceHandle() const;
    TBO_InstanceData* GetInstanceData() const;
    bool RemoveExtra(unsigned char acType)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        return ExtraData.RemoveExtra(acType);
    }
    mutable long uiRefCount; // mutable: a pointer to a const list still counts its references
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() { Release(pPtr); }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
    // out of line in the game (0x1401251b0 for ExtraDataList)
    const BSTSmartPointer& operator=(T* apRhs);
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (arRhs.pPtr != pOld) {
            if (arRhs.pPtr)
                _InterlockedIncrement(&arRhs.pPtr->uiRefCount);
            pPtr = arRhs.pPtr;
            Release(pOld);
        }
        return *this;
    }
    // sets an empty pointer (no old object to release)
    void Assign(T* apRhs)
    {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->uiRefCount);
            pPtr = apRhs;
        }
    }
    void Reset()
    {
        T* pOld = pPtr;
        pPtr = 0;
        Release(pOld);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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
    T* m_pObject;
};
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer and CreateHandle
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR* apPtr);
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle& aHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer(aHandle, spResult);
    return spResult;
}

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data) {
            T* pItem = static_cast<T*>(data);
            for (unsigned int i = 0, uiCount = size; i < uiCount; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }
    // The iterator is a one-member class, as in the engine's containers (the listing keeps it in the first
    // callee-saved register, which cl gives a class-typed value before any integer).
    struct iterator {
        T* pItem;
    };
    T* begin()
    {
        T* pItem = static_cast<T*>(data);
        if (!size)
            pItem = 0;
        return pItem;
    }
    T* end()
    {
        T* pItem;
        if (!size)
            pItem = 0;
        else
            pItem = static_cast<T*>(data) + size;
        return pItem;
    }
    template <class Functor> void ForEach(Functor& arFunctor)
    {
        iterator kIter;
        kIter.pItem = begin();
        T* pEnd = end();
        for (; kIter.pItem != pEnd; ++kIter.pItem) {
            if (arFunctor(*kIter.pItem) != BSContainer::Continue)
                break;
        }
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();
    TESForm* pOwner;
    void* pConditional;
    float fHealthMult;
};
struct KeywordChance {
    BGSKeyword* pKeyword;
    unsigned int uiChance;
};
struct INSTANCE_FILTER {
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<KeywordChance> KeywordChances;
};
struct CALCED_OBJECT {
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

class TESLeveledList {
public:
    void CalculateCurrentFormListForRef(TESObjectREFR* apRef, BSScrapArray<CALCED_OBJECT>& arOutCont, bool abLegendary);
};
class TESLevItem : public TESBoundObject {
public:
    char pad_0020[0x48];
    TESLeveledList LeveledList; // 0x68
};
class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad_0010[0x50];
        TESLevItem* pNPCAddAmmoList; // 0x60
        TESAmmo* pAmmo;              // 0x68
    };
    char pad_0020[0x178];
    InstanceData WeaponData; // 0x198
};
class TESObjectBOOK : public TESBoundObject {
public:
    bool Read(TESObjectREFR* apActionRef);
    char pad_0020[0x150];
    unsigned char cFlags; // 0x170
};
// The layout of a heap BSTArray (the kit splits it into an allocator and a count; only the count is read here)
struct ComponentArray {
    void* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize; // 0x10
};
class TESObjectMISC : public TESBoundObject {
public:
    char pad_0020[0x138];
    ComponentArray* pComponents; // 0x158
};

namespace BGSMod {
namespace Template {
    class Items {
    public:
        static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtra,
                                                        const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
    };
}
}

// IKeywordFormBase with its second slot typed: the kit header has slot 1 as an unresolved void(); the listing passes a
// keyword and an instance and tests a bool result.
class KeywordFormBaseSlots {
public:
    virtual ~KeywordFormBaseSlots();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};
class BGSKeywordForm : public BaseFormComponent, public KeywordFormBaseSlots {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

namespace InventoryInterface {
struct Handle;
}
extern InventoryInterface::Handle* InventoryInterface_Handle_ctor(InventoryInterface::Handle* self, const ObjectRefHandle& ahOwner, TESBoundObject* apObj);
extern void InventoryInterface_Handle_dtor(InventoryInterface::Handle* self);
namespace InventoryInterface {
// Constructor and destructor are not in the PDB mapping; the owner handle is by value in the map's name and passed as the
// address of a copy in the listing (the kit handle has no copy constructor, so a reference parameter and a named copy).
struct Handle {
    Handle(const ObjectRefHandle& ahOwner, TESBoundObject* apObj) { InventoryInterface_Handle_ctor(this, ahOwner, apObj); }
    ~Handle() { InventoryInterface_Handle_dtor(this); }
    unsigned int uiID;
};
struct CountChangedEvent {
    unsigned int uiInventoryOwnerID;
    unsigned int uiItemID;
    unsigned int uiNewCount;
    unsigned int uiOldCount;
};
}
extern void BSTEventSource_Notify(void* self, const InventoryInterface::CountChangedEvent& arEvent); // BSTEventSource<CountChangedEvent>::Notify
class BGSInventoryInterface {
public:
    unsigned int FindFeaturedItemStack(const unsigned int& arHandleID);
    unsigned int FindStackPlayerHasNotTaken(const unsigned int& arHandleID, unsigned int& arStackCount);
    static bool IsValidHandle(const unsigned int& arHandleID);
    void* pSingletonBase;
    char CountChangedSource[0x58]; // 0x8, BSTEventSource<InventoryInterface::CountChangedEvent>
};
extern void BGSInventoryInterface_SetPlayerHasTakenStack(BGSInventoryInterface* self, const unsigned int& arHandleID, unsigned int aStackID); // SetPlayerHasTakenStack
extern BGSInventoryInterface* DAT_1458d4980;

class BGSInventoryItem {
public:
    class Stack;
};
// BGSInventoryItem::Stack's constructor and destructor (not in the PDB mapping; argument types from the call site)
extern void BGSInventoryItem_Stack_ctor(BGSInventoryItem::Stack* self, ExtraDataList* apExtra, unsigned int auiCount, unsigned short ausFlags);
extern void BGSInventoryItem_Stack_dtor(BGSInventoryItem::Stack* self);
class BGSInventoryItem::Stack {
public:
    Stack(ExtraDataList* apExtra, unsigned int auiCount, unsigned short ausFlags) { BGSInventoryItem_Stack_ctor(this, apExtra, auiCount, ausFlags); }
    ~Stack() { BGSInventoryItem_Stack_dtor(this); }
    void* pVtbl;
    void* pRefCount;
    void* spNextStack;
    void* spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    void* pPad; // the frame gives the object 0x30 bytes
};
class BGSInventoryList {
public:
    void AddItem(TESBoundObject* apObj, const BGSInventoryItem::Stack& arStack, unsigned int* apuiOldCount, unsigned int* apuiNewCount);
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

// A private TESObjectREFR: the kit header declares BSTSmartPointer<ExtraDataList> as a plain pointer (by value it would
// travel in a register; the listing receives the address of the caller's copy and releases it at exit) and has no virtual
// list. Only the bases and fields this function touches are laid out.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78) VPAD(79)
    VPAD10(8) VPAD10(9) VPAD10(10) VPAD10(11) VPAD10(12) VPAD10(13) VPAD10(14) VPAD10(15)
    VPAD(160) VPAD(161) VPAD(162) VPAD(163) VPAD(164) VPAD(165) VPAD(166)
    virtual void CreateInventoryList(const TESContainer* apContainer); // slot 167 (+0x538)
    VPAD(168) VPAD(169) VPAD10(17) VPAD10(18) VPAD(190) VPAD(191)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)

    void AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter, const TESObjectREFR* apOverrideRef);
    unsigned short FindNextUniqueID() const;
    void SendContainerChangedEvent(const ExtraDataList* apExtra, TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer,
                                   TESBoundObject* apBaseObject, int aiCount) const;
    ObjectRefHandle GetHandle();
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;

    char pad_0030[0xb0];
    TESBoundObject* pObjectReference;            // 0xe0
    char pad_00e8[0x10];
    BGSInventoryList* pInventoryList;            // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;  // 0x100
    char pad_0108[0x8];
};
class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};
// Actor::GetCurrentAmmo, by address: the map's name for it spells the index type with the struct key and the one for
// GetCurrentWeapon with the class key, so only one of the two can be declared by name.
extern TESAmmo* Actor_GetCurrentAmmo(const Actor* self, BGSEquipIndex aEquipIndex);
extern BaseFormComponent* TESForm_GetFormComponent(TESForm* self, unsigned int auiComponentType); // TESForm::GetFormComponent (private)

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
// The handle of a reference that still has handle references (inline at three sites here; GetHandle itself is a call).
inline ObjectRefHandle MakeHandle(TESObjectREFR* apRef)
{
    if ((apRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface_CreateHandle(apRef);
}

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// The game keeps the resolved reference in a callee-saved register up to its release without reloading the smart
// pointer slot, which cl does only with the resolver body visible. The body is EQUAL at its own address. Its PDB name is
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class AddCalcedObjectToInventoryFunctor {
public:
    TESObjectREFR& rRef;
    TESForm* pLevItemSource;
    bool bSilent;
    BSContainer::ForEachResult operator()(const CALCED_OBJECT& arObject);
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};
class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
};
namespace InterfaceStrings {
const BSFixedString& QBarterMenu();
const BSFixedString& QContainerMenu();
}
namespace TESObjectREFR_Events {
void SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID,
                        unsigned int auiNewBaseID, unsigned int auiObjectID);
void SendBookRead(const NiPointer<TESObjectREFR>& ahRef, unsigned short ausUniqueID, unsigned int auiBaseID);
}
namespace SendUIMessage {
void SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj);
}
namespace BobbleheadCollected {
void NotifyOfBobbleheadCollected();
}
namespace JunkItemFound {
void NotifyOfJunkItemFound(unsigned int aAmount);
}
namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
void HandleAddInventoryItem(Actor& arWearer, TESBoundObject* apObj, BSTSmartPointer<const ExtraDataList> aspExtra);
}
class HUDInventoryChangeMessageEvent {
public:
    static void HandlePlayerItemAdded(TESBoundObject* apBoundObject, const ExtraDataList& arExtra, unsigned int aNumAdded);
};
// ExamineMenu::ShowInspectMenu; the owner handle is by value in the PDB (see ExtraDataList_SetContainerReferenceHandle above)
extern void ExamineMenu_ShowInspectMenu(const ObjectRefHandle& ahOwner, const InventoryInterface::Handle& ahItem, unsigned int aStackID,
                          bool aSingleItemOnly, bool aForFeaturedItem, bool aShowFeaturedItemMessage);

extern Actor* pPlayer;              // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;      // the player again (a second global the listing compares this with)
extern bool DAT_1459d6ee0;                // set while container events are suppressed
extern UI* DAT_1458d0898;
extern BGSKeyword* DAT_1459d7430;         // the featured item keyword
extern BGSKeyword* DAT_1459d7070;         // the bobblehead keyword
extern ActorEquipManager* DAT_1459d75c8;

// Singleton accessors (names by use). At the sites that use them the listing loads the global before it evaluates the
// other arguments' calls, which cl does for an inline accessor's result and not for a direct read of the global.
inline Actor* GetPlayer() { return pPlayer; }
inline UI* GetUI() { return DAT_1458d0898; }
inline ActorEquipManager* GetEquipManager() { return DAT_1459d75c8; }
inline BGSKeyword* GetFeaturedItemKeyword() { return DAT_1459d7430; }

// src: PC_PDB_2019 0x1403fbb00
void TESObjectREFR::AddInventoryItem(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                                     TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apInstanceFilter,
                                     const TESObjectREFR* apOverrideRef)
{
    // The PDB local list has the frame-resident locals only (usoldID, uioldBaseID, inewcount, ioldcount, count,
    // newItemData, spextraRef, hitem, hnewItem, addammo, usuniqueID, uibaseID, sporiginalRef, weapon). Every other local
    // below lives in a register or is a temporary in the listing and is named here by its use.
    BSMemoryContextScope kMemoryContext(0x5f);
    if (auiCount) {
        if (!pInventoryList) {
            TESBoundObject* pBase = pObjectReference;
            if (pBase) {
                TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent(pBase, 0x544e4343));
                if (pContainer)
                    CreateInventoryList(pContainer);
            }
        }
        if (pInventoryList) {
            // uiRemaining and spNextExtra are not in the PDB local list; the listing keeps a running count beside the
            // per-pass count and a list pointer that one pass fills for the next.
            unsigned int uiRemaining = auiCount;
            AddChange(0x20);
            BSTSmartPointer<ExtraDataList> spNextExtra;
            do {
                unsigned int inewcount = 0;
                unsigned int ioldcount = 0;
                unsigned int count = uiRemaining;
                if (spNextExtra.pPtr) {
                    aspExtra = spNextExtra;
                    spNextExtra.Reset();
                } else if (!aspExtra.pPtr) {
                    aspExtra = new ExtraDataList;
                }
                bool bInstanced = false;
                bool bSplit = false;
                if (BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(*apObj, *aspExtra.pPtr, apInstanceFilter, false)) {
                    count = 1;
                    bInstanced = true;
                    if (uiRemaining > 1)
                        bSplit = true;
                }
                unsigned int uiFlags = apOverrideRef ? apOverrideRef->iFormFlags : apObj->iFormFlags;
                bool bUnique = (uiFlags >> 22) & 1;
                unsigned short usoldID = 0;
                unsigned int uioldBaseID = 0;
                aspExtra->GetUniqueID(usoldID, uioldBaseID);
                if (usoldID == 0 && apOverrideRef)
                    uioldBaseID = apOverrideRef->iFormID;
                bool bNewID = false;
                if (bUnique || usoldID != 0) {
                    bNewID = true;
                    if (apObj->IsUniqueItem() && uiRemaining > 1) {
                        count = 1;
                        bSplit = true;
                    }
                }
                if (bSplit) {
                    spNextExtra.Assign(new ExtraDataList);
                    spNextExtra->CopyList(aspExtra.pPtr);
                    spNextExtra->RemoveExtra(0x35);
                    spNextExtra->RemoveExtra(0xba);
                }
                if (bNewID) {
                    unsigned short usuniqueID = FindNextUniqueID();
                    unsigned int uibaseID = iFormID;
                    aspExtra->SetUniqueID(usuniqueID, uibaseID);
                    TESObjectREFR_Events::SendUniqueIDChange(usoldID, uioldBaseID, usuniqueID, uibaseID, apObj->iFormID);
                }
                if (aspExtra->GetOwner() == GetPlayer() && this == TESObjectREFR_pPlayerRefr)
                    ExtraDataList_RemoveOwnership(aspExtra.pPtr);
                NiPointer<TESObjectREFR> spextraRef = GetSmartPointer(aspExtra->GetOriginalReferenceHandle());
                if (spextraRef.m_pObject)
                    ExtraDataList_SetContainerReferenceHandle(spextraRef.m_pObject->spExtraList.pPtr, MakeHandle(this));
                BGSInventoryItem::Stack newItemData(aspExtra.pPtr, static_cast<unsigned short>(count), 0);
                pInventoryList->AddItem(apObj, newItemData, &ioldcount, &inewcount);
                if (!DAT_1459d6ee0) {
                    SendContainerChangedEvent(aspExtra.pPtr, apOldContainer, this, apObj, auiCount);
                    InventoryInterface::Handle hitem(MakeHandle(this), apObj);
                    InventoryInterface::CountChangedEvent kEvent = {iFormID, hitem.uiID, inewcount, ioldcount};
                    BSTEventSource_Notify(DAT_1458d4980->CountChangedSource, kEvent);
                    SendUIMessage::SendInventoryUpdateMessage(MakeHandle(this), apObj);
                }
                if (bInstanced) {
                    Actor* pActor = AsActor(this);
                    if ((!pActor || !IsDead(false)) && apObj->cFormType == 0x2b) {
                        TESObjectWEAP::InstanceData* pData = static_cast<TESObjectWEAP::InstanceData*>(aspExtra->GetInstanceData());
                        TESLevItem* pAmmoList = pData ? pData->pNPCAddAmmoList : static_cast<TESObjectWEAP*>(apObj)->WeaponData.pNPCAddAmmoList;
                        if (pAmmoList) {
                            BSScrapArray<CALCED_OBJECT> kObjects;
                            pAmmoList->LeveledList.CalculateCurrentFormListForRef(this, kObjects, false);
                            AddCalcedObjectToInventoryFunctor addammo = {*this, pAmmoList, true};
                            kObjects.ForEach(addammo);
                        }
                    }
                }
                uiRemaining -= count;
            } while (uiRemaining);
            if (this == TESObjectREFR_pPlayerRefr && apObj) {
                BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(apObj);
                bool bFeatured = pKeywordForm && pKeywordForm->HasKeyword(GetFeaturedItemKeyword(), aspExtra->GetInstanceData());
                bool bBook = apObj->cFormType == 0x1e;
                unsigned int uiStackID = 0xffffffffu;
                if (bFeatured) {
                    ObjectRefHandle hPlayer = hPlayer_f;
                    InventoryInterface::Handle hnewItem(hPlayer, apObj);
                    uiStackID = DAT_1458d4980->FindFeaturedItemStack(hnewItem.uiID);
                    bool bBarter = GetUI()->GetMenuOpen(InterfaceStrings::QBarterMenu());
                    if (!GetUI()->GetMenuOpen(InterfaceStrings::QContainerMenu()) && !bBarter) {
                        if (BGSInventoryInterface::IsValidHandle(hnewItem.uiID) && uiStackID < 0xffffffffu) {
                            ExamineMenu_ShowInspectMenu(pPlayer->GetHandle(), hnewItem, uiStackID, true, true, true);
                            if (pKeywordForm && pKeywordForm->HasKeyword(DAT_1459d7070, 0))
                                BobbleheadCollected::NotifyOfBobbleheadCollected();
                        }
                    } else if (bBarter) {
                        BGSInventoryInterface_SetPlayerHasTakenStack(DAT_1458d4980, hnewItem.uiID, uiStackID);
                    }
                    if (bBook && !(static_cast<TESObjectBOOK*>(apObj)->cFlags & 8)) {
                        unsigned short usuniqueID = 0;
                        unsigned int uibaseID = 0;
                        const TESObjectREFR* pRef = apOverrideRef;
                        if (aspExtra.pPtr) {
                            aspExtra->GetUniqueID(usuniqueID, uibaseID);
                            if (!pRef) {
                                NiPointer<TESObjectREFR> sporiginalRef = GetSmartPointer(aspExtra->GetOriginalReferenceHandle());
                                pRef = sporiginalRef.m_pObject;
                            }
                        }
                        if (pRef || usuniqueID != 0)
                            TESObjectREFR_Events::SendBookRead(NiPointer<TESObjectREFR>(const_cast<TESObjectREFR*>(pRef)), usuniqueID, uibaseID);
                        static_cast<TESObjectBOOK*>(apObj)->Read(pPlayer);
                    }
                }
                if (uiStackID == 0xffffffffu) {
                    if (apObj->cFormType == 0x23) {
                        ComponentArray* pComponents = static_cast<TESObjectMISC*>(apObj)->pComponents;
                        if (pComponents && pComponents->uiSize != 0) {
                            ObjectRefHandle hPlayer = hPlayer_f;
                            InventoryInterface::Handle hitem(hPlayer, apObj);
                            unsigned int uiCount = 0;
                            for (unsigned int uiID = DAT_1458d4980->FindStackPlayerHasNotTaken(hitem.uiID, uiCount); uiID < 0xffffffffu;
                                 uiID = DAT_1458d4980->FindStackPlayerHasNotTaken(hitem.uiID, uiCount)) {
                                JunkItemFound::NotifyOfJunkItemFound(uiCount);
                                BGSInventoryInterface_SetPlayerHasTakenStack(DAT_1458d4980, hitem.uiID, uiID);
                            }
                        }
                    }
                }
            }
            Actor* pThisActor = AsActor(this);
            if (pThisActor && PowerArmor::QActorInPowerArmor(*pThisActor))
                PowerArmor::HandleAddInventoryItem(*pThisActor, apObj, aspExtra);
            if (this == TESObjectREFR_pPlayerRefr) {
                HUDInventoryChangeMessageEvent::HandlePlayerItemAdded(apObj, *aspExtra.pPtr, auiCount);
                if (apObj->cFormType == 0x2c) {
                    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                    if (weapon.pObject) {
                        TESObjectWEAP::InstanceData* pWeaponData = static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr);
                        TESAmmo* pAmmo = pWeaponData ? pWeaponData->pAmmo : static_cast<TESObjectWEAP*>(weapon.pObject)->WeaponData.pAmmo;
                        if (pAmmo && static_cast<void*>(pAmmo) == static_cast<void*>(apObj)) {
                            if (Actor_GetCurrentAmmo(pPlayer, BGSEquipIndex_DEFAULT) != pAmmo) {
                                BGSObjectInstance kAmmoInstance(reinterpret_cast<TESForm*>(pAmmo), 0);
                                GetEquipManager()->EquipObject(GetPlayer(), kAmmoInstance, 0,
                                                           GetPlayer()->GetInventoryObjectCount(reinterpret_cast<TESBoundObject*>(pAmmo)), 0,
                                                           false, false, true, false, false);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1403fbb00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x140416ff0
// <lambda_f5aeb87ce47e6d80026f2fe45e791488>::operator()   tesobjectrefr.cpp:17042
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140417000 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class ExtraDataList {
public:
  ExtraDataList() throw();
  ~ExtraDataList() throw();
  void SetLevelItemExtra(unsigned) throw();
  void SetOverrideName(const char *) throw();
  long uiRefCount;
  char extraListData[0x24];
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) throw() : pObject(rhs.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
      delete pObject;
  }
  BSTSmartPointer &operator=(T *rhs) throw() {
    if (pObject != rhs) {
      if (rhs)
        _InterlockedIncrement(&rhs->uiRefCount);
      if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
        delete pObject;
      pObject = rhs;
    }
    return *this;
  }
  T *pObject;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned count) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(T));
  }
  T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  bool IsDefault() const throw();
  void AddToExtraDataList(BSTSmartPointer<ExtraDataList>,
                          TESBoundObject *) const throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
class BGSKeyword;
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
enum LeveledListAllBelowForce { LEVELED_LIST_DEFAULT };
class TESLeveledList {
public:
  void CalculateCurrentFormList(unsigned short, unsigned short,
                                BSScrapArray<CALCED_OBJECT> &,
                                LeveledListAllBelowForce, bool,
                                INSTANCE_FILTER *, const char *) throw();
};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};
class TESContainer {
public:
  int GetObjectCount(const TESObject *) const throw();
};
class BGSInventoryList {
public:
  unsigned GetCount(const TESBoundObject *) const throw();
};
extern TESContainer *TESForm_GetFormComponent(TESForm *, unsigned) throw();
class TESObjectREFR : public TESForm {
public:
  char refData[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
  char refData2[0x10];
  BGSInventoryList *pInventoryList;
  int GetInventoryObjectCount(TESBoundObject *object) const {
    int count = 0;
    if (object) {
      if (pInventoryList) {
        count = pInventoryList->GetCount(object);
      } else if (pObjectReference) {
        TESContainer *container = TESForm_GetFormComponent(pObjectReference, 0x544e4343);
        if (container)
          count = container->GetObjectCount(object);
      }
    }
    return count;
  }
  void AddInventoryItem(TESBoundObject *, BSTSmartPointer<ExtraDataList>,
                        unsigned, TESObjectREFR *, const INSTANCE_FILTER *,
                        const TESObjectREFR *) throw();
};
struct lambda_f5aeb87ce47e6d80026f2fe45e791488 {
  unsigned short &usLevel;
  TESObjectREFR *pThis;
  void operator()(TESLevItem *apLev) const;
};
// src: PC_PDB_2019 0x140417000
void lambda_f5aeb87ce47e6d80026f2fe45e791488::operator()(
    TESLevItem *apLev) const {
  if (apLev) {
    BSScrapArray<CALCED_OBJECT> calcobjA(16);
    apLev->leveledList.CalculateCurrentFormList(
        usLevel, 1, calcobjA, LEVELED_LIST_DEFAULT, true, 0, 0);
    for (unsigned i = 0; i < calcobjA.size; ++i) {
      int have = pThis->GetInventoryObjectCount(calcobjA[i].object);
      if (have < calcobjA[i].count) {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = new ExtraDataList;
        spExtra.pObject->SetLevelItemExtra(apLev->iFormID);
        if (!calcobjA[i].itemExtra.IsDefault())
          calcobjA[i].itemExtra.AddToExtraDataList(spExtra,
                                                   calcobjA[i].object);
        const char *name = calcobjA[i].overrideName;
        if (name && *name)
          spExtra.pObject->SetOverrideName(name);
        pThis->AddInventoryItem(calcobjA[i].object, spExtra,
                                      calcobjA[i].count - have, 0,
                                      &calcobjA[i].instanceFilter, 0);
      }
    }
  }
}
}   // namespace f4m_140417000
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
