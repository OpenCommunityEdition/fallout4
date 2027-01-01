#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>

// @f4 0x1402231d0
// BSTScrapSet<TESObjectREFR *>::ForEach<<lambda_e48c2df348cb971fca616d8d5367bfb4> >   bstscrapset.h:82
namespace f4m_1402231e0 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode(void* object, void** value);
int lambda_e48c2df3_op_call(void* value, void* object);

void BSTScrapSet_ForEach(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode(*slot, &value) != 1) {
                        return;
                    }
                }
                if (lambda_e48c2df3_op_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode(*slot, &value);
            }
        }
    }
}
}   // namespace f4m_1402231e0

// @f4 0x140223260
// BSTScrapSet<TESObjectREFR *>::ForEach<<lambda_e509066ef066526dcf38cf9270139435> >   bstscrapset.h:82
namespace f4m_140223270 {
extern "C" {
    void BSTBTreePolicy_IterateNode_2(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_ForEach_2(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_2(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140223270

// @f4 0x140223590
// ActorValue::ForEachActorValue<<lambda_4ff8b4087a7adaef93d630946c8b9e06> >   actorvalue.h:330
namespace f4m_1402235a0 {
class ActorValueInfo;
class TESForm;

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTArray<T> as used here: storage, capacity, count)
template <class T>
class ArrayView1402235a0 {
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && arFunctor(*it) == 0)
                break;
        }
    }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0c
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo {
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    uint32_t uiFlags;       // 16c
    uint32_t eType;         // 170
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    enum AVType {
        kDerived = 5,
        kAll = 10
    };

    // ForEachActorValue<lambda> (its lambda type name cannot be written in source)
    static void ActorValue_ForEachActorValue(const struct ClearDamageLambda1402235a0& arFunctor, AVType aeType);

    ActorValueInfo* pNamedValues[0x87];             // 000 the named actor values (pABSORB_CHANCE...)
    ArrayView1402235a0<ActorValueInfo*> DerivedA;   // 438
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler {
public:
    char unk000[0x998];
    ArrayView1402235a0<ActorValueInfo*> ActorValueInfoA;   // 998 formArrays[ACTOR_VALUE_INFO]
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
};

class Actor {
public:
    char unk00[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of the workshop: clears the damage of each actor value.
struct ClearDamageLambda1402235a0 {
    Actor* pActor;      // 00

    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        pActor->kActorValueOwner.RestoreActorValue(*apInfo, -pActor->kActorValueOwner.GetModifier(2, *apInfo));
        pActor->kActorValueOwner.SetBaseActorValue(*apInfo, 0.0f);
        return BSContainer::kContinue;
    }

    // The same call operator, as compiled out of line in the game.
    BSContainer::ForEachResult lambda_4ff8b408_op_call(ActorValueInfo* apInfo) const;
};

// The filter of ForEachActorValue: the values of a type that are not hidden.
struct FilteredActorValueVisitor1402235a0 {
    FilteredActorValueVisitor1402235a0(const ClearDamageLambda1402235a0& arFunctor, ActorValue::AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if ((eType == ActorValue::kAll || apInfo->eType == (uint32_t)eType) && !apInfo->GetIsHidden())
            return rFunctor.lambda_4ff8b408_op_call(apInfo);
        return BSContainer::kContinue;
    }
    const ClearDamageLambda1402235a0& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x1402235a0
void ActorValue::ActorValue_ForEachActorValue(const ClearDamageLambda1402235a0& arFunctor, AVType aeType)
{
    if (aeType == kDerived)
    {
        QInstance().DerivedA.ForEach(arFunctor);
    }
    else
    {
        FilteredActorValueVisitor1402235a0 kVisitor(arFunctor, aeType);
        DAT_1458cf080->ActorValueInfoA.ForEach(kVisitor);
    }
}
}   // namespace f4m_1402235a0

// @f4 0x1402236c0
// ActorValue::ForEachActorValue<<lambda_73807de327c5e06590db18ed952c45a5> >   actorvalue.h:330
namespace f4m_1402236d0 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor;
extern GlobalEntries* DAT_1458cf080;
LocalEntries* BSTSingletonImplicit_QInstance();
int32_t lambda_73807de3_op_call(EntryVisitor* visitor, VisitEntry* entry);

void ActorValue_ForEachActorValue_2(EntryVisitor* visitor, uint32_t category)
{
    if (category == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && lambda_73807de3_op_call(visitor, entry) == 0)
                break;
        }
    }
    else
    {
        const EntryRange& range = DAT_1458cf080->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (category == 10 || entry->category == category) && !entry->IsHidden() &&
                lambda_73807de3_op_call(visitor, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_1402236d0

// @f4 0x1402237a0
// ActorValue::ForEachActorValue<<lambda_b030d93a28416e4633fac2b0af906460> >   actorvalue.h:330
namespace f4m_1402237b0 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor;
extern GlobalEntries* DAT_1458cf080;
LocalEntries* BSTSingletonImplicit_QInstance();
int32_t lambda_b030d93a_op_call(EntryVisitor* visitor, VisitEntry* entry);

void ActorValue_ForEachActorValue_3(EntryVisitor* visitor, uint32_t category)
{
    if (category == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && lambda_b030d93a_op_call(visitor, entry) == 0)
                break;
        }
    }
    else
    {
        const EntryRange& range = DAT_1458cf080->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (category == 10 || entry->category == category) && !entry->IsHidden() &&
                lambda_b030d93a_op_call(visitor, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_1402237b0

// @f4 0x140223880
// ActorValue::ForEachActorValue<<lambda_fda6ddcdd01e48a537b905f57e561536> >   actorvalue.h:330
namespace f4m_140223890 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_QInstance();
// lambda operator()
int lambda_fda6ddcd_op_call(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void ActorValue_ForEachActorValue_4(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = BSTSingletonImplicit_QInstance().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!lambda_fda6ddcd_op_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_fda6ddcd_op_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140223890

// @f4 0x140223960
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<<lambda_0d86108d67c861dee69e49cf010e39ce> > >   gridcell.h:118
namespace f4m_140223970 {
struct GridEntry_140223970
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_140223970** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference(GridEntry_140223970* entry, void* target);

int GridCellArray_ForEachAttachedCell(Grid* grid, void** target, GridEntry_140223970* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_140223970* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_140223970

// @f4 0x140223a10
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<<lambda_e6d372fb0353050c23c27b164e4f5965> > >   gridcell.h:118
namespace f4m_140223a20 {
struct GridEntry_140223a20
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_140223a20** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_2(GridEntry_140223a20* entry, void* target);

int GridCellArray_ForEachAttachedCell_2(Grid* grid, void** target, GridEntry_140223a20* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_140223a20* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference_2(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_140223a20

// @f4 0x140223ac0
// GridCellArray::ForEachAttachedCell<<lambda_1b331e4343800d0e4e1fa335c350a4a7> >   gridcell.h:118
namespace f4m_140223ad0 {
struct Node
{
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t type;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    void* link;
};

struct NodeRef
{
    Node* node;
};

struct Request
{
    Node** source;
    void* argument;
};

class Grid
{
public:
    NodeRef* GridCellArray_Get(uint32_t row, uint32_t column);
    int GridCellArray_ForEachAttachedCell_3(Request* request, Node* filter);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t size;
};

void TESObjectCELL_ForEachReference_3(Node* node, void* argument);

int Grid::GridCellArray_ForEachAttachedCell_3(Request* request, Node* filter)
{
    for (uint32_t row = 0; row < size; ++row) {
        for (uint32_t column = 0; column < size; ++column) {
            Node* node = GridCellArray_Get(row, column)->node;
            if (!node || node->type != 8)
                continue;
            if (filter) {
                if (filter != node)
                    continue;
                filter = 0;
            }
            void* a = (node->flags & 1) ? 0 : node->link;
            Node* other = *request->source;
            void* b = (other->flags & 1) ? 0 : other->link;
            if (a != b)
                continue;
            TESObjectCELL_ForEachReference_3(node, request->argument);
        }
    }
    return 1;
}
}   // namespace f4m_140223ad0

// @f4 0x140223b90
// GridCellArray::ForEachAttachedCell<<lambda_67ebf12bd617c71c8ed5d998ce365571> >   gridcell.h:118
namespace f4m_140223ba0 {
// GridCellArray_ForEachAttachedCell_4
// Visits every cell of a square grid. The grid's Get returns the address of
// the slot; a cell is taken only when its type byte is 8 and it is not the
// caller's excluded cell. The excluded cell is cleared once it is matched.

struct Cell
{
    uint8_t pad00[0x44];
    uint8_t type; // +0x44
};

struct GridCellArray
{
    uint8_t pad00[0x10];
    uint32_t size; // +0x10
};

extern Cell** GridCellArray_Get(GridCellArray* cells, uint32_t row, uint32_t column);
extern void TESObjectCELL_ForEachReference_4(Cell* cell, void* context);

int GridCellArray_ForEachAttachedCell_4(GridCellArray* cells, void** context, Cell* skip)
{
    for (uint32_t i = 0; i < cells->size; ++i)
    {
        for (uint32_t j = 0; j < cells->size; ++j)
        {
            Cell* cell = *GridCellArray_Get(cells, i, j);
            if (!cell)
                continue;
            if (cell->type != 8)
                continue;
            if (skip)
            {
                if (skip != cell)
                    continue;
                skip = 0;
            }
            TESObjectCELL_ForEachReference_4(cell, *context);
        }
    }
    return true;
}
}   // namespace f4m_140223ba0

// @f4 0x140223c30
// GridCellArray::ForEachAttachedCell<<lambda_d67039b4bb0ed6e15dcb3987e7d94e6d> >   gridcell.h:118
namespace f4m_140223c40 {
extern "C" void* GridCellArray_Get(void* self, uint32_t a, uint32_t b);
extern "C" void TESObjectCELL_ForEachReference_5(void* self, void* a);

struct Cls_140223c40 {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" int GridCellArray_ForEachAttachedCell_5(Cls_140223c40* self, void** a, void* b)
{
    uint32_t eax = self->count;
    uint32_t ebp = 0;
    if (eax != 0) {
        do {
            uint32_t ebx = 0;
            if (eax != 0) {
                do {
                    void* rax = GridCellArray_Get(self, ebp, ebx);
                    void* rcx = *static_cast<void**>(rax);
                    if (rcx != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x44) == 8) {
                        if (b != nullptr) {
                            if (b != rcx) {
                                goto next;
                            }
                            b = nullptr;
                        }
                        TESObjectCELL_ForEachReference_5(rcx, *a);
                    }
                next:
                    ++ebx;
                } while (ebx < self->count);
            }
            eax = self->count;
            ++ebp;
        } while (ebp < eax);
    }
    return 1;
}
}   // namespace f4m_140223c40

// @f4 0x140223e70
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_aabeb3da0119b0dc3d2f2558553a33a8> >   bgsobjectinstanceextra.h:188
namespace f4m_140223e80 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_140223e80

// @f4 0x140223f00
// TESObjectMISC::ForEachComponentAndCount<<lambda_df16a1f2216031332027478767cb5c6b> >   tesobjectmisc.h:118
namespace f4m_140223f10 {
class TESForm;

// The value half of a component pair.  src: reasoned
struct ComponentVal
{
    uint32_t m_uCount;   // 0x08
    uint32_t m_pad00c;
};

// One component entry.  src: reasoned
struct ComponentTuple
{
    TESForm* m_pForm;       // 0x00
    ComponentVal m_kValue;  // 0x08
};

// The component array.  src: reasoned (BSTArray<..., BSTArrayHeapAllocator>)
struct ComponentArray
{
    ComponentTuple* m_pData;   // 0x00
    uint32_t m_uCapacity;      // 0x08
    uint32_t m_pad00c;
    uint32_t m_uSize;          // 0x10
};

// The counting functor: the array to fill and the running maximum.  src: reasoned
struct CountFunctor
{
    void* m_pArray;          // 0x00
    uint32_t* m_puiCount;    // 0x08

    void operator()(TESForm* pForm, uint32_t uiCount) const;
};

class TESObjectMISC
{
public:
    char m_pad000[0x158];
    ComponentArray* pComponentDataA;   // 0x158

    template <class F>
    void ForEachComponentAndCount(const F& aFunctor) const;
};

extern "C" void Workshop_AggregateItemAndCount(void* apArray, TESForm* apForm, unsigned int auiCount);

// A by-value iteration range: the empty case keeps the bounds at NULL.
struct ComponentRange
{
    ComponentTuple* m_pBegin;   // 0x00
    ComponentTuple* m_pEnd;     // 0x08
};

inline ComponentRange GetComponentRange(const ComponentArray* apArray)
{
    ComponentRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apArray->m_uSize != 0)
    {
        kRange.m_pBegin = apArray->m_pData;
        kRange.m_pEnd = apArray->m_pData + apArray->m_uSize;
    }
    return kRange;
}

// src: reasoned 0x140223f10
template <class F>
void TESObjectMISC::ForEachComponentAndCount(const F& aFunctor) const
{
    if (pComponentDataA == NULL)
        return;

    const ComponentRange kRange = GetComponentRange(pComponentDataA);

    for (ComponentTuple* pCur = kRange.m_pBegin; pCur != kRange.m_pEnd; ++pCur)
    {
        TESForm* pForm = pCur->m_pForm;
        uint32_t uiCount = pCur->m_kValue.m_uCount;
        if (*(const uint8_t*)((const char*)pForm + 0x1a) != 8)
            continue;

        uint32_t uiMax = *aFunctor.m_puiCount;
        if (uiMax > uiCount)
            uiCount = uiMax;

        Workshop_AggregateItemAndCount(aFunctor.m_pArray, pForm, uiCount);
    }
}

template void TESObjectMISC::ForEachComponentAndCount<CountFunctor>(const CountFunctor& aFunctor) const;
}   // namespace f4m_140223f10

// @f4 0x140223f80
// `anonymous namespace'::ForEachConnectPoint<<lambda_09033b360aa59d8c0bfd0730523e16da> >   workshop.cpp:1034
namespace f4m_140223f90 {
class BSFixedString { public: BSFixedString(const char*) throw(); const char* data; };
extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString DAT_1458e0c10;
extern unsigned int DAT_1458e0c18;
void ForEachConnectPoint_20_destroy_parentNameStr();

class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* points;
};

class NiObjectNET { public: NiExtraData* GetExtraData(const BSFixedString& key) const; };

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

struct ChildArgs_140223f90 { void* visitor; };
struct ParentArgs_140223f90 { const BSFixedString* const* filter; void* visitor; };

void BSTArray_ForEach(void* points, const ChildArgs_140223f90* args);
void BSTArray_ForEach_2(void* points, const ParentArgs_140223f90* args);

void ForEachConnectPoint_f(const TESObjectREFR* ref, void* visitor, bool parents, const BSFixedString* filter)
{
    if (!ref)
        return;
    NiAVObject* node = ref->Get3D();
    if (!node)
        return;
    if (!parents) {
        NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
        if (!extra)
            return;
        ChildArgs_140223f90 args = { visitor };
        BSTArray_ForEach(&extra->points, &args);
        return;
    }
    NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
    if (!extra)
        return;
    if (!(DAT_1458e0c18 & 1)) {
        DAT_1458e0c18 |= 1;
        new (&DAT_1458e0c10) BSFixedString("WorkshopConnectPoints");
        atexit(ForEachConnectPoint_20_destroy_parentNameStr);
    }
    ParentArgs_140223f90 args = { &filter, visitor };
    BSTArray_ForEach_2(&extra->points, &args);
}
}   // namespace f4m_140223f90
