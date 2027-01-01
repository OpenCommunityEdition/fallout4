#include "f4_common.h"
#include <string.h>
#include "Setting.h"

// @f4 0x142b64190
// `anonymous namespace'::`dynamic atexit destructor for 'sLeveledCharacterFactory''
namespace f4m_142b641a0 {
// Destroys the global ConcreteFormFactory<TESLevCharacter, 46>: clears the factory slot of form type 46 (0x2e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b641a0 {
public:
    virtual ~FormFactoryBase_142b641a0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESLevCharacter;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b641a0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESLevCharacter (form type 46).
extern ConcreteFormFactory<TESLevCharacter, 46> sLeveledCharacterFactory_f;

// Destroys the global factory at shutdown.
void destroy_sLeveledCharacterFactory()
{
    sLeveledCharacterFactory_f.ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
}
}   // namespace f4m_142b641a0
