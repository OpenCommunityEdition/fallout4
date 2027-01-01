#include "f4_common.h"
#include "Setting.h"

// @f4 0x14035bbb0
// ConcreteObjectFormFactory<TESSoulGem,54,97,9>::ConcreteObjectFormFactory<TESSoulGem,54,97,9>   tesform.h:231
namespace f4m_14035bbc0 {
// The constructor of ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 54 (0x36); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESSoulGem;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14035bbc0 {
public:
    IFormFactory_14035bbc0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14035bbc0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14035bbc0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14035bbc0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14035bbc0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14035bbc0

// @f4 0x14035bc20
// ConcreteObjectFormFactory<TESSoulGem,54,97,9>::~ConcreteObjectFormFactory<TESSoulGem,54,97,9>
namespace f4m_14035bc30 {
// The destructor of ConcreteFormFactory<TESSoulGem, 54>: clears the factory slot of form type 54 (0x36), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14035bc30 {
public:
    virtual ~FormFactoryBase_14035bc30() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESSoulGem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14035bc30 {
public:
    void ConcreteObjectFormFactory_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESSoulGem, 54>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14035bc30

// @f4 0x142b67dc0
// `anonymous namespace'::`dynamic atexit destructor for 'sSoulGemFactory''
namespace f4m_142b67dd0 {
// Destroys the global ConcreteFormFactory<TESSoulGem, 54>: clears the factory slot of form type 54 (0x36), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b67dd0 {
public:
    virtual ~FormFactoryBase_142b67dd0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESSoulGem;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b67dd0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESSoulGem (form type 54).
extern ConcreteFormFactory<TESSoulGem, 54> sSoulGemFactory_f;

// Destroys the global factory at shutdown.
void destroy_sSoulGemFactory()
{
    sSoulGemFactory_f.ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory();
}
}   // namespace f4m_142b67dd0
