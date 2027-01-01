#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b626c0
// `anonymous namespace'::`dynamic atexit destructor for 'sSoundTagSetFactory''
namespace f4m_142b626d0 {
// Destroys the global ConcreteFormFactory<BGSSoundTagSet, 153>: clears the factory slot of form type 153 (0x99), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b626d0 {
public:
    virtual ~FormFactoryBase_142b626d0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundTagSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b626d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSSoundTagSet (form type 153).
extern ConcreteFormFactory<BGSSoundTagSet, 153> sSoundTagSetFactory_f;

// Destroys the global factory at shutdown.
void destroy_sSoundTagSetFactory()
{
    sSoundTagSetFactory_f.ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
}
}   // namespace f4m_142b626d0
