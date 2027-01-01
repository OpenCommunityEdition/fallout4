#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14031f3b0
// ConcreteFormFactory<TESLevSpell,85>::ConcreteFormFactory<TESLevSpell,85>   tesform.h:206
namespace f4m_14031f3c0 {
class TESForm;
class TESLevSpell;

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
ConcreteFormFactory<TESLevSpell, 85>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(85, this);
}
}   // namespace f4m_14031f3c0

// @f4 0x14031f4c0
// ConcreteFormFactory<TESLevSpell,85>::~ConcreteFormFactory<TESLevSpell,85>   tesform.h:207
namespace f4m_14031f4d0 {
class TESForm;
class TESLevSpell;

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
ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(85);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14031f4d0

// @f4 0x14031f590
// ConcreteFormFactory<TESLevSpell,85>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031f5a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevSpell;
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

ConcreteFormFactory<TESLevSpell, 85>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031f5a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f600
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031f610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevSpell;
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

ConcreteFormFactory<TESLevSpell, 85>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031f610
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f830
// ConcreteFormFactory<TESLevSpell,85>::GetFormID   tesform.h:219
namespace f4m_14031f840 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevSpellFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x55);
}
}   // namespace f4m_14031f840

// @f4 0x14031f840
// ConcreteFormFactory<TESLevSpell,85>::GetFormName   tesform.h:215
namespace f4m_14031f850 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f850

// @f4 0x14031f870
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::GetObjectCategory   tesform.h:235
namespace f4m_14031f880 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevSpellFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14031f880

// @f4 0x14031f880
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::GetObjectName   tesform.h:233
namespace f4m_14031f890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f890

// @f4 0x14031f890
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::GetObjectType   tesform.h:234
namespace f4m_14031f8a0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevSpellFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1b);
}
}   // namespace f4m_14031f8a0
