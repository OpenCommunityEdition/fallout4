#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14055a990
// ConcreteObjectFormFactory<TESWordOfPower,122,78,9>::ConcreteObjectFormFactory<TESWordOfPower,122,78,9>   tesform.h:231
namespace f4m_14055a9a0 {
// The constructor of ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 122 (0x7a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESWordOfPower;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_14055a9a0 {
public:
    IFormFactory_14055a9a0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_14055a9a0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_14055a9a0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_14055a9a0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_14055a9a0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESWordOfPower, 122, 78, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_14055a9a0

// @f4 0x14055aa00
// ConcreteObjectFormFactory<TESWordOfPower,122,78,9>::~ConcreteObjectFormFactory<TESWordOfPower,122,78,9>
namespace f4m_14055aa10 {
// The destructor of ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055aa10 {
public:
    virtual ~FormFactoryBase_14055aa10() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055aa10 {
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

template void ConcreteFormFactory<TESWordOfPower, 122>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_14055aa10

// @f4 0x14055aa40
// ConcreteFormFactory<TESWordOfPower,122>::`scalar deleting destructor'
namespace f4m_14055aa50 {
// Destroys, and when asked frees, ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14055aa50 {
public:
    virtual ~FormFactoryBase_14055aa50() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14055aa50 {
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

template void* ConcreteFormFactory<TESWordOfPower, 122>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_14055aa50

// @f4 0x142b6cfd0
// `anonymous namespace'::`dynamic atexit destructor for 'sWordOfPowerFactory''
namespace f4m_142b6cfe0 {
// Destroys the global ConcreteFormFactory<TESWordOfPower, 122>: clears the factory slot of form type 122 (0x7a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6cfe0 {
public:
    virtual ~FormFactoryBase_142b6cfe0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESWordOfPower;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6cfe0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESWordOfPower (form type 122).
extern ConcreteFormFactory<TESWordOfPower, 122> sWordOfPowerFactory_f;

// Destroys the global factory at shutdown.
void destroy_sWordOfPowerFactory()
{
    sWordOfPowerFactory_f.ConcreteFormFactory<TESWordOfPower, 122>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6cfe0
