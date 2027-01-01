#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140568170
// ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>::ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>   tesform.h:231
namespace f4m_140568180 {
// The constructor of ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 49 (0x31); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSIdleMarker;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140568180 {
public:
    IFormFactory_140568180(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140568180();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140568180* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140568180 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140568180(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140568180

// @f4 0x1405681e0
// ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>::~ConcreteObjectFormFactory<BGSIdleMarker,49,30,4>
namespace f4m_1405681f0 {
// The destructor of ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1405681f0 {
public:
    virtual ~FormFactoryBase_1405681f0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSIdleMarker;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1405681f0 {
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

template void ConcreteFormFactory<BGSIdleMarker, 49>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1405681f0

// @f4 0x140568240
// ConcreteFormFactory<BGSIdleMarker,49>::`scalar deleting destructor'
namespace f4m_140568250 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140568250 {
public:
    virtual ~FormFactoryBase_140568250() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSIdleMarker;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140568250 {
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

template void* ConcreteFormFactory<BGSIdleMarker, 49>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_140568250

// @f4 0x142b6d360
// `anonymous namespace'::`dynamic atexit destructor for 'sIdleMarkerFactory''
namespace f4m_142b6d370 {
// Destroys the global ConcreteFormFactory<BGSIdleMarker, 49>: clears the factory slot of form type 49 (0x31), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d370 {
public:
    virtual ~FormFactoryBase_142b6d370() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSIdleMarker;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d370 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSIdleMarker (form type 49).
extern ConcreteFormFactory<BGSIdleMarker, 49> sIdleMarkerFactory_f;

// Destroys the global factory at shutdown.
void destroy_sIdleMarkerFactory()
{
    sIdleMarkerFactory_f.ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d370
