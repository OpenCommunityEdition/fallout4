#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140560a30
// ConcreteFormFactory<BGSDialogueBranch,119>::`scalar deleting destructor'
namespace f4m_140560a40 {
// Destroys, and when asked frees, ConcreteFormFactory<BGSDialogueBranch, 119>: clears the factory slot of form type 119 (0x77), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140560a40 {
public:
    virtual ~FormFactoryBase_140560a40() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSDialogueBranch;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140560a40 {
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

template void* ConcreteFormFactory<BGSDialogueBranch, 119>::DeletingDestructor(uint32_t a_flags);
}   // namespace f4m_140560a40

// @f4 0x142b6d170
// `anonymous namespace'::`dynamic atexit destructor for 'sDialogBranchFactory''
namespace f4m_142b6d180 {
// Destroys the global ConcreteFormFactory<BGSDialogueBranch, 119>: clears the factory slot of form type 119 (0x77), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b6d180 {
public:
    virtual ~FormFactoryBase_142b6d180() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSDialogueBranch;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b6d180 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSDialogueBranch (form type 119).
extern ConcreteFormFactory<BGSDialogueBranch, 119> sDialogBranchFactory_f;

// Destroys the global factory at shutdown.
void destroy_sDialogBranchFactory()
{
    sDialogBranchFactory_f.ConcreteFormFactory<BGSDialogueBranch, 119>::~ConcreteFormFactory();
}
}   // namespace f4m_142b6d180
