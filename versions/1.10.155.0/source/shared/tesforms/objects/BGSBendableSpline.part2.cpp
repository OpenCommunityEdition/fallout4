#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b62960
// `anonymous namespace'::`dynamic atexit destructor for 'sBendableSplineFactory''
namespace f4m_142b62970 {
// Destroys the global ConcreteFormFactory<BGSBendableSpline, 53>: clears the factory slot of form type 53 (0x35), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62970 {
public:
    virtual ~FormFactoryBase_142b62970() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSBendableSpline;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62970 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSBendableSpline (form type 53).
extern ConcreteFormFactory<BGSBendableSpline, 53> sBendableSplineFactory_f;

// Destroys the global factory at shutdown.
void destroy_sBendableSplineFactory()
{
    sBendableSplineFactory_f.ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62970
