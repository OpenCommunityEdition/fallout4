#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x142b67ff0
// `anonymous namespace'::`dynamic atexit destructor for 'sGodRaysFactory''
namespace f4m_142b68000 {
// Destroys the global ConcreteFormFactory<BGSGodRays, 157>: clears the factory slot of form type 157 (0x9d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b68000 {
public:
    virtual ~FormFactoryBase_142b68000() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSGodRays;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b68000 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSGodRays (form type 157).
extern ConcreteFormFactory<BGSGodRays, 157> sGodRaysFactory_f;

// Destroys the global factory at shutdown.
void destroy_sGodRaysFactory()
{
    sGodRaysFactory_f.ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory();
}
}   // namespace f4m_142b68000
