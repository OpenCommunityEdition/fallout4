#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <stdlib.h>
#include <atomic>
#include <windows.h>

// @f4 0x140f23390
// AutoRegisterCreator<MovementParametersFixed,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::AutoRegisterCreator<MovementParametersFixed,BSTSmartPointerPathingFactoryManager<IMovementPa   bstcreatefactory.h:124
namespace f4m_140f233a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace f4m_140f233a0

// @f4 0x140f23430
// AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed,IMovementParameters>,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementParamet   bstfactory.h:205
namespace f4m_140f23440 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_140f23440

// @f4 0x140f23540
// AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed,IMovementParameters,64>::AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed,IMovementParameters,64>   bstpathingfactory.h:127
namespace f4m_140f23550 {
extern const uint8_t DAT_142d47110;
extern const uint8_t DAT_142d47150;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_2(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d47110;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d47150;
    return factory;
}
}   // namespace f4m_140f23550

// @f4 0x140f239d0
// AutoRegisterCreator<MovementParametersFixed,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::`scalar deleting destructor'
namespace f4m_140f239e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f239e0

// @f4 0x140f23a70
// AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed,IMovementParameters>,BSTSmartPointerPathingFactoryManager<IMovementParameters,64> >::`scalar deleting destructor'
namespace f4m_140f23a80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23a80

// @f4 0x140f23b10
// AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed,IMovementParameters,64>::`scalar deleting destructor'
namespace f4m_140f23b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParametersFixed@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64> : public AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23b20

// @f4 0x140f23bb0
// BSTDerivedCreator<MovementParametersFixed,IMovementParameters>::`scalar deleting destructor'
namespace f4m_140f23bc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23bc0

// @f4 0x140f23db0
// BSTDerivedCreator<MovementParametersFixed,IMovementParameters>::Create   bstcreatefactory.h:110
namespace f4m_140f23dc0 {
class MemoryManager;
class MovementParametersFixed;
class IMovementParameters;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementParametersFixed* MovementParametersFixed_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementParametersFixed* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementParametersFixed* BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return MovementParametersFixed_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f23dc0

// @f4 0x140f23e30
// BSTDerivedCreator<MovementParametersFixed,IMovementParameters>::Destroy   bstcreatefactory.h:111
namespace f4m_140f23e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* creator, IMovementParameters* object)
{
    delete object;
}
}   // namespace f4m_140f23e40
