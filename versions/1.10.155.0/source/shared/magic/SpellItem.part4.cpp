#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14007e4d0
// ConcreteFormFactory<SpellItem,25>::ConcreteFormFactory<SpellItem,25>   tesform.h:206
namespace f4m_14007e4d0 {
class SpellItem;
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

// src: RTTI for ConcreteFormFactory<SpellItem, 25>; registers the named form factory.
template <>
ConcreteFormFactory<SpellItem, 25>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(25, this);
}
}   // namespace f4m_14007e4d0

// @f4 0x14007e500
// ConcreteObjectFormFactory<SpellItem,25,15,2>::ConcreteObjectFormFactory<SpellItem,25,15,2>   tesform.h:231
namespace f4m_14007e500 {
class SpellItem;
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

// src: RTTI for the SpellItem object factory specialization.
template <>
ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<SpellItem, 25>(name)
{}
}   // namespace f4m_14007e500

// @f4 0x14007e570
// ConcreteFormFactory<SpellItem,25>::~ConcreteFormFactory<SpellItem,25>   tesform.h:207
namespace f4m_14007e570 {
class SpellItem;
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

// src: RTTI for ConcreteFormFactory<SpellItem, 25>; unregisters the form factory.
template <>
ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(25);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14007e570

// @f4 0x14007e5a0
// ConcreteObjectFormFactory<SpellItem,25,15,2>::~ConcreteObjectFormFactory<SpellItem,25,15,2>
namespace f4m_14007e5a0 {
class SpellItem;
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

// src: RTTI for the SpellItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_14007e5a0

// @f4 0x14007e660
// ConcreteFormFactory<SpellItem,25>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14007e660 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class SpellItem;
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

ConcreteFormFactory<SpellItem, 25>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<SpellItem, 25>* object, unsigned int flags)
{
    object->ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007e660
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007e6d0
// ConcreteObjectFormFactory<SpellItem,25,15,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14007e6d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class SpellItem;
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

ConcreteFormFactory<SpellItem, 25>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<SpellItem, 25>* object, unsigned int flags)
{
    object->ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007e6d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007e7a0
// ConcreteFormFactory<SpellItem,25>::Create   tesform.h:210
namespace f4m_14007e7a0 {
class MemoryManager;
class SpellItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern SpellItem* SpellItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<SpellItem, static_cast<ENUM_FORM_ID>(25)> {
public:
    virtual SpellItem* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
SpellItem* ConcreteFormFactory<SpellItem, static_cast<ENUM_FORM_ID>(25)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x130;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return SpellItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14007e7a0

// @f4 0x14007e800
// ConcreteFormFactory<SpellItem,25>::GetFormID   tesform.h:219
namespace f4m_14007e800 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: SpellItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetSpellItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x19);
}
}   // namespace f4m_14007e800

// @f4 0x14007e810
// ConcreteFormFactory<SpellItem,25>::GetFormName   tesform.h:215
namespace f4m_14007e810 {
struct ValueBox {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* ConcreteFormFactory_GetFormName(ValueBox* self)
{
    return self->value;
}
}   // namespace f4m_14007e810

// @f4 0x14007e820
// ConcreteObjectFormFactory<SpellItem,25,15,2>::GetObjectCategory   tesform.h:235
namespace f4m_14007e820 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: SpellItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetSpellItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14007e820

// @f4 0x14007e830
// ConcreteObjectFormFactory<SpellItem,25,15,2>::GetObjectName   tesform.h:233
namespace f4m_14007e830 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14007e830

// @f4 0x14007e840
// ConcreteObjectFormFactory<SpellItem,25,15,2>::GetObjectType   tesform.h:234
namespace f4m_14007e840 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: SpellItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetSpellItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xf);
}
}   // namespace f4m_14007e840
