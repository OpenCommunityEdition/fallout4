#include "f4_common.h"
#include "Setting.h"

// @f4 0x1405a1580
// ConcreteObjectFormFactory<BGSVoiceType,101,48,5>::ConcreteObjectFormFactory<BGSVoiceType,101,48,5>   tesform.h:231
namespace f4m_1405a1590 {
// The constructor of ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 101 (0x65); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSVoiceType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405a1590 {
public:
    IFormFactory_1405a1590(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405a1590();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1405a1590* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405a1590 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405a1590(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSVoiceType, 101, 48, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1405a1590

// @f4 0x1405a15f0
// ConcreteObjectFormFactory<BGSVoiceType,101,48,5>::~ConcreteObjectFormFactory<BGSVoiceType,101,48,5>
namespace f4m_1405a1600 {
// The destructor of ConcreteFormFactory<BGSVoiceType, 101>: clears the factory slot of form type 101 (0x65), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1405a1600 {
public:
    virtual ~FormFactoryBase_1405a1600() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSVoiceType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1405a1600 {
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

template void ConcreteFormFactory<BGSVoiceType, 101>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1405a1600

// @f4 0x142b6e110
// `anonymous namespace'::`dynamic atexit destructor for 'sVoiceTypeFactory''
namespace f4m_142b6e120 {
// Destroys the global ConcreteFormFactory<BGSVoiceType, 101>: clears the factory slot of form type 101 (0x65), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6e120 {
public:
    virtual ~FormFactoryBase_142b6e120() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSVoiceType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6e120 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSVoiceType (form type 101).
extern ConcreteFormFactory<BGSVoiceType, 101> sVoiceTypeFactory_f;

// Destroys the global factory at shutdown.
void destroy_sVoiceTypeFactory()
{
    sVoiceTypeFactory_f.ConcreteFormFactory<BGSVoiceType, 101>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6e120
