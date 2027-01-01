#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1409bb390
// AutoRegisterCreator<CombatTunnelPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatTunnelPathController,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1409bb3a0 {
class CombatTunnelPathController;
class CombatObjectBase;

template<class Derived, class Base>
struct BSTDerivedCreator
{
    virtual Base* Create() const;
};

struct FactoryTable;
struct CombatFactoryManager
{
    void* registrationState;
    FactoryTable* Table()
    {
        return reinterpret_cast<FactoryTable*>(this + 1);
    }
};

CombatFactoryManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(FactoryTable* table, const uint32_t* key, const void* creator);

template<class Key, class Base, unsigned Capacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory : public Creator
{
public:
    AutoRegisterFactory(const uint32_t* key)
    {
        AutoRegisterFactory* creator = this;
        BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->Table(), key, &creator);
    }
};

template<class Derived, class Manager>
class AutoRegisterCreator :
    public AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t* key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>(key) {}
    AutoRegisterCreator* AutoRegisterCreator_ctor(const uint32_t* key);
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> Manager;

template<>
AutoRegisterCreator<CombatTunnelPathController, Manager>*
AutoRegisterCreator<CombatTunnelPathController, Manager>::AutoRegisterCreator_ctor(const uint32_t* key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1409bb3a0

// @f4 0x1409bb3e0
// AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathC   bstfactory.h:205
namespace f4m_1409bb3f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTunnelPathController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1409bb3f0

// @f4 0x1409bb5b0
// CombatPathController::~CombatPathController
namespace f4m_1409bb5c0 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long referenceCount;
};

struct ReferenceOwner : NiRefObject
{
    NiRefObject* object;
};

void CombatObjectBase_dtor(NiRefObject* owner);

void CombatPathController_dtor(ReferenceOwner* owner)
{
    NiRefObject* object = owner->object;
    if (object && !_InterlockedDecrement(&object->referenceCount))
    {
        object->DeleteThis();
    }
    return CombatObjectBase_dtor(owner);
}
}   // namespace f4m_1409bb5c0

// @f4 0x1409bb670
// AutoRegisterCreator<CombatTunnelPathController,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bb680 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409bb680

// @f4 0x1409bb6c0
// AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1409bb6d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409bb6d0

// @f4 0x1409bb710
// BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1409bb720 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatTunnelPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bb720

// @f4 0x1409bb820
// CombatPathController::`scalar deleting destructor'
namespace f4m_1409bb830 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x10 on top of its base part.
struct CountedRefMemberHolder10 {
    char base[0x10];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 10
};

void CombatObjectBase_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder10* CombatPathController_scalar_deleting_destructor(CountedRefMemberHolder10* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1409bb830

// @f4 0x1409bb9c0
// BSTDerivedCreator<CombatTunnelPathController,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1409bb9d0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bb9d0

// @f4 0x1409bb9f0
// CombatPathController::Fail   combatpath.h:660
namespace f4m_1409bba00 {
// Does nothing (an empty override or callback).
void CombatPathController_Fail()
{
}
}   // namespace f4m_1409bba00

// @f4 0x1409bba00
// CombatPathController::Finish   combatpath.h:659
namespace f4m_1409bba10 {
// Does nothing (an empty override or callback).
void CombatPathController_Finish()
{
}
}   // namespace f4m_1409bba10

// @f4 0x1409bbb70
// CombatPathController::Init   combatpath.h:656
namespace f4m_1409bbb80 {
// Does nothing (an empty override or callback).
void CombatPathController_Init()
{
}
}   // namespace f4m_1409bbb80

// @f4 0x1409bbcb0
// CombatPathController::Shutdown   combatpath.h:661
namespace f4m_1409bbcc0 {
// Does nothing (an empty override or callback).
void CombatPathController_Shutdown()
{
}
}   // namespace f4m_1409bbcc0

// @f4 0x1409bbcc0
// CombatPathController::Start   combatpath.h:657
namespace f4m_1409bbcd0 {
// Does nothing (an empty override or callback).
void CombatPathController_Start()
{
}
}   // namespace f4m_1409bbcd0
