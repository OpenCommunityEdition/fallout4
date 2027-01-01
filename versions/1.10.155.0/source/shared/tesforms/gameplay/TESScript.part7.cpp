#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x1404e5ad0
// ConcreteObjectFormFactory<Script,22,66,9>::ConcreteObjectFormFactory<Script,22,66,9>   tesform.h:231
namespace f4m_1404e5ae0 {
// The constructor of ConcreteObjectFormFactory<Script, 22, 66, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 22 (0x16); then it sets its own vtable.  src: RTTI (the vtables it stores)

class Script;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404e5ae0 {
public:
    IFormFactory_1404e5ae0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404e5ae0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404e5ae0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404e5ae0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404e5ae0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404e5ae0

// @f4 0x1404e5e50
// ConcreteObjectFormFactory<Script,22,66,9>::~ConcreteObjectFormFactory<Script,22,66,9>
namespace f4m_1404e5e60 {
// The destructor of ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404e5e60 {
public:
    virtual ~FormFactoryBase_1404e5e60() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404e5e60 {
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

template void ConcreteFormFactory<Script, 22>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1404e5e60
