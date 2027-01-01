#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14055ad40
// ConcreteObjectFormFactory<BGSAction,6,76,0>::ConcreteObjectFormFactory<BGSAction,6,76,0>   tesform.h:231
namespace f4m_14055ad50 {
// The constructor of ConcreteObjectFormFactory<BGSAction, 6, 76, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 6 (0x6); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSAction;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14055ad50 {
public:
    IFormFactory_14055ad50(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14055ad50();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14055ad50* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14055ad50 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14055ad50(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSAction, 6, 76, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14055ad50

// @f4 0x14055adb0
// ConcreteObjectFormFactory<BGSAction,6,76,0>::~ConcreteObjectFormFactory<BGSAction,6,76,0>
namespace f4m_14055adc0 {
// The destructor of ConcreteFormFactory<BGSAction, 6>: clears the factory slot of form type 6 (0x6), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055adc0 {
public:
    virtual ~FormFactoryBase_14055adc0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055adc0 {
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

template void ConcreteFormFactory<BGSAction, 6>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14055adc0

// @f4 0x14055ade0
// ConcreteFormFactory<BGSAction,6>::`scalar deleting destructor'
namespace f4m_14055adf0 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSAction, 6>: clears the factory slot of form type 6 (0x6), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055adf0 {
public:
    virtual ~FormFactoryBase_14055adf0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055adf0 {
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

template void* ConcreteFormFactory<BGSAction, 6>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_14055adf0

// @f4 0x142b6d000
// `anonymous namespace'::`dynamic atexit destructor for 'sActorActionFactory''
namespace f4m_142b6d010 {
// Destroys the global ConcreteFormFactory<BGSAction, 6>: clears the factory slot of form type 6 (0x6), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d010 {
public:
    virtual ~FormFactoryBase_142b6d010() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSAction;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d010 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSAction (form type 6).
extern ConcreteFormFactory<BGSAction, 6> sActorActionFactory_f;

// Destroys the global factory at shutdown.
void destroy_sActorActionFactory()
{
    sActorActionFactory_f.ConcreteFormFactory<BGSAction, 6>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d010
