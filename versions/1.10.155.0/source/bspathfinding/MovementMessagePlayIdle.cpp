#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142537e20
// MovementMessagePlayIdle::MovementMessagePlayIdle   movementmessageplayidle.cpp:31
namespace f4m_142537e30 {
struct Member10
{
	char data[0x90];
};

struct Membera0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	Membera0 ka0;
	volatile unsigned __int64 ua8;
};
extern void* DAT_143033038[];
void MovementCorrection_ctor(void* apThis);
void BSFixedString_ctor(void* apThis);

Object* MovementMessagePlayIdle_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_143033038;
	MovementCorrection_ctor(&apThis->k10);
	BSFixedString_ctor(&apThis->ka0);
	apThis->ua8 = 0;
	return apThis;
}
}   // namespace f4m_142537e30

// @f4 0x142537e70
// MovementMessagePlayIdle::MovementMessagePlayIdle   movementmessageplayidle.cpp:46
namespace f4m_142537e80 {
// src: symbol map (??0BSFixedString@@QEAA@AEBV0@@Z)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

class RefObject_142537e80
{
public:
    virtual void v0();
    virtual void v1();
    virtual void AddRef();
};

struct RefPtr_142537e80
{
    RefObject_142537e80* ptr;

    RefPtr_142537e80(const RefPtr_142537e80& other) throw()
    {
        ptr = other.ptr;
        RefObject_142537e80* p = other.ptr;
        if (p)
            p->AddRef();
    }
};

class Member_FUN_142536d50
{
public:
    Member_FUN_142536d50(void* arg) throw();

    char pad[0x90];
};

struct MessageHeader_142537e80
{
    MessageHeader_142537e80() throw() : unk08(0) {}

    uint32_t unk08;             // 0x08
    uint32_t pad0c;
};

// src: RTTI (class name)
class MovementMessagePlayIdle : public MessageHeader_142537e80
{
public:
    MovementMessagePlayIdle(uint32_t id, const BSFixedString& name, void* owner, const RefPtr_142537e80& target) throw();
    virtual ~MovementMessagePlayIdle();

    Member_FUN_142536d50 member;    // 0x10
    BSFixedString name;             // 0xa0
    RefPtr_142537e80 target;        // 0xa8
    uint32_t id;                    // 0xb0
};

MovementMessagePlayIdle::MovementMessagePlayIdle(uint32_t id_, const BSFixedString& name_, void* owner, const RefPtr_142537e80& target_) throw()
    : member(owner), name(name_), target(target_), id(id_)
{
}
}   // namespace f4m_142537e80

// @f4 0x142537ef0
// MovementMessagePlayIdle::~MovementMessagePlayIdle   movementmessageplayidle.cpp:52
namespace f4m_142537f00 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MovementMessage_dtor(void* self);
extern "C" void* DAT_143033038;

struct Cls_142537f00 {
    void* vtable;
    uint8_t unk08[0x98];
    uint8_t unk_a0[0x8];
    void* unk_a8;
};

extern "C" void MovementMessagePlayIdle_dtor(Cls_142537f00* self)
{
    void* rdi = self->unk_a8;
    self->vtable = &DAT_143033038;
    if (rdi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rdi);
        if (reinterpret_cast<int(*)(void*)>(vtbl[3])(rdi) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rdi);
            reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(rdi, 1);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xa0);
    MovementCorrection_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    MovementMessage_dtor(self);
}
}   // namespace f4m_142537f00

// @f4 0x142537f60
// MovementMessagePlayIdle::GetType   movementmessageplayidle.cpp:59
namespace f4m_142537f70 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessagePlayIdle_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessagePlayIdle", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142537f70

// @f4 0x142537fa0
// MovementMessagePlayIdle::GetClassType   movementmessageplayidle.cpp:67
namespace f4m_142537fb0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessagePlayIdle_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessagePlayIdle", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142537fb0

// @f4 0x142537fe0
// MovementMessagePlayIdle::Write   movementmessageplayidle.cpp:78
namespace f4m_142537ff0 {
extern "C" void MovementCorrection_Write(void* self, void* arg);

struct Cls_142537ff0 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x90];
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint8_t unkAC[0x4];
    uint32_t unkB0;
};

extern "C" void MovementMessagePlayIdle_Write(Cls_142537ff0* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn58)(void*, uint32_t);
    reinterpret_cast<Fn58>(vtable[0x58 / 8])(obj, self->unkB0);
    MovementCorrection_Write(self->unk10, obj);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn70)(void*, uint32_t*);
    reinterpret_cast<Fn70>(vtable[0x70 / 8])(obj, &self->unkA8);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn0)(void*, uint32_t*);
    reinterpret_cast<Fn0>(vtable[0])(obj, &self->unkA0);
}
}   // namespace f4m_142537ff0

// @f4 0x142538040
// MovementMessagePlayIdle::Read   movementmessageplayidle.cpp:89
namespace f4m_142538050 {
// src: reasoned (a serialisation stream)
class Stream_142538050
{
public:
    virtual void ReadPointer(void* value); // slot 0
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void ReadUInt32(uint32_t* value); // slot 12
    virtual void Unk13();
    virtual void Unk14();
    virtual void ReadFloat(float* value);     // slot 15
};

void MovementCorrection_Read(void* message, Stream_142538050* stream); // loads the base message

// src: RTTI
class MovementMessagePlayIdle
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Load(Stream_142538050* stream); // slot 4

    uint64_t unk08;
    uint8_t  base[0x90];  // 0x10
    void*    idle;        // 0xA0
    float    unkA8;       // 0xA8
    uint32_t unkAC;
    uint32_t unkB0;       // 0xB0
};

// Virtual slot 4: reads the message from the stream.
void MovementMessagePlayIdle::Load(Stream_142538050* stream)
{
    unkB0 = 0;
    stream->ReadUInt32(&unkB0);
    MovementCorrection_Read(base, stream);
    stream->ReadFloat(&unkA8);
    stream->ReadPointer(&idle);
}
}   // namespace f4m_142538050

// @f4 0x1425380a0
// AutoRegisterCreator<MovementMessagePlayIdle,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessagePlayIdle,BSTSmartPointerPathingFactoryManager<MovementMessage   bstcreatefactory.h:124
namespace f4m_1425380b0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePlayIdle;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_1425380b0

// @f4 0x1425380f0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle   bstfactory.h:205
namespace f4m_142538100 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePlayIdle;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142538100

// @f4 0x142538140
// AutoRegisterPathing<MovementMessagePlayIdle,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessagePlayIdle,BSTSmartPointerPathingFactoryManager<MovementMessage   bstpathingfactory.h:116
namespace f4m_142538150 {
extern const uint8_t DAT_143033098;
extern const uint8_t DAT_1430330d8;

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
    factory->vtable = &DAT_143033098;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_1430330d8;
    return factory;
}
}   // namespace f4m_142538150

// @f4 0x142538250
// AutoRegisterCreator<MovementMessagePlayIdle,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142538260 {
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
}   // namespace f4m_142538260

// @f4 0x1425382a0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1425382b0 {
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
}   // namespace f4m_1425382b0

// @f4 0x1425382f0
// AutoRegisterPathing<MovementMessagePlayIdle,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142538300 {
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

	void* AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538300

// @f4 0x142538340
// BSTDerivedCreator<MovementMessagePlayIdle,MovementMessage>::`scalar deleting destructor'
namespace f4m_142538350 {
class MovementMessage;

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
//   BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePlayIdle_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142538350

// @f4 0x142538390
// MovementMessagePlayIdle::`scalar deleting destructor'
namespace f4m_1425383a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x8f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    Object2* ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual int vf3(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_143033038[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* MovementCorrection_dtor(void*);
void* MovementMessage_dtor(Object*);

Object* MovementMessagePlayIdle_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->ma8;
    apArg1->m0 = DAT_143033038;
    if (value != 0)
    {
        int result = value->vf3(apArg2);
        if (result == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->ma0);
    MovementCorrection_dtor(&apArg1->m10);
    MovementMessage_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425383a0

// @f4 0x142538440
// BSTDerivedCreator<MovementMessagePlayIdle,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142538450 {
struct Result1;

struct Member10_Result1
{
	char data[0x90];
};

struct Membera0_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result1 k10;
	Membera0_Result1 ka0;
	unsigned __int64 ua8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_143033038[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementCorrection_ctor(void*);
void BSFixedString_ctor(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0xb8, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_143033038;
	MovementCorrection_ctor(&r1->k10);
	BSFixedString_ctor(&r1->ka0);
	r1->ua8 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_142538450

// @f4 0x1425384d0
// BSTDerivedCreator<MovementMessagePlayIdle,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425384e0 {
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
}   // namespace f4m_1425384e0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c6a0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessagePlayIdle''   movementmessageplayidle.cpp:25
namespace f4m_142b3c6b0 {
// Registration record for one movement message type.
struct MessageRegistration
{
    uint64_t data;
};

extern uint32_t icrc;
extern MessageRegistration DAT_146594ab0;

void BSCRC32_GenerateCRC(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);
void AutoRegisterPathing_ctor(MessageRegistration* registration, uint32_t typeId);
int atexit_f(void (*function)());
void destroy_autoRegisterMovementMessagePlayIdle();

// Static initialiser: hashes the message name once, registers the message type and schedules its teardown.
void init_autoRegisterMovementMessagePlayIdle()
{
    if (!icrc)
        BSCRC32_GenerateCRC(&icrc, "MovementMessagePlayIdle", 0, 0);
    AutoRegisterPathing_ctor(&DAT_146594ab0, icrc);
    atexit_f(destroy_autoRegisterMovementMessagePlayIdle);
}
}   // namespace f4m_142b3c6b0

// @f4 0x142c031d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessagePlayIdle''
namespace f4m_142c031e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ab0;

void destroy_autoRegisterMovementMessagePlayIdle_2()
{
    DAT_146594ab0 = &DAT_142d484d8;
}
}   // namespace f4m_142c031e0
