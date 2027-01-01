#include "f4_common.h"
#include "Setting.h"

// @f4 0x1404a8ae0
// ConcreteObjectFormFactory<BGSColorForm,137,101,4>::ConcreteObjectFormFactory<BGSColorForm,137,101,4>   tesform.h:231
namespace f4m_1404a8af0 {
// The constructor of ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 137 (0x89); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSColorForm;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404a8af0 {
public:
    IFormFactory_1404a8af0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404a8af0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404a8af0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404a8af0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404a8af0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404a8af0

// @f4 0x1404a8b50
// ConcreteObjectFormFactory<BGSColorForm,137,101,4>::~ConcreteObjectFormFactory<BGSColorForm,137,101,4>
namespace f4m_1404a8b60 {
// The destructor of ConcreteFormFactory<BGSColorForm, 137>: clears the factory slot of form type 137 (0x89), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404a8b60 {
public:
    virtual ~FormFactoryBase_1404a8b60() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSColorForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404a8b60 {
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

template void ConcreteFormFactory<BGSColorForm, 137>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1404a8b60

// @f4 0x142b6b860
// `anonymous namespace'::`dynamic atexit destructor for 'sColorFormFactory''
namespace f4m_142b6b870 {
// Destroys the global ConcreteFormFactory<BGSColorForm, 137>: clears the factory slot of form type 137 (0x89), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b870 {
public:
    virtual ~FormFactoryBase_142b6b870() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSColorForm;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b870 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSColorForm (form type 137).
extern ConcreteFormFactory<BGSColorForm, 137> sColorFormFactory_f;

// Destroys the global factory at shutdown.
void destroy_sColorFormFactory()
{
    sColorFormFactory_f.ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b870
