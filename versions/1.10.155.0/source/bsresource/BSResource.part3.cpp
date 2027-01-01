#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <ctype.h>
#include <string.h>
#include <wctype.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141b7ce40
// BSResource::SkipPrefix   bsresource.cpp:1669
namespace f4m_141b7ce50 {
void* BSTSingletonImplicit_QInstance(void*);
void BSResource_SkipPrefix(void*, void*, void*);

void BSResource_SkipPrefix_2(void* object, void* object2)
{
    BSResource_SkipPrefix(object, object2, BSTSingletonImplicit_QInstance(object));
}
}   // namespace f4m_141b7ce50

// @f4 0x141b7ced0
// BSResource::ArchiveRegisteredEvent::~ArchiveRegisteredEvent   bsresource.cpp:89
namespace f4m_141b7cee0 {
struct Cls_141b7cee0 {
    void** vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" void BSResource_ArchiveRegisteredEvent_dtor(Cls_141b7cee0** self)
{
    Cls_141b7cee0* obj = *self;
    if (obj == nullptr) {
        return;
    }
    long eax = obj->refCount;
    long r8d;
    long edx;
    do {
        edx = eax;
        r8d = eax - 0x1000;
        eax = _InterlockedCompareExchange(&obj->refCount, r8d, edx);
    } while (eax != edx);
    if ((r8d & 0xFFFFF000) != 0) {
        return;
    }
    void** vtbl = obj->vtable;
    typedef void (*Fn)(Cls_141b7cee0*, int);
    Fn fn = reinterpret_cast<Fn>(vtbl[0]);
    fn(obj, 1);
}
}   // namespace f4m_141b7cee0

// @f4 0x141b7d0f0
// BSResource::SetAllowRuntimeStreamCreation   bsresource.cpp:1131
namespace f4m_141b7d100 {
// mov byte ptr [rip -> BSResource_AllowRuntimeStreamCreation], cl. // src: reasoned name

extern "C" { extern unsigned char BSResource_AllowRuntimeStreamCreation; }

void BSResource_SetAllowRuntimeStreamCreation(char v)
{
    BSResource_AllowRuntimeStreamCreation = v;
}
}   // namespace f4m_141b7d100

// @f4 0x141b7d1e0
// BSResource::UnregisterLocation   bsresource.cpp:1156
namespace f4m_141b7d1f0 {
extern void* DAT_145c07eb8;
void BSResource_GlobalLocations_Unregister(void*, void*);

void BSResource_UnregisterLocation(void* apArg1)
{
    BSResource_GlobalLocations_Unregister(DAT_145c07eb8, apArg1);
}
}   // namespace f4m_141b7d1f0

// @f4 0x141b7d3c0
// BSResource::UnregisterDBExtension   bsresource.cpp:1250
namespace f4m_141b7d3d0 {
extern void* DAT_145c07ed0;
void BSResource_ExtensionToDB_Unregister(void*, int, void*);

void BSResource_UnregisterDBExtension(int apArg1, void* apArg2)
{
    BSResource_ExtensionToDB_Unregister(DAT_145c07ed0, apArg1, apArg2);
}
}   // namespace f4m_141b7d3d0

// @f4 0x141b7da20
// BSResource::RegisterNameFoundEventSink   bsresource.cpp:1518
namespace f4m_141b7da30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Object* DAT_145c07ed8;

void BSTEventSource_RegisterSink(uint8_t* field, void* object);

void BSResource_RegisterNameFoundEventSink(void* object)
{
    BSTEventSource_RegisterSink(&DAT_145c07ed8->unknown010, object);
}
}   // namespace f4m_141b7da30

// @f4 0x141b7da40
// BSResource::UnregisterNameFoundEventSink   bsresource.cpp:1524
namespace f4m_141b7da50 {
extern void *DAT_145c07ed8;
void BSTEventSource_UnregisterSink(void *adjusted, void *object);

void BSResource_UnregisterNameFoundEventSink(void *object) {
  char *adjusted = static_cast<char *>(DAT_145c07ed8) + 0x10;
  BSTEventSource_UnregisterSink(adjusted, object);
}
}   // namespace f4m_141b7da50

// @f4 0x141b7db50
// BSResource::Update   bsresource.cpp:1600
namespace f4m_141b7db60 {
extern void* DAT_145c07eb8;
void BSResource_GlobalLocations_FlushPendingMounts(void*);

void BSResource_Update()
{
    BSResource_GlobalLocations_FlushPendingMounts(DAT_145c07eb8);
}
}   // namespace f4m_141b7db60

// @f4 0x141b7db70
// UnitTestBSResource   bsresource.cpp:1680
namespace f4m_141b7db80 {
// Does nothing (an empty override or callback).
void UnitTestBSResource()
{
}
}   // namespace f4m_141b7db80

// @f4 0x141b806a0
// BSTEventSource<BSResource::NameFoundEvent>::~BSTEventSource<BSResource::NameFoundEvent>
namespace f4m_141b806b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141b806b0

// @f4 0x141b80a30
// BSResource::`anonymous namespace'::EventSources::~EventSources   bsresource.cpp:1073
namespace f4m_141b80a40 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145c07ed8;
extern void* DAT_142e13ac0[];
unsigned __int64 BSTEventSource_dtor(void*);

void BSResource_EventSources_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e13ac0;
	unsigned __int64 r0 = BSTEventSource_dtor(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145c07ed8 = 0;
}
}   // namespace f4m_141b80a40

// @f4 0x141b80a60
// BSResource::`anonymous namespace'::ExtensionToDB::~ExtensionToDB   bsresource.cpp:1017
namespace f4m_141b80a70 {
extern "C" {
    void BSTScatterTableBase_dtor(void* param_rcx);
}

extern "C" uint64_t DAT_145c07ed0;

void BSResource_ExtensionToDB_dtor(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    BSTScatterTableBase_dtor(param_rcx_adj);
    DAT_145c07ed0 = 0;
}
}   // namespace f4m_141b80a70

// @f4 0x141b80f80
// BSResource::`anonymous namespace'::DevNull::`scalar deleting destructor'
namespace f4m_141b80f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_DevNull_dtor(void*, int);

void* BSResource_DevNull_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_DevNull_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b80f90

// @f4 0x141b80fe0
// BSResource::`anonymous namespace'::EventSources::`scalar deleting destructor'
namespace f4m_141b80ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e13ac0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c07ed8;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTEventSource_dtor(void*, int);

void* BSResource_EventSources_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e13ac0;
    BSTEventSource_dtor(&apArg1->m10, apArg2);
    DAT_145c07ed8 = 0;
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
}   // namespace f4m_141b80ff0

// @f4 0x141b81120
// BSResource::`anonymous namespace'::GlobalPaths::`scalar deleting destructor'
namespace f4m_141b81130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_GlobalPaths_dtor(void*, int);

void* BSResource_GlobalPaths_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_GlobalPaths_dtor(apArg1, apArg2);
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
}   // namespace f4m_141b81130

// @f4 0x141b811d0
// BSResource::`anonymous namespace'::LocationTree::`scalar deleting destructor'
namespace f4m_141b811e0 {
// Table BSResource::Location's subobjects are entered on. Only the entry at +0x10 is reached here.
struct LocationVftable
{
    void* entry0;
    void* entry1;
    void (*entry10)(void);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const LocationVftable DAT_142c5bb68;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

namespace BSResource
{
    namespace
    {
        // src: RTTI ".?AULocationTree@?A0xf274e698@BSResource@@"
        struct LocationTree
        {
            void* Destroy(unsigned int flags);

            const LocationVftable* vftable;   // +0x00
            unsigned char state;              // +0x08
        };

        // Slot 0 of LocationTree's table. Lets go of the subobject: it puts the object back on
        // BSResource::Location's table, runs the table's routine while the state byte is set and,
        // when asked, hands the block back to the allocator. The object pointer comes back.
        void* LocationTree::Destroy(unsigned int flags)
        {
            this->vftable = &DAT_142c5bb68;

            if (this->state != 0)
            {
                this->vftable->entry10();
            }

            if ((flags & 1) != 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }

                DAT_1438cc980.Deallocate(this, false);
            }

            return this;
        }
    }
}
}   // namespace f4m_141b811e0

// @f4 0x141b81290
// BSResource::`anonymous namespace'::RegisterFoundStreamTraverser::`scalar deleting destructor'
namespace f4m_141b812a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e13828[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSResource_RegisterFoundStreamTraverser_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e13828;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b812a0

// @f4 0x141b817d0
// BSResource::`anonymous namespace'::DevNull::NullStream::DoClose   bsresource.cpp:974
namespace f4m_141b817e0 {
// Does nothing (an empty override or callback).
void DevNull_NullStream_DoClose()
{
}
}   // namespace f4m_141b817e0

// @f4 0x141b81d50
// BSResource::`anonymous namespace'::DevNull::DoMount   bsresource.cpp:989
namespace f4m_141b81d60 {
namespace BSResource {
namespace {

// Null-object resource standing in where a real resource would be. (src: RTTI)
class DevNull {
public:
    virtual int BSResource_DevNull_DoMount();
};

} // namespace
} // namespace BSResource

int BSResource::DevNull::BSResource_DevNull_DoMount()
{
    return 0;
}
}   // namespace f4m_141b81d60

// @f4 0x141b81e40
// BSResource::`anonymous namespace'::DevNull::NullStream::DoOpen   bsresource.cpp:967
namespace f4m_141b81e50 {
int DevNull_NullStream_DoOpen()
{
    return 0;
}
}   // namespace f4m_141b81e50

// @f4 0x141b81e50
// BSResource::`anonymous namespace'::DevNull::NullStream::DoRead   bsresource.cpp:969
namespace f4m_141b81e60 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int DevNull_NullStream_DoRead(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b81e60

// @f4 0x141b81e60
// BSResource::`anonymous namespace'::DevNull::NullStream::DoSeek   bsresource.cpp:971
namespace f4m_141b81e70 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int DevNull_NullStream_DoSeek(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b81e70

// @f4 0x141b81e70
// BSResource::`anonymous namespace'::DevNull::DoTraversePrefix   bsresource.cpp:1004
namespace f4m_141b81e80 {
namespace BSResource {
namespace { class DevNull; }
class LocationTraverser;
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };

// src: RTTI and the modding community virtual interface.
ErrorCode DoTraversePrefix(DevNull*, const char*, LocationTraverser&)
{
    return ErrorCode::kNotExist;
}
}
}   // namespace f4m_141b81e80

// @f4 0x141b81fa0
// BSResource::`anonymous namespace'::DevNull::DoUnmount   bsresource.cpp:991
namespace f4m_141b81fb0 {
// Does nothing (an empty override or callback).
void BSResource_DevNull_DoUnmount()
{
}
}   // namespace f4m_141b81fb0

// @f4 0x141b82020
// BSResource::`anonymous namespace'::DevNull::NullStream::DoWrite   bsresource.cpp:973
namespace f4m_141b82030 {
// A callback that has nothing to give: clears the pointer it is handed in its fourth argument and returns 0.
// The first three arguments are not read.
int DevNull_NullStream_DoWrite(void* a_unused1, void* a_unused2, void* a_unused3, void** a_out)
{
	*a_out = 0;
	return 0;
}
}   // namespace f4m_141b82030

// @f4 0x141b830e0
// BSResource::`anonymous namespace'::GlobalLocations::Register   bsresource.cpp:523
namespace f4m_141b830f0 {
void BSResource_GlobalLocations_FlushPendingMounts(void*, void*, int);
void BSResource_GlobalLocations_Insert(void*, void*, int);

void BSResource_GlobalLocations_Register(void* apArg1, void* apArg2, int apArg3)
{
    BSResource_GlobalLocations_FlushPendingMounts(apArg1, apArg2, apArg3);
    BSResource_GlobalLocations_Insert(apArg1, apArg2, apArg3);
}
}   // namespace f4m_141b830f0
