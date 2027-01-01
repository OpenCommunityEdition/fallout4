#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1402d1f90
// BGSDefaultObject::InitItemImpl   bgsdefaultobject.cpp:117
namespace f4m_1402d1fa0 {
class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    bool IsInitialized() const { return ((flags >> 3) & 1) != 0; }

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
    uint8_t unk1b[5];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

class FormReference : public TESForm {
public:
    void BGSDefaultObject_InitItemImpl();

    union {
        TESForm* target;
        uint32_t targetID;
    };
    uint8_t targetType;
};

// Resolves the loaded target ID to a form of the expected type.
void FormReference::BGSDefaultObject_InitItemImpl() {
    if (!target) {
        return;
    }
    if (IsInitialized()) {
        return;
    }
    uint32_t id = targetID;
    if (id) {
        AddCompileIndex(id, GetFile(-1));
        target = TESForm_GetFormByNumericID(id);
        if (!target) {
            target = 0;
            return;
        }
    }
    if (!target || target->formType != targetType) {
        target = 0;
    }
}
}   // namespace f4m_1402d1fa0

// @f4 0x1402d2010
// BGSDefaultObject::ClearDataComponent   bgsdefaultobject.cpp:132
namespace f4m_1402d2020 {
struct Obj {
    char m_pad_0x0[0x20];
    void* m_value;
};

void BGSDefaultObject_ClearDataComponent(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1402d2020

// @f4 0x1402d2020
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::ConstructItems<BGSDefaultObject * const &>   bstarray.inl:1352
namespace f4m_1402d2030 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1402d2030

// @f4 0x1402d2050
// Find<BGSDefaultObject *,ArrayEqualFunctor<BGSDefaultObject *,BGSDefaultObject *>,BSTArrayHeapAllocator,BGSDefaultObject *>   bstarrayalg.h:197
namespace f4m_1402d2060 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSDefaultObject*, BGSDefaultObject*>: tells whether two items are the same.
struct BGSDefaultObjectEqualFunctor {
    bool operator()(const BGSDefaultObject* a, const BGSDefaultObject* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BGSDefaultObjectPtrArray& array, BGSDefaultObject*& key, uint32_t start, BGSDefaultObjectEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSDefaultObject**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402d2060

// @f4 0x1402d20a0
// RemoveFirstEqual<BGSDefaultObject *,ArrayEqualFunctor<BGSDefaultObject *,BGSDefaultObject *>,BSTArrayHeapAllocator,BGSDefaultObject *>   bstarrayalg.h:409
namespace f4m_1402d20b0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1402d20b0

// @f4 0x1402d2140
// RemoveFirstEqual<BGSDefaultObject *,BSTArrayHeapAllocator,BGSDefaultObject *>   bstarrayalg.h:417
namespace f4m_1402d2150 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1402d2150

// @f4 0x1402d21e0
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402d21f0 {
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
}   // namespace f4m_1402d21f0

// @f4 0x1402d2200
// `anonymous namespace'::DefaultObjectFormFactory::DefaultObjectFormFactory   bgsdefaultobject.cpp:31
namespace f4m_1402d2210 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c6d038[];

uint64_t DefaultObjectFormFactory_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d038);
    IFormFactory_RegisterFormFactory(0x6f, arg1);
    return arg1;
}
}   // namespace f4m_1402d2210

// @f4 0x1402d2230
// `anonymous namespace'::DefaultObjectFormFactory::~DefaultObjectFormFactory   bgsdefaultobject.cpp:32
namespace f4m_1402d2240 {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char DAT_142c6d038[];

uint64_t DefaultObjectFormFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6d038);
    IFormFactory_UnregisterFormFactory(0x6f);
    return IFormFactory_dtor(arg1);
}
}   // namespace f4m_1402d2240

// @f4 0x1402d2280
// BGSDefaultObject::`scalar deleting destructor'
namespace f4m_1402d2290 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSDefaultObject_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSDefaultObject_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSDefaultObject_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402d2290

// @f4 0x1402d22e0
// `anonymous namespace'::DefaultObjectFormFactory::`scalar deleting destructor'
namespace f4m_1402d22f0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c6d038[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI DefaultObjectFormFactory; REASONED destroys the object and conditionally releases its storage.
void* DeleteDefaultObjectFormFactory(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c6d038;
    IFormFactory_UnregisterFormFactory(111);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402d22f0

// @f4 0x1402d2350
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402d2360 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BGSDefaultObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSDefaultObjectPtrArray::BSTArray_Add(BGSDefaultObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSDefaultObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSDefaultObject**>(data)[index]) BGSDefaultObject*(item);
    }
    return index;
}
}   // namespace f4m_1402d2360

// @f4 0x1402d23b0
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402d23c0 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDefaultObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDefaultObject*));
}
}   // namespace f4m_1402d23c0

// @f4 0x1402d23f0
// `anonymous namespace'::DefaultObjectFormFactory::Create   bgsdefaultobject.cpp:34
namespace f4m_1402d2400 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BGSDefaultObject_ctor(void*, const char*, int, const char*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void DefaultObjectFormFactory_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 56, 0, 0);
    if (result != 0) {
        BGSDefaultObject_ctor(result, DAT_142c4bb83, 0, DAT_142c4bb83);
    }
}
}   // namespace f4m_1402d2400

// @f4 0x1402d2450
// BGSDefaultObject::GetFormEditorID   bgsdefaultobject.h:84
namespace f4m_1402d2460 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void* BSFixedString_QString(void*);

void BGSDefaultObject_GetFormEditorID(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m30);
}
}   // namespace f4m_1402d2460

// @f4 0x1402d2460
// `anonymous namespace'::DefaultObjectFormFactory::GetFormID   bgsdefaultobject.cpp:36
namespace f4m_1402d2470 {
enum class ENUM_FORM_ID : int32_t { kDFOB = 0x6F };
namespace {
class DefaultObjectFormFactory;
}

// src: RTTI and the modding community form factory interface.
ENUM_FORM_ID GetFormID(const DefaultObjectFormFactory*)
{
    return ENUM_FORM_ID::kDFOB;
}
}   // namespace f4m_1402d2470

// @f4 0x1402d2470
// `anonymous namespace'::DefaultObjectFormFactory::GetFormName   bgsdefaultobject.cpp:35
namespace f4m_1402d2480 {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 2 and the returned literal.
const char* GetDefaultObjectFactoryFormName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace f4m_1402d2480

// @f4 0x1402d2480
// `anonymous namespace'::DefaultObjectFormFactory::GetObjectCategory   bgsdefaultobject.cpp:40
namespace f4m_1402d2490 {
// Returns the constant 4.
int DefaultObjectFormFactory_GetObjectCategory()
{
    return 4;
}
}   // namespace f4m_1402d2490

// @f4 0x1402d2490
// `anonymous namespace'::DefaultObjectFormFactory::GetObjectName   bgsdefaultobject.cpp:38
namespace f4m_1402d24a0 {
class IFormFactory;

// src: DefaultObjectFormFactory RTTI, IFormFactory slot 4 and the returned literal.
const char* GetDefaultObjectFactoryObjectName(const IFormFactory*)
{
    return "DefaultObject";
}
}   // namespace f4m_1402d24a0

// @f4 0x1402d24a0
// `anonymous namespace'::DefaultObjectFormFactory::GetObjectType   bgsdefaultobject.cpp:39
namespace f4m_1402d24b0 {
// Returns the fixed state value 107.
int DefaultObjectFormFactory_GetObjectType()
{
    return 107;
}
}   // namespace f4m_1402d24b0

// @f4 0x1402d24b0
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1402d24c0 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSDefaultObjectPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSDefaultObject*));
}
}   // namespace f4m_1402d24c0

// @f4 0x1402d24e0
// BSTArray<BGSDefaultObject *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1402d24f0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1402d24f0

// @f4 0x1402d2540
// BGSDefaultObject::SetFormEditorID   bgsdefaultobject.h:81
namespace f4m_1402d2550 {
extern "C" void* BSFixedString_ctor(void* string, const char* str);
extern "C" void  BSFixedString_op_assign(void* a, void* b);
extern "C" void  BSFixedString_dtor(void* string);
bool BGSDefaultObject_SetFormEditorID(void* self, const char* str)
{
    uint8_t buffer[8];
    void* temp = BSFixedString_ctor(buffer, str);
    BSFixedString_op_assign((char*)self + 0x30, temp);
    BSFixedString_dtor(buffer);
    return true;
}
}   // namespace f4m_1402d2550

// @f4 0x1429c0c70
// `anonymous namespace'::`dynamic initializer for 'DOFactory''   bgsdefaultobject.cpp:42
namespace f4m_1429c0c80 {
extern unsigned char DAT_1436e0d18[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_DOFactory();

void init_DOFactory()
{
    IFormFactory_RegisterFormFactory(0x6f, DAT_1436e0d18);
    atexit_f(destroy_DOFactory);
}
}   // namespace f4m_1429c0c80

// @f4 0x142b62570
// `anonymous namespace'::`dynamic atexit destructor for 'DOFactory''
namespace f4m_142b62580 {
extern unsigned char DAT_142c6d038[];
extern void* DAT_1436e0d18;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void destroy_DOFactory()
{
    DAT_1436e0d18 = DAT_142c6d038;
    IFormFactory_UnregisterFormFactory(0x6f);
    IFormFactory_dtor(&DAT_1436e0d18);
}
}   // namespace f4m_142b62580
