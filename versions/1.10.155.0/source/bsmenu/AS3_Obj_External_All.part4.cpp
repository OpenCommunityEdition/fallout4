#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <type_traits>

// @f4 0x142401520
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:298
namespace f4m_142401530 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char DAT_142f10200;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_external_ExtensionContext_ctor(ConstructedObject* object)
{
    fl_events_EventDispatcher_ctor(object);
    object->vtable = &DAT_142f10200;
    return object;
}
}   // namespace f4m_142401530

// @f4 0x142401550
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:230
namespace f4m_142401560 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f10260[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExtensionContext_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExtensionContext_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f10260;
    return this;
}
}   // namespace f4m_142401560

// @f4 0x142401580
// Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:210
namespace f4m_142401590 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f10180[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExtensionContext_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExtensionContext_ctor_3()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f10180;
    return this;
}
}   // namespace f4m_142401590

// @f4 0x142401610
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::ExternalInterface   as3_obj_external_externalinterface.cpp:244
namespace f4m_142401620 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ff10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExternalInterface_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExternalInterface_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ff10;
    return this;
}
}   // namespace f4m_142401620

// @f4 0x142401640
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::ExternalInterface   as3_obj_external_externalinterface.cpp:37
namespace f4m_142401650 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ff70[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExternalInterface_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExternalInterface_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f0ff70;
    return this;
}
}   // namespace f4m_142401650

// @f4 0x142401820
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::~ExtensionContext
namespace f4m_142401830 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_external_ExtensionContext_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_142401830

// @f4 0x1424018a0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::~ExtensionContext   as3_obj_external_extensioncontext.cpp:181
namespace f4m_1424018b0 {
extern "C" void* DAT_142f100e0;
extern "C" void GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void fl_events_EventDispatcher_dtor(void* self);

struct Cls_1424018b0 {
    void* vtable;
    uint8_t unk08[0x50];
    void* ptr58;
    void* ptr60;
};

extern "C" void fl_external_ExtensionContext_dtor_2(Cls_1424018b0* self)
{
    self->vtable = &DAT_142f100e0;
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p60);
    }
    void* p58 = self->ptr58;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p58) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p58);
    }
    fl_events_EventDispatcher_dtor(self);
}
}   // namespace f4m_1424018b0

// @f4 0x1424018e0
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::~ExternalInterface
namespace f4m_1424018f0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_external_ExternalInterface_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1424018f0

// @f4 0x142401970
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_142401980 {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Reference-counted traits object; RefCount sits at offset 0x20. // src: PDB 1.10.155
struct TraitsRefObject
{
    char pad0[0x20];
    uint32_t RefCount;
};

// Heap object with a vtable; the Free slot sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* ptr);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

// ClassTraits object; the managed object pointer sits at offset 0xc8. // src: PDB 1.10.155
struct ExtensionContextTraits
{
    char pad0[0xc8];
    TraitsRefObject* pObject;
};

// ReleaseInternal of the GC reference-counted base. // src: PDB 1.10.155
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(TraitsRefObject* pObject);
// Traits base destructor. // src: PDB 1.10.155
extern "C" void AS3_Traits_dtor(ExtensionContextTraits* pTraits);

// ClassTraits::fl_external::ExtensionContext scalar deleting destructor. // src: PDB 1.10.155
ExtensionContextTraits* fl_external_ExtensionContext_scalar_deleting_destructor(ExtensionContextTraits* this_ptr, int flags)
{
    TraitsRefObject* pObject = this_ptr->pObject;
    if (pObject != nullptr)
    {
        if (((uintptr_t)pObject & 1) != 0)
        {
            this_ptr->pObject = (TraitsRefObject*)((char*)pObject - 1);
        }
        else
        {
            uint32_t refCount = pObject->RefCount;
            if ((refCount & 0x3fffffu) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
    }
    AS3_Traits_dtor(this_ptr);
    if ((flags & 1) != 0)
    {
        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        heap->vtable->Free(heap, this_ptr);
    }
    return this_ptr;
}
}   // namespace f4m_142401980

// @f4 0x1424019e0
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_1424019f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_external_ExtensionContext_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424019f0

// @f4 0x142401a20
// Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_142401a30 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_142401a30(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142401a30

// @f4 0x142401a60
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_142401a70 {
extern char DAT_142f100e0;
extern void* Scaleform_Memory_pGlobalHeap;

void GFx_ASStringNode_ReleaseNode(void* object);
void fl_events_EventDispatcher_dtor(void* object);

struct Owner_142401a70;

struct RefCountedBlock_142401a70 {
    char pad00[0x18];
    int refCount;
};

struct Subsystem_142401a70 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* object);
};

struct Owner_142401a70 {
    void* vtable;
    char pad08[0x50];
    RefCountedBlock_142401a70* block58;
    RefCountedBlock_142401a70* block60;
};

Owner_142401a70* fl_external_ExtensionContext_scalar_deleting_destructor_3(Owner_142401a70* self, int freeFlags)
{
    self->vtable = (void*)&DAT_142f100e0;

    RefCountedBlock_142401a70* block60 = self->block60;
    if (--block60->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(block60);
    }

    RefCountedBlock_142401a70* block58 = self->block58;
    if (--block58->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(block58);
    }

    fl_events_EventDispatcher_dtor(self);

    if (freeFlags & 1) {
        Subsystem_142401a70* subsystem = (Subsystem_142401a70*)Scaleform_Memory_pGlobalHeap;
        subsystem->unk60(self);
    }

    return self;
}
}   // namespace f4m_142401a70

// @f4 0x142401ad0
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::`scalar deleting destructor'
namespace f4m_142401ae0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_external_ExternalInterface_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142401ae0

// @f4 0x142401b40
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::`scalar deleting destructor'
namespace f4m_142401b50 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_external_ExternalInterface_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142401b50

// @f4 0x142401d50
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::actionScriptDataGet   as3_obj_external_extensioncontext.cpp:56
namespace f4m_142401d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_actionScriptDataGet()
{
}
}   // namespace f4m_142401d60

// @f4 0x142401d60
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::actionScriptDataSet   as3_obj_external_extensioncontext.cpp:80
namespace f4m_142401d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_actionScriptDataSet()
{
}
}   // namespace f4m_142401d70

// @f4 0x142401dc0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::call   as3_obj_external_extensioncontext.cpp:101
namespace f4m_142401dd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_call()
{
}
}   // namespace f4m_142401dd0

// @f4 0x142401fe0
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::createExtensionContext   as3_obj_external_extensioncontext.cpp:235
namespace f4m_142401ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_createExtensionContext()
{
}
}   // namespace f4m_142401ff0

// @f4 0x142401ff0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::dispose   as3_obj_external_extensioncontext.cpp:158
namespace f4m_142402000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_dispose()
{
}
}   // namespace f4m_142402000

// @f4 0x142402000
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::getExtensionDirectory   as3_obj_external_extensioncontext.cpp:260
namespace f4m_142402010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_getExtensionDirectory()
{
}
}   // namespace f4m_142402010
