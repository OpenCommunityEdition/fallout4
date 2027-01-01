#include "f4_common.h"
#include "Setting.h"

// @f4 0x14031b370
// ConcreteObjectFormFactory<TESKey,47,19,1>::ConcreteObjectFormFactory<TESKey,47,19,1>   tesform.h:231
namespace f4m_14031b380 {
// The constructor of ConcreteObjectFormFactory<TESKey, 47, 19, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 47 (0x2f); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESKey;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14031b380 {
public:
    IFormFactory_14031b380(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14031b380();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14031b380* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14031b380 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14031b380(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESKey, 47, 19, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14031b380

// @f4 0x14031b3e0
// ConcreteObjectFormFactory<TESKey,47,19,1>::~ConcreteObjectFormFactory<TESKey,47,19,1>
namespace f4m_14031b3f0 {
// The destructor of ConcreteFormFactory<TESKey, 47>: clears the factory slot of form type 47 (0x2f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14031b3f0 {
public:
    virtual ~FormFactoryBase_14031b3f0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESKey;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14031b3f0 {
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

template void ConcreteFormFactory<TESKey, 47>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14031b3f0

// @f4 0x142b640d0
// `anonymous namespace'::`dynamic atexit destructor for 'sKeyFactory''
namespace f4m_142b640e0 {
// Destroys the global ConcreteFormFactory<TESKey, 47>: clears the factory slot of form type 47 (0x2f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b640e0 {
public:
    virtual ~FormFactoryBase_142b640e0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESKey;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b640e0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESKey (form type 47).
extern ConcreteFormFactory<TESKey, 47> sKeyFactory_f;

// Destroys the global factory at shutdown.
void destroy_sKeyFactory()
{
    sKeyFactory_f.ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
}
}   // namespace f4m_142b640e0
