#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140228480
// BGSLocation::ForEachSpecialRef<<lambda_420da21ad78890d0de772a391a4e4dfb> >   bgslocation.h:362
namespace f4m_140228490 {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}
using BSContainer::ForEachResult;
using BSContainer::kContinue;
using BSContainer::kStop;

class BGSLocationRefType;
class BGSKeyword;
class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
struct UniqueNPCData;
struct OverrideData;

template<int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    RefHandle GetHandle();
};

struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), iParentSpaceID(0), uiCellKey(0x7fff7fff) {}
    unsigned iRefID;
    unsigned iParentSpaceID;
    unsigned uiCellKey;
};
struct SpecialRefData {
    SpecialRefData() : pType(0) {}
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};
template<class T, class U> struct BSTTuple;

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};
class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;
    unsigned uiNumKeywords;
};
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    RefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    RefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData* pOverrideData;
    BSTArray<unsigned> NewUnloadedRefsA;
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned> > NewSpecialRefsA;

    template<class Visitor> ForEachResult ForEachSpecialRef(Visitor& aVisitor) const;
};

extern BGSLocationRefType* DAT_1459dd7b8;
extern TESForm* TESForm_GetFormByNumericID(unsigned id);

struct WorkshopVisitor {
    RefHandle& result;

    ForEachResult operator()(const SpecialRefData& ref) const {
        ForEachResult visitResult = kContinue;
        if (DAT_1459dd7b8 && ref.pType == DAT_1459dd7b8) {
            TESForm* form = TESForm_GetFormByNumericID(ref.RefData.iRefID);
            if (form && form->cFormType == 0x40)
                result = static_cast<TESObjectREFR*>(form)->GetHandle();
            visitResult = kStop;
        }
        return visitResult;
    }
};

struct NewSpecialRefVisitor {
    SpecialRefData& tempdata;
    ForEachResult& eres;
    WorkshopVisitor& aVisitor;
};
extern void BSTArray_ForEach(const BSTArray<BSTTuple<BGSLocationRefType*, unsigned> >* refs, NewSpecialRefVisitor& visitor);

// src: PC_PDB_2019 0x140228490
template<> ForEachResult BGSLocation::ForEachSpecialRef(WorkshopVisitor& aVisitor) const
{
    ForEachResult eres = kContinue;
    const unsigned count = SpecialRefsA.size;
    for (unsigned i = 0; i < count && eres == kContinue; ++i)
        eres = aVisitor(SpecialRefsA[i]);

    if (eres == kContinue) {
        SpecialRefData tempdata;
        NewSpecialRefVisitor visitor = { tempdata, eres, aVisitor };
        BSTArray_ForEach(&NewSpecialRefsA, visitor);
    }
    return eres;
}
}   // namespace f4m_140228490

// @f4 0x140228580
// BGSInventoryItem::ForEachStack<<lambda_2a35e3c5a5c689ce0ad149c5a7e31f8e> >   bgsinventoryitem.h:265
namespace f4m_140228590 {
class TESBoundObject;
class TBO_InstanceData;
class BGSKeyword;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Capture names inferred from their use in the workshop inventory visitor.
struct WorkshopKeywordCounts {
    BGSKeywordForm*& keywordForm;
    const BGSKeyword*& firstKeyword;
    unsigned int& firstCount;
    const BGSKeyword*& secondKeyword;
    unsigned int& secondCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        if (keywordForm->HasKeyword(firstKeyword, stack.spExtra->GetInstanceData()))
            firstCount += stack.uiCount;
        else if (keywordForm->HasKeyword(secondKeyword, stack.spExtra->GetInstanceData()))
            secondCount += stack.uiCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140228590
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<WorkshopKeywordCounts>(const WorkshopKeywordCounts& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace f4m_140228590

// @f4 0x140228630
// Workshop::ForEachStackedItem<<lambda_77b646b0011711871e9e8e29a5b5a301> >   workshop.cpp:5240
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace f4m_140228640 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;
struct BGSKeyword;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* DAT_1458df790;
void ExtraDataList_ForEachLinkedRefChild(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void Workshop_ForEachStackedItem(TESObjectREFR* reference, void* context, uint32_t depth)
{
    if (reference && DAT_1458df790) {
        LinkedChildVisit visit = { context, &depth };
        ExtraDataList_ForEachLinkedRefChild(reference->extraList, visit, DAT_1458df790);
    }
}
}   // namespace f4m_140228640
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x140228670
// Workshop::ForEachStackedItem<<lambda_81d1e7e17f27d0fda4c836506bbc9a14> >   workshop.cpp:5240
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace f4m_140228680 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;
struct BGSKeyword;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* DAT_1458df790;
void ExtraDataList_ForEachLinkedRefChild_2(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void Workshop_ForEachStackedItem_2(TESObjectREFR* reference, void* context, uint32_t depth)
{
    if (reference && DAT_1458df790) {
        LinkedChildVisit visit = { context, &depth };
        ExtraDataList_ForEachLinkedRefChild_2(reference->extraList, visit, DAT_1458df790);
    }
}
}   // namespace f4m_140228680
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x1402286b0
// Workshop::ForEachStackedItem<<lambda_842672ac09a1e4b18497bda843386691> >   workshop.cpp:5240
namespace f4m_1402286c0 {
extern void* DAT_1458df790;

void ExtraDataList_ForEachLinkedRefChild_3(void* owner, void* request, void* key);

// Stand-in layout: only the pointer at 0x100 is used by this function.
struct RefObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
};

struct QueryRequest
{
    const void* item;
    const int* value;
};

void Workshop_ForEachStackedItem_3(RefObject* object, const void* item, int value)
{
    if (!object)
        return;
    if (!DAT_1458df790)
        return;
    QueryRequest request;
    request.item = item;
    request.value = &value;
    ExtraDataList_ForEachLinkedRefChild_3(object->unk100, &request, DAT_1458df790);
}
}   // namespace f4m_1402286c0

// @f4 0x1402286f0
// Workshop::ForEachStackedItem<<lambda_c8f802081ce706e65a1a570fb5ae1a9e> >   workshop.cpp:5240
namespace f4m_140228700 {
extern void* DAT_1458df790;
void ExtraDataList_ForEachLinkedRefChild_4(void* owner, void* request, void* key);

struct LocalRequestOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    void* requestOwner;
};

struct LocalQueryRequest
{
    const void* item;
    const int* value;
};

void Workshop_ForEachStackedItem_4(LocalRequestOwner* object, const void* item, int value)
{
    if (object == nullptr)
        return;
    if (DAT_1458df790 == nullptr)
        return;
    LocalQueryRequest request;
    request.item = item;
    request.value = &value;
    ExtraDataList_ForEachLinkedRefChild_4(object->requestOwner, &request, DAT_1458df790);
}
}   // namespace f4m_140228700

// @f4 0x140228730
// Workshop::ForEachStackedItem<<lambda_e8f54d4db40cad5ca67853f52498da66> >   workshop.cpp:5240
namespace f4m_140228740 {
struct DispatchContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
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
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    void* unk100;
};

struct ForwardedArguments
{
    void* value;
    uint32_t* count;

    ForwardedArguments(void* initialValue, uint32_t* initialCount) : value(initialValue), count(initialCount)
    {
    }
};

extern void* DAT_1458df790;
void ExtraDataList_ForEachLinkedRefChild_5(void* context, const ForwardedArguments& arguments, void* shared, void* fourth);

void Workshop_ForEachStackedItem_5(DispatchContext* context, void* value, uint32_t count, void* fourth)
{
    if (context == 0)
        return;

    void* shared = DAT_1458df790;
    if (shared == 0)
        return;

    ExtraDataList_ForEachLinkedRefChild_5(context->unk100, ForwardedArguments(value, &count), shared, fourth);
}
}   // namespace f4m_140228740

// @f4 0x140228770
// Workshop::ForEachStackedItem<<lambda_f78f545954d7024c997ee5ea3b713e98> >   workshop.cpp:5240
namespace f4m_140228780 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct PayloadHolder {
    char pad0000[0x100];
    void* payload;               // 0x100
};

extern void* DAT_1458df790;      // the current handler, process-wide

void ExtraDataList_ForEachLinkedRefChild_6(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void Workshop_ForEachStackedItem_6(PayloadHolder* self, void* subject, unsigned int mode)
{
    if (self == NULL) {
        return;
    }

    void* handler = DAT_1458df790;
    if (handler != NULL) {
        void* args[2];
        args[0] = subject;
        args[1] = &mode;
        ExtraDataList_ForEachLinkedRefChild_6(self->payload, args, handler);
    }
}
}   // namespace f4m_140228780

// @f4 0x1402287b0
// Workshop::ForEachStackedItem<<lambda_fa8d5452a4610e31ce9cf9a5234045b2> >   workshop.cpp:5240
namespace f4m_1402287c0 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct PayloadHolder {
    char pad0000[0x100];
    void* payload;               // 0x100
};

extern void* DAT_1458df790;      // the current handler, process-wide

void ExtraDataList_ForEachLinkedRefChild_7(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void Workshop_ForEachStackedItem_7(PayloadHolder* self, void* subject, unsigned int mode)
{
    if (self == NULL) {
        return;
    }

    void* handler = DAT_1458df790;
    if (handler != NULL) {
        void* args[2];
        args[0] = subject;
        args[1] = &mode;
        ExtraDataList_ForEachLinkedRefChild_7(self->payload, args, handler);
    }
}
}   // namespace f4m_1402287c0

// @f4 0x1402287f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:342
namespace f4m_140228800 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140228800

// @f4 0x140228860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:342
namespace f4m_140228870 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140228870

// @f4 0x140228980
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:342
namespace f4m_140228990 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_3(const ScatterTable* table, HashEntry* entries, uint32_t hash, const uint32_t& key)
{
    HashEntry* found = 0;
    if (entries)
    {
        const size_t bucket = size_t(table->capacity - 1) & hash;
        HashEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            const uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140228990
