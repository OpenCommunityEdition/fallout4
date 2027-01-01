#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140379590
// ConcreteFormFactory<BGSLightingTemplate,112>::ConcreteFormFactory<BGSLightingTemplate,112>   tesform.h:206
namespace f4m_1403795a0 {
class TESForm;
class BGSLightingTemplate;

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
ConcreteFormFactory<BGSLightingTemplate, 112>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(112, this);
}
}   // namespace f4m_1403795a0

// @f4 0x140379690
// ConcreteFormFactory<BGSLightingTemplate,112>::~ConcreteFormFactory<BGSLightingTemplate,112>   tesform.h:207
namespace f4m_1403796a0 {
class TESForm;
class BGSLightingTemplate;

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
ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(112);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403796a0

// @f4 0x1403796f0
// ConcreteFormFactory<BGSLightingTemplate,112>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140379700 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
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

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140379700
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140379760
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140379770 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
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

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140379770
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403798c0
// ConcreteFormFactory<BGSLightingTemplate,112>::GetFormID   tesform.h:219
namespace f4m_1403798d0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLightingTemplateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x70);
}
}   // namespace f4m_1403798d0

// @f4 0x1403798d0
// ConcreteFormFactory<BGSLightingTemplate,112>::GetFormName   tesform.h:215
namespace f4m_1403798e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403798e0

// @f4 0x1403798e0
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::GetObjectCategory   tesform.h:235
namespace f4m_1403798f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLightingTemplateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_1403798f0

// @f4 0x1403798f0
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::GetObjectName   tesform.h:233
namespace f4m_140379900 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140379900

// @f4 0x140379900
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::GetObjectType   tesform.h:234
namespace f4m_140379910 {
class LightingTemplateFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for BGSLightingTemplate.
unsigned int LightingTemplateFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 87;
}
}   // namespace f4m_140379910
