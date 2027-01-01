#include "f4_common.h"
#include "Setting.h"

// @f4 0x14033a8d0
// ConcreteObjectFormFactory<TESObjectCONT,31,3,3>::ConcreteObjectFormFactory<TESObjectCONT,31,3,3>   tesform.h:231
namespace f4m_14033a8e0 {
// The constructor of ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 31 (0x1f); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectCONT;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14033a8e0 {
public:
    IFormFactory_14033a8e0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14033a8e0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14033a8e0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14033a8e0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14033a8e0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectCONT, 31, 3, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14033a8e0

// @f4 0x14033a940
// ConcreteObjectFormFactory<TESObjectCONT,31,3,3>::~ConcreteObjectFormFactory<TESObjectCONT,31,3,3>
namespace f4m_14033a950 {
// The destructor of ConcreteFormFactory<TESObjectCONT, 31>: clears the factory slot of form type 31 (0x1f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14033a950 {
public:
    virtual ~FormFactoryBase_14033a950() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectCONT;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14033a950 {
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

template void ConcreteFormFactory<TESObjectCONT, 31>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14033a950

// @f4 0x142b65110
// `anonymous namespace'::`dynamic atexit destructor for 'sContainerFactory''
namespace f4m_142b65120 {
// Destroys the global ConcreteFormFactory<TESObjectCONT, 31>: clears the factory slot of form type 31 (0x1f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b65120 {
public:
    virtual ~FormFactoryBase_142b65120() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectCONT;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b65120 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectCONT (form type 31).
extern ConcreteFormFactory<TESObjectCONT, 31> sContainerFactory_f;

// Destroys the global factory at shutdown.
void destroy_sContainerFactory()
{
    sContainerFactory_f.ConcreteFormFactory<TESObjectCONT, 31>::~ConcreteFormFactory();
}
}   // namespace f4m_142b65120
