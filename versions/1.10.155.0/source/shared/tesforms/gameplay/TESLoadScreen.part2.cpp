#include "f4_common.h"
#include "Setting.h"

// @f4 0x1404e0240
// ConcreteObjectFormFactory<TESLoadScreen,84,26,4>::ConcreteObjectFormFactory<TESLoadScreen,84,26,4>   tesform.h:231
namespace f4m_1404e0250 {
// The constructor of ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 84 (0x54); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLoadScreen;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404e0250 {
public:
    IFormFactory_1404e0250(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404e0250();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404e0250* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404e0250 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404e0250(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404e0250

// @f4 0x1404e02f0
// ConcreteObjectFormFactory<TESLoadScreen,84,26,4>::~ConcreteObjectFormFactory<TESLoadScreen,84,26,4>
namespace f4m_1404e0300 {
// The destructor of ConcreteFormFactory<TESLoadScreen, 84>: clears the factory slot of form type 84 (0x54), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404e0300 {
public:
    virtual ~FormFactoryBase_1404e0300() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESLoadScreen;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404e0300 {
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

template void ConcreteFormFactory<TESLoadScreen, 84>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1404e0300

// @f4 0x142b6c440
// `anonymous namespace'::`dynamic atexit destructor for 'sLoadScreenFactory''
namespace f4m_142b6c450 {
// Destroys the global ConcreteFormFactory<TESLoadScreen, 84>: clears the factory slot of form type 84 (0x54), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6c450 {
public:
    virtual ~FormFactoryBase_142b6c450() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESLoadScreen;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6c450 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESLoadScreen (form type 84).
extern ConcreteFormFactory<TESLoadScreen, 84> sLoadScreenFactory_f;

// Destroys the global factory at shutdown.
void destroy_sLoadScreenFactory()
{
    sLoadScreenFactory_f.ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6c450
