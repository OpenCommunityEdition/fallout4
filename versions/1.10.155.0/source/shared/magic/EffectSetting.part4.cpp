#include "f4_common.h"
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <stdlib.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x140071270
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140071270 {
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
}   // namespace f4m_140071270

// @f4 0x140071290
// ConcreteFormFactory<EffectSetting,21>::ConcreteFormFactory<EffectSetting,21>   tesform.h:206
namespace f4m_140071290 {
// ConcreteFormFactory<EffectSetting, 21> constructor: 42 bytes
// (src: RTTI). The stored pointer lands at offset 8 through the
// base, this class's vtable is installed next, and the body hands
// the form type and the object to IFormFactory_RegisterFormFactory. Neither type is in
// the shared headers yet, so only what this function needs is
// declared here.

class EffectSetting;

template <typename T, int N>
struct ConcreteFormFactory;

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);

struct FactoryStoredPointer
{
    void* stored;

    FactoryStoredPointer(void* value)
        : stored(value)
    {
    }
};

template <>
struct ConcreteFormFactory<EffectSetting, 21> : FactoryStoredPointer
{
    virtual ~ConcreteFormFactory();

    ConcreteFormFactory(void* value);
};

ConcreteFormFactory<EffectSetting, 21>::ConcreteFormFactory(void* value)
    : FactoryStoredPointer(value)
{
    IFormFactory_RegisterFormFactory(21, this);
}
}   // namespace f4m_140071290

// @f4 0x1400712c0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::ConcreteObjectFormFactory<EffectSetting,21,67,2>   tesform.h:231
namespace f4m_1400712c0 {
class EffectSetting;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EffectSetting object factory specialization.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EffectSetting, 21>(name)
{}
}   // namespace f4m_1400712c0

// @f4 0x140071480
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::~BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140071480 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectSetting_SoundPairArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140071480

// @f4 0x1400714c0
// ConcreteFormFactory<EffectSetting,21>::~ConcreteFormFactory<EffectSetting,21>   tesform.h:207
namespace f4m_1400714c0 {
class EffectSetting;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EffectSetting, 21>; unregisters the form factory.
template <>
ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(21);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1400714c0

// @f4 0x1400714f0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::~ConcreteObjectFormFactory<EffectSetting,21,67,2>
namespace f4m_1400714f0 {
class EffectSetting;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EffectSetting object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_1400714f0

// @f4 0x140071700
// ConcreteFormFactory<EffectSetting,21>::`scalar deleting destructor'
namespace f4m_140071700 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for EffectSetting (form type 0x15).
struct EffectSettingFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c4e698; // ConcreteFormFactory<EffectSetting, 21> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(EffectSettingFormFactory* factory);

// src: RTTI ConcreteFormFactory<EffectSetting,21> (scalar deleting destructor)
EffectSettingFormFactory* EffectSettingFormFactory_DeletingDestructor(EffectSettingFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c4e698;
    IFormFactory_UnregisterFormFactory(0x15);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140071700

// @f4 0x140071770
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140071770 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EffectSetting;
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

ConcreteFormFactory<EffectSetting, 21>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<EffectSetting, 21>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140071770
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140071850
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140071850 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140071850

// @f4 0x140071960
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140071960 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectSetting_SoundPairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace f4m_140071960

// @f4 0x1400719a0
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400719a0 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectSetting_SoundPairArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400719a0

// @f4 0x1400719d0
// ConcreteFormFactory<EffectSetting,21>::Create   tesform.h:210
namespace f4m_1400719d0 {
class MemoryManager;
class EffectSetting;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EffectSetting* EffectSetting_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)> {
public:
    virtual EffectSetting* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
EffectSetting* ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1b0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return EffectSetting_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1400719d0

// @f4 0x140071a40
// ConcreteFormFactory<EffectSetting,21>::GetFormID   tesform.h:219
namespace f4m_140071a40 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEffectSettingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x15);
}
}   // namespace f4m_140071a40

// @f4 0x140071a50
// ConcreteFormFactory<EffectSetting,21>::GetFormName   tesform.h:215
namespace f4m_140071a50 {
// Virtual slot 2 of the factory: hands back the pointer held at offset 8.
struct Holder
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_GetFormName(Holder *self)
{
    return self->unk08;
}
}   // namespace f4m_140071a50

// @f4 0x140071ab0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::GetObjectCategory   tesform.h:235
namespace f4m_140071ab0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEffectSettingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_140071ab0

// @f4 0x140071ac0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::GetObjectName   tesform.h:233
namespace f4m_140071ac0 {
struct HolderD
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(HolderD* self)
{
    return self->unk08;
}
}   // namespace f4m_140071ac0

// @f4 0x140071ae0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::GetObjectType   tesform.h:234
namespace f4m_140071ae0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEffectSettingFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x43);
}
}   // namespace f4m_140071ae0

// @f4 0x140071c80
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140071c80 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectSetting_SoundPairArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace f4m_140071c80

// @f4 0x140071e80
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140071e80 {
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140071e80
