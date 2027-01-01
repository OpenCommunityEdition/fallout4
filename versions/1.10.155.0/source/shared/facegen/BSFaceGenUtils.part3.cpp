#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <vector>
#include <stddef.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdexcept>

// @f4 0x1406877a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406877b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406877b0

// @f4 0x1406877f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140687800 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140687800

// @f4 0x14068e4a0
// <lambda_c30c00023e244c9f99f68c29ba7a6916>::operator()   aiprocess.h:1380
namespace f4m_14068e4b0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c30c0002_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14068e4b0

// @f4 0x14068e4d0
// <lambda_053b8356b3dcbd1a963c7e5636de22bc>::operator()   aiprocess.h:1395
namespace f4m_14068e4e0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_053b8356_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14068e4e0

// @f4 0x1406908d0
// <lambda_a8dc1c3c8d08c8f020feaa69277f457d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406908e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a8dc1c3c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406908e0

// @f4 0x140690950
// <lambda_855723b0ac0c505c33124875870b0440>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140690960 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_855723b0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140690960

// @f4 0x1406909d0
// <lambda_2d29e79c27768908e49199d8164a48cd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406909e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d29e79c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406909e0

// @f4 0x140690a90
// <lambda_d4a4b0ac75977fca2655570bed6f2cd7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140690aa0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_d4a4b0ac_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140690aa0

// @f4 0x140690ae0
// <lambda_d4a4b0ac75977fca2655570bed6f2cd7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140690af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d4a4b0ac(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140690af0

// @f4 0x140690ba0
// <lambda_e0b6b66a240feeb7bb97097ed27b43a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140690bb0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e0b6b66a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140690bb0

// @f4 0x140690bc0
// <lambda_e0b6b66a240feeb7bb97097ed27b43a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140690bd0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e0b6b66a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140690bd0

// @f4 0x140690c10
// <lambda_b6591a86db1bed3616cda846f3980606>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140690c20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_b6591a86_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140690c20

// @f4 0x140690c60
// <lambda_b6591a86db1bed3616cda846f3980606>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140690c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b6591a86(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140690c70

// @f4 0x140690d20
// <lambda_996bc5862ead9190d8f4d4ecc7272329>::operator()   aiprocess.h:1441
namespace f4m_140690d30 {
class TESForm;
class FormEntryArray;

struct FormEntry140690d30 {
    TESForm* form;
};

struct FormTypeCollector140690d30 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140690d30* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140690d30(FormTypeCollector140690d30* collector, const FormEntry140690d30& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140690d30

// @f4 0x140690d60
// <lambda_083d9e915465a3339ecc35aafd12237e>::operator()   aiprocess.h:1453
namespace f4m_140690d70 {
void BSTArray_Add_2(void* apArg1);

int lambda_083d9e91_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140690d70

// @f4 0x140690da0
// <lambda_6c626738c0145c566bbe22089f9e296a>::operator()   aiprocess.h:1441
namespace f4m_140690db0 {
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

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_6c626738_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140690db0

// @f4 0x140691180
// AllocateSufficient<BGSHeadPart *,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_140691190 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BGSHeadPartPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace f4m_140691190

// @f4 0x140692300
// BSVisit::TraverseScenegraphGeometries<`anonymous namespace'::CacheBoneNamesFunctor>   bsnodevisitation.h:165
namespace f4m_140692310 {
struct Node_140692310;
struct Leaf_140692310;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140692310 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140692310* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140692310* AsLeaf();
};

struct Node_140692310 {
    uint8_t unk00[0x128];
    Object_140692310** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int CacheBoneNamesFunctor_op_call(void* visitor, Leaf_140692310* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_6(Object_140692310* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140692310* leaf = object->AsLeaf()) {
            result = CacheBoneNamesFunctor_op_call(visitor, leaf);
        } else if (Node_140692310* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140692310* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_6(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140692310

// @f4 0x1406926e0
// BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::DoUpdateBodyTint>   bsnodevisitation.h:130
namespace f4m_1406926f0 {
struct Node_1406926f0;
struct Leaf_1406926f0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1406926f0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1406926f0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1406926f0* AsLeaf();
};

struct Node_1406926f0 {
    uint8_t unk00[0x128];
    Object_1406926f0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_DoUpdateBodyTint_op_call(void* visitor, Leaf_1406926f0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1406926f0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1406926f0* leaf = object->AsLeaf()) {
            result = BSFaceGenUtils_DoUpdateBodyTint_op_call(visitor, leaf);
        } else if (Node_1406926f0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1406926f0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1406926f0

// @f4 0x1406927a0
// BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::UpdateFaceCustomizationTexturesFunctor>   bsnodevisitation.h:130
namespace f4m_1406927b0 {
struct Node_1406927b0;
struct Leaf_1406927b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1406927b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1406927b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1406927b0* AsLeaf();
};

struct Node_1406927b0 {
    uint8_t unk00[0x128];
    Object_1406927b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_op_call(void* visitor, Leaf_1406927b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_3(Object_1406927b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1406927b0* leaf = object->AsLeaf()) {
            result = BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_op_call(visitor, leaf);
        } else if (Node_1406927b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1406927b0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_3(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1406927b0

// @f4 0x140692860
// BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::UpdateHairColorFunctor>   bsnodevisitation.h:130
namespace f4m_140692870 {
struct Node_140692870;
struct Leaf_140692870;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140692870 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140692870* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140692870* AsLeaf();
};

struct Node_140692870 {
    uint8_t unk00[0x128];
    Object_140692870** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenUtils_UpdateHairColorFunctor_op_call(void* visitor, Leaf_140692870* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_4(Object_140692870* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140692870* leaf = object->AsLeaf()) {
            result = BSFaceGenUtils_UpdateHairColorFunctor_op_call(visitor, leaf);
        } else if (Node_140692870* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140692870* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140692870

// @f4 0x140692aa0
// std::_Allocate<float>   xmemory0:22
namespace f4m_140692ab0 {
// std_Allocate: allocates room for a_count 4-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140692ab0 {
    uint32_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140692ab0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140692ab0* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140692ab0) < a_count ||
               (block = HeapAllocate_140692ab0(a_count * sizeof(Item_140692ab0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140692ab0*>(block);
}
}   // namespace f4m_140692ab0

// @f4 0x140692cf0
// BSTArray<BSFaceGenUtils::`anonymous namespace'::BoneData,BSTArrayHeapAllocator>::BSTArray<BSFaceGenUtils::`anonymous namespace'::BoneData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140692d00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140692d00

// @f4 0x140693000
// BSTArray<BSFaceGenUtils::`anonymous namespace'::BoneData,BSTArrayHeapAllocator>::~BSTArray<BSFaceGenUtils::`anonymous namespace'::BoneData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140693010 {
struct BSFaceGenUtils_Anonymous_namespace_BoneData;  // BSFaceGenUtils::`anonymous_namespace'::BoneData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFaceGenUtils::`anonymous_namespace'::BoneData, BSTArrayHeapAllocator>
struct BSFaceGenUtils_Anonymous_namespace_BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFaceGenUtils_Anonymous_namespace_BoneDataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140693010

// @f4 0x140693110
// FR2MatrixVTC<float>::operator==   matrixvt.hpp:232
namespace f4m_140693120 {
uint64_t memcmp_f(uint64_t, uint64_t, uint64_t, uint32_t);

bool FR2MatrixVTC_op_equals(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
        if (!(value4 != value3)) {
            if (!(value1 == 0)) {
                if (!(value3 == 0)) {
                    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t callResult1 = memcmp_f(value6, value5, ((static_cast<uint64_t>(value3) * static_cast<uint64_t>(value1)) << 2), value1);
                    return static_cast<uint32_t>(callResult1) == 0;
                }
                return static_cast<bool>(1);
            }
            return static_cast<bool>(1);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_140693120

// @f4 0x1406932a0
// FR2MatrixVTC<float>::operator*   matrixvt.hpp:353
namespace f4m_1406932b0 {
// addr: 0x1406932b0
// src: reasoned from the matrix scale by scalar shape, PC_PDB_2019 0x1406932b0

class FloatVector_1406932b0
{
public:
    FloatVector_1406932b0() : first(0), last(0), end(0) {}
    void std_vector_resize(unsigned __int64 n);

    float* first;
    float* last;
    float* end;
};

class FR2MatrixVTC_1406932b0
{
public:
    FR2MatrixVTC_1406932b0(unsigned int r, unsigned int c) : nrows(r), ncols(c)
    {
        data.std_vector_resize(r * c);
    }

    FR2MatrixVTC_1406932b0 FR2MatrixVTC_op_times(float d) const;

    FloatVector_1406932b0 data;
    unsigned int nrows;
    unsigned int ncols;
};

FR2MatrixVTC_1406932b0 FR2MatrixVTC_1406932b0::FR2MatrixVTC_op_times(float d) const
{
    FR2MatrixVTC_1406932b0 ret(nrows, ncols);
    float* dst = ret.data.first;
    for (const float* src = data.first; src != data.last; ++src, ++dst)
        *dst = *src * d;
    return ret;
}
}   // namespace f4m_1406932b0

// @f4 0x140693d00
// BSTArray<BSFaceGenUtils::`anonymous namespace'::BoneData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140693d10 {
struct BSFaceGenUtils_Anonymous_namespace_BoneData;  // BSFaceGenUtils::`anonymous_namespace'::BoneData

// BSTArray<BSFaceGenUtils::`anonymous_namespace'::BoneData, BSTArrayHeapAllocator>
struct BSFaceGenUtils_Anonymous_namespace_BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFaceGenUtils_Anonymous_namespace_BoneDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140693d10

// @f4 0x140693e10
// NiExtraDataContainer::GetAt   niextradata.h:140
namespace f4m_140693e20 {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock_140693e20
{
    ScopedReadLock_140693e20(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock_140693e20()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct LookupTable_140693e20
{
    void** entries;
};

struct OwnerWithTable_140693e20
{
    char pad00[0x18];
    void* lock;
};

void* NiExtraDataContainer_GetAt(OwnerWithTable_140693e20* owner, uint32_t index)
{
    LookupTable_140693e20* table = (LookupTable_140693e20*)owner;
    ScopedReadLock_140693e20 guard(&owner->lock);

    return table->entries[index];
}
}   // namespace f4m_140693e20

// @f4 0x140693e80
// NiObjectNET::GetExtraDataAt   niobjectnet.inl:42
namespace f4m_140693e90 {
// src: modding community -- BSSpinLock acquire/release helpers
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

struct Container {
    void** entries;
    uint64_t unk08;
    uint64_t unk10;
    BSSpinLock lock;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Container* container;
};

// Holds the container's spin lock for as long as the guard lives; the lock is
// released again when the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~SpinLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

// Looks up an entry in the container's pointer table by index, under its lock.
void* NiObjectNET_GetExtraDataAt(Holder* self, uint16_t index) {
    Container* c = self->container;
    void* result = 0;
    if (c) {
        SpinLockGuard guard(&c->lock);
        result = c->entries[index];
    }
    return result;
}
}   // namespace f4m_140693e90

// @f4 0x140693ee0
// NiObjectNET::GetExtraDataSize   niobjectnet.inl:37
namespace f4m_140693ef0 {
uint64_t BSReadWriteLock_LockForRead(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

uint32_t NiObjectNET_GetExtraDataSize(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t result;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value61 == 0)) {
        BSReadWriteLock_LockForRead(value61 + 0x18, arg2, arg3, arg4);
        const uint32_t value321 = *reinterpret_cast<const uint32_t*>(value61 + 0x10);
        if (!(value61 + 0x18 == 0)) {
            BSReadWriteLock_UnlockRead(value61 + 0x18);
        }
        result = static_cast<uint32_t>(static_cast<uint16_t>(value321));
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140693ef0

// @f4 0x140693fb0
// NiExtraDataContainer::GetSize   niextradata.h:126
namespace f4m_140693fc0 {
struct BSReadWriteLock {
    uint32_t owningThread;
    uint32_t lockCount;

    void BSReadWriteLock_LockForRead();  // lock for read
    void BSReadWriteLock_UnlockRead();  // unlock read
};

struct BSReadLocker {
    BSReadWriteLock* lock;

    BSReadLocker(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSReadLocker()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct LockedCounter {
    void* vtable;
    void* unk08;
    uint32_t count;
    uint32_t unk14;
    BSReadWriteLock lock;

    uint32_t NiExtraDataContainer_GetSize();
};

// Reads the count while holding the read lock.
uint32_t LockedCounter::NiExtraDataContainer_GetSize()
{
    BSReadLocker locker(&lock);
    return count;
}
}   // namespace f4m_140693fc0

// @f4 0x140694040
// BSFaceGenMorphData::IsExactKindOf   bsfacegenmorphdata.h:59
namespace f4m_140694050 {
struct TypeInfo; struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool BSFaceGenMorphData_IsExactKindOf(const TypeInfo* type); };
bool Object::BSFaceGenMorphData_IsExactKindOf(const TypeInfo* type) { return GetType()==type; }
}   // namespace f4m_140694050

// @f4 0x140694060
// BSFaceGenMorphData::IsExactKindOf   bsfacegenmorphdata.h:59
namespace f4m_140694070 {
struct TypeInfo;
struct Object { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* getType() const; };
// Compares the exact runtime type, rejecting null objects.
bool BSFaceGenMorphData_IsExactKindOf_2(const TypeInfo* type,const Object* object) { if(!object) return false; return object->getType()==type; }
}   // namespace f4m_140694070

// @f4 0x140694090
// TESNPC::IsHeadPartInArray   tesnpc.h:525
namespace f4m_1406940a0 {
struct List {
    char pad[0x2d0]; void** items; char pad2[0x10]; unsigned char count;
    bool TESNPC_QUsingAlternateHeadPartList();
    void** TESNPC_GetAlternateHeadPartList();
    unsigned int TESNPC_GetAlternateHeadPartListSize();
    bool TESNPC_IsHeadPartInArray(void* item);
};
bool List::TESNPC_IsHeadPartInArray(void* item) {
    void** it = items;
    unsigned int n = count;
    if (TESNPC_QUsingAlternateHeadPartList()) {
        it = TESNPC_GetAlternateHeadPartList();
        n = TESNPC_GetAlternateHeadPartListSize();
    }
    bool found = false;
    for (unsigned int i = 0; i < n && !found; ++i, ++it) found = *it == item;
    return found;
}
}   // namespace f4m_1406940a0

// @f4 0x1406942f0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140694300 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140694300

// @f4 0x140694550
// BSTArray<BSFaceGenUtils::`anonymous namespace'::BoneData,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140694560 {
// Swaps the 16-byte elements a_first and a_second of the array through a temporary buffer.

void BSTArrayInternal_SwapElements(void* a_first, void* a_second, void* a_buffer, uint32_t a_size);

struct Element16
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct Array140694560
{
	void BSTArray_Swap(uint32_t a_first, uint32_t a_second);

	Element16* data;  // 00
};

void Array140694560::BSTArray_Swap(uint32_t a_first, uint32_t a_second)
{
	Element16 buffer;
	BSTArrayInternal_SwapElements(&data[a_first], &data[a_second], &buffer, sizeof(Element16));
}
}   // namespace f4m_140694560

// @f4 0x140694590
// BSTArrayInternal::SwapItems<BSFaceGenUtils::`anonymous namespace'::BoneData,16>::Swap   bstarray.inl:1231
namespace f4m_1406945a0 {
struct Object_1406945a0;

void BSTArrayInternal_SwapElements(Object_1406945a0* object, void* argument, void* buffer, uint32_t bufferSize);

// Calls the worker with a 16-byte scratch buffer.
void BSTArrayInternal_SwapItems_Swap(Object_1406945a0* object, void* argument)
{
    uint8_t buffer[0x10];
    BSTArrayInternal_SwapElements(object, argument, buffer, sizeof(buffer));
}
}   // namespace f4m_1406945a0

// @f4 0x1406948b0
// std::_Wrap_alloc<std::allocator<float> >::allocate   xmemory0:875
namespace f4m_1406948c0 {
// std_Wrap_alloc_allocate: allocates room for a_count 4-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1406948c0 {
    uint32_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1406948c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1406948c0 {
    Item_1406948c0* std_Wrap_alloc_allocate(size_t a_count);
};

Item_1406948c0* Allocator_1406948c0::std_Wrap_alloc_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1406948c0) < a_count ||
               (block = HeapAllocate_1406948c0(a_count * sizeof(Item_1406948c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1406948c0*>(block);
}
}   // namespace f4m_1406948c0

// @f4 0x140694920
// std::allocator<float>::allocate   xmemory0:590
namespace f4m_140694930 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates storage for the given number of 4-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_allocate(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x3fffffffffffffff) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = MemoryManager_Allocate(&DAT_1438cc980, count * 4, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_140694930

// @f4 0x140694ae0
// FR2MatrixVTC<float>::lengthSqr   matrixvt.hpp:942
namespace f4m_140694af0 {
// Dense row-major float matrix.
struct Matrix
{
    float* data;       // 0x00
    uint8_t pad08[0x10];
    uint32_t rows;     // 0x18
    uint32_t columns;  // 0x1c

    float Get(size_t row, size_t column) const { return data[row * columns + column]; }

    float FR2MatrixVTC_lengthSqr() const;
};

// Sum of the squares of all elements (the squared Frobenius norm).
float Matrix::FR2MatrixVTC_lengthSqr() const
{
    float sum = 0.0f;
    for (uint32_t row = 0; row < rows; ++row)
    {
        for (uint32_t column = 0; column < columns; ++column)
        {
            float value = Get(row, column);
            sum += value * value;
        }
    }
    return sum;
}
}   // namespace f4m_140694af0

// @f4 0x140694c30
// std::vector<float,std::allocator<float> >::push_back   vector:836
namespace f4m_140694c40 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector140694c40 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_push_back(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_Reserve(UIntVector140694c40* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector140694c40::std_vector_push_back(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_140694c40

// @f4 0x142a54310
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a54320 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a54320

// @f4 0x142a54330
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a54340 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a54340

// @f4 0x142a54350
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a54360 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a54360

// @f4 0x142a543c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a543d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a543d0

// @f4 0x142a54610
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a54620 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a54620

// @f4 0x142a54630
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a54640 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a54640

// @f4 0x142a54650
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a54660 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a54660

// @f4 0x142a54670
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a54680 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a54680

// @f4 0x142a54690
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a546a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a012c4;
extern float DAT_145a012c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a012c4 = fBS2HkScaleSC_f;
	DAT_145a012c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a546a0

// @f4 0x142a546c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a546d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a012b4;
extern float DAT_145a012b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a012b4 = fHk2BSScaleSC;
	DAT_145a012b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a546d0

// @f4 0x142bb7550
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb7560 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bb7560
