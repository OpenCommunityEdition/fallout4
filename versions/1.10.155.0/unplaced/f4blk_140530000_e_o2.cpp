#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>


// 1.10.163: 0x14053e060
namespace f4m_14053e060 {
class Visitor
{
public:
    uint32_t FUN_140534e40(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_14053e060(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_14053e060(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140534e40(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e060

// 1.10.163: 0x14053e0e0
namespace f4m_14053e0e0 {
struct ReferenceForm;
struct AliasData;
struct AliasVisitor;
struct AliasFilter;
struct AliasResult;

struct AliasEntry
{
    ReferenceForm* reference;
    AliasData* aliases;
};

struct AliasVisitOptions
{
    AliasVisitor* visitor;
    AliasFilter* filter;
    AliasResult* result;
};

struct AliasVisit
{
    ReferenceForm** reference;
    AliasVisitor* visitor;
    AliasFilter* filter;
    AliasResult* result;
};

void FUN_140540610(AliasEntry* entry, const AliasVisit& visit);

struct AliasEntries
{
    AliasEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    AliasEntry* Iterator(uint32_t index, uint32_t entryCount)
    {
        AliasEntry* position = 0;
        if (entryCount)
        {
            position = entries + index;
        }
        return position;
    }
};

uint32_t FUN_14053e0e0(AliasEntries* aliases, const AliasVisitOptions& options)
{
    const uint32_t count = aliases->count;
    AliasEntry* first = aliases->Iterator(0, count);
    AliasEntry* last = aliases->Iterator(count, count);
    for (; first != last; ++first)
    {
        ReferenceForm* reference = first->reference;
        if (reference)
        {
            AliasVisit visit = { &reference, options.visitor, options.filter, options.result };
            FUN_140540610(first, visit);
        }
    }
    return 1;
}
}   // namespace f4m_14053e0e0

// 1.10.163: 0x14053e170
namespace f4m_14053e170 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;
class TableKeyVisitor;  // is given the key it looks for

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_14053e0e0(TableVisitor& visitor) throw();
    void FUN_14053ed50(TableKeyVisitor& visitor) throw();  // the same walk with a visitor that holds a key
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x58 behind a reader/writer lock
// at +0x78 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_14053e170(TableVisitor& visitor);
    void FUN_14053edf0(TableKeyVisitor& visitor);

    char unk00[0x58];
    TableEntryArray entries;  // 58
    char unk70[0x8];
    BSReadWriteLock lock;     // 78
};

// Visits every entry while holding the read lock.
void LockedEntryTable::FUN_14053e170(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_14053e0e0(visitor);
}
}   // namespace f4m_14053e170

// 1.10.163: 0x14053e1c0
namespace f4m_14053e1c0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140539840(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14053e1c0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140539840(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e1c0

// 1.10.163: 0x14053e230
namespace f4m_14053e230 {
// addr: 0x14053e230
// src: public PC_PDB_2019 0x14053e230

namespace BSContainer
{
enum ForEachResult_14053e230 { kStop = 0, kContinue = 1 };
}

class BSFixedString_14053e230
{
public:
    const char* FUN_141b41fe0() const;   // QString
    void* pData;
};

const char* FUN_140053f30(const char* apString, const char* apSubString);   // BSstristr

struct NiNode_14053e230
{
    char pad00[0x10];
    BSFixedString_14053e230 name;
};

struct FindNodeLambda_14053e230
{
    const char* pName;
    NiNode_14053e230*& rpFound;

    BSContainer::ForEachResult_14053e230 operator()(NiNode_14053e230* const& arpNode) const
    {
        if (FUN_140053f30(arpNode->name.FUN_141b41fe0(), pName))
            rpFound = arpNode;
        return rpFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class NodeArray_14053e230
{
public:
    NiNode_14053e230** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;

    NiNode_14053e230** begin() const { return uiSize == 0 ? 0 : pData; }
    NiNode_14053e230** end() const { return uiSize == 0 ? 0 : pData + uiSize; }

    BSContainer::ForEachResult_14053e230 FUN_14053e230(const FindNodeLambda_14053e230& arFunctor) const;
};

BSContainer::ForEachResult_14053e230 NodeArray_14053e230::FUN_14053e230(const FindNodeLambda_14053e230& arFunctor) const
{
    BSContainer::ForEachResult_14053e230 eResult = BSContainer::kContinue;
    NiNode_14053e230** pIter = begin();
    NiNode_14053e230** pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = arFunctor(*pIter);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14053e230

// 1.10.163: 0x14053e2e0
namespace f4m_14053e2e0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

enum QUEST_OBJECTIVE_STATE {
    QOS_DISPLAYED = 1,
    QOS_COMPLETED_DISPLAYED = 3,
};

// src: PDB 1.10.155
struct BGSQuestObjective {
    void SetState(QUEST_OBJECTIVE_STATE state);
};

// The lambda passed to ForEach has no captures.
struct QuestObjectiveFunctor {
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data;
    }

    T* end() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data + size;
    }
};

struct ObjectiveCursor {
    BGSQuestObjective** p;
};

// BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>::ForEach<<lambda_6a8ffa4d74489b61d42f742f3337dc81> >
// src: PC_PDB_2019 0x14053e2e0
BSContainer::ForEachResult FUN_14053e2e0(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>* pArray,
                                         const QuestObjectiveFunctor* /*functor*/)
{
    ObjectiveCursor first = { pArray->begin() };
    BGSQuestObjective** last = pArray->end();
    for (; first.p != last; ++first.p) {
        BGSQuestObjective* objective = *first.p;
        objective->SetState(QOS_DISPLAYED);
        objective->SetState(QOS_COMPLETED_DISPLAYED);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14053e2e0

// 1.10.163: 0x14053e350
namespace f4m_14053e350 {
struct VisitEntry;

struct EntryVisitor;
extern "C" int FUN_140539400(EntryVisitor*, VisitEntry* const*);

struct VisitArray {
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int FUN_14053e350(const VisitArray* array, EntryVisitor* visitor)
{
    VisitEntry** end = 0;
    VisitEntry** entry = end;
    if (array->count)
        entry = array->entries;
    if (array->count)
        end = array->entries + array->count;

    int result = 1;
    for (; entry != end; ++entry) {
        const int status = FUN_140539400(visitor, entry);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053e350

// 1.10.163: 0x14053e500
namespace f4m_14053e500 {
struct NameString;
const char* FUN_141b41fe0(NameString* name);

struct NameBlock {
    NameString* names[32];
    NameBlock* next;
};

struct JoinContext {
    bool* first;
    char* buffer;
    const char** separator;
};

struct NameList {
    uint32_t FUN_14053e500(JoinContext* context);

    uint64_t unk00;
    NameBlock* head;
    uint8_t unk10[0x20];
    NameString** firstName;
    uint32_t count;
};

// Joins every name into the context buffer, separated.
uint32_t NameList::FUN_14053e500(JoinContext* context) {
    NameBlock* block = head;
    uint32_t remaining = count;
    NameString** item = firstName;
    NameString** blockEnd = reinterpret_cast<NameString**>(&block->next);
    while (remaining) {
        --remaining;
        if (!*context->first) {
            strcat_s(context->buffer, 0x100, *context->separator);
        }
        strcat_s(context->buffer, 0x100, FUN_141b41fe0(reinterpret_cast<NameString*>(item)));
        *context->first = false;
        ++item;
        if (item >= blockEnd) {
            block = block->next;
            if (block) {
                item = block->names;
                blockEnd = reinterpret_cast<NameString**>(&block->next);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14053e500

// 1.10.163: 0x14053ec70
namespace f4m_14053ec70 {
class ArrayElement;

uint32_t FUN_14053f4e0(ArrayElement* element, void* first, void* second);  // visits one element with both values

// src: reasoned name. What the walk hands to each element: two values the caller set up.
struct ElementPairVisitor {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned name. A BSTArray of element pointers.
class ElementPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14053ec70(ElementPairVisitor& visitor);

    ArrayElement** Items() const { return static_cast<ArrayElement**>(data); }
};

// Visits each element with the visitor's values until one asks to stop, and returns that answer (1 when the
// walk reached the end).
uint32_t ElementPointerArray::FUN_14053ec70(ElementPairVisitor& visitor)
{
    ArrayElement** it = size == 0 ? 0 : Items();
    ArrayElement** end = size == 0 ? 0 : Items() + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_14053f4e0(*it, visitor.first, visitor.second);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14053ec70

// 1.10.163: 0x14053ecf0
namespace f4m_14053ecf0 {
// Applies FUN_140545fb0 to every pointer in an array, passing the same context each time; always returns 1
// (continue). Reached only through a pointer table, so its real name is unknown.

struct Element;
struct Context;
void FUN_140545fb0(Element* element, Context* context);

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T** begin() { T** p = 0; if (size) p = (T**)data; return p; }
    T** end() { T** p = 0; if (size) p = (T**)data + size; return p; }
};

int FUN_14053ecf0(PointerArray<Element>& elements, Context* const& context)
{
    for (Element** it = elements.begin(), **last = elements.end(); it != last; ++it)
        FUN_140545fb0(*it, context);
    return 1;
}
}   // namespace f4m_14053ecf0

// 1.10.163: 0x14053ed50
namespace f4m_14053ed50 {
struct Element_14053ed50
{
    char pad00[0x10];
};

struct Context_14053ed50
{
    void* value0;
    void* value8;
};

struct FunctorLocal_14053ed50
{
    void* value0;
    Element_14053ed50* current;
    void* value8;
    int* zero;
};

struct Array_14053ed50
{
    Element_14053ed50* data;   // +0x00
    char pad08[0x08];
    uint32_t size;             // +0x10

    bool empty() const { return size == 0; }
    Element_14053ed50* begin() const { return empty() ? 0 : data; }
    Element_14053ed50* end() const { return empty() ? 0 : data + size; }
};

void FUN_1405404a0(Element_14053ed50* element, FunctorLocal_14053ed50* local);

int FUN_14053ed50(Array_14053ed50* self, Context_14053ed50* context)
{
    Element_14053ed50* current = self->begin();
    Element_14053ed50* limit = self->end();

    while (current != limit)
    {
        int zero = 0;
        FunctorLocal_14053ed50 local;
        local.value0 = context->value0;
        local.current = current;
        local.value8 = context->value8;
        local.zero = &zero;

        FUN_1405404a0(current, &local);
        ++current;
    }
    return 1;
}
}   // namespace f4m_14053ed50

// 1.10.163: 0x14053edf0
namespace f4m_14053edf0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;
class TableKeyVisitor;  // is given the key it looks for

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_14053e0e0(TableVisitor& visitor) throw();
    void FUN_14053ed50(TableKeyVisitor& visitor) throw();  // the same walk with a visitor that holds a key
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x58 behind a reader/writer lock
// at +0x78 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_14053e170(TableVisitor& visitor);
    void FUN_14053edf0(TableKeyVisitor& visitor);

    char unk00[0x58];
    TableEntryArray entries;  // 58
    char unk70[0x8];
    BSReadWriteLock lock;     // 78
};

// Visits the entries with a keyed visitor while holding the read lock.
void LockedEntryTable::FUN_14053edf0(TableKeyVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_14053ed50(visitor);
}
}   // namespace f4m_14053edf0

// 1.10.163: 0x14053ee40
namespace f4m_14053ee40 {
class Visitor;

extern "C" void FUN_14053c7b0(Visitor* visitor, uint32_t* item);

class ItemArray
{
public:
    uint32_t FUN_14053ee40(Visitor* const& visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_14053ee40(Visitor* const& visitor)
{
    uint32_t* current = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
        FUN_14053c7b0(visitor, current);
    return 1;
}
}   // namespace f4m_14053ee40

// 1.10.163: 0x14053eea0
namespace f4m_14053eea0 {
struct FormIdSet;

struct FormIdCollector
{
    FormIdSet* set;
};

struct FormIdArray
{
    const uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const uint32_t* GetIterator(uint32_t index, uint32_t size) const
    {
        const uint32_t* iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }

    uint32_t FUN_14053eea0(FormIdCollector& collector) const;
};

void FUN_14053c7b0(FormIdSet* set, const uint32_t& formId);

uint32_t FormIdArray::FUN_14053eea0(FormIdCollector& collector) const
{
    const uint32_t size = count;
    const uint32_t* current = GetIterator(0, size);
    const uint32_t* end = GetIterator(size, size);
    for (; current != end; ++current)
        FUN_14053c7b0(collector.set, *current);
    return 1;
}
}   // namespace f4m_14053eea0

// 1.10.163: 0x14053ef00
namespace f4m_14053ef00 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140539c80(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_14053ef00(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140539c80(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053ef00

// 1.10.163: 0x14053ef70
namespace f4m_14053ef70 {
// src: PC_PDB_2019 0x14053ef70

class ConsoleLog
{
public:
	void PrintLine(const char* a_format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// Form with the name accessor at vtable slot 58 (+0x1d0).
class BGSLocation14053ef70
{
public:
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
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
	virtual const char* GetName();

	uint64_t unk08;
	uint32_t unk10;
	uint32_t m_formID;
};

struct LocationArray14053ef70
{
	void*                   unk00;       // 00
	BGSLocation14053ef70**  m_data;      // 08
	uint32_t                m_capacity;  // 10
	uint32_t                unk14;       // 14
	uint32_t                m_size;      // 18

	bool empty() const { return m_size == 0; }

	BGSLocation14053ef70** begin() { return empty() ? 0 : m_data; }
	BGSLocation14053ef70** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053ef70();
};

struct LocationIterator14053ef70
{
	BGSLocation14053ef70** pCurr;
};

int LocationArray14053ef70::FUN_14053ef70()
{
	LocationIterator14053ef70 it = { begin() };
	BGSLocation14053ef70** last = end();
	for (; it.pCurr != last; ++it.pCurr) {
		ConsoleLog* log = DAT_1458e0ae0;
		uint32_t id = (*it.pCurr)->m_formID;
		const char* name = (*it.pCurr)->GetName();
		log->PrintLine("-%s (%08X)", name, id);
	}
	return 1;
}
}   // namespace f4m_14053ef70
