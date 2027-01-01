#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x142535d50
// MovementMessageWarpToMultiple::MovementMessageWarpToMultiple   movementmessagewarptomultiple.cpp:31
namespace f4m_142535d60 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);

class MovementMessageWarpToLocation;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};
 
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple();
    ~MovementMessageWarpToMultiple();

private:
    BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> LocationsA;
};

// src: PC_PDB_2019 0x142535d60
MovementMessageWarpToMultiple::MovementMessageWarpToMultiple() {}
}   // namespace f4m_142535d60

// @f4 0x142535da0
// MovementMessageWarpToMultiple::~MovementMessageWarpToMultiple   movementmessagewarptomultiple.cpp:37
namespace f4m_142535db0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_143032e38[];
void BSTArray_dtor(void* apThis);
void MovementMessage_dtor(Object* apThis);

void MovementMessageWarpToMultiple_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143032e38;
	BSTArray_dtor(&apThis->k10);
	MovementMessage_dtor(apThis);
}
}   // namespace f4m_142535db0

// @f4 0x142535dd0
// MovementMessageWarpToMultiple::GetType   movementmessagewarptomultiple.cpp:44
namespace f4m_142535de0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535de0

// @f4 0x142535e10
// MovementMessageWarpToMultiple::GetClassType   movementmessagewarptomultiple.cpp:52
namespace f4m_142535e20 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535e20

// @f4 0x142535e60
// MovementMessageWarpToMultiple::Write   movementmessagewarptomultiple.cpp:72
namespace f4m_142535e70 {
// src: RTTI (MovementMessageWarpToMultiple, virtual slot 3) and a reasoned name: writes the number of warp targets to
// the stream, then lets each 0x50-byte target write itself through the same slot.

class MessageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

class WarpTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    char unk08[0x50 - 0x08];
};

// src: RTTI (MovementMessage)
class MovementMessage
{
public:
    virtual ~MovementMessage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    void* unk08;   // 08
};

// src: RTTI (MovementMessageWarpToMultiple)
class MovementMessageWarpToMultiple : public MovementMessage
{
public:
    void Write(MessageStream& stream);

    BSTArrayHeapAllocator targets;   // 10: WarpTarget block
    BSTArrayBase targetCount;        // 20
};

void MovementMessageWarpToMultiple::Write(MessageStream& stream)
{
    uint32_t count = targetCount.size;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        WarpTarget& target = ((WarpTarget*)targets.data)[i];
        target.Write(stream);
    }
}
}   // namespace f4m_142535e70

// @f4 0x142535ed0
// MovementMessageWarpToMultiple::Read   movementmessagewarptomultiple.cpp:80
namespace f4m_142535ee0 {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void BSPathingStream_Trait_Read(unsigned __int64, void*);
void MovementMessageWarpToMultiple_Read(Obj* self, unsigned __int64 a) { BSPathingStream_Trait_Read(a, self->m_arr); }
}   // namespace f4m_142535ee0

// @f4 0x142535ef0
// MovementMessageWarpToMultiple::FixupNumericID   movementmessagewarptomultiple.cpp:88
namespace f4m_142535f00 {
class MovementMessageWarpToMultiple;

void MovementMessageWarpToMultiple_FixupNumericID(MovementMessageWarpToMultiple*)
{
}
}   // namespace f4m_142535f00

// @f4 0x142535f00
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::Add<BSPathingLocation const &,NiPoint3 const &>   bstarray.inl:641
namespace f4m_142535f10 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall MovementMessageWarpToLocation_ctor(void* a1, void* a2, void* a3);

struct Functor_142535f10 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add(void* pThis, void* a2, void* a3) {
    Functor_142535f10 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x50);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x50;
        if (elem) {
            MovementMessageWarpToLocation_ctor(elem, a2, a3);
        }
    }
    return idx;
}
}   // namespace f4m_142535f10

// @f4 0x142535f90
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation const &,NiPoint3 const &>   bstarray.inl:1366
namespace f4m_142535fa0 {
void MovementMessageWarpToLocation_ctor(void* entry, void* arg1, void* arg2);

struct Entry50_142535fa0
{
    uint8_t unk00[0x50];
};

struct Owner50_142535fa0
{
    Entry50_142535fa0* entries;
};

void BSTArray_ConstructItems(Owner50_142535fa0* owner, uint32_t index, uint32_t count, void* arg1, void* arg2)
{
    Entry50_142535fa0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry)
            MovementMessageWarpToLocation_ctor(entry, arg1, arg2);
        ++entry;
    }
}
}   // namespace f4m_142535fa0

// @f4 0x142536010
// BSPathingStreamWrite::Write<BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_142536020 {
// src: PDB 1.10.155  BSPathingStreamWrite_vtbl (first five slots)
struct BSPathingStreamWrite {
    virtual void DoWrite(const void* value) = 0;
    virtual void DoWrite_2(float value) = 0;
    virtual void DoWrite_3(uint64_t value) = 0;
    virtual void DoWrite_4(int64_t value) = 0;
    virtual void DoWrite_5(uint32_t count) = 0;
};

// src: PDB 1.10.155  MovementMessageWarpToLocation_vtbl (first four slots)
struct MovementMessageWarpToLocation {
    virtual void Destroy() = 0;
    virtual uint32_t GetMessageType() = 0;
    virtual uint32_t GetType() = 0;
    virtual void Write(BSPathingStreamWrite* stream) = 0;
};

struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSPathingStreamWrite::Write<BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> >
// src: PDB 1.10.155
char BSPathingStreamWrite_Write(BSPathingStreamWrite* self, const MovementMessageWarpToLocationArray* arVal) {
    uint64_t iSize = arVal->size;
    self->DoWrite_5((uint32_t)iSize);
    if ((uint32_t)iSize != 0) {
        uint64_t offset = 0;
        do {
            MovementMessageWarpToLocation* elem =
                (MovementMessageWarpToLocation*)((char*)arVal->data + offset);
            elem->Write(self);
            offset += 80;
            --iSize;
        } while (iSize != 0);
    }
    return 1;
}
}   // namespace f4m_142536020

// @f4 0x142536070
// AutoRegisterCreator<MovementMessageWarpToMultiple,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageWarpToMultiple,BSTSmartPointerPathingFactoryManager<Mov   bstcreatefactory.h:124
namespace f4m_142536080 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_143032e98[];
extern const void* const DAT_143032eb8[];

struct FixedString142536080 {
    const char* data;
};

struct FactoryManager142536080 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager142536080* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString142536080& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator142536080 {
    const void* const* vftable;

    AutoRegisterCreator142536080* AutoRegisterCreator_ctor(const FixedString142536080& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator142536080* AutoRegisterCreator142536080::AutoRegisterCreator_ctor(const FixedString142536080& name)
{
    vftable = DAT_143032e98;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_143032eb8;
    return this;
}
}   // namespace f4m_142536080

// @f4 0x1425360c0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageWa   bstfactory.h:205
namespace f4m_1425360d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>,
// BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
extern const void* const DAT_143032e98;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString* name, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, ...> (constructor):
// registers the creator under its name with the pathing factory manager.
const void** AutoRegisterFactory_MovementMessageWarpToMultiple(const void** creator, const BSFixedString* name)
{
    *creator = &DAT_143032e98;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, name, &self);
    return creator;
}
}   // namespace f4m_1425360d0

// @f4 0x142536110
// AutoRegisterPathing<MovementMessageWarpToMultiple,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageWarpToMultiple,BSTSmartPointerPathingFactoryManager<Mov   bstpathingfactory.h:116
namespace f4m_142536120 {
extern const uint8_t DAT_143032e98;
extern const uint8_t DAT_143032ed8;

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
    factory->vtable = &DAT_143032e98;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_143032ed8;
    return factory;
}
}   // namespace f4m_142536120

// @f4 0x1425361d0
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1425361e0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1425361e0

// @f4 0x142536230
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::~BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142536240 {
class Element_142536240
{
public:
    virtual ~Element_142536240();

    char data[0x48];
};

struct Array_142536240
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

void BSTArray_dtor(Array_142536240* array)
{
    Element_142536240* data = (Element_142536240*)array->allocator.data;
    if (data)
    {
        uint32_t count = array->base.size;
        if (count)
        {
            Element_142536240* p = data;
            for (uint64_t n = count; n; --n)
            {
                p->~Element_142536240();
                ++p;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_142536240

// @f4 0x1425362c0
// AutoRegisterCreator<MovementMessageWarpToMultiple,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1425362d0 {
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
}   // namespace f4m_1425362d0

// @f4 0x142536310
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142536320 {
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
}   // namespace f4m_142536320

// @f4 0x142536360
// AutoRegisterPathing<MovementMessageWarpToMultiple,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142536370 {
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
}   // namespace f4m_142536370

// @f4 0x1425363b0
// BSTDerivedCreator<MovementMessageWarpToMultiple,MovementMessage>::`scalar deleting destructor'
namespace f4m_1425363c0 {
class MovementMessage;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageWarpToMultiple_MovementMessage_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425363c0

// @f4 0x142536400
// MovementMessageWarpToMultiple::`scalar deleting destructor'
namespace f4m_142536410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032e38[];
void BSTArray_dtor(void* ptr);
void MovementMessage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementMessageWarpToMultiple_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_143032e38;
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    MovementMessage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142536410

// @f4 0x142536470
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142536480 {
struct MovementMessageWarpToLocation;  // MovementMessageWarpToLocation

// BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>
struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementMessageWarpToLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(MovementMessageWarpToLocation) */);
}
}   // namespace f4m_142536480

// @f4 0x1425364b0
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1425364c0 {
// Clears an array of 0x50-byte polymorphic elements: destroys each element in place and, when asked to, frees the
// array's block.

class ArrayElement50
{
public:
	virtual ~ArrayElement50();

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
};

struct ElementArray50
{
	void BSTArray_Clear(bool a_freeMemory);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void ElementArray50::BSTArray_Clear(bool a_freeMemory)
{
	ArrayElement50* element = static_cast<ArrayElement50*>(allocator.data);
	if (!element)
		return;
	uint32_t count = base.size;
	for (uint32_t i = 0; i < count; ++i) {
		element->~ArrayElement50();
		++element;
	}
	if (a_freeMemory)
		allocator.Deallocate();
	base.size = 0;
}
}   // namespace f4m_1425364c0

// @f4 0x142536520
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_142536530 {
// MovementMessageWarpToLocation (80 bytes)
struct MovementMessageWarpToLocation {
    // MovementMessageWarpToLocation::MovementMessageWarpToLocation  // src: modding community (Buffout 4 PDB)
    void MovementMessageWarpToLocation_ctor_2();

    uint8_t bytes[80];
};

// BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>
struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void MovementMessageWarpToLocationArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    MovementMessageWarpToLocation* item = &static_cast<MovementMessageWarpToLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->MovementMessageWarpToLocation_ctor_2();
        }
        ++item;
    }
}
}   // namespace f4m_142536530

// @f4 0x1425365f0
// BSTDerivedCreator<MovementMessageWarpToMultiple,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142536600 {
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
}   // namespace f4m_142536600
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142536610
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142536620 {
struct Element_142536620
{
    virtual void unk00(int flags);

    uint8_t unk08[0x48];
};

struct ElementArray_142536620
{
    Element_142536620* elements;
};

void BSTArray_DestructItems(ElementArray_142536620* array, uint32_t start, uint32_t count)
{
    Element_142536620* element = &array->elements[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace f4m_142536620

// @f4 0x142536650
// BSPathingStream::Trait<BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_142536660 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);

struct Cls_142536660 {
    void* vtable;
};

struct Elem_142536660 {
    void* vtable;
};

struct Arr_142536660 {
    Elem_142536660* data;
};

extern "C" bool BSPathingStream_Trait_Read(Cls_142536660* self, Arr_142536660* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_142536660*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            Elem_142536660* elem = reinterpret_cast<Elem_142536660*>(
                reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x50);
            void** evtbl = *reinterpret_cast<void***>(elem);
            reinterpret_cast<void(*)(Elem_142536660*, Cls_142536660*)>(evtbl[4])(elem, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_142536660

// @f4 0x1425366c0
// BSPathingStream::Trait<MovementMessageWarpToLocation>::Read   bspathingstream.h:69
namespace f4m_1425366d0 {
struct Visitor_1425366d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 4) and answers true.
bool BSPathingStream_Trait_Read_2(void* object, Visitor_1425366d0* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_1425366d0

// @f4 0x1425366e0
// BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1425366f0 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems(void*, uint32_t, uint32_t);
}

typedef void (*ElemDtorFn)(void*, uint32_t);
struct ArrElem {
    void** vtbl;
    uint8_t rest[0x48];
    __forceinline ~ArrElem() {
        ((ElemDtorFn)vtbl[0])(this, 0);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1425366f0
    bool BSTArray_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1425366f0

// @f4 0x1425367d0
// BSPathingStream::Trait<BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1425367e0 {
// One element of the array.  src: reasoned name
struct Element;

struct ElementVtbl {
    void* pad000[3];                                // +0x00 .. +0x17
    void (*apply)(Element* self, void* owner);      // +0x18
};

struct Element {
    ElementVtbl* vtable;
};

// Owner of the elements.  src: reasoned name
struct Owner;

struct OwnerVtbl {
    void* pad000[4];                                    // +0x00 .. +0x1f
    void (*reserve)(Owner* self, uint32_t count);       // +0x20
};

struct Owner {
    OwnerVtbl* vtable;
};

// 0x50-byte element array.  src: reasoned name
struct ElementArray {
    void* data;         // +0
    char pad008[8];
    uint32_t count;     // +0x10
    uint32_t pad014;
};

// Applies every element of the array.  src: reasoned name
bool BSPathingStream_Trait_Write(Owner* self, ElementArray* array)
{
    uint32_t count = array->count;
    self->vtable->reserve(self, count);

    if (count) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            Element* element = (Element*)((char*)array->data + offset);
            element->vtable->apply(element, self);
            offset += 0x50;
        } while (--remaining);
    }
    return true;
}
}   // namespace f4m_1425367e0

// @f4 0x142536830
// BSPathingStream::Trait<MovementMessageWarpToLocation>::Write   bspathingstream.h:64
namespace f4m_142536840 {
struct Visitor_142536840 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 3) and answers true.
bool BSPathingStream_Trait_Write_2(void* object, Visitor_142536840* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_142536840

// @f4 0x142b3c4f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageWarpToMultiple''   movementmessagewarptomultiple.cpp:24
namespace f4m_142b3c500 {
extern int icrc;
extern unsigned char DAT_146594a80[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageWarpToMultiple();

void init_autoRegisterMovementMessageWarpToMultiple()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a80, icrc);
    atexit_f(destroy_autoRegisterMovementMessageWarpToMultiple);
}
}   // namespace f4m_142b3c500

// @f4 0x142c03170
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageWarpToMultiple''
namespace f4m_142c03180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a80;

void destroy_autoRegisterMovementMessageWarpToMultiple()
{
    DAT_146594a80 = &DAT_142d484d8;
}
}   // namespace f4m_142c03180
