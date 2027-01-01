#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6bf70
// `anonymous namespace'::`dynamic atexit destructor for 'sSoundDescriptorFactory''
namespace f4m_142b6bf80 {
// Destroys the global ConcreteFormFactory<BGSSoundDescriptorForm, 132>: clears the factory slot of form type 132 (0x84), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bf80 {
public:
    virtual ~FormFactoryBase_142b6bf80() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundDescriptorForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bf80 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSSoundDescriptorForm (form type 132).
extern ConcreteFormFactory<BGSSoundDescriptorForm, 132> sSoundDescriptorFactory_f;

// Destroys the global factory at shutdown.
void destroy_sSoundDescriptorFactory()
{
    sSoundDescriptorFactory_f.ConcreteFormFactory<BGSSoundDescriptorForm, 132>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bf80
