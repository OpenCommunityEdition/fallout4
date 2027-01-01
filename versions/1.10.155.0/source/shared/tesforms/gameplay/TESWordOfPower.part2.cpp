#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x142b6cfd0
// `anonymous namespace'::`dynamic atexit destructor for 'sWordOfPowerFactory''
namespace f4m_142b6cfe0 {
// Destroys the global ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6cfe0 {
public:
    virtual ~FormFactoryBase_142b6cfe0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6cfe0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESWordOfPower (form type 122).
extern ConcreteFormFactory<TESWordOfPower, 122> sWordOfPowerFactory_f;

// Destroys the global factory at shutdown.
void destroy_sWordOfPowerFactory()
{
    sWordOfPowerFactory_f.ConcreteFormFactory<TESWordOfPower, 122>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6cfe0
