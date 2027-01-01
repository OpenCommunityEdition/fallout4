#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <float.h>
#include "Setting.h"

// @f4 0x142b6e240
// `anonymous namespace'::`dynamic atexit destructor for 'sEyesFactory''
namespace f4m_142b6e250 {
// Destroys the global ConcreteFormFactory<TESEyes, 16>: clears the factory slot of form type 16 (0x10), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e250 {
public:
    virtual ~FormFactoryBase_142b6e250() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESEyes;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e250 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESEyes (form type 16).
extern ConcreteFormFactory<TESEyes, 16> sEyesFactory_f;

// Destroys the global factory at shutdown.
void destroy_sEyesFactory()
{
    sEyesFactory_f.ConcreteFormFactory<TESEyes, 16>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e250
