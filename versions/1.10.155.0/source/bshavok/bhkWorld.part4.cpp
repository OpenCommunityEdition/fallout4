#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "hkMultiMap.h"
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <Windows.h>
#include <windows.h>
#include "BSNonReentrantSpinLock.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d77300
// DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands
namespace f4m_141d77310 {
extern char DAT_143852000[4];

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct TLCArray_141d77310 {
    TLCArray_141d77310() { BSTAlignedHeapArrayAllocatorBase_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
};

struct DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        ThreadLocalCommands();

        TLCArray_141d77310 a0;
        TLCArray_141d77310 a1;
        TLCArray_141d77310 a2;
        TLCArray_141d77310 a3;
        TLCArray_141d77310 a4;
        uint32_t unk78;
        uint32_t unk7c;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8c;
        char* unk90;
        uint64_t unk98;
        uint64_t unka0;
    };
};

// src: PC_PDB_2019 0x141d77310
DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands()
    : unk84(0), unk88(0), unk8c(0), unk90(DAT_143852000), unka0(0)
{
}
}   // namespace f4m_141d77310

// @f4 0x141d78700
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::~DeferredHkObjectInteractionsCmd
namespace f4m_141d78710 {
class Allocator_141d78710 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141d78710 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer_141d78710 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor(RecordBuffer_141d78710* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Allocator_141d78710* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141d78710

// @f4 0x141d787b0
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds
namespace f4m_141d787c0 {
struct Object;

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	char pad38[0x8];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
	Member58_Object k58;
};

void BSTArray_Clear_2(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);

void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Object* apThis)
{
	BSTArray_Clear_2(&apThis->k48, 1);
	BSTArrayBase_dtor(&apThis->k58);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->k48);
	if (apThis->u30)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u30);
	apThis->u40 = 0;
	}
	BSTArrayBase_dtor(&apThis->u40);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u30);
	if (apThis->u18)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->u18);
	apThis->u28 = 0;
	}
	BSTArrayBase_dtor(&apThis->u28);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->u18);
	if (apThis->u0)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(apThis);
	apThis->u10 = 0;
	}
	BSTArrayBase_dtor(&apThis->u10);
	BSTAlignedHeapArrayAllocatorBase_dtor(apThis);
}
}   // namespace f4m_141d787c0

// @f4 0x141d788f0
// DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands
namespace f4m_141d78900 {
// Stand-ins: allocator (Deallocate = BSTAlignedHeapArrayAllocatorBase_Deallocate, dtor = BSTAlignedHeapArrayAllocatorBase_dtor) and size base (dtor = BSTArrayBase_dtor).
class Allocator_FUN_141b11790
{
public:
    ~Allocator_FUN_141b11790() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
};

struct Base_FUN_141b10fc0 : public BSTArrayBase
{
    ~Base_FUN_141b10fc0() throw();
};

template <class T>
class Array_141d78900 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    ~Array_141d78900() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// The array at +0x60 is cleared (BSTArray_Clear) before its own destruction.
template <class T>
class ClearedArray_141d78900 : public Allocator_FUN_141b11790, public Base_FUN_141b10fc0
{
public:
    void BSTArray_Clear(bool flag) throw();

    ~ClearedArray_141d78900() throw() { BSTArray_Clear(true); }
};

class Member_FUN_141d78160
{
public:
    ~Member_FUN_141d78160() throw();

    char pad[0x40];
};

class Owner_141d78900
{
public:
    ~Owner_141d78900() throw();

    Array_141d78900<void*> a0;                 // 0x00
    Array_141d78900<void*> a1;                 // 0x18
    Array_141d78900<void*> a2;                 // 0x30
    Array_141d78900<void*> a3;                 // 0x48
    ClearedArray_141d78900<void*> a4;          // 0x60
    char pad78[8];
    Member_FUN_141d78160 m;                    // 0x80
};

Owner_141d78900::~Owner_141d78900() throw()
{
}
}   // namespace f4m_141d78900

// @f4 0x141d789f0
// DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::~hknpBSScaleConvexShapeCommand
namespace f4m_141d78a00 {
// The vtable slots this function uses.  src: reasoned name
struct RefThing;

struct RefThingVtable
{
    void* m_pUnused[3];
    void (*m_pDeleteThis)(RefThing* aSelf);
};

// The reference-counted thing the owner holds.  src: reasoned name
struct RefThing
{
    RefThingVtable* m_pVtable;      // +0x00
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// The owner of the reference.  src: reasoned name
struct RefHolder
{
    char pad0[0x20];
    RefThing* m_pField20;  // +0x20
};

// Lowers the low 16-bit count and returns the new whole word.
// src: reasoned name
static __forceinline long DecRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue - 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
    return newValue;
}

// Drops the held reference, deleting the thing when its count reaches zero.
// src: reasoned name
void DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor(RefHolder* self)
{
    RefThing* thing = self->m_pField20;
    if (thing && *(unsigned short*)((char*)thing + 0x0A) != 0)
    {
        long value = DecRef16(&thing->m_uiRefAndFlags);
        if ((value & 0xFFFF) == 0)
            thing->m_pVtable->m_pDeleteThis(thing);
    }
    self->m_pField20 = NULL;
}
}   // namespace f4m_141d78a00

// @f4 0x141d79760
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_141d79770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor_21(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor_21(apArg1, apArg2);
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
}   // namespace f4m_141d79770

// @f4 0x141d797c0
// BSTScatterTableEntry<bhkCharProxyController *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141d797d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object141d797d0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object141d797d0* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object141d797d0* Object141d797d0::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141d797d0

// @f4 0x141d79810
// BSTScatterTableEntry<bhkCharRigidBodyController *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141d79820 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_2(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141d79820

// @f4 0x141d79860
// BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_141d79870 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141d79870

// @f4 0x141d798b0
// DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>::`scalar deleting destructor'
namespace f4m_141d798c0 {
union PackedReferenceCounts
{
    long value;
    struct
    {
        unsigned int references : 16;
        unsigned int flags : 16;
    } parts;
};

struct PackedReferenceObject
{
    void** vtable;
    PackedReferenceCounts counts;
};

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: reasoned name; releases a packed reference and optionally frees its aligned owner.
void* DestroyPackedReferenceOwner(void* owner, unsigned int flags)
{
    PackedReferenceObject** slot = reinterpret_cast<PackedReferenceObject**>(
        static_cast<char*>(owner) + 0x20);
    PackedReferenceObject* object = *slot;
    if (object && object->counts.parts.flags) {

        PackedReferenceCounts expected;
        PackedReferenceCounts desired;
        do {
            expected.value = object->counts.value;
            desired = expected;
            --desired.parts.references;
        } while (_InterlockedCompareExchange(&object->counts.value,
                    desired.value, expected.value) != expected.value);
        if (!desired.parts.references) {
            typedef void (*Release)(PackedReferenceObject*);
            ((Release)object->vtable[3])(object);
        }
    }
    *slot = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owner, true);
    }
    return owner;
}
}   // namespace f4m_141d798c0

// @f4 0x141d79c00
// hkRefPtr<hclBSClothParameterizedWindAction>::`scalar deleting destructor'
namespace f4m_141d79c10 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d79c10 {
    hkRefPtr_141d79c10& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141d79c10& hkRefPtr_141d79c10::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_141d79c10

// @f4 0x141d79c70
// bhkCharProxyManager::DeferredHkObjectInteractionsCmd::`scalar deleting destructor'
namespace f4m_141d79c80 {
// Reference: saved FNV hkpcharacterproxy.cpp owned-array teardown; target stride48, global allocator, and independent outer MemoryManager release.
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->Free(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
struct Object {void* field0;Array entries;Object* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_destructor(unsigned);};
Object* Object::bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_destructor(unsigned flags){entries.Clear(&hkContainerHeapAllocator_s_alloc);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141d79c80

// @f4 0x141d79e00
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::`scalar deleting destructor'
namespace f4m_141d79e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79e10

// @f4 0x141d79e60
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::`scalar deleting destructor'
namespace f4m_141d79e70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79e70

// @f4 0x141d79ec0
// DeferredPhysicsWorld::ThreadLocalCommands::`scalar deleting destructor'
namespace f4m_141d79ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void*, int);

void* DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DeferredPhysicsWorld_ThreadLocalCommands_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d79ed0

// @f4 0x141d79fe0
// bhkMultithreadedSystem::`scalar deleting destructor'
namespace f4m_141d79ff0 {
// Data and callees, by address.
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void bhkMultithreadedSystem_dtor(void* self);
void MemoryManager_UpdateInitState(void* pool, void* initState);
void MemoryManager_Deallocate(void* pool, void* block, int zero);

// Runs the object's teardown; when bit 0 of flags is set, releases the block through the shared pool.
// Returns the object pointer.
void* bhkMultithreadedSystem_scalar_deleting_destructor(void* self, uint32_t flags) {
    bhkMultithreadedSystem_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141d79ff0

// @f4 0x141d7a0a0
// hclBSWorld::`scalar deleting destructor'
namespace f4m_141d7a0b0 {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141d7a0b0

// @f4 0x141d7a100
// hknpBSShapeCodec::`scalar deleting destructor'
namespace f4m_141d7a110 {
// src: PC_PDB_2019 0x141d7a110
// hknpBSShapeCodec is the shape tag codec the Havok world installs: a reference counted
// hknpShapeTagCodec that is also a static singleton. Its deleting destructor releases the
// singleton and, when the delete flag is set, returns the storage to Havok's thread-local
// memory router, using the allocation size recorded in the object header (0xFFFF means the
// object was allocated as a plain block of its own size).

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* DAT_1465434b8;          // hknpBSShapeCodec* pinstanceS
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() { }
};

class hknpShapeTagCodec : public hkBaseObject
{
public:
    virtual ~hknpShapeTagCodec() { }

    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a
    unsigned int m_unk0c;         // +0x0c
    unsigned char m_type;         // +0x10
};

template <class T>
class BSTSingletonSDM
{
};

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec>
{
public:
    virtual ~hknpBSShapeCodec()
    {
        DAT_1465434b8 = 0;
    }

    unsigned int m_unk18;   // +0x18, the class occupies 0x20 bytes

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        unsigned int numBytes = (unsigned int)nbytes;
        unsigned short recorded = ((hknpBSShapeCodec*)p)->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
    }
};

// The codec's storage; destroying it releases the singleton.
hknpBSShapeCodec g_shapeCodec;
}   // namespace f4m_141d7a110

// @f4 0x141d7a220
// hknpBackfaceCollisionModifier::`scalar deleting destructor'
namespace f4m_141d7a230 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142cbe828[];
extern uint64_t DAT_1459d6e00;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBackfaceCollisionModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  DAT_1459d6e00 = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cbe828);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141d7a230
