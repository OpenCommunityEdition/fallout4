#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <string.h>

// @f4 0x14006a700
// TESForm::InitItemTT<SpellItem,TESForm::DefaultFormIDResolver<SpellItem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_SpellItem_DEFINED")
namespace f4m_14006a700 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_SpellItem_DEFINED
#define F4_FORM_REFERENCE_SpellItem_DEFINED
class SpellItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<SpellItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<SpellItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14006a700
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_SpellItem_DEFINED")

// @f4 0x14006a780
// ConcreteFormFactory<AlchemyItem,48>::ConcreteFormFactory<AlchemyItem,48>   tesform.h:206
namespace f4m_14006a780 {
class AlchemyItem;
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

// src: RTTI for ConcreteFormFactory<AlchemyItem, 48>; registers the named form factory.
template <>
ConcreteFormFactory<AlchemyItem, 48>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(48, this);
}
}   // namespace f4m_14006a780

// @f4 0x14006a7b0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::ConcreteObjectFormFactory<AlchemyItem,48,17,2>   tesform.h:231
namespace f4m_14006a7b0 {
class AlchemyItem;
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

// src: RTTI for the alchemy-item object factory specialization.
template <>
ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<AlchemyItem, 48>(name)
{}
}   // namespace f4m_14006a7b0

// @f4 0x14006a870
// ConcreteFormFactory<AlchemyItem,48>::~ConcreteFormFactory<AlchemyItem,48>   tesform.h:207
namespace f4m_14006a870 {
class AlchemyItem;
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

// src: RTTI for ConcreteFormFactory<AlchemyItem, 48>; unregisters the form factory.
template <>
ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(48);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14006a870

// @f4 0x14006a8a0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::~ConcreteObjectFormFactory<AlchemyItem,48,17,2>
namespace f4m_14006a8a0 {
class AlchemyItem;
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

// src: RTTI for the alchemy-item object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_14006a8a0

// @f4 0x14006a980
// TESForm::DefaultFormIDResolver<SpellItem>::operator()   tesform.h:1147
namespace f4m_14006a980 {
class SpellItem : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and SpellItem; looks up a form and checks the requested type.
SpellItem* LookupSpellItem(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14006a980

// @f4 0x14006aa40
// ConcreteFormFactory<AlchemyItem,48>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14006aa40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class AlchemyItem;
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

ConcreteFormFactory<AlchemyItem, 48>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<AlchemyItem, 48>* object, unsigned int flags)
{
    object->ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14006aa40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006aab0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14006aab0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class AlchemyItem;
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

ConcreteFormFactory<AlchemyItem, 48>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<AlchemyItem, 48>* object, unsigned int flags)
{
    object->ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14006aab0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006abe0
// ConcreteFormFactory<AlchemyItem,48>::Create   tesform.h:210
namespace f4m_14006abe0 {
class MemoryManager;
class AlchemyItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern AlchemyItem* AlchemyItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<AlchemyItem, static_cast<ENUM_FORM_ID>(48)> {
public:
    virtual AlchemyItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
AlchemyItem* ConcreteFormFactory<AlchemyItem, static_cast<ENUM_FORM_ID>(48)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1e0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return AlchemyItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14006abe0

// @f4 0x14006ad80
// ConcreteFormFactory<AlchemyItem,48>::GetFormID   tesform.h:219
namespace f4m_14006ad80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetAlchemyItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x30);
}
}   // namespace f4m_14006ad80

// @f4 0x14006ad90
// ConcreteFormFactory<AlchemyItem,48>::GetFormName   tesform.h:215
namespace f4m_14006ad90 {
struct Object_14006ad90
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_GetFormName(const Object_14006ad90* object)
{
    return object->value;
}
}   // namespace f4m_14006ad90

// @f4 0x14006adf0
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::GetObjectCategory   tesform.h:235
namespace f4m_14006adf0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetAlchemyItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14006adf0

// @f4 0x14006ae00
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::GetObjectName   tesform.h:233
namespace f4m_14006ae00 {
struct Object_14006ae00
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_GetObjectName(const Object_14006ae00* object)
{
    return object->value;
}
}   // namespace f4m_14006ae00

// @f4 0x14006ae20
// ConcreteObjectFormFactory<AlchemyItem,48,17,2>::GetObjectType   tesform.h:234
namespace f4m_14006ae20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetAlchemyItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x11);
}
}   // namespace f4m_14006ae20
