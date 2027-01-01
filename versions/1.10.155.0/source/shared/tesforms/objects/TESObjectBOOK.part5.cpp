#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <atomic>
#include "BSFixedString.h"
#include <stddef.h>
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1403376a0
// Find<BSTEventSink<BooksRead::Event> *,ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *,BSTEventSink<BooksRead::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:197
namespace f4m_1403376b0 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BooksRead::Event>*, BSTEventSink<BooksRead::Event>*>: tells whether two items are the same.
struct BSTEventSinkBooksRead_EventEqualFunctor {
    bool operator()(const BSTEventSinkBooksRead_Event* a, const BSTEventSinkBooksRead_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key, uint32_t start, BSTEventSinkBooksRead_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403376b0

// @f4 0x1403376f0
// Find<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:220
namespace f4m_140337700 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140337700

// @f4 0x1403378a0
// TESFile::GetChunkFormID<BGSMessage>   tesfile.h:600
namespace f4m_1403378b0 {
extern "C" bool TESFile_GetChunkData(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1403378b0

// @f4 0x140337990
// IsInArray<BSTEventSink<BooksRead::Event> *,ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *,BSTEventSink<BooksRead::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:305
namespace f4m_1403379a0 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BooksRead::Event>*, BSTEventSink<BooksRead::Event>*>: tells whether two items are the same.
struct BSTEventSinkBooksRead_EventEqualFunctor {
    bool operator()(const BSTEventSinkBooksRead_Event* a, const BSTEventSinkBooksRead_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key, BSTEventSinkBooksRead_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403379a0

// @f4 0x1403379f0
// IsInArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:310
namespace f4m_140337a00 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140337a00

// @f4 0x140337a50
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140337a60 {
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
}   // namespace f4m_140337a60

// @f4 0x140337a90
// BSTEventSource<BooksRead::Event>::BSTEventSource<BooksRead::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140337aa0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140337aa0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140337b00
// ConcreteFormFactory<TESObjectBOOK,30>::ConcreteFormFactory<TESObjectBOOK,30>   tesform.h:206
namespace f4m_140337b10 {
class TESForm;
class TESObjectBOOK;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectBOOK, 30>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(30, this);
}
}   // namespace f4m_140337b10

// @f4 0x140337b80
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140337b90 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBooksRead_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140337b90

// @f4 0x140337c80
// ConcreteFormFactory<TESObjectBOOK,30>::~ConcreteFormFactory<TESObjectBOOK,30>   tesform.h:207
namespace f4m_140337c90 {
class TESForm;
class TESObjectBOOK;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectBOOK, 30>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(30);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140337c90

// @f4 0x140337e20
// ConcreteFormFactory<TESObjectBOOK,30>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140337e30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectBOOK;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectBOOK, 30>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectBOOK, 30>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectBOOK, 30>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140337e30
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140337e90
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::`scalar deleting destructor'
namespace f4m_140337ea0 {
// ConcreteObjectFormFactory_scalar_deleting_destructor: ConcreteObjectFormFactory<TESObjectBOOK, 0x1e, 1, 0>, virtual function slot 0
// (the deleting destructor). Unwinds to ConcreteFormFactory, which unregisters the factory for
// form type 0x1e and runs the factory base teardown, then returns the object to its pool when
// bit 0 of a_flags asks for it.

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

void IFormFactory_UnregisterFormFactory(unsigned char a_formType);
void IFormFactory_dtor(void* a_factory);

class TESObjectBOOK;

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FORM_TYPE);
        IFormFactory_dtor(this);
    }
};

template <class T, int FORM_TYPE, int OBJECT_TYPE, int UNK>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>
{
public:
    virtual ~ConcreteObjectFormFactory() {}

    ConcreteObjectFormFactory* ConcreteObjectFormFactory_scalar_deleting_destructor(unsigned int a_flags);
};

template <class T, int FORM_TYPE, int OBJECT_TYPE, int UNK>
ConcreteObjectFormFactory<T, FORM_TYPE, OBJECT_TYPE, UNK>*
ConcreteObjectFormFactory<T, FORM_TYPE, OBJECT_TYPE, UNK>::ConcreteObjectFormFactory_scalar_deleting_destructor(unsigned int a_flags)
{
    this->ConcreteObjectFormFactory::~ConcreteObjectFormFactory();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}

template ConcreteObjectFormFactory<TESObjectBOOK, 0x1e, 1, 0>*
ConcreteObjectFormFactory<TESObjectBOOK, 0x1e, 1, 0>::ConcreteObjectFormFactory_scalar_deleting_destructor(unsigned int a_flags);
}   // namespace f4m_140337ea0

// @f4 0x140337f60
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140337f70 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkBooksRead_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBooksRead_EventPtrArray::BSTArray_Add(BSTEventSinkBooksRead_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBooksRead_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBooksRead_Event**>(data)[index]) BSTEventSinkBooksRead_Event*(item);
    }
    return index;
}
}   // namespace f4m_140337f70

// @f4 0x140337fc0
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140337fd0 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBooksRead_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBooksRead_Event*));
}
}   // namespace f4m_140337fd0

// @f4 0x140338010
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140338020 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140338020

// @f4 0x140338040
// ConcreteFormFactory<TESObjectBOOK,30>::Create   tesform.h:210
namespace f4m_140338050 {
class MemoryManager;
class TESObjectBOOK;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectBOOK* TESObjectBOOK_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectBOOK, static_cast<ENUM_FORM_ID>(30)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectBOOK* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectBOOK* ConcreteFormFactory<TESObjectBOOK, static_cast<ENUM_FORM_ID>(30)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1a8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectBOOK_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140338050

// @f4 0x140338090
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403380a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1403380a0

// @f4 0x1403380a0
// TESObjectBOOK::GetAddsPerk   tesobjectbook.h:252
namespace f4m_1403380b0 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetAddsPerk() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::TESObjectBOOK_GetAddsPerk() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_1403380b0

// @f4 0x1403380b0
// TESObjectBOOK::GetAdvancesActorValue   tesobjectbook.h:240
namespace f4m_1403380c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt170By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[368]) & 0x1;
}
}   // namespace f4m_1403380c0

// @f4 0x1403380c0
// TESObjectBOOK::GetCantTake   tesobjectbook.h:233
namespace f4m_1403380d0 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetCantTake() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::TESObjectBOOK_GetCantTake() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_1403380d0

// @f4 0x1403380d0
// ConcreteFormFactory<TESObjectBOOK,30>::GetFormID   tesform.h:219
namespace f4m_1403380e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectBOOK factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectBOOKFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1e);
}
}   // namespace f4m_1403380e0

// @f4 0x1403380e0
// ConcreteFormFactory<TESObjectBOOK,30>::GetFormName   tesform.h:215
namespace f4m_1403380f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403380f0

// @f4 0x1403380f0
// TESObjectBOOK::GetHasBeenRead   tesobjectbook.h:257
namespace f4m_140338100 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetHasBeenRead() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::TESObjectBOOK_GetHasBeenRead() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_140338100

// @f4 0x140338100
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::GetObjectCategory   tesform.h:235
namespace f4m_140338110 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectBOOK factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectBOOKFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140338110

// @f4 0x140338110
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::GetObjectName   tesform.h:233
namespace f4m_140338120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140338120

// @f4 0x140338120
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::GetObjectType   tesform.h:234
namespace f4m_140338130 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectBOOK factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(2);
}
}   // namespace f4m_140338130

// @f4 0x140338130
// TESObjectBOOK::GetTeachesSpell   tesobjectbook.h:247
namespace f4m_140338140 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetTeachesSpell() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::TESObjectBOOK_GetTeachesSpell() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_140338140

// @f4 0x140338230
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140338240 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBooksRead_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBooksRead_Event*));
}
}   // namespace f4m_140338240

// @f4 0x140338260
// BSTEventSource<BooksRead::Event>::Notify   bstevent.h:207
namespace f4m_140338270 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140338270Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140338270Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140338270;
class Unknown140338270;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140338270 {
public:
    virtual ~UnknownSink140338270();
    virtual int ProcessEvent(const UnknownEvent140338270* event, Unknown140338270* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140338270 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140338270*> sinks;
    BSTArray<UnknownSink140338270*> pendingRegisters;
    BSTArray<UnknownSink140338270*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140338270* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140338270::BSTEventSource_Notify(const UnknownEvent140338270* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140338270

// @f4 0x140338560
// BSTEventSource<BooksRead::Event>::RegisterSink   bstevent.h:131
namespace f4m_140338570 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140338570

// @f4 0x140338710
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140338720 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBooksRead_EventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBooksRead_Event*));
    size -= count;
}
}   // namespace f4m_140338720

// @f4 0x1403389a0
// BSTEventSource<BooksRead::Event>::UnregisterSink   bstevent.h:166
namespace f4m_1403389b0 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1403389b0
