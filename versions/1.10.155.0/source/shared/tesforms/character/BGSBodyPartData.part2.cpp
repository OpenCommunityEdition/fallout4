#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14055f070
// BGSBodyPartData::~BGSBodyPartData   bgsbodypartdata.cpp:60
namespace f4m_14055f080 {
void BGSBodyPartData_ClearParts();
void BSFixedString_dtor(void*);
void TESModel_dtor(void*);
void TESForm_dtor(void*);
extern char DAT_142cb2618[];
extern char DAT_142cb2878[];
extern char DAT_142cb28d8[];
extern char DAT_142c4bf38[];

class StringHolder
{
public:
    void* pData;
    ~StringHolder() { BSFixedString_dtor(this); }
};

class HitReactionData
{
public:
    StringHolder s0;
    StringHolder s1;
    StringHolder s2;
    StringHolder s3;
    StringHolder s4;
};

class __declspec(novtable) FormStub
{
public:
    virtual ~FormStub() { TESForm_dtor(this); }
    unsigned char pad[0x18];
};

class __declspec(novtable) ModelStub
{
public:
    virtual ~ModelStub() { TESModel_dtor(this); }
    unsigned char pad[0x28];
};

class __declspec(novtable) PreloadStub
{
public:
    virtual ~PreloadStub() { ((void**)this)[0] = (void*)&DAT_142c4bf38; }
};

class __declspec(novtable) BGSBodyPartData : public FormStub, public ModelStub, public PreloadStub
{
public:
    virtual ~BGSBodyPartData();
    unsigned char pPartArray[0xD0];
    HitReactionData DefaultHitReactionData;
};

BGSBodyPartData::~BGSBodyPartData()
{
    ((void**)this)[0] = (void*)&DAT_142cb2618;
    ((void**)((unsigned char*)this + 0x20))[0] = (void*)&DAT_142cb2878;
    ((void**)((unsigned char*)this + 0x50))[0] = (void*)&DAT_142cb28d8;
    BGSBodyPartData_ClearParts();
}
}   // namespace f4m_14055f080

// @f4 0x142b6d130
// `anonymous namespace'::`dynamic atexit destructor for 'sBodyPartDataFactory''
namespace f4m_142b6d140 {
// Destroys the global ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d140 {
public:
    virtual ~FormFactoryBase_142b6d140() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSBodyPartData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d140 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSBodyPartData (form type 96).
extern ConcreteFormFactory<BGSBodyPartData, 96> sBodyPartDataFactory_f;

// Destroys the global factory at shutdown.
void destroy_sBodyPartDataFactory()
{
    sBodyPartDataFactory_f.ConcreteFormFactory<BGSBodyPartData, 96>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d140
