#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6d030
// `anonymous namespace'::`dynamic atexit destructor for 'sFactory''
namespace f4m_142b6d040 {
// Destroys the global ConcreteFormFactory<BGSAssociationType, 127>: clears the factory slot of form type 127 (0x7f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d040 {
public:
    virtual ~FormFactoryBase_142b6d040() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAssociationType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d040 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSAssociationType (form type 127).
extern ConcreteFormFactory<BGSAssociationType, 127> sFactory_f;

// Destroys the global factory at shutdown.
void destroy_sFactory()
{
    sFactory_f.ConcreteFormFactory<BGSAssociationType, 127>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d040
