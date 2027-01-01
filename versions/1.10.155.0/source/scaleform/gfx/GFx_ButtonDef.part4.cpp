#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14231e1c0
// Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::Ptr<Scaleform::GFx::ButtonActionBase>   sf_refcount.h:402
namespace f4m_14231e1d0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14231e1d0

// @f4 0x14231e200
// Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::Ptr<Scaleform::GFx::ButtonActionBase>   sf_refcount.h:397
namespace f4m_14231e210 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14231e210

// @f4 0x14231e240
// Scaleform::GFx::ButtonDef::ButtonDef   gfx_buttondef.cpp:129
namespace f4m_14231e250 {
// src: PC_PDB_2019 0x14231e250 (declaration types; members are read and written at byte offsets)
// Constructor of Scaleform::GFx::ButtonDef (??0ButtonDef@GFx@Scaleform@@QEAA@XZ): Resource and CharacterDef bases inline.

extern uint8_t DAT_142eafc20[];
extern uint8_t DAT_142eeaa40[];

struct AtomicInt14231e250
{
    volatile int32_t Value;

    void Store_Release(int32_t val)
    {
        Value;
        Value;
        Value = val;
    }
};

class Resource14231e250
{
public:
    Resource14231e250()
    {
        vtbl = DAT_142eafc20;
        RefCount.Store_Release(1);
        pLib = 0;
    }

    void* vtbl;
    AtomicInt14231e250 RefCount;
    void* pLib;
};

class CharacterDef14231e250 : public Resource14231e250
{
public:
    CharacterDef14231e250() { Id = 0x40000; }

    uint32_t Id;
};

template <class T>
struct ArrayLH14231e250
{
    void Init()
    {
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    T* Data;
    size_t Size;
    size_t Capacity;
};

struct ButtonRecord14231e250;
struct ButtonAction14231e250;
struct ButtonSoundDef14231e250;

class GFx_ButtonDef_ctor : public CharacterDef14231e250
{
public:
    GFx_ButtonDef_ctor();

    ArrayLH14231e250<ButtonRecord14231e250> ButtonRecords;
    ArrayLH14231e250<ButtonAction14231e250> ButtonActions;
    ButtonSoundDef14231e250* pSound;
    bool Menu;
};

GFx_ButtonDef_ctor::GFx_ButtonDef_ctor()
{
    vtbl = DAT_142eeaa40;
    ButtonRecords.Init();
    ButtonActions.Init();
    pSound = 0;
    Menu = false;
}
}   // namespace f4m_14231e250

// @f4 0x14231e2a0
// Scaleform::GFx::ButtonRecord::ButtonRecord
namespace f4m_14231e2b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned short u4c;
	char pad4e[0x2];
	unsigned int u50;
	unsigned char u54;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned short u4c;
	char pad4e[0x2];
	unsigned int u50;
	unsigned char u54;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Object* GFx_ButtonRecord_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	unsigned __int64 v0 = apArg1->u40;
	if (v0)
	{
	Scaleform_RefCountImpl_AddRef(v0);
	}
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->u4c = (unsigned short)apArg1->u4c;
	apThis->u50 = apArg1->u50;
	apThis->u54 = (unsigned char)apArg1->u54;
	return apThis;
}
}   // namespace f4m_14231e2b0

// @f4 0x14231e340
// Scaleform::GFx::ButtonRecord::ButtonRecord   gfx_buttondef.h:86
namespace f4m_14231e350 {
struct UVTransformBlock {
    float row0[4];
    float row1[4];
    uint8_t member20[0x20];
    void* data;
    uint32_t flags;
    uint32_t unknown4c;
    uint32_t unknown50;
    bool dirty;
};

void Render_Cxform_ctor(void* member);

// src: reasoned name (initializes the two identity rows, the embedded member and the default flags)
UVTransformBlock* UVTransformBlock_Init(UVTransformBlock* block)
{
    block->row0[0] = 1.0f;
    block->row0[1] = 0.0f;
    block->row0[2] = 0.0f;
    block->row0[3] = 0.0f;
    block->row1[0] = 0.0f;
    block->row1[1] = 1.0f;
    block->row1[2] = 0.0f;
    block->row1[3] = 0.0f;
    Render_Cxform_ctor(block->member20);
    block->data = 0;
    block->flags = 0x40000;
    block->dirty = false;
    return block;
}
}   // namespace f4m_14231e350

// @f4 0x14231e390
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy> >
namespace f4m_14231e3a0 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e3a0(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_14231e3a0

// @f4 0x14231e400
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy>::~ArrayData<Scaleform:
namespace f4m_14231e410 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e410(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_14231e410

// @f4 0x14231e470
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Sc   sf_array.h:94
namespace f4m_14231e480 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e480(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_14231e480

// @f4 0x14231e4d0
// Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord,Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord,258>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::GFx::ButtonRecord,Scaleform::Al   sf_array.h:94
namespace f4m_14231e4e0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release(); /* Release */ };
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* pObject;
};
namespace GFx {
class CharacterDef : public RefCountVImpl {};
struct ButtonRecord { uint8_t m_data[0x40]; Ptr<CharacterDef> pCharacterDef; uint64_t m_unk48, m_unk50, m_unk58; };
}
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef GFx::ButtonRecord TFRange;

// src: PC_PDB_2019 0x14231e4e0
template <>
ArrayDataBase<TFRange, AllocatorLH<TFRange, 258>, ArrayDefaultPolicy>::~ArrayDataBase() {
    AllocatorLH<TFRange, 258>::DestructArray(Data, Size);
    AllocatorLH<TFRange, 258>::Free(Data);
}
}   // namespace f4m_14231e4e0

// @f4 0x14231e540
// Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258,Scaleform::ArrayDefaultPolicy>::~ArrayLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258,Scaleform::ArrayDefaultPolicy>
namespace f4m_14231e550 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e550(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace f4m_14231e550

// @f4 0x14231e5c0
// Scaleform::GFx::ButtonDef::~ButtonDef   gfx_buttondef.cpp:134
namespace f4m_14231e5d0 {
struct Allocator_14231e5d0 {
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
    virtual void unk60(void* ptr);
};

struct Object_14231e5d0 {
    void* vtable;
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void** items;
    uint64_t count;
    uint8_t unk48[8];
    void* unk50;
};

extern void* DAT_142eeaa40;
extern void* DAT_142eafc20;
extern Allocator_14231e5d0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_ArrayDataBase_dtor(void* obj);

void GFx_ButtonDef_dtor(Object_14231e5d0* obj)
{
    obj->vtable = &DAT_142eeaa40;
    Scaleform_Memory_pGlobalHeap->unk60(obj->unk50);

    uint64_t count = obj->count;
    void** items = obj->items;
    void** end = items + (count - 1);
    for (uint64_t i = count; i != 0; i--)
    {
        void* item = *end;
        if (item != 0)
            Scaleform_RefCountImpl_Release(item);
        end--;
    }

    Scaleform_Memory_pGlobalHeap->unk60(obj->items);
    Scaleform_ArrayDataBase_dtor(&obj->unk20);
    obj->vtable = &DAT_142eafc20;
}
}   // namespace f4m_14231e5d0

// @f4 0x14231e670
// Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>::`scalar deleting destructor'
namespace f4m_14231e680 {
uint64_t op_delete(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_scalar_deleting_destructor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_14231e680

// @f4 0x14231e6b0
// Scaleform::GFx::ButtonDef::`scalar deleting destructor'
namespace f4m_14231e6c0 {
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
void GFx_ButtonDef_dtor(void* apThis);

void* GFx_ButtonDef_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	GFx_ButtonDef_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14231e6c0

// @f4 0x14231e6f0
// Scaleform::GFx::ButtonRecord::`scalar deleting destructor'
namespace f4m_14231e700 {
uint64_t op_delete(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t GFx_ButtonRecord_scalar_deleting_destructor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_14231e700

// @f4 0x14231e730
// Scaleform::GFx::ButtonDef::AddButtonAction   gfx_buttondef.cpp:279
namespace f4m_14231e740 {
struct GFxRefCounted14231e740;
void Scaleform_RefCountImpl_AddRef(GFxRefCounted14231e740* object) throw();
void Scaleform_RefCountImpl_Release(GFxRefCounted14231e740* object) throw();

// A reference-holding pointer: adds a reference on copy and drops it on destruction.
struct GFxRefPtr14231e740 {
    GFxRefCounted14231e740* object;

    GFxRefPtr14231e740(GFxRefCounted14231e740* p) : object(p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
    }
    GFxRefPtr14231e740(const GFxRefPtr14231e740& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        object = other.object;
    }
    ~GFxRefPtr14231e740()
    {
        if (object)
            Scaleform_RefCountImpl_Release(object);
    }
};

struct GFxRefPtrArray14231e740;
void Scaleform_ArrayDataBase_ResizeNoConstruct(GFxRefPtrArray14231e740* array, const void* heapAddr, uint64_t newSize) throw();

struct GFxRefPtrArray14231e740 {
    GFxRefPtr14231e740* data;
    uint64_t size;
    uint64_t capacity;

    void PushBack(const GFxRefPtr14231e740& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct(this, this, size + 1);
        new (&data[size - 1]) GFxRefPtr14231e740(value);
    }
};

struct GFxObjectOwner14231e740 {
    char unk00[0x38];
    GFxRefPtrArray14231e740 objects;

    void AddObject(GFxRefCounted14231e740* object);
};

// src: reasoned name (appends a referenced object to the owner's array)
void GFxObjectOwner14231e740::AddObject(GFxRefCounted14231e740* object)
{
    GFxRefPtr14231e740 ref(object);
    objects.PushBack(ref);
}
}   // namespace f4m_14231e740

// @f4 0x14231e7a0
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> >::Construct   sf_allocator.h:326
namespace f4m_14231e7b0 {
void Scaleform_RefCountImpl_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_RefCountImpl_AddRef(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_14231e7b0

// @f4 0x14231e900
// Scaleform::ConstructorMov<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase> >::DestructArray   sf_allocator.h:365
namespace f4m_14231e910 {
void Scaleform_RefCountImpl_Release(void* p) throw();

void Scaleform_ConstructorMov_DestructArray(void** items, uint64_t count)
{
    uint64_t i = count;
    void** p = items + (count - 1);
    while (i != 0)
    {
        if (*p)
            Scaleform_RefCountImpl_Release(*p);
        --p;
        --i;
    }
}
}   // namespace f4m_14231e910

// @f4 0x14231e950
// Scaleform::ConstructorMov<Scaleform::GFx::ButtonRecord>::DestructArray   sf_allocator.h:365
namespace f4m_14231e960 {
struct Resource;
struct ResourceEntry;

void Scaleform_RefCountImpl_Release(Resource* resource);

struct EntryReference
{
    Resource* resource;
};

void Scaleform_ConstructorMov_DestructArray_2(ResourceEntry* entries, size_t count)
{
    const size_t entrySize = 0x60;
    const size_t referenceOffset = 0x40;

    if (count != 0)
    {
        uintptr_t address = reinterpret_cast<uintptr_t>(entries) -
                            (entrySize - referenceOffset) + count * entrySize;
        size_t remaining = count;
        do
        {
            Resource* resource = reinterpret_cast<const EntryReference*>(address)->resource;
            if (resource)
                Scaleform_RefCountImpl_Release(resource);
            address -= entrySize;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14231e960

// @f4 0x14231e9a0
// Scaleform::GFx::ButtonDef::GetBoundsLocal   gfx_buttondef.h:142
namespace f4m_14231e9b0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Object* GFx_ButtonDef_GetBoundsLocal(void* context, Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = 0;
    return object;
}
}   // namespace f4m_14231e9b0

// @f4 0x14231e9b0
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14231e9c0 {
// Scaleform_ArrayDataBase_GetCapacity: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_ArrayDataBase_GetCapacity(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_14231e9c0

// @f4 0x14231e9c0
// Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord,Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord,258>,Scaleform::ArrayDefaultPolicy>::GetCapacity   sf_array.h:100
namespace f4m_14231e9d0 {
// Stand-in for the object this getter reads; only the accessed field is known.
struct Unk14231e9d0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the pointer-sized field at offset 0x10.
void* Scaleform_ArrayDataBase_GetCapacity_2(Unk14231e9d0* obj) {
    return obj->unk10;
}
}   // namespace f4m_14231e9d0

// @f4 0x14231e9d0
// Scaleform::GFx::ButtonDef::GetResourceTypeCode   gfx_buttondef.h:167
namespace f4m_14231e9e0 {
int GFx_ButtonDef_GetResourceTypeCode(void* self) { return 33024; }
}   // namespace f4m_14231e9e0

// @f4 0x14231e9e0
// Scaleform::GFx::ButtonDef::GetType   gfx_buttondef.h:138
namespace f4m_14231e9f0 {
int GFx_ButtonDef_GetType(void* self) { return 6; }
}   // namespace f4m_14231e9f0

// @f4 0x14231ead0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy> >   sf_array.h:503
namespace f4m_14231eae0 {
struct RefCounted;

void Scaleform_RefCountImpl_AddRef(RefCounted* object) throw();

// Counted reference: copying it adds a reference to the target.
struct RefPtr
{
    RefCounted* object;

    RefPtr(const RefPtr& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        object = other.object;
    }
};

// Growable array of counted references.
struct RefPtrArray
{
    RefPtr* data;
    uint64_t size;  // 0x08
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(RefPtrArray* array, RefPtrArray* allocator, uint64_t newSize);

// Appends a copy of the reference to the end of the array.
void Scaleform_ArrayBase_PushBack(RefPtrArray* array, const RefPtr& value)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(array, array, array->size + 1);
    new (&array->data[array->size - 1]) RefPtr(value);
}
}   // namespace f4m_14231eae0

// @f4 0x14231eb30
// Scaleform::ArrayData<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_14231eb40 {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack(Object* object, void* const& source)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            Scaleform_RefCountImpl_AddRef(source);
        *last = source;
    }
}
}   // namespace f4m_14231eb40

// @f4 0x14231f480
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14231f490 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class ButtonActionBase;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14231f490
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14231f490

// @f4 0x14231f520
// Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord,Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord,258>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_14231f530 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { struct ButtonRecord { char data[96]; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14231f530
	template <>
	void ArrayDataBase<GFx::ButtonRecord, AllocatorLH<GFx::ButtonRecord, 258>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::ButtonRecord, 258> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ButtonRecord*)Alloc::Realloc(Data, sizeof(GFx::ButtonRecord) * capacity);
			else
				Data = (GFx::ButtonRecord*)Alloc::Alloc(pheapAddr, sizeof(GFx::ButtonRecord) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_14231f530

// @f4 0x14231f5c0
// Scaleform::ArrayData<Scaleform::GFx::ButtonRecord,Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord,258>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_14231f5d0 {
struct DisplayResource;

struct DisplayEntry
{
    float transform[2][4];
    void* resourceState[4];
    DisplayResource* resource;
    uint32_t depthAndFlags;
    uint32_t characterId;
    uint32_t clipDepth;
    bool active;
    uintptr_t renderState;
};

struct DisplayEntryArray
{
    DisplayEntry* entries;
    size_t count;
    size_t capacity;

    void Scaleform_ArrayData_Resize(size_t newCount);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(DisplayEntryArray* array, const void* heapAddress, size_t newCount);
void Scaleform_ConstructorMov_ConstructArray(DisplayEntry* first, size_t count);

void DisplayEntryArray::Scaleform_ArrayData_Resize(size_t newCount)
{
    const size_t oldCount = count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(this, this, newCount);
    if (newCount > oldCount)
        Scaleform_ConstructorMov_ConstructArray(entries + oldCount, newCount - oldCount);
}
}   // namespace f4m_14231f5d0

// @f4 0x14231f610
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>,258>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14231f620 {
extern void Scaleform_RefCountImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_14231f620

// @f4 0x14231f6c0
// Scaleform::ArrayDataBase<Scaleform::GFx::ButtonRecord,Scaleform::AllocatorLH<Scaleform::GFx::ButtonRecord,258>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_14231f6d0 {
extern "C" void Scaleform_RefCountImpl_Release(void* value);
extern "C" void Scaleform_ArrayDataBase_Reserve_2(void* self, void* arg, size_t capacity);

// One 0x60-byte slot of the table.  src: reasoned name
struct Slot {
    char pad00[0x40];
    void* value;            // +0x40
    char pad48[0x18];
};

// The growable table.  src: reasoned name
struct Table {
    Slot* data;             // +0x00
    size_t size;            // +0x08
    size_t capacity;        // +0x10
};

// Resizes the table, tearing down the slots above the new size.  src: reasoned name
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Table* self, void* arg, size_t newSize)
{
    size_t oldSize = self->size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Slot* slot = self->data + count + newSize - 1;
        for (; count != 0; --count) {
            if (slot->value != NULL)
                Scaleform_RefCountImpl_Release(slot->value);
            --slot;
        }

        if (newSize < self->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_2(self, arg, newSize);
        self->size = newSize;
    } else if (newSize > self->capacity) {
        Scaleform_ArrayDataBase_Reserve_2(self, arg, newSize + newSize / 4);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
}   // namespace f4m_14231f6d0

// @f4 0x14231f7a0
// Scaleform::GFx::SkipButtonSoundDef   gfx_buttondef.cpp:142
namespace f4m_14231f7b0 {
namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 Scaleform::GFx::Stream
class Stream
{
public:
    unsigned int ReadUInt(unsigned int bitcount);  // src: PC_PDB_2019 0x1422fbc20

    void Align_14231f7b0()
    {
        UnusedBits = 0;
    }

    void EnsureBufferSize1_14231f7b0()
    {
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer1();
        }
    }

    void EnsureBufferSize_14231f7b0(int size)
    {
        if (static_cast<int>(DataSize - Pos) < size)
        {
            PopulateBuffer(size);
        }
    }

    unsigned char ReadU8_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize1_14231f7b0();
        return pBuffer[Pos++];
    }

    unsigned short ReadU16_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize_14231f7b0(2);
        unsigned short value = static_cast<unsigned short>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return value;
    }

    void SkipU32_14231f7b0()
    {
        Align_14231f7b0();
        EnsureBufferSize_14231f7b0(4);
        Pos += 4;
    }

private:
    bool PopulateBuffer1();  // src: PC_PDB_2019 0x1422fa580
    bool PopulateBuffer(int size);  // src: PC_PDB_2019 0x1422fa590

    char m_pad00[0x29];
    unsigned char UnusedBits;
    char m_pad2A[0x22];
    unsigned int Pos;
    unsigned int DataSize;
    char m_pad54[0xc];
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess
class LoadProcess
{
public:
    Stream* GetStream_14231f7b0()
    {
        return pAltStream ? pAltStream : reinterpret_cast<Stream*>(unk50);
    }

    unsigned short ReadU16_14231f7b0()
    {
        return GetStream_14231f7b0()->ReadU16_14231f7b0();
    }

private:
    char m_pad000[0x50];
    char unk50[0x3c8];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x14231f7b0
void SkipButtonSoundDef(LoadProcess* p)
{
    Stream* in = p->GetStream_14231f7b0();
    for (int i = 0; i < 4; ++i)
    {
        if (p->ReadU16_14231f7b0() == 0)
        {
            continue;
        }
        in->ReadUInt(2);
        in->ReadUInt(1);
        in->ReadUInt(1);
        bool hasEnvelope = in->ReadUInt(1) != 0;
        bool hasLoops = in->ReadUInt(1) != 0;
        bool hasOutPoint = in->ReadUInt(1) != 0;
        if (in->ReadUInt(1) != 0)
        {
            in->SkipU32_14231f7b0();
        }
        if (hasOutPoint)
        {
            in->SkipU32_14231f7b0();
        }
        if (hasLoops)
        {
            in->ReadU16_14231f7b0();
        }
        if (hasEnvelope)
        {
            int pointCount = in->ReadU8_14231f7b0();
            for (int j = 0; j < pointCount; ++j)
            {
                in->SkipU32_14231f7b0();
                in->ReadU16_14231f7b0();
                in->ReadU16_14231f7b0();
            }
        }
    }
}
}
}
}   // namespace f4m_14231f7b0

// @f4 0x142b245a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b245b0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b245b0
