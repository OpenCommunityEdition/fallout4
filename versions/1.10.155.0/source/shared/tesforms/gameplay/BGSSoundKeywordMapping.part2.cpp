#include "f4_common.h"
#include "BSTArray.h"
#include "TESFileContainer.h"
#include "Setting.h"

// @f4 0x142b62690
// `anonymous namespace'::`dynamic atexit destructor for 'sSoundKeywordMappingFactory''
namespace f4m_142b626a0 {
// Destroys the global ConcreteFormFactory<BGSSoundKeywordMapping, 148>: clears the factory slot of form type 148 (0x94), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b626a0 {
public:
    virtual ~FormFactoryBase_142b626a0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundKeywordMapping;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b626a0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSSoundKeywordMapping (form type 148).
extern ConcreteFormFactory<BGSSoundKeywordMapping, 148> sSoundKeywordMappingFactory_f;

// Destroys the global factory at shutdown.
void destroy_sSoundKeywordMappingFactory()
{
    sSoundKeywordMappingFactory_f.ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
}
}   // namespace f4m_142b626a0
