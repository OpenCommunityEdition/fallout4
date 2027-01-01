#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <type_traits>
#include <string.h>
#include <stddef.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140076590
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned __int64,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_140076590 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140076590

// @f4 0x140076700
// ConcreteFormFactory<IngredientItem,33>::ConcreteFormFactory<IngredientItem,33>   tesform.h:206
namespace f4m_140076700 {
class IngredientItem;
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

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; registers the named form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(33, this);
}
}   // namespace f4m_140076700

// @f4 0x140076730
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::ConcreteObjectFormFactory<IngredientItem,33,5,1>   tesform.h:231
namespace f4m_140076730 {
class IngredientItem;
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

// src: RTTI for the IngredientItem object factory specialization.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<IngredientItem, 33>(name)
{}
}   // namespace f4m_140076730

// @f4 0x1400768f0
// ConcreteFormFactory<IngredientItem,33>::~ConcreteFormFactory<IngredientItem,33>   tesform.h:207
namespace f4m_1400768f0 {
class IngredientItem;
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

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; unregisters the form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(33);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1400768f0

// @f4 0x140076920
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::~ConcreteObjectFormFactory<IngredientItem,33,5,1>
namespace f4m_140076920 {
class IngredientItem;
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

// src: RTTI for the IngredientItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_140076920

// @f4 0x140076b10
// ConcreteFormFactory<IngredientItem,33>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140076b10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class IngredientItem;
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

ConcreteFormFactory<IngredientItem, 33>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<IngredientItem, 33>* object, unsigned int flags)
{
    object->ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140076b10
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140076b80
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::`scalar deleting destructor'
namespace f4m_140076b80 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c4f488[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfIngredientItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfIngredientItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4f488;
    IFormFactory_UnregisterFormFactory(33);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140076b80

// @f4 0x140076d50
// ConcreteFormFactory<IngredientItem,33>::Create   tesform.h:210
namespace f4m_140076d50 {
class MemoryManager;
class IngredientItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern IngredientItem* IngredientItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)> {
public:
    virtual IngredientItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
IngredientItem* ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x188;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return IngredientItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140076d50

// @f4 0x140076f80
// ConcreteFormFactory<IngredientItem,33>::GetFormID   tesform.h:219
namespace f4m_140076f80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetIngredientItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x21);
}
}   // namespace f4m_140076f80

// @f4 0x140076f90
// ConcreteFormFactory<IngredientItem,33>::GetFormName   tesform.h:215
namespace f4m_140076f90 {
// src: RTTI ?$ConcreteFormFactory@VIngredientItem@@$0CB@, virtual slot 2 of the
// concrete form factory instantiated for IngredientItem; it hands back the form
// it created, held in the pointer at offset 8.
struct ConcreteFormFactoryIngredientItem
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_GetFormName(ConcreteFormFactoryIngredientItem *self)
{
    return self->unk08;
}
}   // namespace f4m_140076f90

// @f4 0x1400770a0
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::GetObjectCategory   tesform.h:235
namespace f4m_1400770a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetIngredientItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1400770a0

// @f4 0x1400770b0
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::GetObjectName   tesform.h:233
namespace f4m_1400770b0 {
struct HolderF
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(HolderF* self)
{
    return self->unk08;
}
}   // namespace f4m_1400770b0

// @f4 0x1400770c0
// ConcreteObjectFormFactory<IngredientItem,33,5,1>::GetObjectType   tesform.h:234
namespace f4m_1400770c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, IngredientItem factory object-type template argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(5);
}
}   // namespace f4m_1400770c0
