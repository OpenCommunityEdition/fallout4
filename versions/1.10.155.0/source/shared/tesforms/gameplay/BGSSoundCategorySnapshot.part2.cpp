#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1402da1d0
// ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>::~ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>
namespace f4m_1402da1e0 {
// The destructor of ConcreteFormFactory<BGSSoundCategorySnapshot, 152>: clears the factory slot of form type 152 (0x98), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402da1e0 {
public:
    virtual ~FormFactoryBase_1402da1e0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundCategorySnapshot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402da1e0 {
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

template void ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1402da1e0

// @f4 0x142b62620
// `anonymous namespace'::`dynamic atexit destructor for 'sSoundCategorySnapshotFactory''
namespace f4m_142b62630 {
// Destroys the global ConcreteFormFactory<BGSSoundCategorySnapshot, 152>: clears the factory slot of form type 152 (0x98), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b62630 {
public:
    virtual ~FormFactoryBase_142b62630() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSSoundCategorySnapshot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b62630 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSSoundCategorySnapshot (form type 152).
extern ConcreteFormFactory<BGSSoundCategorySnapshot, 152> sSoundCategorySnapshotFactory_f;

// Destroys the global factory at shutdown.
void destroy_sSoundCategorySnapshotFactory()
{
    sSoundCategorySnapshotFactory_f.ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
}
}   // namespace f4m_142b62630
