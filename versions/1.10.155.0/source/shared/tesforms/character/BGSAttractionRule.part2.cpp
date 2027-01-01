#include "f4_common.h"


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
