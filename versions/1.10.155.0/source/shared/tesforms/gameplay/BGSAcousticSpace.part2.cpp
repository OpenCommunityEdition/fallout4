#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x14049efb0
// ConcreteObjectFormFactory<BGSAcousticSpace,19,64,8>::ConcreteObjectFormFactory<BGSAcousticSpace,19,64,8>   tesform.h:231
namespace f4m_14049efc0 {
// The constructor of ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 19 (0x13); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAcousticSpace;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14049efc0 {
public:
    IFormFactory_14049efc0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14049efc0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14049efc0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14049efc0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14049efc0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSAcousticSpace, 19, 64, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14049efc0

// @f4 0x14049f020
// ConcreteObjectFormFactory<BGSAcousticSpace,19,64,8>::~ConcreteObjectFormFactory<BGSAcousticSpace,19,64,8>
namespace f4m_14049f030 {
// The destructor of ConcreteFormFactory<BGSAcousticSpace, 19>: clears the factory slot of form type 19 (0x13), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14049f030 {
public:
    virtual ~FormFactoryBase_14049f030() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAcousticSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14049f030 {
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

template void ConcreteFormFactory<BGSAcousticSpace, 19>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14049f030

// @f4 0x142b6b4a0
// `anonymous namespace'::`dynamic atexit destructor for 'sAcousticSpaceFactory''
namespace f4m_142b6b4b0 {
// Destroys the global ConcreteFormFactory<BGSAcousticSpace, 19>: clears the factory slot of form type 19 (0x13), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6b4b0 {
public:
    virtual ~FormFactoryBase_142b6b4b0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAcousticSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6b4b0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSAcousticSpace (form type 19).
extern ConcreteFormFactory<BGSAcousticSpace, 19> sAcousticSpaceFactory_f;

// Destroys the global factory at shutdown.
void destroy_sAcousticSpaceFactory()
{
    sAcousticSpaceFactory_f.ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6b4b0
