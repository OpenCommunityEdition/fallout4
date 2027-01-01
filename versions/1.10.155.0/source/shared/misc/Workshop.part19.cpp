#include "f4_common.h"
#include <stdint.h>

// @f4 0x14021c1d0
// <lambda_9656ec2329d67b8d2c13d09269547511>::operator()   workshop.cpp:17613
namespace f4m_14021c1e0 {
// src: PC_PDB_2019 0x14021c1e0

class TESForm;
class TESObjectREFR;

extern TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR* apRef);

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t Size>
class BSTObjectArena {
public:
    struct Page {
        T aData[Size];
        Page* pNext;
    };

    struct iterator {
        T* pCurrent;
        Page* pPage;

        iterator(T* apCurrent, Page* apPage)
            : pCurrent(apPage ? apCurrent : 0)
            , pPage(apPage)
        {
        }

        iterator(T* apEnd)
            : pCurrent(apEnd)
            , pPage(0)
        {
        }

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T& operator*() const {
            return *pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            if (pCurrent >= &pPage->aData[Size]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCurrent = pPage->aData;
                }
            }
            return *this;
        }
    };

    iterator begin() const {
        return (pFirst == pNext) ? end() : iterator(static_cast<T*>(pFirst), pHead);
    }

    iterator end() const {
        Page* pPage = pCurrentPage;
        T* pEnd = static_cast<T*>(pNext);
        if (pPage && pEnd >= &pPage->aData[Size]) {
            if (pPage->pNext) {
                pEnd = pPage->pNext->aData;
            }
        }
        return iterator(pEnd);
    }

    void* pAllocator;
    Page* pHead;
    Page* pFree;
    Page* pCurrentPage;
    uint32_t uiAllocated;
    uint32_t uiPad24;
    void* pNext;
    void* pFirst;
};

extern void* BSTObjectArena_Reserve(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* apArena);

struct GridConnection {
    uint32_t uiNodeID;
    uint32_t uiFormID;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SplineCollector {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSplines;

    ForEachResult lambda_9656ec23_op_call(const GridConnection& arGridConnection);
};

ForEachResult SplineCollector::lambda_9656ec23_op_call(const GridConnection& arGridConnection) {
    TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(arGridConnection.uiFormID));
    if (pRef && TESObjectREFR_IsSpline(pRef)) {
        typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> Arena;
        Arena* pArena = pSplines;
        int32_t iFound = -1;
        int32_t iIndex = 0;
        Arena::iterator it = pArena->begin();
        Arena::iterator itEnd = pArena->end();
        for (; it != itEnd; ++it) {
            if (*it == pRef) {
                iFound = iIndex;
                break;
            }
            ++iIndex;
        }
        if (iFound == -1) {
            void* pSlot = BSTObjectArena_Reserve(pArena);
            if (pSlot) {
                *static_cast<TESObjectREFR**>(pSlot) = pRef;
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_14021c1e0

// @f4 0x14021c2f0
// <lambda_bc3de99deb5a7f3d36d833421ef4a336>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14021c300 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bc3de99d_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c300

// @f4 0x14021c370
// <lambda_7eb145eafecf92ee5a8d091de99b0139>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14021c380 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7eb145ea_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c380

// @f4 0x14021c3f0
// <lambda_0bc194854c9e21154a3a8a40333d7cd0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14021c400 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0bc19485_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c400

// @f4 0x14021c470
// <lambda_8d6556a1f119cab713f4f12448643cd8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14021c480 {
extern void* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8d6556a1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1458d0800) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c480

// @f4 0x14021c4f0
// <lambda_cb12c6b5ca51a588eb861579057e1cb5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14021c500 {
extern void* DAT_1458cf070;

void BSResource_Streamer_RescheduleEntry_5(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_cb12c6b5_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_5(static_cast<char*>(DAT_1458cf070) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14021c500

// @f4 0x14021c560
// <lambda_3f23b66fc23b9e1d8388cf719c26a03a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14021c570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3f23b66f_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14021c570

// @f4 0x14021c5b0
// <lambda_3f23b66fc23b9e1d8388cf719c26a03a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14021c5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3f23b66f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14021c5c0

// @f4 0x14021c630
// <lambda_c65fb5ce85b4250d0e774f9116fb2b86>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14021c640 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c65fb5ce_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14021c640

// @f4 0x14021c650
// <lambda_c65fb5ce85b4250d0e774f9116fb2b86>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14021c660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c65fb5ce(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14021c660

// @f4 0x14021c6c0
// <lambda_156586a5787e8e7af4253acb06bf1779>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14021c6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_156586a5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14021c6d0

// @f4 0x14021c710
// <lambda_156586a5787e8e7af4253acb06bf1779>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14021c720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_156586a5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14021c720

// @f4 0x14021c7b0
// <lambda_10b961a48509a86f74cf7de7b84a5364>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14021c7c0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_10b961a4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14021c7c0

// @f4 0x14021c7d0
// <lambda_10b961a48509a86f74cf7de7b84a5364>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14021c7e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_10b961a4(void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14021c7e0

// @f4 0x14021c800
// <lambda_2060867ff3614eca41ed076024d4ac7c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14021c810 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_2060867f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14021c810

// @f4 0x14021c820
// <lambda_2060867ff3614eca41ed076024d4ac7c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14021c830 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_2060867f(void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14021c830

// @f4 0x14021c870
// <lambda_71967b72ea95415033600f264ce02212>::operator()   aiprocess.h:1441
namespace f4m_14021c880 {
class TESForm;
class FormEntryArray;

struct FormEntry14021c880 {
    TESForm* form;
};

struct FormTypeCollector14021c880 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14021c880* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14021c880(FormTypeCollector14021c880* collector, const FormEntry14021c880& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14021c880

// @f4 0x14021c8b0
// <lambda_18a48d49908e33b3ebff835354f585c2>::operator()   aiprocess.h:1453
namespace f4m_14021c8c0 {
void BSTArray_Add_2(void* apArg1);

int lambda_18a48d49_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14021c8c0

// @f4 0x14021c930
// <lambda_6406f82ae349fd31392c9e2817c490c9>::operator()   workshop.cpp:1062
namespace f4m_14021c940 {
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
extern int lambda_5a6045c1_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0af0;

int lambda_6406f82a_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0af0 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_5a6045c1_op_call(state->context, reference);
        return 1;
    }
    return lambda_5a6045c1_op_call(state->context, reference);
}
}   // namespace f4m_14021c940

// @f4 0x14021c9b0
// <lambda_2489579b124b6f86bbbfe0c969cc3d3a>::operator()   workshop.cpp:1045
namespace f4m_14021c9c0 {
struct TrackedObject_14021c9c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    void* unk10;                       
};

struct SourceHandle_14021c9c0
{
    TrackedObject_14021c9c0* object;   
};

struct ResultSlot_14021c9c0
{
    uint8_t* target;                   
};

struct ResultHolder_14021c9c0
{
    ResultSlot_14021c9c0* slot;        
};

extern void* FixedStrings_strWorkshopSnapPointString;

extern "C" uint8_t IsValidSnapPoint(SourceHandle_14021c9c0* handle);

int lambda_2489579b_op_call(ResultHolder_14021c9c0* resultHolder, SourceHandle_14021c9c0* handle)
{
    TrackedObject_14021c9c0* object = handle->object;
    if (object->unk10 == FixedStrings_strWorkshopSnapPointString) {
        ResultSlot_14021c9c0* slot = resultHolder->slot;
        uint32_t compared = IsValidSnapPoint(handle);
        *slot->target = static_cast<uint8_t>(compared);
        return *slot->target == 0;
    }
    return 1;
}
}   // namespace f4m_14021c9c0

// @f4 0x14021ca20
// <lambda_e214072238d72038578ea904c6ae1b38>::operator()   workshop.cpp:1062
namespace f4m_14021ca30 {
// addr: 0x14021ca30
// src: reasoned predicate callback with two captured references

struct Item_14021ca30 {
    void* vtable;
    void* type;
    char key[8];
};

struct Closure_14021ca30 {
    void** filter;
    bool** result;
};

extern void* DAT_1458e0b00;
extern bool ConnectPointNamesMatch(void* filter, void* key);
extern bool IsValidSnapPoint(Item_14021ca30** item);

uint32_t lambda_e2140722_op_call(Closure_14021ca30* self, Item_14021ca30** item)
{
    void* filter = *self->filter;
    if ((filter && (*item)->type == DAT_1458e0b00 && ConnectPointNamesMatch(filter, (*item)->key)) || !*self->filter) {
        bool** result = self->result;
        **result = IsValidSnapPoint(item);
        return **result == 0;
    }
    return 1;
}
}   // namespace f4m_14021ca30

// @f4 0x14021cb00
// <lambda_a3ebd9f70314a547167d74a7bfd74781>::operator()   workshop.cpp:1062
namespace f4m_14021cb10 {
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
extern int lambda_9dace970_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b10;

int lambda_a3ebd9f7_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b10 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_9dace970_op_call(state->context, reference);
        return 1;
    }
    return lambda_9dace970_op_call(state->context, reference);
}
}   // namespace f4m_14021cb10

// @f4 0x14021cbd0
// <lambda_aad38bcc42d4a94f1e646ae7313a281e>::operator()   workshop.cpp:1062
namespace f4m_14021cbe0 {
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
extern int lambda_251b328c_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b20;

int lambda_aad38bcc_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b20 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_251b328c_op_call(state->context, reference);
        return 1;
    }
    return lambda_251b328c_op_call(state->context, reference);
}
}   // namespace f4m_14021cbe0

// @f4 0x14021cca0
// <lambda_303ce1ae2770af6a95cb4041bd387aa2>::operator()   workshop.cpp:1062
namespace f4m_14021ccb0 {
struct Filter;
struct Collector;
struct KindTag;

// Item visited by the collector: kind tag at 0x08, payload at 0x10.
struct VisitedItem
{
    void* unk00;
    KindTag* kind;        // 0x08
    uint8_t payload[8];   // 0x10
};

extern KindTag* DAT_1458e0b30;

bool ConnectPointNamesMatch(Filter* filter, uint8_t* payload);
uint32_t lambda_711f7a2c_op_call(Collector* collector, VisitedItem** item);

// Callback state: the optional filter and the collector.
struct FilteredCollect
{
    Filter** filter;       // 0x00
    Collector* collector;  // 0x08

    uint32_t lambda_303ce1ae_op_call(VisitedItem** item);
};

// Collects the item when there is no filter, or when the filter accepts an item of the filtered kind; 1 continues.
uint32_t FilteredCollect::lambda_303ce1ae_op_call(VisitedItem** item)
{
    if ((*filter && (*item)->kind == DAT_1458e0b30 && ConnectPointNamesMatch(*filter, (*item)->payload)) || !*filter)
        return lambda_711f7a2c_op_call(collector, item);
    return 1;
}
}   // namespace f4m_14021ccb0

// @f4 0x14021cd70
// <lambda_09da1860b34a8a5904b7d8cb5fcaec16>::operator()   workshop.cpp:1062
namespace f4m_14021cd80 {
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
extern int lambda_7cb17451_op_call(void* context, ObjectReference* reference);
extern const void* DAT_1458e0b40;

int lambda_09da1860_op_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == DAT_1458e0b40 &&
          ConnectPointNamesMatch(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_7cb17451_op_call(state->context, reference);
        return 1;
    }
    return lambda_7cb17451_op_call(state->context, reference);
}
}   // namespace f4m_14021cd80

// @f4 0x14021cdf0
// <lambda_d7600ad0001a222639bcb522922c6e33>::operator()   workshop.cpp:1045
namespace f4m_14021ce00 {
struct Inner_14021ce00 { char pad[0x10]; void* type; };
struct Item_14021ce00 { Inner_14021ce00* inner; };
struct Owner_14021ce00 { char* base; };

extern void* FixedStrings_strWorkshopSnapPointString;
bool IsValidSnapPoint(Item_14021ce00* item);
void BSTArray_Add_3(void* dst, Item_14021ce00* item);

struct Lambda_14021ce00 {
    Owner_14021ce00* owner;
    int lambda_d7600ad0_op_call(Item_14021ce00* item);
};

int Lambda_14021ce00::lambda_d7600ad0_op_call(Item_14021ce00* item)
{
    if (item->inner->type == FixedStrings_strWorkshopSnapPointString) {
        Owner_14021ce00* o = owner;
        if (IsValidSnapPoint(item)) {
            BSTArray_Add_3(o->base + 0x38, item);
        }
    }
    return 1;
}
}   // namespace f4m_14021ce00

// @f4 0x14021ce70
// <lambda_83bbf3b8c383a43e8b7ed65a267f567d>::operator()   workshop.cpp:1062
namespace f4m_14021ce80 {
extern "C" bool ConnectPointNamesMatch(void* a, void* b);
extern "C" bool IsValidSnapPoint(void* a);
extern "C" void BSTArray_Add_3(void* a, void* b);
extern "C" void* DAT_1458e0c10;

struct Cls_14021ce80 {
    void** unk00;
    uint8_t* unk08;
};

extern "C" int lambda_83bbf3b8_op_call(Cls_14021ce80* self, void** arg)
{
    void* rcx = *self->unk00;
    if (rcx != nullptr) {
        void* rdx = *arg;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) == DAT_1458e0c10) {
            if (ConnectPointNamesMatch(rcx, reinterpret_cast<uint8_t*>(rdx) + 0x10)) {
                goto label_41;
            }
        }
    }
    if (*self->unk00 != nullptr) {
        goto label_60;
    }
label_41:
    {
        uint8_t* rbx = self->unk08;
        if (IsValidSnapPoint(arg)) {
            void* rcx2 = *reinterpret_cast<void**>(rbx);
            BSTArray_Add_3(reinterpret_cast<uint8_t*>(rcx2) + 0x38, arg);
        }
    }
label_60:
    return 1;
}
}   // namespace f4m_14021ce80
