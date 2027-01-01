#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <type_traits>
#include "BSTArray.h"
#include <functional>

// @f4 0x140224810
// TESContainer::ForEachContainerObject<<lambda_8b423114efeba8da3062ed03eff92a82> >   tescontainer.h:183
namespace f4m_140224820 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public KeywordFormInterface {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

template <class T>
struct SmartPointer {
    T* pPtr;
};

struct ContainerObject {
    uint32_t i_count;
    TESForm* pObj;
};

struct BGSInventoryItem {
    struct Stack {
        uint8_t pad00[0x10];
        SmartPointer<Stack> spNextStack;
        SmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
    };

    TESForm* pObject;
    SmartPointer<Stack> spStackData;

    template <class Func>
    int ForEachStack(Func& arFunc)
    {
        Stack* stack = spStackData.pPtr;
        int result = 1;
        do {
            if (stack == nullptr) {
                break;
            }
            result = arFunc(*stack);
            if (result == 0) {
                break;
            }
            stack = stack->spNextStack.pPtr;
        } while (result == 1);
        return result;
    }
};

struct TESContainer {
    void* vftable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct FoodWaterFunctor {
    const BGSKeyword** pfoodKeyword;
    uint32_t* storedFood;
    const BGSKeyword** pwaterKeyword;
    uint32_t* storedWater;

    struct StackFunctor {
        BGSKeywordForm* keywordForm;
        const BGSKeyword** pfoodKeyword;
        uint32_t* storedFood;
        const BGSKeyword** pwaterKeyword;
        uint32_t* storedWater;

        int operator()(BGSInventoryItem::Stack& arStack) const
        {
            if (keywordForm->HasKeyword(*pfoodKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedFood += arStack.uiCount;
                return 1;
            }
            if (keywordForm->HasKeyword(*pwaterKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedWater += arStack.uiCount;
            }
            return 1;
        }
    };

    void operator()(BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (keywordForm != nullptr) {
            StackFunctor stackFunctor;
            stackFunctor.keywordForm = keywordForm;
            stackFunctor.pfoodKeyword = pfoodKeyword;
            stackFunctor.storedFood = storedFood;
            stackFunctor.pwaterKeyword = pwaterKeyword;
            stackFunctor.storedWater = storedWater;
            arItem.ForEachStack(stackFunctor);
        }
    }
};

struct ContainerFunctor {
    BGSInventoryItem* ritem;
    const FoodWaterFunctor* arFunctor;
};

// Iterates container entries and accumulates keyword-matched stack counts.
// src: PC_PDB_2019 0x140224820
int TESContainer_ForEachContainerObject_2(TESContainer* apContainer, ContainerFunctor* apFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < apContainer->uiNumContainerObjects; ++i) {
        ContainerObject* pEntry = apContainer->pContainerObjectsA[i];
        if (pEntry != nullptr) {
            uint32_t i_count = pEntry->i_count;
            BGSInventoryItem& rItem = *apFunc->ritem;
            rItem.pObject = pEntry->pObj;
            if (rItem.spStackData.pPtr != nullptr) {
                rItem.spStackData.pPtr->uiCount = i_count < 1 ? 1 : i_count;
            }
            (*apFunc->arFunctor)(*apFunc->ritem);
            result = 1;
            if (result == 0) {
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140224820

// @f4 0x1402249f0
// TESDataHandler::ForEachFormOfType<<lambda_5fc654ea4451c2dd5cbcfa658c8007f3> >   tesdatahandler.h:413
namespace f4m_140224a00 {
struct ChildReference;
struct ChildVisitor;
int lambda_5fc654ea_op_call(ChildVisitor* visitor, ChildReference* child);

struct ChildArray
{
    ChildReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct CellChildren
{
    std::aligned_storage<0x68, 8>::type cellState;
    ChildArray groups[4];

    void TESDataHandler_ForEachFormOfType(int group, ChildVisitor* visitor);
};

void CellChildren::TESDataHandler_ForEachFormOfType(int group, ChildVisitor* visitor)
{
    ChildArray& children = groups[group];
    ChildReference** current = 0;
    if (children.count)
        current = children.entries;
    ChildReference** end = 0;
    if (children.count)
        end = children.entries + children.count;
    for (; current != end; ++current)
    {
        ChildReference* child = *current;
        if (child && !lambda_5fc654ea_op_call(visitor, child))
            break;
    }
}
}   // namespace f4m_140224a00

// @f4 0x140224a60
// TESDataHandler::ForEachFormOfType<<lambda_65b5a74cb4bdf31e0b51271e9447c0f6> >   tesdatahandler.h:413
namespace f4m_140224a70 {
struct Candidate
{
    void* vtable;
    uint8_t eventState[0x164];
    uint32_t flags;
    int32_t category;
};

struct CandidateGroup
{
    Candidate** entries;
    uint64_t capacity;
    uint32_t count;

    Candidate** Iterator(uint32_t index, uint32_t length)
    {
        Candidate** iterator = 0;
        if (length)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct CandidateRegistry
{
    uint8_t registryState[0x68];
    CandidateGroup groups[1];
};

struct CategoryFilter
{
    int32_t category;
};

struct CandidateVisitor
{
    CategoryFilter* filter;
    void* destination;

    bool Continue(Candidate* candidate);
};

int lambda_73807de3_op_call(void* destination, Candidate* candidate);

inline bool CandidateVisitor::Continue(Candidate* candidate)
{
    if (candidate)
    {
        const int32_t category = filter->category;
        if ((category == 10 || candidate->category == category) &&
            !(static_cast<uint8_t>(candidate->flags >> 1) & 1))
        {
            return lambda_73807de3_op_call(destination, candidate) != 0;
        }
    }
    return true;
}

void TESDataHandler_ForEachFormOfType_2(CandidateRegistry* registry, int32_t groupIndex, CandidateVisitor* visitor)
{
    CandidateGroup& group = registry->groups[groupIndex];
    const uint32_t count = group.count;
    Candidate** current = group.Iterator(0, count);
    Candidate** end = group.Iterator(count, count);

    if (current != end)
    {
        do
        {
            if (!visitor->Continue(*current))
            {
                break;
            }
            ++current;
        } while (current != end);
    }
}
}   // namespace f4m_140224a70

// @f4 0x140224af0
// TESDataHandler::ForEachFormOfType<<lambda_7d41476ba19bcdb13e7646d09aa3e2f8> >   tesdatahandler.h:413
namespace f4m_140224b00 {
struct ListedItem {
    void* unk000;  // 000
    void* unk008;  // 008
    void* unk010;  // 010
    void* unk018;  // 018
    void* unk020;  // 020
    void* unk028;  // 028
    void* unk030;  // 030
    void* unk038;  // 038
    void* unk040;  // 040
    void* unk048;  // 048
    void* unk050;  // 050
    void* unk058;  // 058
    void* unk060;  // 060
    void* unk068;  // 068
    void* unk070;  // 070
    void* unk078;  // 078
    void* unk080;  // 080
    void* unk088;  // 088
    void* unk090;  // 090
    void* unk098;  // 098
    void* unk0A0;  // 0A0
    void* unk0A8;  // 0A8
    void* unk0B0;  // 0B0
    void* unk0B8;  // 0B8
    void* unk0C0;  // 0C0
    void* unk0C8;  // 0C8
    void* unk0D0;  // 0D0
    void* unk0D8;  // 0D8
    void* unk0E0;  // 0E0
    void* unk0E8;  // 0E8
    void* unk0F0;  // 0F0
    void* unk0F8;  // 0F8
    void* unk100;  // 100
    void* unk108;  // 108
    void* unk110;  // 110
    void* unk118;  // 118
    void* unk120;  // 120
    void* unk128;  // 128
    void* unk130;  // 130
    void* unk138;  // 138
    void* unk140;  // 140
    void* unk148;  // 148
    void* unk150;  // 150
    void* unk158;  // 158
    void* unk160;  // 160
    uint32_t unk168;  // 168
    uint32_t flags;  // 16C: bit 1 set while the item is skipped

    bool IsSkipped() const { return (flags >> 1) & 1; }
    int32_t type;    // 170
};

struct ItemVisitor {
    int32_t lambda_b030d93a_op_call(ListedItem* item);
};

// The type every visited item must have (10: any type) and the visitor that sees them.
struct ItemFilter {
    const int32_t* type;   // 00
    ItemVisitor* visitor;  // 08
};

// An array of item pointers.
struct ItemList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ItemLists {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    void* unk18;  // 18
    void* unk20;  // 20
    void* unk28;  // 28
    void* unk30;  // 30
    void* unk38;  // 38
    void* unk40;  // 40
    void* unk48;  // 48
    void* unk50;  // 50
    void* unk58;  // 58
    void* unk60;  // 60
    ItemList lists[1];  // 68

    void TESDataHandler_ForEachFormOfType_3(int32_t listIndex, ItemFilter& filter);
};

// Shows the visitor every item of one list that has the filter's type and is not skipped; stops when it says so.
void ItemLists::TESDataHandler_ForEachFormOfType_3(int32_t listIndex, ItemFilter& filter)
{
    ItemList& list = lists[listIndex];
    ListedItem** it = NULL;
    if (list.size) {
        it = static_cast<ListedItem**>(list.data);
    }
    ListedItem** end = NULL;
    if (list.size) {
        end = static_cast<ListedItem**>(list.data) + list.size;
    }
    for (; it != end; ++it) {
        ListedItem* item = *it;
        if (item) {
            int32_t type = *filter.type;
            if (type == 10 || item->type == type) {
                if (!item->IsSkipped()) {
                    if (filter.visitor->lambda_b030d93a_op_call(item) == 0) {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140224b00

// @f4 0x140224b80
// TESDataHandler::ForEachFormOfType<<lambda_9f0e8aa76c8f64a778abfae1c49c8d75> >   tesdatahandler.h:413
namespace f4m_140224b90 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_4ff8b408_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_4(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_4ff8b408_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140224b90

// @f4 0x140224c10
// TESDataHandler::ForEachFormOfType<<lambda_9f4fa36a795b03867aa439c5b8cce08c> >   tesdatahandler.h:413
namespace f4m_140224c20 {
struct GroupEntry;
struct GroupVisitor;

struct EntryArray
{
    GroupEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    GroupEntry** GetIterator(uint32_t index, uint32_t size) const
    {
        GroupEntry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

struct GroupCollection
{
    static const size_t GroupsOffset = 0x68;

    const EntryArray& GetGroup(int32_t groupIndex) const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return reinterpret_cast<const EntryArray*>(storage + GroupsOffset)[groupIndex];
    }

    void TESDataHandler_ForEachFormOfType_5(int32_t groupIndex, GroupVisitor* visitor);
};

int32_t lambda_9f4fa36a_op_call(GroupVisitor* visitor, GroupEntry* entry);

void GroupCollection::TESDataHandler_ForEachFormOfType_5(int32_t groupIndex, GroupVisitor* visitor)
{
    const EntryArray& group = GetGroup(groupIndex);
    const uint32_t count = group.count;
    GroupEntry** entry = group.GetIterator(0, count);
    GroupEntry** end = group.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        GroupEntry* current = *entry;
        if (current && lambda_9f4fa36a_op_call(visitor, current) == 0)
            break;
    }
}
}   // namespace f4m_140224c20

// @f4 0x140224c80
// TESDataHandler::ForEachFormOfType<<lambda_a75a944ea55e92e2a73d03d5cb1723bd> >   tesdatahandler.h:413
namespace f4m_140224c90 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_a75a944e_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_6(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_a75a944e_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140224c90

// @f4 0x140224cf0
// TESDataHandler::ForEachFormOfType<<lambda_cc0c30fc9b1ae766fd9f33bf5711b2fa> >   tesdatahandler.h:413
namespace f4m_140224d00 {
class TESFile;
struct TESFileContainer {
    TESFile** files;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm {};
class BGSConstructibleObject : public TESForm {};

class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* objects[394];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace Workshop {
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct WorkshopRecipeFilterFunctor {
    BGSKeyword** pKeyword;
    bool* pbCanShow;

    void operator()(TESForm* apForm) const {
        if (!apForm) {
            return;
        }
        if (*pKeyword && !(*pKeyword)->IsDeleted()) {
            BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            BGSKeyword* pFilter = *pKeyword;
            if (rManager.objects[382] == pFilter) {
                pFilter = 0;
            }
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), pFilter)) {
                *pbCanShow = true;
            }
        }
    }
};

enum ENUM_FORM_ID : int;

class TESDataHandler {
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t eventSource[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140224d00
template <>
void TESDataHandler::ForEachFormOfType<WorkshopRecipeFilterFunctor>(ENUM_FORM_ID aeType, const WorkshopRecipeFilterFunctor& arFunc) {
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        arFunc(*it);
    }
}
}   // namespace f4m_140224d00

// @f4 0x140224db0
// TESDataHandler::ForEachFormOfType<<lambda_ef5863bbba599549b01ad71dd8be7e18> >   tesdatahandler.h:413
namespace f4m_140224dc0 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_fda6ddcd_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_7(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_fda6ddcd_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140224dc0

// @f4 0x140224f10
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1505
namespace f4m_140224f20 {
struct Value;

struct Entry {
    uint64_t key;
    Value* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;
};

struct Target;

int lambda_752d9629_op_call(Target* target, uint64_t key, Value* value);

static bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Calls a function on every key and value of a hash table while the result stays 1.
int BSTScatterTableBase_ForEachImpl_2(Table* table, Target* target)
{
    Entry* begin = 0;
    Entry* end = 0;
    if (table->entries) {
        begin = table->entries;
        end = begin + table->count;
        while (IsEmpty(begin, end)) {
            ++begin;
        }
    }
    Entry* last = table->entries ? table->entries + table->count : 0;
    int result = 1;
    while (begin != last && result == 1) {
        result = lambda_752d9629_op_call(target, begin->key, begin->value);
        do {
            ++begin;
        } while (begin < end && begin->link == 0);
    }
    return result;
}
}   // namespace f4m_140224f20
