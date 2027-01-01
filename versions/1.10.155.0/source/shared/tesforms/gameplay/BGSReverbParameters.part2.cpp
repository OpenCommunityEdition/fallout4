#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "Setting.h"

// @f4 0x142b6beb0
// `anonymous namespace'::`dynamic atexit destructor for 'sReverbFactory''
namespace f4m_142b6bec0 {
// Destroys the global ConcreteFormFactory<BGSReverbParameters, 138>: clears the factory slot of form type 138 (0x8a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6bec0 {
public:
    virtual ~FormFactoryBase_142b6bec0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSReverbParameters;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6bec0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSReverbParameters (form type 138).
extern ConcreteFormFactory<BGSReverbParameters, 138> DAT_1436efdc8;

// Destroys the global factory at shutdown.
void destroy_sReverbFactory()
{
    DAT_1436efdc8.ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6bec0
