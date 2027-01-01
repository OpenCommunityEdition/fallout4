#include "f4_common.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x1404a59b0
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPoseAABBFunctor>   bsanimationgraphmanager.h:157
namespace f4m_1404a59c0 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_GetRagdollPoseAABBFunctor_op_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_GetRagdollPoseAABBFunctor_op_call(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_1404a59c0

// @f4 0x1404a5b10
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::ConcreteObjectFormFactory<BGSCameraShot,99,43,6>   tesform.h:231
namespace f4m_1404a5b20 {
// The constructor of ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 99 (0x63); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSCameraShot;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404a5b20 {
public:
    IFormFactory_1404a5b20(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404a5b20();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1404a5b20* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404a5b20 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404a5b20(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404a5b20

// @f4 0x1404a5eb0
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::~ConcreteObjectFormFactory<BGSCameraShot,99,43,6>
namespace f4m_1404a5ec0 {
// The destructor of ConcreteFormFactory<BGSCameraShot, 99>: clears the factory slot of form type 99 (0x63), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404a5ec0 {
public:
    virtual ~FormFactoryBase_1404a5ec0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSCameraShot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404a5ec0 {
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

template void ConcreteFormFactory<BGSCameraShot, 99>::ConcreteObjectFormFactory_dtor();
}   // namespace f4m_1404a5ec0
