#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140165170
// GROUP_REACTION::LoadFrom   tesreactionform.cpp:1403
namespace f4m_140165180 {
struct ByteStream_140165180 {
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

struct Quad_140165180 {
    uint8_t b0, b1, b2, b3;
};

struct Record_140165180 {
    uint64_t head;
    Quad_140165180 mid;
    Quad_140165180 last;
};

static inline void ReadQuad(Quad_140165180* dst, ByteStream_140165180* stream)
{
    dst->b0 = *stream->cursor++;
    dst->b1 = *stream->cursor++;
    dst->b2 = *stream->cursor++;
    dst->b3 = *stream->cursor++;
}

void GROUP_REACTION_LoadFrom(Record_140165180* out, ByteStream_140165180* stream)
{
    union {
        uint32_t value;
        Quad_140165180 quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->mid, stream);
    ReadQuad(&out->last, stream);
    out->head = head.value;
}
}   // namespace f4m_140165180

// @f4 0x140165240
// TESReactionForm::TESReactionForm   tesreactionform.cpp:49
namespace f4m_140165250 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows TESReactionForm: BSSimpleList<GROUP_REACTION*> m_reactionList at +8 here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// TESReactionForm: the two spin locks occupy offsets 8 and 0x10 and the
// reaction type byte sits at 0x18; the vftable is installed by the constructor.
class TESReactionForm {
public:
    TESReactionForm() : lock1(), lock2(), type(14) {}
    virtual void Update();
    PairOfUInt32 lock1;
    PairOfUInt32 lock2;
    uint8_t type;
};

TESReactionForm* TESReactionForm_ctor(TESReactionForm* p)
{
    p->TESReactionForm::TESReactionForm();
    return p;
}
}   // namespace f4m_140165250

// @f4 0x140165270
// TESReactionForm::~TESReactionForm   tesreactionform.cpp:57
namespace f4m_140165280 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142c5a278[];
void TESReactionForm_FreeReactionList(Object* apThis);
void BSSimpleList_dtor(void* apThis);
extern void* DAT_142c4bf38[];

void TESReactionForm_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c5a278;
	TESReactionForm_FreeReactionList(apThis);
	BSSimpleList_dtor(&apThis->k8);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140165280

// @f4 0x1401652b0
// TESReactionForm::InitializeDataComponent   tesreactionform.cpp:65
namespace f4m_1401652c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void TESReactionForm_InitializeDataComponent(UnkObject* self) {
    self->unk18 = 14;
}
}   // namespace f4m_1401652c0

// @f4 0x1401652c0
// TESReactionForm::ClearDataComponent   tesreactionform.cpp:74
namespace f4m_1401652d0 {
extern "C" void TESReactionForm_FreeReactionList(void* self);
// src: PC_PDB_2019 0x1401652d0
void TESReactionForm_ClearDataComponent(void* self) { TESReactionForm_FreeReactionList(self); }
}   // namespace f4m_1401652d0

// @f4 0x1401652d0
// TESReactionForm::CopyComponent   tesreactionform.cpp:176
namespace f4m_1401652e0 {
class BaseFormComponent
{
public:
    virtual void Initialize();
};

class TESFaction;
struct MemoryManager;

struct Reaction
{
    TESFaction* faction;
    int32_t modifier;
    uint32_t classification;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateReactionMemory(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
}

struct ReactionNode
{
    Reaction* reaction;
    ReactionNode* next;

    explicit ReactionNode(Reaction* value) : reaction(value), next(0) {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    void TESReactionForm_CopyComponent(BaseFormComponent* component);
    void TESReactionForm_FreeReactionList();

    ReactionNode reactions;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = etMemContextS;
        etMemContextS = value;
    }

    void Leave() { etMemContextS = previous; }
};

void TESReactionForm::TESReactionForm_CopyComponent(BaseFormComponent* component)
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    TESReactionForm* source = dynamic_cast<TESReactionForm*>(component);
    if (source)
    {
        TESReactionForm_FreeReactionList();
        ReactionNode* destination = &reactions;
        ReactionNode* current = &source->reactions;
        while (current)
        {
            Reaction* original = current->reaction;
            if (!original)
                break;
            Reaction* copied = static_cast<Reaction*>(AllocateReactionMemory(sizeof(Reaction)));
            copied->faction = original->faction;
            copied->modifier = original->modifier;
            copied->classification = original->classification;

            ReactionNode* tail = destination;
            while (tail->next)
                tail = tail->next;
            if (tail->reaction)
            {
                void* memory = AllocateReactionMemory(sizeof(ReactionNode));
                tail->next = memory ? new (memory) ReactionNode(copied) : 0;
            }
            else
            {
                tail->reaction = copied;
            }
            if (destination->next)
                destination = destination->next;
            current = current->next;
        }
    }
    allocation.Leave();
}
}   // namespace f4m_1401652e0

// @f4 0x140165480
// TESReactionForm::InitComponent   tesreactionform.cpp:121
namespace f4m_140165490 {
// src: PC_PDB_2019 0x140165490

class TESForm;
class TESFile;

struct GROUP_REACTION
{
    TESForm* form;
    int reaction;
    int unk0C;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);
    void TESForm_AddCompileIndex(unsigned int* apID, TESFile* apFile);
    TESForm* TESForm_GetFormByNumericID(unsigned int auiID);
    void BSSimpleList_RemoveAll(BSSimpleList<GROUP_REACTION*>* apNode,
                       void* apCallback, void* apParam);
    void MemoryManager_Deallocate(char* apManager, void* apMemory, bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void FreeMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, apMemory, false);
}

void TESReactionForm::InitComponent(TESForm* apOwner)
{
    BSMemoryContext context(0x62);
    BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList;
    TESFile* pFile = apOwner ? TESForm_GetFile(apOwner, -1) : 0;
    while (pNode)
    {
        GROUP_REACTION* pReaction = pNode->m_item;
        if (!pReaction)
            break;

        uint32_t tempID = (uint32_t)(uintptr_t)pReaction->form;
        TESForm_AddCompileIndex(&tempID, pFile);
        pReaction->form = TESForm_GetFormByNumericID(tempID);
        if (pReaction->form)
        {
            pNode = pNode->m_pkNext;
            continue;
        }

        BSSimpleList<GROUP_REACTION*>* pNext = pNode->m_pkNext;
        if (pNext)
        {
            pNode->m_pkNext = pNext->m_pkNext;
            pNode->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            BSSimpleList_RemoveAll(pNext, 0, 0);
            FreeMemory(pNext);
        }
        else
        {
            pNode->m_item = 0;
        }
        FreeMemory(pReaction);
    }
}
}   // namespace f4m_140165490

// @f4 0x140165700
// TESReactionForm::GetLowestReaction   tesreactionform.cpp:1121
namespace f4m_140165710 {
struct RankedItem
{
    void*   object;
    int32_t rank;
};

// A node of the engine's singly linked list; the head node is stored in the owner.
struct RankedItemNode
{
    RankedItem*     item;
    RankedItemNode* next;
};

struct RankedItemOwner
{
    int32_t TESReactionForm_GetLowestReaction(void** bestObject, bool (*filter)(void* object, void* context), void* context);

    uint64_t       unk00;
    RankedItemNode items; // 0x08
};

// Finds the lowest rank among the items the filter accepts (all of them without a filter), optionally returning
// the object that has it. Returns 0 when nothing qualifies.
int32_t RankedItemOwner::TESReactionForm_GetLowestReaction(void** bestObject, bool (*filter)(void* object, void* context), void* context)
{
    int32_t best = 0x7FFFFFFF;
    for (RankedItemNode* node = &items; node; node = node->next)
    {
        RankedItem* item = node->item;
        if (!item)
            break;
        if (!filter || filter(item->object, context))
        {
            if (item->rank < best)
            {
                best = item->rank;
                if (bestObject)
                    *bestObject = item->object;
            }
        }
    }
    if (best == 0x7FFFFFFF)
        return 0;
    return best;
}
}   // namespace f4m_140165710

// @f4 0x1401657a0
// TESReactionForm::GetHighestReaction   tesreactionform.cpp:1155
namespace f4m_1401657b0 {
struct PriorityEntry {
    void* object;
    int32_t priority;
};

struct PriorityNode {
    PriorityEntry* entry;
    PriorityNode* next;
};

typedef bool (*PriorityFilter)(void* object, void* context);

struct PriorityList {
    int32_t TESReactionForm_GetHighestReaction(void** best, PriorityFilter filter, void* context);

    uint64_t unk00;
    PriorityNode head;
};

// Returns the highest priority accepted by the filter (0 when none) and its object.
int32_t PriorityList::TESReactionForm_GetHighestReaction(void** best, PriorityFilter filter, void* context) {
    int32_t highest = static_cast<int32_t>(0x80000000);
    for (PriorityNode* node = &head; node; node = node->next) {
        PriorityEntry* entry = node->entry;
        if (!entry) {
            break;
        }
        if (!filter || filter(entry->object, context)) {
            if (entry->priority > highest) {
                highest = entry->priority;
                if (best) {
                    *best = entry->object;
                }
            }
        }
    }
    if (highest != static_cast<int32_t>(0x80000000)) {
        return highest;
    }
    return 0;
}
}   // namespace f4m_1401657b0

// @f4 0x1401659d0
// TESReactionForm::GetReaction   tesreactionform.cpp:1187
namespace f4m_1401659e0 {
struct Node
{
    void* key;
    uint32_t value;
};

struct Link
{
    Node* node;
    Link* next;
};

struct Object
{
    uint8_t unknown000[8];
    Link link;
};

uint32_t TESReactionForm_GetReaction(Object* object, void* key)
{
    if (key == nullptr)
        return 0;
    Link* link = &object->link;
    while (link != nullptr)
    {
        Node* node = link->node;
        if (node == nullptr)
            return 0;
        if (node->key == key)
            return node->value;
        link = link->next;
    }
    return 0;
}
}   // namespace f4m_1401659e0

// @f4 0x140165a10
// TESReactionForm::ModReaction   tesreactionform.cpp:1253
namespace f4m_140165a20 {
// src: PC_PDB_2019 0x140165a20

class TESForm;

struct GROUP_REACTION
{
    TESForm* form;
    int reaction;
    int unk0C;
};

class BaseFormComponent
{
public:
    uint64_t m_unk00;
};

class TESReactionForm : public BaseFormComponent
{
public:
    void ModReaction(TESForm* apForm, int aiReaction);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    void op_delete(void* apMemory);
    void BSSimpleList_Remove(BSSimpleList<GROUP_REACTION*>* apList,
                       GROUP_REACTION* const& arReaction,
                       void* apUnused1, void* apUnused2);
    void* MemoryManager_Allocate(char* apManager, uint64_t auiSize, unsigned int auiAlign,
                        bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void* AllocateMemory(uint64_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

inline BSSimpleList<GROUP_REACTION*>* NewListNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew =
        (BSSimpleList<GROUP_REACTION*>*)AllocateMemory(0x10);
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::ModReaction(TESForm* apForm, int aiReaction)
{
    BSMemoryContext context(0x62);
    if (!apForm || !aiReaction)
        return;
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    for (BSSimpleList<GROUP_REACTION*>* pNode = pList; pNode;
         pNode = pNode->m_pkNext)
    {
        GROUP_REACTION* pItem = pNode->m_item;
        if (!pItem)
            break;
        GROUP_REACTION* fr = pItem;
        if (pItem->form == apForm)
        {
            pItem->reaction += aiReaction;
            if (!pItem->reaction)
            {
                BSSimpleList_Remove(pList, fr, 0, 0);
                op_delete(pItem);
            }
            return;
        }
    }

    GROUP_REACTION* pReaction = (GROUP_REACTION*)AllocateMemory(0x10);
    pReaction->form = apForm;
    pReaction->reaction = aiReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = pList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewListNode(pReaction);
    else
        pTail->m_item = pReaction;

}
}   // namespace f4m_140165a20

// @f4 0x140165b90
// TESReactionForm::GetFactionCombatRelation   tesreactionform.cpp:1297
namespace f4m_140165ba0 {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[4];
    uint32_t unknown00c;
};

struct Node
{
    Entry* unknown000;
    Node* unknown008;
};

struct Object
{
    uint8_t unknown000[8];
    Node unknown008;
};

uint32_t TESReactionForm_GetFactionCombatRelation(Object* object, void* key)
{
    if (key == nullptr)
        return 0;
    Node* node = &object->unknown008;
    while (node != nullptr)
    {
        Entry* entry = node->unknown000;
        if (entry == nullptr)
            return 0;
        if (entry->unknown000 == key)
            return entry->unknown00c;
        node = node->unknown008;
    }
    return 0;
}
}   // namespace f4m_140165ba0

// @f4 0x140165bd0
// TESReactionForm::SetFightReaction   tesreactionform.cpp:1318
namespace f4m_140165be0 {
// src: PC_PDB_2019 0x140165be0
// Shared/FormComponents/TESReactionForm.cpp

class TESForm;

class GROUP_REACTION
{
public:
    TESForm* pForm;         // 0x00
    uint32_t unk08;         // 0x08
    int iFightReaction;     // 0x0C
};

class BaseFormComponent
{
public:
    void* pVftable;         // 0x00
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

class TESReactionForm : public BaseFormComponent
{
public:
    void SetFightReaction(TESForm* apForm, int aiFightReaction);

    BSSimpleList<GROUP_REACTION*> m_reactionList;   // 0x08
    unsigned char m_cGroupFormType;                 // 0x18
};

// Allocates one list node holding the new reaction, or returns null.
__forceinline BSSimpleList<GROUP_REACTION*>* NewReactionNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew = new BSSimpleList<GROUP_REACTION*>;
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::SetFightReaction(TESForm* apForm, int aiFightReaction)
{
    MemoryContext context(98);

    if (!apForm)
        return;

    BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList;
    while (pNode)
    {
        GROUP_REACTION* pReaction = pNode->m_item;
        if (!pReaction)
            break;
        if (pReaction->pForm == apForm)
        {
            pReaction->iFightReaction = aiFightReaction;
            return;
        }
        pNode = pNode->m_pkNext;
    }

    if (!aiFightReaction)
        return;

    GROUP_REACTION* pNewReaction = new GROUP_REACTION;
    pNewReaction->pForm = apForm;
    pNewReaction->unk08 = 0;
    pNewReaction->iFightReaction = aiFightReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = &m_reactionList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewReactionNode(pNewReaction);
    else
        pTail->m_item = pNewReaction;
}
}   // namespace f4m_140165be0

// @f4 0x140165d20
// TESReactionForm::SaveGame   tesreactionform.cpp:1357
namespace f4m_140165d30 {
class TESForm;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct GROUP_REACTION {
    TESForm* pGroup;
    int32_t iModifier;
    int32_t iGroupCombatReaction;
};

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint8_t cFormID[3];
    uint32_t iChangeFlags;

    bool GetChangeFlag(unsigned int auiBit) const { return ((iChangeFlags >> auiBit) & 1) != 0; }
};
#pragma pack(pop)

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int auiValue, unsigned int auiStart);

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    void* pUnknown;
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
};

class TESReactionForm : public BaseFormComponent {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

// src: PC_PDB_2019 0x140165d30
void TESReactionForm::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    if (apSaveGameBuffer->Header.GetChangeFlag(2)) {
        unsigned int uiCount = 0;
        unsigned int uiStart = apSaveGameBuffer->StartVariableSizedValue();
        for (BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList; pNode; pNode = pNode->m_pkNext) {
            GROUP_REACTION* pReaction = pNode->m_item;
            if (pReaction) {
                apSaveGameBuffer->SaveFormID(pReaction->pGroup, 0);
                apSaveGameBuffer->SaveData(pReaction->iModifier);
                apSaveGameBuffer->SaveData(pReaction->iGroupCombatReaction);
                ++uiCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiStart);
    }
}
}   // namespace f4m_140165d30

// @f4 0x140165e10
// TESReactionForm::LoadGame   tesreactionform.cpp:1371
namespace f4m_140165e20 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;                          // the memory manager
extern int DAT_1438cce00;                           // its initialization state (2 = ready)

struct ScopedMemoryContext_140165e20
{
    explicit ScopedMemoryContext_140165e20(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140165e20() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* memory, bool aligned) throw();
};

static inline void* Allocate_140165e20(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

static inline void Free_140165e20(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct TESFile_140165e20
{
    uint8_t pad00[0x40];
    uint32_t flags;             // 0x40

    bool IsFlag2() const { return (flags >> 2) & 1; }
};

struct TESForm;

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(TESFile_140165e20* file) throw();
bool BGSLoadGameBuffer_LoadFormID(TESFile_140165e20* file, uint32_t* formID) throw();
void BGSLoadGameBuffer_LoadDataEndian(TESFile_140165e20* file, void* data, uint32_t size, uint32_t count) throw();
TESForm* TESForm_GetFormByNumericID(uint32_t formID) throw();

struct Item_140165e20
{
    TESForm* form;              // 0x00
    uint32_t value08;           // 0x08
    uint32_t value0C;           // 0x0C
};

struct ListNode_140165e20
{
    ListNode_140165e20(Item_140165e20* i) : item(i), next(0) {}

    Item_140165e20* item;
    ListNode_140165e20* next;
};

struct ItemList_140165e20
{
    void TESReactionForm_FreeReactionList() throw();
    void TESReactionForm_LoadGame(TESFile_140165e20* file);

    void* vtable;
    ListNode_140165e20 head;    // 0x08
};

void ItemList_140165e20::TESReactionForm_LoadGame(TESFile_140165e20* file)
{
    ScopedMemoryContext_140165e20 scope(0x62);
    if (file->IsFlag2())
    {
        TESReactionForm_FreeReactionList();
        uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(file);
        if (count)
        {
            uint64_t i = count;
            do
            {
                Item_140165e20* item = (Item_140165e20*)Allocate_140165e20(sizeof(Item_140165e20));
                uint32_t formID = 0;
                BGSLoadGameBuffer_LoadFormID(file, &formID);
                item->form = TESForm_GetFormByNumericID(formID);
                BGSLoadGameBuffer_LoadDataEndian(file, &item->value08, 4, 4);
                BGSLoadGameBuffer_LoadDataEndian(file, &item->value0C, 4, 4);
                if (item->form)
                {
                    if (head.item)
                    {
                        void* memory = Allocate_140165e20(sizeof(ListNode_140165e20));
                        ListNode_140165e20* node = memory ? new (memory) ListNode_140165e20(head.item) : 0;
                        node->next = head.next;
                        head.next = node;
                    }
                    head.item = item;
                }
                else
                    Free_140165e20(item);
            } while (--i);
        }
    }
}
}   // namespace f4m_140165e20

// @f4 0x140165fc0
// TESReactionForm::RemoveReactionItem   tesreactionform.cpp:290
namespace f4m_140165fd0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140165fd0
{
    explicit ScopedMemoryContext_140165fd0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140165fd0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned) throw();
};

struct Node_140165fd0
{
    void* item;                 // 0x00
    Node_140165fd0* next;       // 0x08
};

void BSSimpleList_RemoveAll(Node_140165fd0* node, int a, int b) throw();

struct List_140165fd0
{
    char pad00[8];
    Node_140165fd0 first;       // 0x08

    void TESReactionForm_RemoveReactionItem(void* key);
};

void List_140165fd0::TESReactionForm_RemoveReactionItem(void* key)
{
    ScopedMemoryContext_140165fd0 scope(0x62);
    for (Node_140165fd0* node = &first; node; node = node->next)
    {
        if (node->item == key)
        {
            Node_140165fd0* next = node->next;
            if (next)
            {
                node->next = next->next;
                node->item = next->item;
                next->next = 0;
                BSSimpleList_RemoveAll(next, 0, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)&DAT_1438cc980)->Deallocate(next, false);
            }
            else
            {
                node->item = 0;
            }
            return;
        }
    }
}
}   // namespace f4m_140165fd0

// @f4 0x1401660e0
// BSSimpleList<GROUP_REACTION *>::~BSSimpleList<GROUP_REACTION *>   bssimplelist.inl:40
namespace f4m_1401660f0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1401660f0

// @f4 0x140166180
// BSSimpleList<GROUP_REACTION *>::`scalar deleting destructor'
namespace f4m_140166190 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140166190 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140166190* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140166190* Cls140166190::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140166190

// @f4 0x1401661e0
// TESReactionForm::`scalar deleting destructor'
namespace f4m_1401661f0 {
// TESReactionForm_scalar_deleting_destructor: TESReactionForm, virtual function slot 0 (the deleting destructor). Clears
// the reactions, destroys the reaction list, unwinds to BaseFormComponent, then returns the
// object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct ReactionList;

void BSSimpleList_dtor(ReactionList* a_list) throw();

struct ReactionList
{
    ~ReactionList() throw()
    {
        BSSimpleList_dtor(this);
    }

    void* head;
    void* next;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual ~TESReactionForm() throw()
    {
        TESReactionForm_FreeReactionList();
    }

    void TESReactionForm_FreeReactionList() throw();

    TESReactionForm* TESReactionForm_scalar_deleting_destructor(unsigned int a_flags);

    ReactionList reactions;
};

TESReactionForm* TESReactionForm::TESReactionForm_scalar_deleting_destructor(unsigned int a_flags)
{
    this->TESReactionForm::~TESReactionForm();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1401661f0

// @f4 0x140166260
// BSSimpleList<GROUP_REACTION *>::AddHead   bssimplelist.inl:93
namespace f4m_140166270 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140166270

// @f4 0x140166300
// BSSimpleList<GROUP_REACTION *>::AddTail   bssimplelist.inl:237
namespace f4m_140166310 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Singly linked list whose head node is stored inline (BSSimpleList).
struct ListNode
{
    void* item;
    ListNode* next;  // 0x08

    ListNode(void* newItem) : item(newItem), next(0) {}
};

typedef ListNode* (*NodeFactory)(void* item, void* context);

// Appends item at the end of the list; the factory, when given, makes the new node.
void BSSimpleList_AddTail(ListNode* list, void* const* item, NodeFactory factory, void* context)
{
    if (*item)
    {
        ListNode* node = list;
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (factory)
            {
                node->next = factory(*item, context);
            }
            else
            {
                void* memory = GameHeapAlloc(sizeof(ListNode));
                node->next = memory ? new (memory) ListNode(*item) : 0;
            }
        }
        else
        {
            node->item = *item;
        }
    }
}
}   // namespace f4m_140166310

// @f4 0x140166420
// BSSimpleList<GROUP_REACTION *>::Remove   bssimplelist.inl:125
namespace f4m_140166430 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140166430

// @f4 0x140166550
// BSSimpleList<GROUP_REACTION *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140166560 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Singly linked list node; the list head is a node too.
struct ListNode
{
    typedef void (*RemoveCallback)(ListNode* node, void* context);

    void* item;      // 0x00
    ListNode* next;  // 0x08

    ~ListNode() { BSSimpleList_RemoveAll(0, 0); }
    static void operator delete(void* memory) { GameHeapFree(memory); }

    void BSSimpleList_RemoveAll(RemoveCallback callback, void* context);
};

// Unlinks every node after this one, handing each to the callback or freeing it (with its own tail), then clears the item.
void ListNode::BSSimpleList_RemoveAll(RemoveCallback callback, void* context)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (callback)
        {
            callback(next, context);
        }
        else
        {
            delete next;
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_140166560

// @f4 0x140166620
// BSSimpleList<GROUP_REACTION *>::RemoveHead   bssimplelist.inl:190
namespace f4m_140166630 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_140166630
