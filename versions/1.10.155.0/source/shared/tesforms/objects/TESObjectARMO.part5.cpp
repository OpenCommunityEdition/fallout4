#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <type_traits>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140333e40
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::CopyTo<BGSMaterialSwap *,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140333e50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140333e50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140333e50Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140333e50Iterator {
public:
    explicit Unknown140333e50Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140333e50Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140333e50Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140333e50Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140333e50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140333e50Item* T;

    Unknown140333e50Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140333e50Iterator<const T>(first);
    }
    Unknown140333e50Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140333e50Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140333e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140333e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo(const Unknown140333e50Array* source, Unknown140333e50Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140333e50

// @f4 0x140333fd0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::CopyTo<EnchantmentItem *,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140333fe0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140333fe0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140333fe0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140333fe0Iterator {
public:
    explicit Unknown140333fe0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140333fe0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140333fe0Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140333fe0Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140333fe0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140333fe0Item* T;

    Unknown140333fe0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140333fe0Iterator<const T>(first);
    }
    Unknown140333fe0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140333fe0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140333fe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140333fe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize_2(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_2(const Unknown140333fe0Array* source, Unknown140333fe0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize_2(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140333fe0

// @f4 0x140334960
// TESForm::InitItemTT<TESObjectARMO,TESForm::DefaultFormIDResolver<TESObjectARMO> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")
namespace f4m_140334970 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectARMO_DEFINED
#define F4_FORM_REFERENCE_TESObjectARMO_DEFINED
class TESObjectARMO : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESObjectARMO>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectARMO*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140334970
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")

// @f4 0x1403349f0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140334a00 {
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
}   // namespace f4m_140334a00

// @f4 0x140334a10
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140334a20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140334a20

// @f4 0x140334a30
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140334a40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140334a40

// @f4 0x140334ad0
// ConcreteFormFactory<TESObjectARMO,29>::ConcreteFormFactory<TESObjectARMO,29>   tesform.h:206
namespace f4m_140334ae0 {
class TESForm;
class TESObjectARMO;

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
ConcreteFormFactory<TESObjectARMO, 29>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(29, this);
}
}   // namespace f4m_140334ae0

// @f4 0x140334bc0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::~BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140334bd0 {
struct BGSMaterialSwap;  // BGSMaterialSwap
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMaterialSwapPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140334bd0

// @f4 0x140334c00
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::~BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140334c10 {
struct EnchantmentItem;  // EnchantmentItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EnchantmentItemPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140334c10

// @f4 0x140334c40
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::~BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140334c50 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectARMO_ArmorAddonArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140334c50

// @f4 0x140334cb0
// ConcreteFormFactory<TESObjectARMO,29>::~ConcreteFormFactory<TESObjectARMO,29>   tesform.h:207
namespace f4m_140334cc0 {
class TESForm;
class TESObjectARMO;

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
ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(29);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140334cc0

// @f4 0x140334db0
// TESForm::DefaultFormIDResolver<TESObjectARMO>::operator()   tesform.h:1147
namespace f4m_140334dc0 {
// src: RTTI
class TESObjectARMO : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectARMO.
TESObjectARMO* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140334dc0

// @f4 0x140335050
// ConcreteFormFactory<TESObjectARMO,29>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140335060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMO;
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

ConcreteFormFactory<TESObjectARMO, 29>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectARMO, 29>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140335060
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403350c0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::`scalar deleting destructor'
namespace f4m_1403350d0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c7c1e8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectARMO; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectARMO(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7c1e8;
    IFormFactory_UnregisterFormFactory(29);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403350d0

// @f4 0x140335230
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140335240 {
// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::Add(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace f4m_140335240

// @f4 0x140335290
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403352a0 {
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
}   // namespace f4m_1403352a0

// @f4 0x140335300
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140335310 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectARMO_ArmorAddonArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
}
}   // namespace f4m_140335310

// @f4 0x140335440
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140335450 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectARMO_ArmorAddonArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140335450

// @f4 0x140335490
// ConcreteFormFactory<TESObjectARMO,29>::Create   tesform.h:210
namespace f4m_1403354a0 {
class MemoryManager;
class TESObjectARMO;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMO* TESObjectARMO_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMO* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMO* ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2e0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectARMO_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403354a0

// @f4 0x140335560
// TESObjectARMO::GetBaseInstanceData   tesobjectarmo.h:193
namespace f4m_140335570 {
struct Obj { char m_pad[1]; };
Obj* TESObjectARMO_GetBaseInstanceData(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace f4m_140335570

// @f4 0x1403355b0
// ConcreteFormFactory<TESObjectARMO,29>::GetFormID   tesform.h:219
namespace f4m_1403355c0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1d);
}
}   // namespace f4m_1403355c0

// @f4 0x1403355c0
// ConcreteFormFactory<TESObjectARMO,29>::GetFormName   tesform.h:215
namespace f4m_1403355d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403355d0

// @f4 0x1403355d0
// TESObjectARMO::GetModelArray   tesobjectarmo.h:262
namespace f4m_1403355e0 {
// src: RTTI (TESObjectARMO); its armor-addon array (TESObjectARMO_ArmorAddonArray) sits at +0x2a8
class TESObjectARMO
{
public:
    // src: reasoned name (returns the armor-addon array member).
    BSTArrayBase* GetArmorAddons();

    char unknown[0x2a8];
    BSTArrayBase armorAddons;  // 2a8
};

BSTArrayBase* TESObjectARMO::GetArmorAddons()
{
    return &armorAddons;
}
}   // namespace f4m_1403355e0

// @f4 0x1403355e0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::GetObjectCategory   tesform.h:235
namespace f4m_1403355f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1403355f0

// @f4 0x1403355f0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::GetObjectName   tesform.h:233
namespace f4m_140335600 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140335600

// @f4 0x140335600
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::GetObjectType   tesform.h:234
namespace f4m_140335610 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectARMOFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1);
}
}   // namespace f4m_140335610

// @f4 0x1403357d0
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1403357e0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1403357e0

// @f4 0x140335910
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140335920 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectARMO_ArmorAddonArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
    size -= count;
}
}   // namespace f4m_140335920

// @f4 0x1403359b0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403359c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1403359c0

// @f4 0x1403359f0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140335a00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140335a00

// @f4 0x140335a40
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140335a50 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140335a50 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_140335a50* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140335a50

// @f4 0x140335ad0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140335ae0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140335ae0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_2(PointerArray_140335ae0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140335ae0

// @f4 0x1429c51b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c51c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c51c0

// @f4 0x1429c51d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c51e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c51e0
