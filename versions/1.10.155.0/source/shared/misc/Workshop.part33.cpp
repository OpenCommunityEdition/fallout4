#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14021d130
// <lambda_fff4f2070fa520ccb1f111d86b5ee73b>::operator()   workshop.cpp:7711
namespace f4m_14021d140 {
// addr: 0x14021d140
// src: reasoned from PC_PDB_2019 0x14021d140
// <lambda_fff4f2070fa520ccb1f111d86b5ee73b>::operator() (PDB 1.10.155)

class TESForm;

template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

struct Tuple_14021d140
{
    TESForm* first;
    uint32_t second;
};

struct Array_14021d140
{
    Tuple_14021d140* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Form_14021d140
{
    uint8_t unk_00[0x1a];
    uint8_t formType;
    uint8_t unk_1b[0x158 - 0x1b];
    Array_14021d140* unk_158;
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}

struct Closure_14021d140
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
};

bool lambda_fff4f207_op_call(Closure_14021d140* self, Form_14021d140* form, uint32_t count)
{
    Form_14021d140* container = form;

    if (form != 0 && form->formType == 0x23)
    {
        Array_14021d140* entries = form->unk_158;
        BSScrapArray<BSTTuple<TESForm*, uint32_t>>& items = *self->items;

        auto visit = [&items, &count](TESForm* item, uint32_t itemCount)
        {
            if (reinterpret_cast<Form_14021d140*>(item)->formType == 8)
                Workshop::AggregateItemAndCount(items, item, count > itemCount ? count : itemCount);
        };

        if (entries)
        {
            Tuple_14021d140* it = entries->size == 0 ? 0 : entries->data;
            Tuple_14021d140* last = entries->size == 0 ? 0 : entries->data + entries->size;
            auto functor = visit;
            for (; it != last; ++it)
                functor(it->first, it->second);
        }
    }
    else
    {
        container = 0;
    }

    return container != 0;
}
}   // namespace f4m_14021d140

// @f4 0x14021d1f0
// <lambda_b620b0bed7e948f293509b9e644e5616>::operator()   workshop.cpp:7730
namespace f4m_14021d200 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSTypedFormValuePair
{
public:
    // src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// A position in an array.
template <class T>
class BSTArrayIterator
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BGSConstructibleObject; only the component list is read here)
class BGSConstructibleObject : public TESForm
{
public:
    // 0x20-0x4f: the BGSPickupPutdownSounds and TESDescription bases, not read here
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* pRequiredItems;   // 0x50
};

namespace Workshop
{
// src: PC_PDB_2019 0x14021f1f0 (AggregateItemAndCount<TESForm>)
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int> >& arItems, T* apItem, unsigned int auiCount);
}

// src: reasoned name (the inner callback: adds one recipe component and its count to the list)
struct AddComponentFunctor
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int> >& rItems;   // 0x00

    BSContainer::ForEachResult operator()(BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& arComponent) const
    {
        Workshop::AggregateItemAndCount(rItems, arComponent.first, arComponent.second.i);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (<lambda_b620b0bed7e948f293509b9e644e5616>, Workshop.cpp: adds a recipe's components to the list)
struct lambda_b620b0bed7e948f293509b9e644e5616
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int> >& rItems;   // 0x00

    void operator()(BGSConstructibleObject* apRecipe) const;
};

// src: PC_PDB_2019 0x14021d200
void lambda_b620b0bed7e948f293509b9e644e5616::operator()(BGSConstructibleObject* apRecipe) const
{
    if (apRecipe)
    {
        AddComponentFunctor kAddComponent = { rItems };   // Q14: built before the list's null test (the game reads the capture there)
        if (apRecipe->pRequiredItems)
            apRecipe->pRequiredItems->ForEach(kAddComponent);
    }
}
}   // namespace f4m_14021d200

// @f4 0x14021d280
// <lambda_aabeb3da0119b0dc3d2f2558553a33a8>::operator()   workshop.cpp:7769
namespace f4m_14021d290 {
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t lambda_b620b0be_op_call(uint64_t, uint64_t);

uint32_t lambda_aabeb3da_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BGSConstructibleObject_FindRecipe(arg2);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
            lambda_b620b0be_op_call(value3, callResult1);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_14021d290

// @f4 0x14021d3a0
// <lambda_a0bd3c649186575c9b264a3bf11a6887>::operator()   workshop.cpp:1062
namespace f4m_14021d3b0 {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int lambda_e75324c6_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0da0;

int lambda_a0bd3c64_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0da0 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_e75324c6_op_call(state->context, reference);
        return 1;
    }
    return lambda_e75324c6_op_call(state->context, reference);
}
}   // namespace f4m_14021d3b0

// @f4 0x14021d430
// <lambda_e4fa970320c74d921b14f9ede8830313>::operator()   workshop.cpp:5245
namespace f4m_14021d440 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xdf];
    void* m100; // +0x100
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern void* DAT_1458df790;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* Workshop_HandleUnsupportedItem(void*, void*);
void* ExtraDataList_ForEachLinkedRefChild(void*, void*, void*);
unsigned char TESObjectREFR_IsSpline(void*);

int lambda_e4fa9703_op_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    int tmp2;
    StackObj20 tmp3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object4* value2 = (Object4*)tmp;
        unsigned char result2 = TESObjectREFR_IsSpline(tmp);
        if (result2 == 0)
        {
            Workshop_HandleUnsupportedItem(apArg1->m0->m0, value2);
            tmp2 = apArg1->m8->m0 + 1;
            if (DAT_1458df790 != 0)
            {
                void* value6 = value2->m100;
                tmp3.m0 = apArg1->m0;
                tmp3.m8 = &tmp2;
                ExtraDataList_ForEachLinkedRefChild(value6, &tmp3, DAT_1458df790);
            }
        }
        Object5* sub = (Object5*)&value2->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value2;
    }
    return 1;
}
}   // namespace f4m_14021d440

// @f4 0x14021d510
// <lambda_1e128cbe38dba0d5920c76feee2b9537>::operator()   workshop.cpp:5245
namespace f4m_14021d520 {
struct ExtraDataList;
struct ReferenceHandle;
struct VisitState;
struct ReferenceFilter;
struct FormFileList;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct InventoryList;

struct FormHeader
{
    void* vtable;
    FormFileList* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceBits;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&referenceBits, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct EventSinkArray
{
    void* sinks;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct ActorValueEventSource
{
    void* vtable;
    uint64_t lock;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemoves;
    bool dispatching;
};

struct ReferenceTransform
{
    float rotation[4];
    float position[4];
    TESBoundObject* baseObject;
};

struct TESObjectREFR
{
    FormHeader form;
    HandleReference handle;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    void* graphManager;
    void* keywordInterface;
    void* actorValueOwner;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraList;
};

struct ReferenceCollector
{
    ReferenceFilter* filter;
    const float* threshold;
};

struct VisitContext
{
    ReferenceCollector* collector;
    const uint32_t* depth;
};

extern VisitState* DAT_1458df790;

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, TESObjectREFR** reference);
bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
void Workshop_PrepareToMoveStackedItem(TESObjectREFR* reference, ReferenceFilter* filter, float threshold);
void ExtraDataList_ForEachLinkedRefChild_2(ExtraDataList* extraList, const VisitContext* context, VisitState* state);

int lambda_1e128cbe_op_call(const VisitContext* context, const ReferenceHandle* handle)
{
    TESObjectREFR* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &resolved);
    TESObjectREFR* reference = resolved;
    if (reference)
    {
        if (!TESObjectREFR_IsSpline(reference))
        {
            Workshop_PrepareToMoveStackedItem(reference, context->collector->filter, *context->collector->threshold);

            const uint32_t nextDepth = *context->depth + 1;
            VisitState* state = DAT_1458df790;
            if (state)
            {
                const VisitContext nested = { context->collector, &nextDepth };
                ExtraDataList_ForEachLinkedRefChild_2(reference->extraList, &nested, state);
            }
        }
        reference->handle.Release();
    }
    return 1;
}
}   // namespace f4m_14021d520

// @f4 0x14021d5f0
// <lambda_19e96a0f0eceded34c4a8ab1fc739e09>::operator()   workshop.cpp:5245
namespace f4m_14021d600 {
extern void* DAT_1458df790;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Object {
    uint64_t unk00[2];
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    Inner inner;
    uint64_t unk30[26];
    void* unk100;

    bool GetFlag11() const { return ((flags >> 11) & 1) != 0; }
};

struct Manager {
    void* unk00;
    uint32_t* count;
};

struct Pair {
    void* first;
    uint32_t* second;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void* a, void** b);
bool TESObjectREFR_IsSpline(Object* a);
void TESObjectREFR_Enable(Object* a, int b);
void ExtraDataList_ForEachLinkedRefChild_3(void* a, Pair* b, void* c);

int32_t lambda_19e96a0f_op_call(Manager* manager, void* arg)
{
    void* out = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(arg, &out);
    Object* obj = (Object*)out;
    if (obj != nullptr)
    {
        if (!TESObjectREFR_IsSpline(obj))
        {
            if (obj->GetFlag11())
            {
                TESObjectREFR_Enable(obj, 0);
            }
            uint32_t newCount = *manager->count + 1;
            if (DAT_1458df790 != nullptr)
            {
                Pair p;
                p.first = manager->unk00;
                p.second = &newCount;
                ExtraDataList_ForEachLinkedRefChild_3(obj->unk100, &p, DAT_1458df790);
            }
        }
        Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
        if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
        {
            ((void(*)(Inner*))inner->vtbl[1])(inner);
        }
    }
    return 1;
}
}   // namespace f4m_14021d600

// @f4 0x14021d6d0
// <lambda_3425b21465c2ac480084ac10efd61fca>::operator()   workshop.cpp:5245
namespace f4m_14021d6e0 {
class HandleRefObject
{
public:
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	void DecRefHandle()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;
};

struct HandleTarget
{
	uint64_t unk00;
	uint64_t unk08;
	uint32_t flags;
	uint32_t unk14;
	uint64_t unk18;
	HandleRefObject handle;
	uint8_t unk30[0xd0];
	void* extraData;

	bool IsFlagged() const { return ((flags >> 11) & 1) != 0; }
};

struct HandleVisitContext
{
	void** owner;
	uint32_t* counter;
};

struct ExtraVisitArgs
{
	void** owner;
	uint32_t* index;
};

extern void* DAT_1458df790;

void BSPointerHandleManagerInterface_GetSmartPointer(void* handle, HandleTarget** target);
bool TESObjectREFR_IsSpline(HandleTarget* target);
HandleTarget** BSTObjectArena_Reserve(void* owner);
void ExtraDataList_ForEachLinkedRefChild_4(void* extraData, ExtraVisitArgs* args, void* manager);

// Visits one handle: records flagged targets in the owner's slot and passes the next index to the extra data.
uint32_t lambda_3425b214_op_call(HandleVisitContext* context, void* handle)
{
	HandleTarget* target = NULL;
	BSPointerHandleManagerInterface_GetSmartPointer(handle, &target);
	HandleTarget* object = target;
	if (!object)
		return 1;
	if (!TESObjectREFR_IsSpline(object))
	{
		if (object->IsFlagged())
		{
			void* owner = *context->owner;
			HandleTarget** slot = BSTObjectArena_Reserve(owner);
			if (slot)
				*slot = object;
		}
		uint32_t index = *context->counter + 1;
		void* manager = DAT_1458df790;
		if (manager)
		{
			ExtraVisitArgs args = { context->owner, &index };
			ExtraDataList_ForEachLinkedRefChild_4(object->extraData, &args, manager);
		}
	}
	object->handle.DecRefHandle();
	return 1;
}
}   // namespace f4m_14021d6e0

// @f4 0x14021d7c0
// <lambda_6cf27b34db9dc5f0aaddefe6cf0634a3>::operator()   workshop.cpp:5245
namespace f4m_14021d7d0 {
struct RefBase_14021d7d0 {
    virtual void v0();
    virtual void Destroy();
    uint32_t ref;
};

struct Head_14021d7d0 {
    virtual void h0();
    char pad[8];
    uint32_t flags;         // 0x10
    bool Bit11() const { return (flags >> 11) & 1; }
    char pad2[0xc];
};

struct Form_14021d7d0 : Head_14021d7d0, RefBase_14021d7d0 {
    char pad3[0xd0];
    void* component;        // 0x100
};

struct Args_14021d7d0 {
    void* a;
    uint32_t* b;
};

struct Owner_14021d7d0 {
    void* first;
    int* counter;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void* key, Form_14021d7d0** out);
bool TESObjectREFR_IsSpline(Form_14021d7d0* f);
void TESObjectREFR_Enable(Form_14021d7d0* f, int arg);
void ExtraDataList_ForEachLinkedRefChild_5(void* component, Args_14021d7d0* args, void* dat);
extern void* DAT_1458df790;

int lambda_6cf27b34_op_call(Owner_14021d7d0* self, void* key)
{
    Form_14021d7d0* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(key, &found);
    Form_14021d7d0* form = found;
    if (form) {
        if (!TESObjectREFR_IsSpline(form)) {
            if (form->Bit11())
                TESObjectREFR_Enable(form, 0);
            uint32_t count = *self->counter + 1;
            void* dat = DAT_1458df790;
            if (dat) {
                Args_14021d7d0 args;
                args.a = self->first;
                args.b = &count;
                ExtraDataList_ForEachLinkedRefChild_5(form->component, &args, dat);
            }
        }
        RefBase_14021d7d0* b = form;
        if (((_InterlockedExchangeAdd((long*)&b->ref, -1) - 1) & 0x3ff) == 0)
            b->Destroy();
    }
    return 1;
}
}   // namespace f4m_14021d7d0

// @f4 0x14021d8a0
// <lambda_7ea01dca917a8139256d93872040a643>::operator()   workshop.cpp:5245
namespace f4m_14021d8b0 {
struct ExtraDataList;
struct ReferenceHandle;
struct VisitState;
struct ReferenceSet;
struct FormFileList;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct InventoryList;

struct FormHeader
{
    void* vtable;
    FormFileList* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceBits;

    void Release()
    {
        if ((_InterlockedDecrement(&referenceBits) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct EventSinkArray
{
    void* sinks;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct ActorValueEventSource
{
    void* vtable;
    uint64_t lock;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemoves;
    bool dispatching;
};

struct ReferenceTransform
{
    float rotation[4];
    float position[4];
    TESBoundObject* baseObject;
};

struct TESObjectREFR
{
    FormHeader form;
    HandleReference handle;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    void* graphManager;
    void* keywordInterface;
    void* actorValueOwner;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraList;
};

struct ReferenceCollector
{
    ReferenceSet* visited;
};

struct VisitContext
{
    ReferenceCollector* collector;
    const uint32_t* depth;
};

extern VisitState* DAT_1458df790;

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, TESObjectREFR** reference);
bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
void BSTBTreePolicy_SetAtImpl(ReferenceSet* visited, TESObjectREFR** key, TESObjectREFR** value);
void ExtraDataList_ForEachLinkedRefChild_6(ExtraDataList* extraList, const VisitContext* context, VisitState* state);

int lambda_7ea01dca_op_call(const VisitContext* context, const ReferenceHandle* handle)
{
    TESObjectREFR* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &resolved);
    TESObjectREFR* reference = resolved;
    if (reference)
    {
        if (!TESObjectREFR_IsSpline(reference))
        {
            TESObjectREFR* key = reference;
            BSTBTreePolicy_SetAtImpl(context->collector->visited, &key, &key);

            const uint32_t nextDepth = *context->depth + 1;
            if (DAT_1458df790)
            {
                const VisitContext nested = { context->collector, &nextDepth };
                ExtraDataList_ForEachLinkedRefChild_6(reference->extraList, &nested, DAT_1458df790);
            }
        }
        reference->handle.Release();
    }
    return 1;
}
}   // namespace f4m_14021d8b0

// @f4 0x14021d990
// <lambda_2babbac5dc73fef8a72e2345f5077f2b>::operator()   workshop.cpp:5245
namespace f4m_14021d9a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    float m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xdf];
    void* m100; // +0x100
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern void* DAT_1458df790;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* Workshop_PrepareToMoveStackedItem(void*, void*, float);
void* ExtraDataList_ForEachLinkedRefChild_7(void*, void*, void*);
unsigned char TESObjectREFR_IsSpline(void*);

int lambda_2babbac5_op_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    int tmp2;
    StackObj20 tmp3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object5* value2 = (Object5*)tmp;
        unsigned char result2 = TESObjectREFR_IsSpline(tmp);
        if (result2 == 0)
        {
            Workshop_PrepareToMoveStackedItem(value2, apArg1->m0->m0, apArg1->m0->m8->m0);
            tmp2 = apArg1->m8->m0 + 1;
            if (DAT_1458df790 != 0)
            {
                void* value6 = value2->m100;
                tmp3.m0 = apArg1->m0;
                tmp3.m8 = &tmp2;
                ExtraDataList_ForEachLinkedRefChild_7(value6, &tmp3, DAT_1458df790);
            }
        }
        Object6* sub = (Object6*)&value2->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value2;
    }
    return 1;
}
}   // namespace f4m_14021d9a0

// @f4 0x14021da70
// <lambda_5f65c5897f3c4f4100a6f104e3d561ff>::operator()   bgslocation.h:376
namespace f4m_14021da80 {
class ObjectRefHandle
{
public:
    ObjectRefHandle() {}

    uint32_t handle;
};

class TESForm
{
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle TESObjectREFR_GetHandle();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

extern const void* DAT_1459dd7b8;

struct HandleEntry
{
    const void* owner;
    uint32_t formID;
};

struct HandleSearch
{
    HandleEntry* current;
    int* result;
    ObjectRefHandle** handle;

    int lambda_5f65c589_op_call(const HandleEntry& entry);
};

// Records the entry and, when it belongs to the tracked owner, resolves its
// reference handle; returns 0 to stop the walk, 1 to continue.
int HandleSearch::lambda_5f65c589_op_call(const HandleEntry& entry)
{
    current->owner = entry.owner;
    current->formID = entry.formID;
    HandleEntry* item = current;
    ObjectRefHandle** out = handle;
    int value = 1;
    if (DAT_1459dd7b8 && item->owner == DAT_1459dd7b8)
    {
        TESForm* form = TESForm_GetFormByNumericID(item->formID);
        if (form && form->formType == 0x40)
        {
            **out = static_cast<TESObjectREFR*>(form)->TESObjectREFR_GetHandle();
        }
        value = 0;
    }
    *result = value;
    return *result;
}
}   // namespace f4m_14021da80

// @f4 0x14021db20
// <lambda_df16a1f2216031332027478767cb5c6b>::operator()   workshop.cpp:7716
namespace f4m_14021db30 {
uint64_t Workshop_AggregateItemAndCount(uint64_t, uint64_t, uint32_t);

uint32_t lambda_df16a1f2_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1);
    Workshop_AggregateItemAndCount(value2, arg2, (value3 > static_cast<uint32_t>(arg3)) ? value4 : static_cast<uint32_t>(arg3));
    return 1;
}
}   // namespace f4m_14021db30

// @f4 0x14021db60
// <lambda_ecc49ca65bc9bd9ec2d63ae357c96edf>::operator()   workshop.cpp:7734
namespace f4m_14021db70 {
struct Target;
void Workshop_AggregateItemAndCount(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ecc49ca6_op_call(Target** slot)
{
    Workshop_AggregateItemAndCount(*slot);
    return 1;
}
}   // namespace f4m_14021db70

// @f4 0x14021dba0
// <lambda_85e211b492137e5cf6c92216639c308c>::operator()   aiprocess.h:1441
namespace f4m_14021dbb0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_85e211b4_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14021dbb0

// @f4 0x14021dc00
// <lambda_1e44b046de0b2f675cffab26b3ecdfa3>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_14021dc10 {
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t lambda_b620b0be_op_call(uint64_t, uint64_t);

uint32_t lambda_1e44b046_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value41 = *reinterpret_cast<const uint8_t*>(arg3 + 0x6);
    if (!(value41 != 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint8_t value141 = *reinterpret_cast<const uint8_t*>(value111);
        if ((value141 == 0) || !((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(arg2 + 0x10)) >> 7)) & 1) != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult411 = BGSConstructibleObject_FindRecipe(arg2);
            if (!((callResult411 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(callResult411 + 0x10)) >> 5)) & 1) != 0))) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value341);
                lambda_b620b0be_op_call(value621, callResult411);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14021dc10

// @f4 0x14021dc70
// <lambda_4f1c626a43b189fd1f79e9bf1df3da9c>::operator()   tesobjectmisc.h:120
namespace f4m_14021dc80 {
uint64_t Workshop_AggregateItemAndCount(uint64_t, uint64_t, uint32_t);

uint32_t lambda_4f1c626a_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3);
    Workshop_AggregateItemAndCount(value4, arg2, (value5 > static_cast<uint32_t>(arg3)) ? value6 : static_cast<uint32_t>(arg3));
    return 1;
}
}   // namespace f4m_14021dc80

// @f4 0x14021dcb0
// <lambda_b40b585f3ca50043ffa0bcb553940547>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_14021dcc0 {
// src: PC_PDB_2019 0x14021dcc0 (callees: BGSObjectInstanceExtra::GetModFromID(unsigned int),
//      BGSConstructibleObject::FindRecipe(TESForm const*); a for-each callback over an instance's mod entries)

class TESForm
{
public:
    bool TestFormFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    void* vtable00;
    uint64_t unk08;
    uint32_t formFlags;   // 10
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

class BGSConstructibleObject : public TESForm
{
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* form);
};

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t id);
};

struct ModEntry14021dcc0
{
    uint32_t modID;     // 00
    uint8_t index;      // 04
    uint8_t rank;       // 05
    uint8_t disabled;   // 06
};

struct RecipeList14021dcc0;
void lambda_b620b0be_op_call(RecipeList14021dcc0* list, BGSConstructibleObject* recipe);

struct Captures14021dcc0
{
    bool* skipFlagged;
    RecipeList14021dcc0** recipes;
};

struct Callback14021dcc0
{
    uint32_t lambda_b40b585f_op_call(const ModEntry14021dcc0& entry) const;

    Captures14021dcc0* captures;
};

uint32_t Callback14021dcc0::lambda_b40b585f_op_call(const ModEntry14021dcc0& entry) const
{
    BGSMod::Attachment::Mod* mod = BGSObjectInstanceExtra::GetModFromID(entry.modID);
    if (mod) {
        const Captures14021dcc0* c = captures;
        if (!entry.disabled && (!*c->skipFlagged || !mod->TestFormFlag(7))) {
            RecipeList14021dcc0** recipes = c->recipes;
            BGSConstructibleObject* recipe = BGSConstructibleObject::FindRecipe(mod);
            if (recipe && !recipe->TestFormFlag(5)) {
                lambda_b620b0be_op_call(*recipes, recipe);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14021dcc0
