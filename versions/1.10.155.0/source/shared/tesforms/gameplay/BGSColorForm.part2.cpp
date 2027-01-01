#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b6b860
// `anonymous namespace'::`dynamic atexit destructor for 'sColorFormFactory''
namespace f4m_142b6b870 {
// Destroys the global ConcreteFormFactory<BGSColorForm, 137>: clears the factory slot of form type 137 (0x89), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b870 {
public:
    virtual ~FormFactoryBase_142b6b870() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSColorForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b870 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSColorForm (form type 137).
extern ConcreteFormFactory<BGSColorForm, 137> sColorFormFactory_f;

// Destroys the global factory at shutdown.
void destroy_sColorFormFactory()
{
    sColorFormFactory_f.ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b870
