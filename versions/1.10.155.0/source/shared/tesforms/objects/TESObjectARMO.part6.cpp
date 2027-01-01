#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x140334b00
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::ConcreteObjectFormFactory<TESObjectARMO,29,1,1>   tesform.h:231
namespace f4m_140334b10 {
// The constructor of ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 29 (0x1d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectARMO;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140334b10 {
public:
    IFormFactory_140334b10(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140334b10();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140334b10* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140334b10 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140334b10(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140334b10

// @f4 0x140334ce0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::~ConcreteObjectFormFactory<TESObjectARMO,29,1,1>
namespace f4m_140334cf0 {
// The destructor of ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140334cf0 {
public:
    virtual ~FormFactoryBase_140334cf0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140334cf0 {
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

template void ConcreteFormFactory<TESObjectARMO, 29>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_140334cf0
