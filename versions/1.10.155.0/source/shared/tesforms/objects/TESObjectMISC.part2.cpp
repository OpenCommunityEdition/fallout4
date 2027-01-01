#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b65570
// `anonymous namespace'::`dynamic atexit destructor for 'sMiscItemFactory''
namespace f4m_142b65580 {
// Destroys the global ConcreteFormFactory<TESObjectMISC, 35>: clears the factory slot of form type 35 (0x23), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65580 {
public:
    virtual ~FormFactoryBase_142b65580() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectMISC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65580 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectMISC (form type 35).
extern ConcreteFormFactory<TESObjectMISC, 35> sMiscItemFactory_f;

// Destroys the global factory at shutdown.
void destroy_sMiscItemFactory()
{
    sMiscItemFactory_f.ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65580
