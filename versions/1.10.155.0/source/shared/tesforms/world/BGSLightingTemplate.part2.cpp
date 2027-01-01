#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x142b68160
// `anonymous namespace'::`dynamic atexit destructor for 'sLightingTemplateFactory''
namespace f4m_142b68170 {
// Destroys the global ConcreteFormFactory<BGSLightingTemplate, 112>: clears the factory slot of form type 112 (0x70), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68170 {
public:
    virtual ~FormFactoryBase_142b68170() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSLightingTemplate;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68170 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSLightingTemplate (form type 112).
extern ConcreteFormFactory<BGSLightingTemplate, 112> sLightingTemplateFactory_f;

// Destroys the global factory at shutdown.
void destroy_sLightingTemplateFactory()
{
    sLightingTemplateFactory_f.ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68170
