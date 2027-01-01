#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b640d0
// `anonymous namespace'::`dynamic atexit destructor for 'sKeyFactory''
namespace f4m_142b640e0 {
// Destroys the global ConcreteFormFactory<TESKey, 47>: clears the factory slot of form type 47 (0x2f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b640e0 {
public:
    virtual ~FormFactoryBase_142b640e0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESKey;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b640e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESKey (form type 47).
extern ConcreteFormFactory<TESKey, 47> sKeyFactory_f;

// Destroys the global factory at shutdown.
void destroy_sKeyFactory()
{
    sKeyFactory_f.ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
}
}   // namespace f4m_142b640e0
