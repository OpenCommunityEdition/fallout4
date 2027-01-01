#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142536850
// MovementMessageBlocked::MovementMessageBlocked   movementmessageblocked.cpp:29
namespace f4m_142536860 {
extern void* DAT_143032f18[];

void** MovementMessageBlocked_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_143032f18;
	return apThis;
}
}   // namespace f4m_142536860

// @f4 0x142536870
// MovementMessageBlocked::~MovementMessageBlocked   movementmessageblocked.cpp:35
namespace f4m_142536880 {
extern char DAT_143032f18;
void MovementMessage_dtor(void *object);

void MovementMessageBlocked_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_143032f18;
  MovementMessage_dtor(object);
}
}   // namespace f4m_142536880

// @f4 0x142536890
// MovementMessageBlocked::GetType   movementmessageblocked.cpp:42
namespace f4m_1425368a0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageBlocked_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageBlocked", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1425368a0

// @f4 0x1425368d0
// MovementMessageBlocked::GetClassType   movementmessageblocked.cpp:50
namespace f4m_1425368e0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageBlocked_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageBlocked", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1425368e0

// @f4 0x142536910
// MovementMessageBlocked::Write   movementmessageblocked.cpp:61
namespace f4m_142536920 {
class MovementMessageBlocked;

void MovementMessageBlocked_Write(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536920

// @f4 0x142536920
// MovementMessageBlocked::Read   movementmessageblocked.cpp:69
namespace f4m_142536930 {
class MovementMessageBlocked;

void MovementMessageBlocked_Read(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536930

// @f4 0x142536930
// MovementMessageBlocked::FixupNumericID   movementmessageblocked.cpp:77
namespace f4m_142536940 {
class MovementMessageBlocked;

void MovementMessageBlocked_FixupNumericID(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536940

// @f4 0x142536940
// AutoRegisterCreator<MovementMessageBlocked,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageBlocked,BSTSmartPointerPathingFactoryManager<MovementMessage,6   bstcreatefactory.h:124
namespace f4m_142536950 {
struct FUN_142536950_Registrar {
    void** vtable;
};

struct FUN_142536950_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

FUN_142536950_Manager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* factories, uint64_t id, FUN_142536950_Registrar** creator);

extern void* DAT_143032f78[];
extern void* DAT_143032f98[];

// Constructor: registers this creator with the factory manager under the given id, then installs the final vtable.
FUN_142536950_Registrar* AutoRegisterCreator_ctor(FUN_142536950_Registrar* self, uint64_t id)
{
    FUN_142536950_Registrar* creator = self;
    self->vtable = DAT_143032f78;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, id, &creator);
    self->vtable = DAT_143032f98;
    return self;
}
}   // namespace f4m_142536950

// @f4 0x142536990
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked,M   bstfactory.h:205
namespace f4m_1425369a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageBlocked;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1425369a0

// @f4 0x1425369e0
// AutoRegisterPathing<MovementMessageBlocked,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageBlocked,BSTSmartPointerPathingFactoryManager<MovementMessage,6   bstpathingfactory.h:116
namespace f4m_1425369f0 {
extern const uint8_t DAT_143032f78;
extern const uint8_t DAT_143032fb8;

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
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032f78;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_143032fb8;
    return factory;
}
}   // namespace f4m_1425369f0

// @f4 0x142536af0
// AutoRegisterCreator<MovementMessageBlocked,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142536b00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536b00

// @f4 0x142536b40
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageBlocked,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142536b50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536b50

// @f4 0x142536b90
// AutoRegisterPathing<MovementMessageBlocked,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142536ba0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142d484d8;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VMovementMessage@@@@6B@ - restores the creator vtable, then frees the
    // block through the shared pool when the low bit of the flag asks for it.
    void *Destroy(unsigned char flag);
};

void *CreatorStub::Destroy(unsigned char flag)
{
    *(void **)this = &DAT_142d484d8;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_142536ba0

// @f4 0x142536be0
// BSTDerivedCreator<MovementMessageBlocked,MovementMessage>::`scalar deleting destructor'
namespace f4m_142536bf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536bf0

// @f4 0x142536c30
// MovementMessageBlocked::`scalar deleting destructor'
namespace f4m_142536c40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageBlocked, vtable slot 0 is its scalar deleting destructor)
class MovementMessageBlocked
{
public:
	virtual ~MovementMessageBlocked() { MovementMessage_dtor(this); }

	void* MovementMessageBlocked_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageBlocked::MovementMessageBlocked_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageBlocked::~MovementMessageBlocked();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536c40

// @f4 0x142536c90
// BSTDerivedCreator<MovementMessageBlocked,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142536ca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032f18[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, 0);
}

void* BSTDerivedCreator_Create(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_143032f18;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_142536ca0

// @f4 0x142536cf0
// BSTDerivedCreator<MovementMessageBlocked,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142536d00 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_142536d00
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c540
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageBlocked''   movementmessageblocked.cpp:23
namespace f4m_142b3c550 {
extern int icrc;
extern unsigned char DAT_146594a90[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageBlocked();

void init_autoRegisterMovementMessageBlocked()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageBlocked", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a90, icrc);
    atexit_f(destroy_autoRegisterMovementMessageBlocked);
}
}   // namespace f4m_142b3c550

// @f4 0x142c03180
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageBlocked''
namespace f4m_142c03190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a90;

void destroy_autoRegisterMovementMessageBlocked()
{
    DAT_146594a90 = &DAT_142d484d8;
}
}   // namespace f4m_142c03190
