#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include <new>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiAVObject.h"

// @f4 0x1409cc280
// PowerArmor::HandleItemTransfer   powerarmor.cpp:1765
namespace f4m_1409cc290 {
class BGSBipedObjectForm;
class BGSKeyword;
struct BSExtraData;
class TBO_InstanceData;
class TESContainer;
class TESObjectREFR;
class NiNode;

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    bool IsBroken() const;
    BSExtraData* GetByType(unsigned char aucType);
    BSExtraData* AddExtra(BSExtraData* apExtra);

    void IncRef() const { _InterlockedIncrement(&uiRefCount); }
    long DecRef() const { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: reasoned names (form type values)
enum
{
    ARMO_ID = 0x1d
};

// Slot 1 is the keyword test.  src: PC_PDB_2019 (class name), reasoned member name
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// Only the members this function reads are placed.
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unk008[0xc];
    unsigned int iFormID;        // 0x14
    unsigned short usFlags;      // 0x18
    unsigned char cFormType;     // 0x1a
};

class TESBoundObject : public TESForm
{
};

class TESObjectARMO : public TESBoundObject
{
public:
    unsigned char unk020[0x1f0];
    IKeywordFormBase Keywords;   // 0x210
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
};

BGSBipedObjectForm* BGSBipedObjectForm_GetFormAsBipedObject(TESForm* apForm);   // BGSBipedObjectForm::GetFormAsBipedObject
BGSKeyword* PowerArmor_GetArmorKeyword();                           // PowerArmor::GetFrameKeyword

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// Only the layout and the walk ends of the engine's array.
template <class T>
class BSTArray
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // 0x10
    unsigned int uiPad14;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};

// A plain forward iterator over the inventory list's items.
class BGSInventoryItemIterator
{
public:
    explicit BGSInventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    BGSInventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BGSInventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

class TESObjectREFR
{
public:
    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    TESContainer* TESObjectREFR_HasContainer();   // TESObjectREFR::HasContainer

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            BGSInventoryItemIterator it(pList->uiSize == 0 ? 0 : pList->pData);
            BGSInventoryItemIterator itEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; it != itEnd; ++it)
            {
                if (arFunctor(*it) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer();
            if (pContainer)
            {
                TESContainer_ForEachContainerObject(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    bool IsFurniture() const;
    NiNode* Get3D() const;   // a virtual in the game (slot 140)

    unsigned char unk000[0xe0];
    void* pLoadedData;                  // 0xe0
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    ExtraDataList* pExtraList;          // 0x100
};

// The data handler's list of the forms of one type.
class TESDataHandler
{
public:
    unsigned char unk000[0xdd0];
    BSTArray<TESForm*> Forms;    // 0xdd0, the forms of the type this function walks
};

extern TESDataHandler* DAT_1458cf080;   // the data handler singleton

class TaskQueueInterface
{
public:
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* apFurniture, bool abFlag, BGSInventoryItem* apItem, bool abAddedFusionCore,
                                             bool abFlag2);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

namespace
{
void MoveItemToPlayerInventory(TESObjectREFR& arFurniture, TESBoundObject& arObject, unsigned int auiStackID);
}

// The form walk's closure (the original is a lambda; its body is at 0x1409d3700).
struct AttachItemFunctor
{
    AttachItemFunctor(TESBoundObject& aItem, TESObjectREFR& aFurniture, bool& aFound, bool& aFromContainer, bool& aAttaches,
                      bool& aAddedFusionCore) :
        arItem(aItem), arArmorFurniture(aFurniture), bfound(aFound), abFromContainer(aFromContainer),
        battachesToArmor(aAttaches), baddedFusionCore(aAddedFusionCore)
    {
    }
    BSContainer::ForEachResult lambda_14c69e20_op_call(TESForm* apForm) const;

    TESBoundObject& arItem;
    TESObjectREFR& arArmorFurniture;
    bool& bfound;
    bool& abFromContainer;
    bool& battachesToArmor;
    bool& baddedFusionCore;
};

// What the form walk's closure works with; only what its body reads.
class BGSObjectInstanceExtra;

namespace BGSMod
{
namespace Attachment
{
class Mod
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apName, const TBO_InstanceData* apData) const;

    unsigned char unk000[0xc2];
    unsigned char cTargetFormType;   // 0xc2
};
}
}

class BGSObjectInstanceExtra
{
public:
    BGSObjectInstanceExtra();
    static void* operator new(size_t auiSize);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucIndex);
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucIndex, unsigned char aucRank, bool abFlag);
};

// A recipe: the items it needs and the form it makes.
class BGSConstructibleObject : public TESForm
{
public:
    struct Component
    {
        TESForm* pForm;         // 0x00
        unsigned int uiCount;   // 0x08
    };

    unsigned char unk020[0x30];
    BSTArray<Component>* pRequiredItems;   // 0x50
    void* unk058;
    TESForm* pCreatedItem;                 // 0x60
};

// The mods one walk collects.
struct CollectedMods
{
    CollectedMods() : uiCount(0) {}

    BGSMod::Attachment::Mod* apMods[8];
    unsigned int uiCount;
};

// src: reasoned names (the extra data type of BGSObjectInstanceExtra; the form types of a recipe and of an object mod)
enum
{
    EXTRA_OBJECT_INSTANCE = 0x35,
    COBJ_ID = 0x8f,
    OMOD_ID = 0x90
};

// src: reasoned name (the scene graph update the body ends with)
void UpdateNode(NiNode* apNode);

// The inner walks the closure's body runs: other functions of the game's file, declared here by what they are given
// rather than with the closures the game passes them.
void BGSObjectInstanceExtra_ForEachModIndexData(BGSObjectInstanceExtra* apExtra, BGSConstructibleObject*& arpRecipe, CollectedMods& arMods);
void BGSTypedKeywordValueArray_ForEachKeyword(TESObjectREFR& arRef, BGSMod::Attachment::Mod*& arpMod, bool& arbAttaches);
void BGSObjectInstanceExtra_ForEachModIndexData_2(BGSObjectInstanceExtra* apExtra, BGSMod::Attachment::Mod*& arpMod, TESBoundObject& arItem, bool& arbAddedFusionCore,
                   TESObjectREFR& arRef, bool& arbAdd, CollectedMods& arMods);
BSContainer::ForEachResult lambda_c8558838_op_call(NiNode*& arpRoot, BGSMod::Attachment::Mod* apMod);

namespace PowerArmor
{
bool IsPowerArmorBattery(const TESBoundObject* apObject);
}

// The closure's body: when the form is the recipe that turns the item into an object mod, takes that mod off the
// furniture's armor (the item is leaving) or puts it on (the item is arriving). The game compiles it in the same file
// as its caller, and the caller depends on the body being visible. It follows the game's function but is not checked
// byte for byte here.
BSContainer::ForEachResult AttachItemFunctor::lambda_14c69e20_op_call(TESForm* apForm) const
{
    if (apForm && apForm->cFormType == COBJ_ID)
    {
        BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
        if (pRecipe->pRequiredItems)
        {
            BSTArray<BGSConstructibleObject::Component>::iterator it = pRecipe->pRequiredItems->begin();
            if (it != pRecipe->pRequiredItems->end() && (*it).pForm && (*it).pForm->iFormID == arItem.iFormID && pRecipe->pCreatedItem &&
                pRecipe->pCreatedItem->cFormType == OMOD_ID)
            {
                BGSObjectInstanceExtra* pInstanceExtra =
                    reinterpret_cast<BGSObjectInstanceExtra*>(arArmorFurniture.pExtraList->GetByType(EXTRA_OBJECT_INSTANCE));
                bfound = true;
                if (abFromContainer)
                {
                    if (pInstanceExtra)
                    {
                        CollectedMods mods;
                        BGSObjectInstanceExtra_ForEachModIndexData(pInstanceExtra, pRecipe, mods);
                        if (mods.uiCount)
                        {
                            pInstanceExtra->RemoveMod(mods.apMods[0], 0xff);
                            NiNode* pRoot = arArmorFurniture.Get3D();
                            if (pRoot)
                            {
                                for (unsigned int i = 0; i < mods.uiCount; ++i)
                                {
                                    if (lambda_c8558838_op_call(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                        break;
                                }
                                UpdateNode(pRoot);
                            }
                        }
                    }
                }
                else
                {
                    BGSMod::Attachment::Mod* pMod = reinterpret_cast<BGSMod::Attachment::Mod*>(pRecipe->pCreatedItem);
                    if (pMod->cTargetFormType == ARMO_ID)
                    {
                        if (arArmorFurniture.pLoadedData && arArmorFurniture.IsFurniture())
                            BGSTypedKeywordValueArray_ForEachKeyword(arArmorFurniture, pMod, battachesToArmor);
                        if (battachesToArmor)
                        {
                            bool bAdd = true;
                            if (pInstanceExtra)
                            {
                                CollectedMods mods;
                                BGSObjectInstanceExtra_ForEachModIndexData_2(pInstanceExtra, pMod, arItem, baddedFusionCore, arArmorFurniture, bAdd, mods);
                                if (mods.uiCount)
                                {
                                    NiNode* pRoot = arArmorFurniture.Get3D();
                                    if (pRoot)
                                    {
                                        for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        {
                                            if (lambda_c8558838_op_call(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                                break;
                                        }
                                    }
                                    for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        pInstanceExtra->RemoveMod(mods.apMods[i], 0xff);
                                }
                            }
                            else
                            {
                                pInstanceExtra = new BGSObjectInstanceExtra();
                                arArmorFurniture.pExtraList->AddExtra(reinterpret_cast<BSExtraData*>(pInstanceExtra));
                            }
                            if (bAdd)
                            {
                                pInstanceExtra->AddMod(*pMod, 0, 1, true);
                                NiNode* pRoot = arArmorFurniture.Get3D();
                                if (pRoot)
                                {
                                    pMod->TryAttach3DRecurse(pRoot, 0, 0);
                                    if (PowerArmor::IsPowerArmorBattery(&arItem))
                                        baddedFusionCore = true;
                                    UpdateNode(pRoot);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bfound ? BSContainer::STOP : BSContainer::CONTINUE;
}

struct FindArmorStackFunctor;

// The stack walk's closure (the original is a lambda inside the item walk's lambda).
struct MatchStackFunctor
{
    MatchStackFunctor(BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult, BGSInventoryItem& aItem,
                      unsigned int& aStackID) :
        aspItemExtra(aExtra), containerResult(aResult), arInvItem(aItem), uiarmorStackID(aStackID)
    {
    }

    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
    BGSInventoryItem& arInvItem;
    unsigned int& uiarmorStackID;
};

void BGSInventoryItem_ForEachStack(BGSInventoryItem* apItem, const MatchStackFunctor& arFunctor);   // BGSInventoryItem::ForEachStack

// The item walk's closure (the original is a lambda): finds the furniture's armor piece that fills the item's slots.
struct FindArmorStackFunctor
{
    FindArmorStackFunctor(TESBoundObject*& aObj, BGSBipedObjectForm*& aBipObj, TESBoundObject& aItem, unsigned int& aStackID,
                          BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult) :
        pobj(aObj), pbipObj(aBipObj), arItem(aItem), uiarmorStackID(aStackID), aspItemExtra(aExtra), containerResult(aResult)
    {
    }

    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem& arInvItem) const
    {
        pobj = arInvItem.pObject;
        if (pobj && pobj->cFormType == ARMO_ID)
        {
            BGSBipedObjectForm* pInvBipObj = BGSBipedObjectForm_GetFormAsBipedObject(pobj);
            if (pInvBipObj && pInvBipObj->FillsMatchingBipedSlots(pbipObj))
            {
                if (pobj->iFormID == arItem.iFormID)
                {
                    uiarmorStackID = 0;
                    BGSInventoryItem_ForEachStack(&arInvItem, MatchStackFunctor(aspItemExtra, containerResult, arInvItem, uiarmorStackID));
                }
                else
                {
                    uiarmorStackID = 0;
                    containerResult = BSContainer::STOP;
                }
            }
        }
        return containerResult;
    }

    TESBoundObject*& pobj;
    BGSBipedObjectForm*& pbipObj;
    TESBoundObject& arItem;
    unsigned int& uiarmorStackID;
    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
};

void TESContainer_ForEachContainerObject(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<FindArmorStackFunctor>& arFunctor);

namespace PowerArmor
{
void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                        BSTSmartPointer<const ExtraDataList> aspItemExtra);
}

// src: PC_PDB_2019 0x1409cc290
void PowerArmor::HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                                    BSTSmartPointer<const ExtraDataList> aspItemExtra)
{
    MemoryContextScope memoryContext(0x65);
    bool bfound = false;
    bool battachesToArmor = false;
    bool baddedFusionCore = false;
    AttachItemFunctor attachItem(arItem, arArmorFurniture, bfound, abFromContainer, battachesToArmor, baddedFusionCore);
    BSTArray<TESForm*>& rForms = DAT_1458cf080->Forms;
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        TESForm* pForm = *it;
        if (pForm && attachItem.lambda_14c69e20_op_call(pForm) == BSContainer::STOP)
            break;
    }
    if (!battachesToArmor && !abFromContainer)
    {
        if (arItem.cFormType == ARMO_ID && static_cast<TESObjectARMO&>(arItem).Keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0) &&
            !(aspItemExtra && aspItemExtra->IsBroken()))
        {
            BGSBipedObjectForm* pbipObj = BGSBipedObjectForm_GetFormAsBipedObject(&arItem);
            if (pbipObj)
            {
                unsigned int uiarmorStackID = 0;
                TESBoundObject* pobj = 0;
                BSContainer::ForEachResult containerResult = BSContainer::CONTINUE;
                FindArmorStackFunctor findArmorStack(pobj, pbipObj, arItem, uiarmorStackID, aspItemExtra, containerResult);
                arArmorFurniture.ForEachInventoryItem(findArmorStack);
                if (containerResult == BSContainer::STOP)
                {
                    MoveItemToPlayerInventory(arArmorFurniture, *pobj, uiarmorStackID);
                }
            }
        }
        else
        {
            MoveItemToPlayerInventory(arArmorFurniture, arItem, 0);
        }
    }
    TaskQueueInterface_pInstance->QueueSyncPowerArmorFurnitureVisuals(&arArmorFurniture, true, 0, baddedFusionCore, false);
}
}   // namespace f4m_1409cc290

// @f4 0x1409d4ff0
// <lambda_9e61a92d2c79e82034a1db7fcfdca1f5>::operator()   powerarmor.cpp:2995
namespace f4m_1409d5000 {
class BSExtraData;
class TBO_InstanceData;
class BGSMod;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    void* pHead;
    void* pTail;
    void* pFlags;
};

enum { EXTRA_OBJECT_INSTANCE = 0x35 };

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraLock);
        return List.GetExtraData(aeType);
    }
    void* vtable;
    BaseExtraList List;
    BSReadWriteLock ExtraLock;
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
    void* vtable;
    uint32_t uiSlots;
};

class TESObjectARMOPad
{
public:
    virtual ~TESObjectARMOPad();
    char pad08[0x1E0 - 0x8];
};

class TESObjectARMO : public TESObjectARMOPad, public BGSBipedObjectForm
{
};

struct BGSObjectInstance {
    TESObjectARMO* pObject;
    TBO_InstanceData* pInstanceData;
};

struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    Stack* pNextStack;
    ExtraDataList* pExtra;
};

struct ModVisitInner {
    void*& rModList;
    TBO_InstanceData*& rpInstanceData;
    void*& rResult;
};

struct ModVisitOuter {
    bool& rbFound;
    ModVisitInner& rInner;
};

struct ModVisitor {
    ModVisitOuter& rOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda>
void BGSObjectInstanceExtra_ForEachModIndexData_4(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

struct EquipStackVisitor {
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

BSContainer::ForEachResult lambda_9e61a92d_op_call(EquipStackVisitor& arSelf, Stack& arStack)
{
    BGSObjectInstance* pInstance = arSelf.rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &arSelf.rIgnoredInstance || arSelf.rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = arSelf.rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* pInstanceData = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { arSelf.rModList, pInstanceData, arSelf.rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            BGSObjectInstanceExtra_ForEachModIndexData_4(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1409d5000

// @f4 0x1409dabb0
// TESObjectREFR::ForEachInventoryItem<<lambda_f59a42b8d14daf2c78cd4857e7e0e363> >   tesobjectrefr.h:1031
namespace f4m_1409dabc0 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_9(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_9(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_9(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_1409dabc0
