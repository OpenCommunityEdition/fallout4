#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x14038d3b0
// ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>::ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>   tesform.h:231
namespace f4m_14038d3c0 {
// The constructor of ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 5 (0x5); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLocationRefType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14038d3c0 {
public:
    IFormFactory_14038d3c0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14038d3c0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14038d3c0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14038d3c0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14038d3c0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSLocationRefType, 5, 72, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14038d3c0

// @f4 0x14038d420
// ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>::~ConcreteObjectFormFactory<BGSLocationRefType,5,72,7>
namespace f4m_14038d430 {
// The destructor of ConcreteFormFactory<BGSLocationRefType, 5>: clears the factory slot of form type 5 (0x5), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14038d430 {
public:
    virtual ~FormFactoryBase_14038d430() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSLocationRefType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14038d430 {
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

template void ConcreteFormFactory<BGSLocationRefType, 5>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14038d430

// @f4 0x14038d670
// BGSKeyword::SetFormEditorID   bgskeyword.h:165
namespace f4m_14038d680 {
// Sets the keyword's editor ID from a text: always succeeds.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h; constructor and destructor bound by the f4decomp symbol map
class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();

    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);   // assigns another fixed string

    void* data;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSKeyword); formEditorID after CommonLibF4 TESForms.h
class BGSKeyword : public TESForm
{
public:
    bool BGSKeyword_SetFormEditorID(const char* editorID);   // SetFormEditorID

    BSFixedString formEditorID;   // 020
};

bool BGSKeyword::BGSKeyword_SetFormEditorID(const char* editorID)
{
    formEditorID.BSFixedString_op_assign(BSFixedString(editorID));
    return true;
}
}   // namespace f4m_14038d680
