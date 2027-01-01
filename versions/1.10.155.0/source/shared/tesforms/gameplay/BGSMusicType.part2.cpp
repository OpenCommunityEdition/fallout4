#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "Setting.h"

// @f4 0x1404bc010
// ConcreteObjectFormFactory<BGSMusicType,113,68,8>::ConcreteObjectFormFactory<BGSMusicType,113,68,8>   tesform.h:231
namespace f4m_1404bc020 {
// The constructor of ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 113 (0x71); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMusicType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404bc020 {
public:
    IFormFactory_1404bc020(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404bc020();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404bc020* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404bc020 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404bc020(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404bc020

// @f4 0x1404bc0f0
// ConcreteObjectFormFactory<BGSMusicType,113,68,8>::~ConcreteObjectFormFactory<BGSMusicType,113,68,8>
namespace f4m_1404bc100 {
// The destructor of ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404bc100 {
public:
    virtual ~FormFactoryBase_1404bc100() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404bc100 {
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

template void ConcreteFormFactory<BGSMusicType, 113>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1404bc100

// @f4 0x1404bc3a0
// ConcreteFormFactory<BGSMusicType,113>::Create   tesform.h:210
namespace f4m_1404bc3b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BSIMusicType;
class BSFixedString;
extern void TESForm_ctor(TESForm*);
extern void BSIMusicType_ctor(BSIMusicType*);
extern void BSFixedString_ctor(BSFixedString*);

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TrackArray : BSTArrayHeapAllocator, BSTArrayBase {};

class __declspec(novtable) BSIMusicType {
public:
    BSIMusicType() { BSIMusicType_ctor(this); }
    virtual void DoUpdate() = 0;
    unsigned flags;
    signed char priority;
    unsigned short ducksOtherMusicBy;
    float fadeTime;
    unsigned currentTrackIndex;
    TrackArray trackHistory;
    TrackArray tracks;
    int typeStatus;
};

class BSFixedString {
public:
    BSFixedString() { BSFixedString_ctor(this); }
    const char* data;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    BGSMusicType() { formType = 113; }
    virtual ~BGSMusicType();
    virtual void DoUpdate();
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    BSFixedString formEditorID;
};
template<class Form, int ID> class ConcreteFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};

template<>
// src: PC_PDB_2019 0x1404bc3b0
TESForm* ConcreteFormFactory<BGSMusicType, 113>::Create()
{
    return new BGSMusicType;
}
}   // namespace f4m_1404bc3b0

// @f4 0x142b6be40
// `anonymous namespace'::`dynamic atexit destructor for 'sMusicTypeFactory''
namespace f4m_142b6be50 {
// Destroys the global ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6be50 {
public:
    virtual ~FormFactoryBase_142b6be50() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6be50 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSMusicType (form type 113).
extern ConcreteFormFactory<BGSMusicType, 113> sMusicTypeFactory_f;

// Destroys the global factory at shutdown.
void destroy_sMusicTypeFactory()
{
    sMusicTypeFactory_f.ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6be50
