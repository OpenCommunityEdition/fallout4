#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"


// 1.10.163: 0x1409db540
namespace f4m_1409db540 {
struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    ListNode* next; // +0x10
    uint64_t unk18;
    uint32_t unk20;
    uint8_t flags; // +0x24
};

struct ListOwner {
    uint64_t unk00;
    ListNode* head; // +0x08
};

// Walks a chain of nodes, counting those whose low flag bits are clear
// until a node with one of those bits set is reached or the chain ends.
int FUN_1409db540(ListOwner* owner, int** counter) {
    int result = 1;
    ListNode* node = owner->head;
    do {
        if (!node) break;
        bool b = (node->flags & 7) != 0;
        if (!b) {
            ++**counter;
        }
        node = node->next;
        result = !b;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1409db540

// 1.10.163: 0x1409db580
namespace f4m_1409db580 {
// addr: 0x1409db580
// src: reasoned from the lambda body and the inventory stack list layout

struct Stack1409db580
{
    char pad0[0x10];
    Stack1409db580* next;      // +0x10
    void* extra;               // +0x18
};

struct Item1409db580
{
    void* obj;
    Stack1409db580* stacks;    // +8
};

struct Lambda1409db580
{
    void** pList;              // +0
    int* pFlag;                // +8
    Item1409db580* item;       // +0x10
    int* pCount;               // +0x18
};

extern "C" bool FUN_1400828b0(void*, void*);
extern "C" char* FUN_1401a7c70(Item1409db580*, unsigned int);

int FUN_1409db580(Item1409db580* self, Lambda1409db580* fn)
{
    int r = 1;
    Stack1409db580* s = self->stacks;
    do
    {
        if (!s)
            break;
        if (*fn->pList && FUN_1400828b0(*fn->pList, s->extra))
        {
            *fn->pFlag = 0;
        }
        else
        {
            char* st = FUN_1401a7c70(fn->item, 0);
            if (*(unsigned int*)(st + 0x20) > 1)
            {
                *fn->pCount = 0;
                *fn->pFlag = 0;
            }
        }
        if (*fn->pFlag == 1)
            ++*fn->pCount;
        r = *fn->pFlag;
        s = s->next;
    } while (r == 1);
    return r;
}
}   // namespace f4m_1409db580

// 1.10.163: 0x1409db610
namespace f4m_1409db610 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one ForEachArmorAddonToBeReequipped's lambda over the inventory items passes to this ForEachStack
// instance, for ForEachArmorAddonToBeReequipped's instance over QueueAddonsFunctor.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

namespace
{
struct QueueAddonsFunctor;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types); ForEach's instance over QueueAddonsFunctor has
// no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray::ForEach<QueueAddonsFunctor> (src: PDB 1.10.155)
    BSContainer::ForEachResult FUN_1409d76c0(QueueAddonsFunctor& functor) const;
};

class BGSKeyword;
class TBO_InstanceData;

// src: PDB 1.10.155 (the virtual destructor)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases); private stand-ins until include/ has them
class TESForm : public BaseFormComponent
{
    uint8_t unknown008[0x18];
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    uint8_t unknown020[0x48];
};

class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};

class BGSEquipType : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBipedObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBlockBashData : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the nested addon type, ModelArray, GetModelArray); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
public:
    struct ArmorAddon;

    const BSTArray<ArmorAddon, BSTArrayHeapAllocator>* GetModelArray() const { return &ModelArray; }

private:
    uint8_t unknown250[0x58];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    uint8_t unknown2c0[0x20];
};

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155)
BGSKeyword* FUN_1401e2a10();

// src: PDB 1.10.155 (members, the nested stack with its flags, its virtual destructor, members, QNext, IsFlagSet and
// IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        bool IsFlagSet(Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0xC];
        unsigned short usFlags;
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachArmorAddonToBeReequipped's lambda, which passes the armor's addons to the
// functor for every stack that should be equipped, or is equipped while the armor lacks the power armor keyword
struct ReequipAddonQueuer
{
    ReequipAddonQueuer(TESObjectARMO*& parmor, QueueAddonsFunctor& functor) : parmor(parmor), functor(functor) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsFlagSet(BGSInventoryItem::Stack::INV_SHOULD_EQUIP) ||
            (arStack.IsEquipped() && parmor && !parmor->HasKeyword(FUN_1401e2a10(), 0)))
        {
            if (parmor)
            {
                const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* modelArray = parmor->GetModelArray();
                if (modelArray)
                    modelArray->FUN_1409d76c0(functor);
            }
        }
        return BSContainer::Continue;
    }

    TESObjectARMO*& parmor;
    QueueAddonsFunctor& functor;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<ReequipAddonQueuer>(const ReequipAddonQueuer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_1409db610

// 1.10.163: 0x1409dba70
namespace f4m_1409dba70 {
// src: PDB 1.10.155 (BGSInventoryItem, BGSInventoryItem::Stack)
struct BGSInventoryItem_Stack;

struct BGSInventoryItem_Stack {
	char pad00[0x10];
	BGSInventoryItem_Stack* spNextStack; // +0x10
};

struct BGSInventoryItem {
	void* pObject;                       // +0x00
	BGSInventoryItem_Stack* spStackData; // +0x08 (BSTSmartPointer pPtr)
};

// src: PDB 1.10.155 (lambda functor layout from pseudocode)
struct FUN_1409dba70_Functor {
	BGSInventoryItem* arMovedItem; // +0x00
	uint32_t* containerResult;     // +0x08
	uint32_t* uistackcount;        // +0x10
};

// src: PDB 1.10.155 (BGSInventoryItem::Stack::operator==)
extern "C" bool FUN_1401a5900(BGSInventoryItem_Stack* left, BGSInventoryItem_Stack* right);

// src: PDB 1.10.155 (BGSInventoryItem::ForEachStack<<lambda_8668ebd2aa7400067419c532a6b8e0de>>)
__int64 FUN_1409dba70(BGSInventoryItem* self, FUN_1409dba70_Functor* arFunctor)
{
	BGSInventoryItem_Stack* pStack = self->spStackData;
	__int64 result = 1;

	do {
		if (pStack == nullptr) {
			break;
		}
		BGSInventoryItem_Stack* movedStack = arFunctor->arMovedItem->spStackData;
		if (FUN_1401a5900(movedStack, pStack)) {
			*arFunctor->containerResult = 0;
		} else {
			++*arFunctor->uistackcount;
		}
		pStack = pStack->spNextStack;
		result = *arFunctor->containerResult;
	} while ((unsigned int)result == 1);

	return result;
}
}   // namespace f4m_1409dba70

// 1.10.163: 0x1409dbb30
namespace f4m_1409dbb30 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one ForEachArmorAddonToBeReequipped's lambda over the inventory items passes to this ForEachStack
// instance, for ForEachArmorAddonToBeReequipped's instance over SetAddonTextureDegradeFunctor.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

namespace
{
struct SetAddonTextureDegradeFunctor;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types); ForEach's instance over
// SetAddonTextureDegradeFunctor has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray::ForEach<SetAddonTextureDegradeFunctor> (src: PDB 1.10.155)
    BSContainer::ForEachResult FUN_1409d7730(SetAddonTextureDegradeFunctor& functor) const;
};

class BGSKeyword;
class TBO_InstanceData;

// src: PDB 1.10.155 (the virtual destructor)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases); private stand-ins until include/ has them
class TESForm : public BaseFormComponent
{
    uint8_t unknown008[0x18];
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    uint8_t unknown020[0x48];
};

class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};

class BGSEquipType : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBipedObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBlockBashData : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the nested addon type, ModelArray, GetModelArray); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
public:
    struct ArmorAddon;

    const BSTArray<ArmorAddon, BSTArrayHeapAllocator>* GetModelArray() const { return &ModelArray; }

private:
    uint8_t unknown250[0x58];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    uint8_t unknown2c0[0x20];
};

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155)
BGSKeyword* FUN_1401e2a10();

// src: PDB 1.10.155 (members, the nested stack with its flags, its virtual destructor, members, QNext, IsFlagSet and
// IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        bool IsFlagSet(Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0xC];
        unsigned short usFlags;
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachArmorAddonToBeReequipped's lambda, which passes the armor's addons to the
// functor for every stack that should be equipped, or is equipped while the armor lacks the power armor keyword
struct ReequipAddonDegradeSetter
{
    ReequipAddonDegradeSetter(TESObjectARMO*& parmor, SetAddonTextureDegradeFunctor& functor)
        : parmor(parmor), functor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsFlagSet(BGSInventoryItem::Stack::INV_SHOULD_EQUIP) ||
            (arStack.IsEquipped() && parmor && !parmor->HasKeyword(FUN_1401e2a10(), 0)))
        {
            if (parmor)
            {
                const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* modelArray = parmor->GetModelArray();
                if (modelArray)
                    modelArray->FUN_1409d7730(functor);
            }
        }
        return BSContainer::Continue;
    }

    TESObjectARMO*& parmor;
    SetAddonTextureDegradeFunctor& functor;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<ReequipAddonDegradeSetter>(
    const ReequipAddonDegradeSetter& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_1409dbb30

// 1.10.163: 0x1409dbbd0
namespace f4m_1409dbbd0 {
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
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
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
void FUN_1409db020(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

struct lambda_1409dbbd0 {
    BSContainer::ForEachResult operator()(Stack& arStack) const;
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};


__forceinline BSContainer::ForEachResult lambda_1409dbbd0::operator()(Stack& arStack) const
{
    BGSObjectInstance* pInstance = rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &rIgnoredInstance || rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* pInstanceData = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { rModList, pInstanceData, rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            FUN_1409db020(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}

struct InventoryItem {
    void* pObject;
    Stack* pStackData;
};

BSContainer::ForEachResult FUN_1409dbbd0(InventoryItem* apItem, const lambda_1409dbbd0& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    Stack* pStack = apItem->pStackData;
    while (eResult == BSContainer::FER_CONTINUE && pStack) {
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace f4m_1409dbbd0
