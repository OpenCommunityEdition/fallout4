#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14032d8f0
// TESObjectANIO::InitItemImpl   tesobjectanio.cpp:42
namespace f4m_14032d900 {
// Initializes the animated object's form once: when it is not yet initialized, TESForm_SetInitialized is called with true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }   // src: CommonLibF4 TESForms.h
    void TESForm_SetInitialized(bool value);

    void* sourceFiles;      // 08 (TESFileContainer)
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
};

// src: RTTI (TESObjectANIO; TESForm first)
class TESObjectANIO : public TESForm
{
public:
    void InitItemImpl();   // src: CommonLibF4 TESForms.h (TESForm slot 16; vtable from the f4decomp symbol map)
};

void TESObjectANIO::InitItemImpl()
{
    if (!IsInitialized())
        TESForm_SetInitialized(true);
}
}   // namespace f4m_14032d900

// @f4 0x1429c4e40
// `anonymous namespace'::`dynamic initializer for 'sAnimObjectFactory''   tesobjectanio.cpp:24
namespace f4m_1429c4e50 {
// Static initializer of the TESObjectANIO object factory: constructs it in place (registering it for form type
// 0x56) and registers its exit-time teardown.

class TESObjectANIO;  // src: RTTI
class IFormFactory;

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory* a_factory) throw();

class __declspec(novtable) IFormFactory  // src: RTTI
{
public:
	virtual void* Create();
};

template <class T, int FORM_TYPE>
class __declspec(novtable) ConcreteFormFactory : public IFormFactory  // src: RTTI
{
public:
	ConcreteFormFactory() { IFormFactory_RegisterFormFactory((uint8_t)FORM_TYPE, this); }

	virtual void* Create();
};

template <class T, int FORM_TYPE, int UNK1, int UNK2>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>  // src: RTTI
{
public:
	virtual void* Create();
};

extern ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4> sAnimObjectFactory_f;

void destroy_sAnimObjectFactory();
int atexit_f(void (*a_func)());

void init_sAnimObjectFactory()
{
	new (&sAnimObjectFactory_f) ConcreteObjectFormFactory<TESObjectANIO, 0x56, 0x1C, 4>();
	atexit_f(destroy_sAnimObjectFactory);
}
}   // namespace f4m_1429c4e50
