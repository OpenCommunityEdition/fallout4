#include "f4_common.h"


// @f4 0x1402a28e0
// ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>::ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>   tesform.h:231
namespace f4m_1402a28f0 {
// The constructor of ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 151 (0x97); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAttractionRule;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402a28f0 {
public:
    IFormFactory_1402a28f0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402a28f0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1402a28f0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402a28f0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402a28f0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSAttractionRule, 151, 120, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402a28f0

// @f4 0x1402a2970
// ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>::~ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>
namespace f4m_1402a2980 {
// The destructor of ConcreteFormFactory<BGSAttractionRule, 151>: clears the factory slot of form type 151 (0x97), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402a2980 {
public:
    virtual ~FormFactoryBase_1402a2980() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAttractionRule;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402a2980 {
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

template void ConcreteFormFactory<BGSAttractionRule, 151>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1402a2980

// @f4 0x1402a2be0
// BGSAttractionRule::SetFormEditorID   bgsattractionrule.h:68
namespace f4m_1402a2bf0 {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
};

void BSFixedString_op_assign(void*, const BSFixedString&);

unsigned char BGSAttractionRule_SetFormEditorID(Object* apThis, const char* apArg1)
{
	BSFixedString_op_assign(&apThis->k30, BSFixedString(apArg1));
	return 1;
}
}   // namespace f4m_1402a2bf0

// @f4 0x142b61e50
// `anonymous namespace'::`dynamic atexit destructor for 'sAttractionRuleFactory''
namespace f4m_142b61e60 {
// Destroys the global ConcreteFormFactory<BGSAttractionRule, 151>: clears the factory slot of form type 151 (0x97), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b61e60 {
public:
    virtual ~FormFactoryBase_142b61e60() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAttractionRule;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b61e60 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSAttractionRule (form type 151).
extern ConcreteFormFactory<BGSAttractionRule, 151> sAttractionRuleFactory_f;

// Destroys the global factory at shutdown.
void destroy_sAttractionRuleFactory()
{
    sAttractionRuleFactory_f.ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
}
}   // namespace f4m_142b61e60
