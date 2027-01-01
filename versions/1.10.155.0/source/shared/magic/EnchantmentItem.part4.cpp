#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140074440
// TESForm::InitItemTT<EnchantmentItem,TESForm::DefaultFormIDResolver<EnchantmentItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")
namespace f4m_140074440 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_EnchantmentItem_DEFINED
#define F4_FORM_REFERENCE_EnchantmentItem_DEFINED
class EnchantmentItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<EnchantmentItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<EnchantmentItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140074440
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")

// @f4 0x1400744c0
// RemoveAllEqual<EnchantmentItem *,ArrayEqualFunctor<EnchantmentItem *,EnchantmentItem *>,BSTArrayHeapAllocator,EnchantmentItem *>   bstarrayalg.h:428
namespace f4m_1400744c0 {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870

class BGSMaterialSwap;

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray_1402d7870 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator_1402d7870
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor_1402d7870
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_f(MaterialSwapArray_1402d7870& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor_1402d7870& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator_1402d7870 it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace f4m_1400744c0

// @f4 0x1400745e0
// ConcreteFormFactory<EnchantmentItem,24>::ConcreteFormFactory<EnchantmentItem,24>   tesform.h:206
namespace f4m_1400745e0 {
class EnchantmentItem;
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

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; registers the named form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(24, this);
}
}   // namespace f4m_1400745e0

// @f4 0x140074610
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::ConcreteObjectFormFactory<EnchantmentItem,24,16,2>   tesform.h:231
namespace f4m_140074610 {
class EnchantmentItem;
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

// src: RTTI for the EnchantmentItem object factory specialization.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EnchantmentItem, 24>(name)
{}
}   // namespace f4m_140074610

// @f4 0x1400746b0
// ConcreteFormFactory<EnchantmentItem,24>::~ConcreteFormFactory<EnchantmentItem,24>   tesform.h:207
namespace f4m_1400746b0 {
class EnchantmentItem;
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

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; unregisters the form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(24);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1400746b0

// @f4 0x1400746e0
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::~ConcreteObjectFormFactory<EnchantmentItem,24,16,2>
namespace f4m_1400746e0 {
class EnchantmentItem;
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

// src: RTTI for the EnchantmentItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_1400746e0

// @f4 0x1400747e0
// TESForm::DefaultFormIDResolver<EnchantmentItem>::operator()   tesform.h:1147
namespace f4m_1400747e0 {
class EnchantmentItem : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and EnchantmentItem; looks up a form and checks the requested type.
EnchantmentItem* LookupEnchantmentItem(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1400747e0

// @f4 0x140074840
// ConcreteFormFactory<EnchantmentItem,24>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140074840 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EnchantmentItem;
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

ConcreteFormFactory<EnchantmentItem, 24>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140074840
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400748b0
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1400748b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EnchantmentItem;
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

ConcreteFormFactory<EnchantmentItem, 24>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400748b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400749b0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400749b0 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(EnchantmentItem* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t EnchantmentItemPtrArray::BSTArray_Add(EnchantmentItem* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(EnchantmentItem*));
    if (index != (uint32_t)-1) {
        new (&static_cast<EnchantmentItem**>(data)[index]) EnchantmentItem*(item);
    }
    return index;
}
}   // namespace f4m_1400749b0

// @f4 0x140074a10
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140074a10 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EnchantmentItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EnchantmentItem*));
}
}   // namespace f4m_140074a10

// @f4 0x140074a50
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140074a50 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EnchantmentItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140074a50

// @f4 0x140074a80
// ConcreteFormFactory<EnchantmentItem,24>::Create   tesform.h:210
namespace f4m_140074a80 {
class MemoryManager;
class EnchantmentItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EnchantmentItem* EnchantmentItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)> {
public:
    virtual EnchantmentItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
EnchantmentItem* ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x100;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return EnchantmentItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140074a80

// @f4 0x140074b50
// ConcreteFormFactory<EnchantmentItem,24>::GetFormID   tesform.h:219
namespace f4m_140074b50 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEnchantmentItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x18);
}
}   // namespace f4m_140074b50

// @f4 0x140074b60
// ConcreteFormFactory<EnchantmentItem,24>::GetFormName   tesform.h:215
namespace f4m_140074b60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *ConcreteFormFactory_GetFormName();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory_GetFormName()
{
    return form;
}
}   // namespace f4m_140074b60

// @f4 0x140074b70
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140074b70 {
struct PointerIterator {
    void** position;
};

// src: reasoned name; counts pointer elements between two iterators.
int64_t DistanceBetweenPointerIterators(const PointerIterator* first, const PointerIterator* last)
{
    return last->position - first->position;
}
}   // namespace f4m_140074b70

// @f4 0x140074b80
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::GetObjectCategory   tesform.h:235
namespace f4m_140074b80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEnchantmentItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_140074b80

// @f4 0x140074b90
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::GetObjectName   tesform.h:233
namespace f4m_140074b90 {
struct HolderE
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(HolderE* self)
{
    return self->unk08;
}
}   // namespace f4m_140074b90

// @f4 0x140074ba0
// ConcreteObjectFormFactory<EnchantmentItem,24,16,2>::GetObjectType   tesform.h:234
namespace f4m_140074ba0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEnchantmentItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x10);
}
}   // namespace f4m_140074ba0

// @f4 0x140074cf0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140074cf0 {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EnchantmentItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(EnchantmentItem*));
}
}   // namespace f4m_140074cf0

// @f4 0x140074e10
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140074e10 {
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
}   // namespace f4m_140074e10

// @f4 0x140074e70
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140074e70 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::Erase(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140074e70
