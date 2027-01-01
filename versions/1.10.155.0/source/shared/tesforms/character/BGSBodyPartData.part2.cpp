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

// @f4 0x14055fe60
// ConcreteObjectFormFactory<BGSBodyPartData,96,40,0>::ConcreteObjectFormFactory<BGSBodyPartData,96,40,0>   tesform.h:231
namespace f4m_14055fe70 {
// The constructor of ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 96 (0x60); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSBodyPartData;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14055fe70 {
public:
    IFormFactory_14055fe70(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14055fe70();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14055fe70* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14055fe70 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14055fe70(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14055fe70

// @f4 0x14055fed0
// ConcreteObjectFormFactory<BGSBodyPartData,96,40,0>::~ConcreteObjectFormFactory<BGSBodyPartData,96,40,0>
namespace f4m_14055fee0 {
// The destructor of ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055fee0 {
public:
    virtual ~FormFactoryBase_14055fee0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSBodyPartData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055fee0 {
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

template void ConcreteFormFactory<BGSBodyPartData, 96>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14055fee0

// @f4 0x14055ff70
// ConcreteFormFactory<BGSBodyPartData,96>::`scalar deleting destructor'
namespace f4m_14055ff80 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSBodyPartData, 96>: clears the factory slot of form type 96 (0x60), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055ff80 {
public:
    virtual ~FormFactoryBase_14055ff80() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSBodyPartData;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055ff80 {
public:
    virtual ~ConcreteFormFactory();
    void* DeletingDestructor(uint32_t a_flags);
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

// Vtable slot 0 (the scalar deleting destructor): destroys the factory and, when bit 0 of the flags is set,
// returns its memory to the heap.
template <class T, uint32_t FORM_TYPE>
void* ConcreteFormFactory<T, FORM_TYPE>::DeletingDestructor(uint32_t a_flags)
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}

template void* ConcreteFormFactory<BGSBodyPartData, 96>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_14055ff80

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
