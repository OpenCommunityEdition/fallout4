#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <xlocale>
#include "BSTArray.h"

// @f4 0x1424778f0
// Scaleform::ConstructAlt<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> >   sf_allocator.h:80
namespace f4m_142477900 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct HandleSlot_142477900
{
    void* value;
};

HandleSlot_142477900* Scaleform_ConstructAlt(HandleSlot_142477900* destination, HandleSlot_142477900* source)
{
    if (destination != nullptr)
    {
        if (source->value != nullptr)
            Scaleform_RefCountImpl_AddRef(source->value);

        destination->value = source->value;
        return destination;
    }

    return nullptr;
}
}   // namespace f4m_142477900

// @f4 0x142477950
// Scaleform::DestructArray<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive> >   sf_allocator.h:119
namespace f4m_142477960 {
void Scaleform_RefCountImpl_Release(void* object);

void Scaleform_DestructArray(void** items, uint64_t count)
{
    if (count == 0)
        return;
    void** cursor = items;
    do {
        void* item = *cursor;
        if (item != 0)
            Scaleform_RefCountImpl_Release(item);
        cursor += 1;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142477960

// @f4 0x1424779a0
// Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::Ptr<Scaleform::Render::TextLayerPrimitive>   sf_refcount.h:402
namespace f4m_1424779b0 {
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
}   // namespace f4m_1424779b0

// @f4 0x1424779e0
// Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::Ptr<Scaleform::Render::TextLayerPrimitive>   sf_refcount.h:397
namespace f4m_1424779f0 {
struct Resource;

struct ResourceReference
{
    Resource* resource;
};

void Scaleform_RefCountImpl_AddRef(Resource* resource);

ResourceReference* Scaleform_Ptr_ctor_2(ResourceReference* result, Resource* resource)
{
    if (resource)
        Scaleform_RefCountImpl_AddRef(resource);
    result->resource = resource;
    return result;
}
}   // namespace f4m_1424779f0

// @f4 0x142477a50
// Scaleform::Render::SortKey::SortKey   render_textprimitivebundle.cpp:696
namespace f4m_142477a60 {
// A sort key keeps a pointer to its text-type implementation and an opaque data word.
struct SortKeyVtable {
    void* reserved;
    void (*initialize)(void* object, int flags);
};

struct SortKeyInterface {
    SortKeyVtable* vtable;
};

struct SortKey {
    SortKeyInterface* pImpl;
    void* Data;
};

extern SortKeyInterface Render_SKI_TextPrimitive_Instance;
extern SortKeyInterface Render_SKI_TextPrimitive_Instance3D;

// src: PC_PDB_2019 0x142477a60
SortKey* Render_SortKey_ctor(SortKey* self, int textType, bool is3D) {
    self->Data = nullptr;
    if (!is3D) {
        self->pImpl = &Render_SKI_TextPrimitive_Instance;
        Render_SKI_TextPrimitive_Instance.vtable->initialize(&Render_SKI_TextPrimitive_Instance, 0);
    } else {
        self->pImpl = &Render_SKI_TextPrimitive_Instance3D;
        Render_SKI_TextPrimitive_Instance3D.vtable->initialize(&Render_SKI_TextPrimitive_Instance3D, 0);
    }
    return self;
}
}   // namespace f4m_142477a60

// @f4 0x142477ab0
// Scaleform::Render::TextLayerPrimitive::TextLayerPrimitive   render_textprimitivebundle.h:53
namespace f4m_142477ac0 {
// The engine's refcount-base constructor at +0x00 (called, not inlined).
// src: traced callee
extern "C" void Render_Primitive_ctor(void* self, void* a2, void* a3);

// The primary base: the refcounted core object; its first slot holds the
// primary interface table.  src: reasoned name
struct RefCountedCore {
    void* table;     // 0x00
    uint64_t pad08;  // 0x08

    RefCountedCore(void* a, void* b) { Render_Primitive_ctor(this, a, b); }
};

// The secondary base at +0x10: its first slot holds the secondary interface
// table and its int member sits at +0x50 (absolute +0x60).
// src: reasoned name (layout from the constructor's stores)
struct InterfaceBase {
    void* table;           // 0x00 (absolute +0x10)
    uint8_t pad008[0x48];  // 0x08
    int value;             // 0x50 (absolute +0x60)

    InterfaceBase(int f) : value(f) {}
};

// The two interface tables the object installs.  The primary table's first
// entry is the deleting destructor at 0x142477e30; the secondary table holds
// the adjustor thunk at 0x142477da4.  src: reasoned name (constructor targets)
extern "C" void* DAT_14302b540;
extern "C" void* DAT_14302b548;

// Installs both interface tables into the object's two slots, after the
// refcount core and the interface base are initialized.
// src: reasoned name
struct InterfaceInstaller {
    InterfaceInstaller(RefCountedCore* primary, InterfaceBase* secondary)
    {
        primary->table = &DAT_14302b540;
        secondary->table = &DAT_14302b548;
    }
};

// The 0x80-byte object built by the factory at 0x142478ad0: the two bases,
// then three pointer fields at +0x68.  src: reasoned name
struct BuiltObject : RefCountedCore, InterfaceBase, InterfaceInstaller {
    void* field68;  // 0x68
    void* field70;  // 0x70
    void* field78;  // 0x78

    BuiltObject(void* a, int f, void* b);
};

// Builds the object: core constructor with the two pointers, the interface
// base's int, both interface tables, then the three null fields.
// src: reasoned name
BuiltObject::BuiltObject(void* a, int f, void* b)
    : RefCountedCore(a, b), InterfaceBase(f),
      InterfaceInstaller(static_cast<RefCountedCore*>(this), static_cast<InterfaceBase*>(this)),
      field68(NULL), field70(NULL), field78(NULL)
{
}
}   // namespace f4m_142477ac0

// @f4 0x142477b00
// Scaleform::Render::TextPrimitiveBundle::TextPrimitiveBundle   render_textprimitivebundle.cpp:399
namespace f4m_142477b10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    void* m38; // +0x38
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern unsigned char DAT_142f00910[];
extern unsigned char DAT_14302b560[];
extern unsigned char DAT_14302b580[];
void Render_Bundle_UpdateChain(Object*, int);

Object* Render_TextPrimitiveBundle_ctor(Object* apArg1)
{
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = DAT_142f00910;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m30 = 1;
    apArg1->m34 = 0;
    Render_Bundle_UpdateChain(apArg1, 0);
    apArg1->m30 = 1;
    (&apArg1->m0)[0] = DAT_14302b560;
    apArg1->m38 = DAT_14302b580;
    (&apArg1->m40)[0] = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_142477b10

// @f4 0x142477b70
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::~ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>   render_containers.h:1222
namespace f4m_142477b80 {
extern void* Scaleform_Memory_pGlobalHeap;

struct Released_142477b80 {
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
    virtual void unk60(void* arg);
};

struct InlineRefHandle_142477b80 {
    uint64_t count;
    union {
        void* inlineItems[2];
        struct {
            void** items;
        } heap;
    };
};

void Scaleform_RefCountImpl_Release(void* item);

void Render_ArrayReserveLH_Mov_dtor(InlineRefHandle_142477b80* container)
{
    uint64_t count = container->count;
    void** items = count > 2 ? container->heap.items : container->inlineItems;

    while (count != 0) {
        if (*items != 0)
            Scaleform_RefCountImpl_Release(*items);
        items++;
        count--;
    }

    if (container->count > 2)
        ((Released_142477b80*)Scaleform_Memory_pGlobalHeap)->unk60(container->heap.items);
}
}   // namespace f4m_142477b80

// @f4 0x142477c20
// Scaleform::Render::TextLayerPrimitive::~TextLayerPrimitive
namespace f4m_142477c30 {
class Type_146577eb0;
struct Object;

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

struct Object
{
	char pad00[0x68];
	unsigned __int64 u68;
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Render_Primitive_dtor(Object*);

void Render_TextLayerPrimitive_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u68;
	Scaleform_Memory_pGlobalHeap->V12(v0);
	Render_Primitive_dtor(apThis);
}
}   // namespace f4m_142477c30

// @f4 0x142477c50
// Scaleform::Render::TextPrimitiveBundle::~TextPrimitiveBundle   render_textprimitivebundle.cpp:402
namespace f4m_142477c60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x20];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    void* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eeb0a8[];
extern unsigned char DAT_142f00910[];
extern unsigned char DAT_14302b560[];
extern unsigned char DAT_14302b580[];
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Render_ArrayReserveLH_Mov_dtor(void*);

void Render_TextPrimitiveBundle_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14302b560;
    apArg1->m38 = DAT_14302b580;
    if (apArg1->m58 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m58);
    }
    Render_ArrayReserveLH_Mov_dtor(&apArg1->m40);
    apArg1->m38 = DAT_142eeb0a8;
    apArg1->m0 = DAT_142f00910;
    Scaleform_Memory_pGlobalHeap->vf12((&apArg1->m10)[0]);
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_142477c60

// @f4 0x142477cc0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,67>::operator new   sf_refcount.h:223
namespace f4m_142477cd0 {
struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern VTableObject* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(uint64_t object, uint64_t source)
{
    uint32_t code = 0x43;
    Scaleform_Memory_pGlobalHeap->unknown070(source, object, &code);
}
}   // namespace f4m_142477cd0

// @f4 0x142477cf0
// Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::operator=   sf_refcount.h:462
namespace f4m_142477d00 {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_op_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        Scaleform_RefCountImpl_Release(value1);
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    return arg1;
}
}   // namespace f4m_142477d00

// @f4 0x142477db0
// Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>::`scalar deleting destructor'
namespace f4m_142477dc0 {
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
}   // namespace f4m_142477dc0

// @f4 0x142477df0
// Scaleform::Render::SKI_TextPrimitive::`scalar deleting destructor'
namespace f4m_142477e00 {
void op_delete(void *object);

extern void *DAT_142f008a0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Render_SKI_TextPrimitive_scalar_deleting_destructor(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f008a0;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142477e00

// @f4 0x142477e20
// Scaleform::Render::TextLayerPrimitive::`scalar deleting destructor'
namespace f4m_142477e30 {
extern void* Scaleform_Memory_pGlobalHeap;

void Render_Primitive_dtor(void* pPrimitive);

void* Render_TextLayerPrimitive_scalar_deleting_destructor(void* pTextLayerPrimitive, uint32_t flags)
{
    void** pHeap = *(void***)Scaleform_Memory_pGlobalHeap;
    ((void (*)(void*, void*))pHeap[0x60 / 8])(Scaleform_Memory_pGlobalHeap, *(void**)((char*)pTextLayerPrimitive + 0x68));
    Render_Primitive_dtor(pTextLayerPrimitive);
    if (flags & 1)
    {
        pHeap = *(void***)Scaleform_Memory_pGlobalHeap;
        ((void (*)(void*, void*))pHeap[0x60 / 8])(Scaleform_Memory_pGlobalHeap, pTextLayerPrimitive);
    }
    return pTextLayerPrimitive;
}
}   // namespace f4m_142477e30

// @f4 0x142477e70
// Scaleform::Render::TextPrimitiveBundle::`scalar deleting destructor'
namespace f4m_142477e80 {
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
void Render_TextPrimitiveBundle_dtor(void* apThis);

void* Render_TextPrimitiveBundle_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_TextPrimitiveBundle_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142477e80

// @f4 0x142477eb0
// Scaleform::Render::TextLayerPrimitive::AddEntry   render_textprimitivebundle.cpp:338
namespace f4m_142477ec0 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;

	struct ArrayDefaultPolicy
	{
		UPInt GetCapacity() const { return Capacity; }

		UPInt Capacity;
	};

	template <class T, int SID>
	struct AllocatorLH
	{
		static void Construct(void* p, const T& source) { ::new (p) T(source); }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		typedef T ValueType;

		void Reserve(const void* pheapAddr, UPInt newCapacity);

		void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
		{
			UPInt oldSize = Size;
			if (newSize < oldSize)
			{
				if (newSize < (Policy.GetCapacity() >> 1))
				{
					Reserve(pheapAddr, newSize);
				}
			}
			else if (newSize > Policy.GetCapacity())
			{
				Reserve(pheapAddr, newSize + (newSize >> 2));
			}
			Size = newSize;
		}

		ValueType* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void PushBack(const T& val)
		{
			this->ResizeNoConstruct(this, this->Size + 1);
			Allocator::Construct(this->Data + this->Size - 1, val);
		}
	};

	template <class ArrayData>
	class ArrayBase
	{
	public:
		typedef typename ArrayData::ValueType ValueType;

		void PushBack(const ValueType& val) { Data.PushBack(val); }

		ArrayData Data;
	};

	template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
	class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
	{
	};

	namespace Render
	{
		class Mesh;
		class BundleEntry;

		class MatrixPoolImpl
		{
		public:
			class HMatrix
			{
			public:
				void* pHandle;
			};
		};

		class Primitive
		{
		public:
			unsigned int GetMeshCount() const { return static_cast<unsigned int>(MeshCount); }
			bool Insert(unsigned int index, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m);

			unsigned char pad00[0x48];
			UPInt MeshCount;
			unsigned char pad50[0x60 - 0x50];
		};

		enum TextLayerType
		{
		};

		class TextLayerPrimitive : public Primitive
		{
		public:
			bool AddEntry(BundleEntry* e, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m);

			TextLayerType Type;
			ArrayLH<BundleEntry*> Entries;
		};
	}
}

// src: PC_PDB_2019 0x142477ec0
bool Scaleform::Render::TextLayerPrimitive::AddEntry(BundleEntry* e, Mesh* pmesh, const MatrixPoolImpl::HMatrix& m)
{
	if (Insert(GetMeshCount(), pmesh, m))
	{
		Entries.PushBack(e);
		return true;
	}
	return false;
}
}   // namespace f4m_142477ec0

// @f4 0x142477f50
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::Clear   render_containers.h:1292
namespace f4m_142477f60 {
extern void* Scaleform_Memory_pGlobalHeap;

struct Released_142477f60 {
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
    virtual void unk60(void* arg);
};

struct InlineRefHandle_142477f60 {
    uint64_t count;
    union {
        void* inlineItems[2];
        struct {
            void** items;
        } heap;
    };
};

void Scaleform_RefCountImpl_Release(void* item);

void Render_ArrayReserveLH_Mov_Clear(InlineRefHandle_142477f60* container)
{
    uint64_t count = container->count;
    void** items = count > 2 ? container->heap.items : container->inlineItems;

    while (count != 0) {
        if (*items != 0)
            Scaleform_RefCountImpl_Release(*items);
        items++;
        count--;
    }

    if (container->count > 2)
        ((Released_142477f60*)Scaleform_Memory_pGlobalHeap)->unk60(container->heap.items);

    container->count = 0;
}
}   // namespace f4m_142477f60

// @f4 0x142477fd0
// Scaleform::Ptr<Scaleform::Render::MaskPrimitive>::Clear   sf_refcount.h:521
namespace f4m_142477fe0 {
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

void Scaleform_Ptr_Clear(ObjectSlot* slot)
{
    void* object = slot->object;
    if (object)
        Scaleform_RefCountImpl_Release(object);
    slot->object = 0;
}
}   // namespace f4m_142477fe0

// @f4 0x142478000
// Scaleform::Render::TextPrimitiveBundle::Draw   render_textprimitivebundle.h:80
namespace f4m_142478010 {
struct Source_142478010 {
    char pad[0x38];
    char member;            // 0x38
};

struct Pair_142478010 {
    Pair_142478010(void* p) : first(p), second(0) {}
    void* first;
    void* second;
};

struct Sink_142478010 {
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void Accept(Pair_142478010* pair);     // slot 33
};

void Render_TextPrimitiveBundle_Draw(Source_142478010* source, Sink_142478010* sink) {
    Pair_142478010 pair(source ? &source->member : 0);
    sink->Accept(&pair);
}
}   // namespace f4m_142478010

// @f4 0x142478040
// Scaleform::Render::SKI_TextPrimitive::DrawBundleEntry   render_textprimitivebundle.cpp:679
namespace f4m_142478050 {
struct Obj142478050_V {
    char pad_0[0x38];
    char field_38;
};

struct Obj142478050_A {
    char pad_0[0x28];
    Obj142478050_V *p28;
};

struct Obj142478050_B;

struct Obj142478050_StackArg {
    void *p0;
    void *p8;
};

struct Obj142478050_BVtbl {
    char pad_0[0x108];
    void (*fn108)(Obj142478050_B *, Obj142478050_StackArg *);
};

struct Obj142478050_B {
    Obj142478050_BVtbl *vtbl;
};

struct Obj142478050_C {
    char pad_0[0x50];
    Obj142478050_B *p50;
};

void Render_SKI_TextPrimitive_DrawBundleEntry(void *a1, void *a2, Obj142478050_A *a3, Obj142478050_C *a4)
{
    Obj142478050_V *v = a3->p28;
    if (v) {
        Obj142478050_B *obj = a4->p50;
        Obj142478050_StackArg arg;
        arg.p0 = &v->field_38;
        Obj142478050_BVtbl *vtbl = obj->vtbl;
        arg.p8 = 0;
        vtbl->fn108(obj, &arg);
    }
}
}   // namespace f4m_142478050

// @f4 0x142478080
// Scaleform::Render::TextEmitBuffer::EmitPrimitive   render_textprimitivebundle.cpp:267
namespace f4m_142478090 {
struct Element_142478090
{
    char unk00[0x60];
    int32_t kind;                            
};

struct Container_142478090
{
    char unk00[0x40];
    uint64_t count;                          
    Element_142478090** data;                
    uint64_t unk50;                          
    void* unk58;                             
};

struct Range_142478090
{
    void* unk00;                             
    char unk08[0x20];
    uint64_t position;                       
    char unk30[0x10];
    uint64_t unk40;                          
};

struct State_142478090
{
    void* unk00;                             
    Container_142478090* container;          
    uint64_t index;                          
    int32_t phase;                           
    uint64_t unk20;                          
};

struct Object_142478090
{
    void** vtbl;                             
};

typedef void (*CallbackStartMethod_142478090)(Object_142478090* self, void* context);
typedef void (*CallbackMethod_142478090)(Object_142478090* self);

extern "C" void Render_Primitive_emitToHAL(Element_142478090* element, Element_142478090* owner, uint64_t* context, uint64_t* result, Object_142478090* callback);

void Render_TextEmitBuffer_EmitPrimitive(State_142478090* state, Range_142478090* range, Object_142478090* callback)
{
    uint64_t bound;
    bool finished = true;
    if (state->unk00 != range->unk00) {
        bound = state->container->count;
    } else {
        bound = range->position;
        if (bound < state->container->count) {
            ++bound;
            finished = false;
        }
    }

    if (state->index < bound) {
        do {
            Container_142478090* container = state->container;
            Element_142478090** elements;
            if (container->count > 2)
                elements = container->data;
            else
                elements = (Element_142478090**)&container->data;

            Element_142478090* element = elements[state->index];
            int32_t kind = element->kind;
            if (kind >= 11) {
                if (kind == 11) {
                    if (state->phase == 0 && container->unk58 != 0) {
                        ((CallbackStartMethod_142478090)callback->vtbl[0x24])(callback, container->unk58);
                        state->phase = 1;
                    }
                } else if (state->phase == 1) {
                    ((CallbackMethod_142478090)callback->vtbl[0x25])(callback);
                    state->phase = 2;
                }
            }
            Render_Primitive_emitToHAL(element, element, &range->unk40, &state->unk20, callback);
            ++state->index;
        } while (state->index < bound);
    }

    if (finished) {
        if (state->phase != 0) {
            ((CallbackMethod_142478090)callback->vtbl[0x26])(callback);
            state->phase = 0;
        }
        state->unk00 = 0;
    } else {
        --state->index;
    }
}
}   // namespace f4m_142478090

// @f4 0x1424781c0
// Scaleform::Render::TextPrimitiveBundle::EmitToHAL   render_textprimitivebundle.cpp:464
namespace f4m_1424781d0 {
class Owner;

struct OwnerBase0
{
    virtual ~OwnerBase0();

    uint8_t unk08[0x30];
};

struct DrawContext;

class OwnerInterface
{
public:
    virtual ~OwnerInterface();
    virtual void Render_TextPrimitiveBundle_EmitToHAL(const void* key, DrawContext* context);
};

class Owner : public OwnerBase0, public OwnerInterface
{
public:
    virtual void Render_TextPrimitiveBundle_EmitToHAL(const void* key, DrawContext* context);
};

// Per-key cache of the owner being drawn.
struct OwnerCache
{
    const void* key;
    Owner* owner;
    void* unk10;
    uint32_t unk18;
    void* unk20;
};

struct DrawContext
{
    void* unk00;
    uint8_t unk08[0x28];
    uint32_t skip;
    uint8_t unk34[0x14];
    uint8_t unk48[0xc0];
    OwnerCache cache;
};

void Render_TextEmitBuffer_EmitPrimitive(OwnerCache* cache, void* data, void* first);

void Owner::Render_TextPrimitiveBundle_EmitToHAL(const void* key, DrawContext* context)
{
    if (context->skip != 0)
        return;
    OwnerCache& cache = context->cache;
    void* data = context->unk48;
    if (key != cache.key)
    {
        cache.key = key;
        cache.owner = this;
        cache.unk10 = 0;
        cache.unk18 = 0;
        cache.unk20 = 0;
    }
    Render_TextEmitBuffer_EmitPrimitive(&cache, data, context->unk00);
}
}   // namespace f4m_1424781d0

// @f4 0x142478200
// Scaleform::Render::TextEmitBuffer::EndEmitting   render_textprimitivebundle.cpp:131
namespace f4m_142478210 {
struct Obj {
    void* m_value;
};

void Render_TextEmitBuffer_EndEmitting(Obj* self) { self->m_value = 0; }
}   // namespace f4m_142478210

// @f4 0x142478210
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::GetAllocSize   render_containers.h:1144
namespace f4m_142478220 {
void* Render_ArrayReserveLH_Mov_GetAllocSize(void* p)
{
    return (void*)(((size_t)p + 3) & ~((size_t)3));
}
}   // namespace f4m_142478220

// @f4 0x142478220
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::GetBuffer   render_containers.h:1301
namespace f4m_142478230 {
uint64_t Render_ArrayReserveLH_Mov_GetBuffer(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 <= 2)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    return arg1 + 0x8;
}
}   // namespace f4m_142478230

// @f4 0x142478230
// Scaleform::Render::TextMeshProvider::GetBundle   render_textmeshprovider.h:430
namespace f4m_142478240 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* Render_TextMeshProvider_GetBundle(Obj* self) { return self->m_value; }
}   // namespace f4m_142478240

// @f4 0x142478240
// Scaleform::Render::RQEmitBuffer::GetItem   render_queue.h:157
namespace f4m_142478250 {
// Wrapper around a single pointer.
struct PointerHolder
{
    void* pointer;

    void* Render_RQEmitBuffer_GetItem() const;
};

// Returns the held pointer.
void* PointerHolder::Render_RQEmitBuffer_GetItem() const
{
    return pointer;
}
}   // namespace f4m_142478250

// @f4 0x142478250
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::GetSize   render_containers.h:1299
namespace f4m_142478260 {
__int64 Render_ArrayReserveLH_Mov_GetSize(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142478260

// @f4 0x142478260
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::InsertAt   render_containers.h:1240
namespace f4m_142478270 {
struct Obj_142478270 { void* field; };

Obj_142478270* Render_ArrayReserveLH_Mov_insertSpot(void* a, void* b) throw();
void Scaleform_RefCountImpl_AddRef(void* p) throw();

bool Render_ArrayReserveLH_Mov_InsertAt(void* a, void* b, void** value)
{
    Obj_142478270* slot = Render_ArrayReserveLH_Mov_insertSpot(a, b);
    if (slot) {
        if (*value)
            Scaleform_RefCountImpl_AddRef(*value);
        slot->field = *value;
        return true;
    }
    return false;
}
}   // namespace f4m_142478270

// @f4 0x1424782b0
// Scaleform::Render::TextPrimitiveBundle::InsertEntry   render_textprimitivebundle.cpp:406
namespace f4m_1424782c0 {
void Render_Bundle_InsertEntry();

void Render_TextPrimitiveBundle_InsertEntry(void)
{
    Render_Bundle_InsertEntry();
    return;
}
}   // namespace f4m_1424782c0

// @f4 0x1424782c0
// Scaleform::Render::TextMeshProvider::Pin   render_textmeshprovider.h:427
namespace f4m_1424782d0 {
// Object whose only known field is the 64-bit counter at 0x88.
struct Unk1424782d0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    unsigned __int64 unk88;
};

static_assert(offsetof(Unk1424782d0, unk88) == 0x88, "counter must sit at 0x88");

// Increments the counter at 0x88.
void Render_TextMeshProvider_Pin(Unk1424782d0* object)
{
    ++object->unk88;
}
}   // namespace f4m_1424782d0

// @f4 0x1424782d0
// Scaleform::Render::TextLayerPrimitive::PinEntryBatches   render_textprimitivebundle.cpp:373
namespace f4m_1424782e0 {
namespace Scaleform {
namespace Render {

class TextMeshProvider {
public:
    uint64_t Slot00;
    uint64_t Slot08;
    uint64_t Slot10;
    uint64_t Slot18;
    uint64_t Slot20;
    uint64_t Slot28;
    uint64_t Slot30;
    uint64_t Slot38;
    uint64_t Slot40;
    uint64_t Slot48;
    uint64_t Slot50;
    uint64_t Slot58;
    uint64_t Slot60;
    uint64_t Slot68;
    uint64_t Slot70;
    uint64_t Slot78;
    uint64_t Slot80;
    uint64_t PinCount;
};

struct TreeCacheText {
    TextMeshProvider* GetMeshProvider();
};

struct BundleEntry {
    BundleEntry* pNextPattern;
    BundleEntry* pChain;
    uint16_t ChainHeight;
    uint16_t IndexHint;
    uint32_t Reserved0;
    void* Key0;
    void* Key1;
    void* pBundle;
    void* Reserved30;
    TreeCacheText* pSourceNode;
};

struct Primitive {
    void* Slot00;
    void* Slot08;
    void* Slot10;
    void* Slot18;
    void* Slot20;
    void* Slot28;
    void* Slot30;
    void* Slot38;
    void* Slot40;
    void* Slot48;
    void* Slot50;
    void* Slot58;
};

struct TextLayerPrimitive : Primitive {
    int Type;
    int Reserved64;
    BundleEntry** Data;
    uint64_t Size;
    uint64_t Capacity;

    void PinEntryBatches();
};

// src: PC_PDB_2019 0x1424782e0
void TextLayerPrimitive::PinEntryBatches()
{
    for (uint64_t i = 0; i < Size; ++i) {
        BundleEntry* entry = Data[i];
        TreeCacheText* node = entry->pSourceNode;
        TextMeshProvider* provider = node->GetMeshProvider();
        ++provider->PinCount;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424782e0

// @f4 0x142478320
// Scaleform::Render::TextPrimitiveBundle::Prepare   render_textprimitivebundle.cpp:453
namespace f4m_142478330 {
extern uint64_t Render_TextPrepareBuffer_ProcessPrimitive(uint64_t, uint64_t);
extern void Render_TextPrimitiveBundle_startPrimitive(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Render_TextPrimitiveBundle_Prepare(int64_t argument1,int64_t argument2,int64_t argument3,uint8_t argument4)
{
  uint64_t value1;

  if (*(int *)(argument3 + 0x2c) != 0) {
    return 0;
  }
  if (argument2 != *(int64_t *)(argument3 + 0x48)) {
    Render_TextPrimitiveBundle_startPrimitive((uint64_t)(argument1 + -0x38), (uint64_t)(argument2), (uint64_t)(argument3 + 0x48), (uint64_t)(argument3));
  }
  value1 = Render_TextPrepareBuffer_ProcessPrimitive((uint64_t)(argument3 + 0x48), (uint64_t)(argument4));
  return value1;
}
}   // namespace f4m_142478330

// @f4 0x142478370
// Scaleform::Render::TextPrepareBuffer::ProcessPrimitive   render_textprimitivebundle.cpp:221
namespace f4m_142478380 {
namespace Scaleform { namespace Render {

class HAL;
class MeshCache;
class TreeCacheText;
class TextPrepareBuffer;
class RenderQueueItem {
public:
    enum QIPrepareResult { QIP_Done, QIP_NeedCache };
};
class RQPrepareBuffer {
    RenderQueueItem* pItem;
public:
    void SetItem(RenderQueueItem* item) { pItem = item; }
};
class PrimitivePrepareBuffer : public RQPrepareBuffer {};
class PrimitiveEmitBuffer;
class TextEmitBuffer {
public:
    PrimitiveEmitBuffer* GetPrimitiveBuffer()
    {
        return reinterpret_cast<PrimitiveEmitBuffer*>(reinterpret_cast<char*>(this) + 0x20);
    }
};
class Primitive {
    friend class TextPrepareBuffer;
protected:
    RenderQueueItem::QIPrepareResult prepare(void* data, PrimitivePrepareBuffer* prepareBuffer,
                                             PrimitiveEmitBuffer* emitBuffer, HAL* hal,
                                             MeshCache* cache, bool waitForCache);
};
class TextLayerPrimitive : public Primitive {};

template<class T, size_t InlineCapacity> class ArrayReserveLH_Mov {
    size_t Size;
    union {
        T Inline[InlineCapacity];
        T* Dynamic;
    } Data;
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const
    {
        return (Size > InlineCapacity ? Data.Dynamic : Data.Inline)[index];
    }
};

class TextPrimitiveBundle {
    friend class TextPrepareBuffer;
    void clearBatchLayers();
    void Render_TextPrimitiveBundle_unpinLayerBatches(); // Unpin all layer batches.

    const ArrayReserveLH_Mov<TextLayerPrimitive*, 2>& GetLayers() const
    {
        return *reinterpret_cast<const ArrayReserveLH_Mov<TextLayerPrimitive*, 2>*>(
            reinterpret_cast<const char*>(this) + 0x40);
    }
};

class TextPrepareBuffer : public RQPrepareBuffer {
    TextEmitBuffer* pEmitBuffer;
    HAL* pHal;
    MeshCache* pCache;
    TextPrimitiveBundle* pBundle;
    size_t ProcessingLayer;
    bool LayersPinned;
    bool LayersFinished;
    TreeCacheText* pRemainingTextFields;
    PrimitivePrepareBuffer PPBuffer;

    void addTextFieldLayers(bool start);
public:
    RenderQueueItem::QIPrepareResult ProcessPrimitive(bool waitForCache);
};

// src: reasoned from the registered method and text queue call sites
RenderQueueItem::QIPrepareResult TextPrepareBuffer::ProcessPrimitive(bool waitForCache)
{
    if (LayersFinished) {
        PPBuffer.SetItem(nullptr);
        pBundle->clearBatchLayers();
        addTextFieldLayers(false);
        LayersFinished = false;
        ProcessingLayer = 0;
    }
    for (; ProcessingLayer < pBundle->GetLayers().GetSize(); ++ProcessingLayer) {
        TextLayerPrimitive* layer = pBundle->GetLayers()[ProcessingLayer];
        if (layer->prepare(layer, &PPBuffer, pEmitBuffer->GetPrimitiveBuffer(), pHal, pCache,
                           waitForCache) == RenderQueueItem::QIP_NeedCache)
            return RenderQueueItem::QIP_NeedCache;
    }
    if (LayersPinned) {
        pBundle->Render_TextPrimitiveBundle_unpinLayerBatches();
        LayersPinned = false;
    }
    if (pRemainingTextFields) {
        LayersFinished = true;
        return RenderQueueItem::QIP_NeedCache;
    }
    return RenderQueueItem::QIP_Done;
}

}}
}   // namespace f4m_142478380

// @f4 0x142478480
// Scaleform::ArrayData<Scaleform::Render::BundleEntry *,Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142478490 {
void Scaleform_ArrayDataBase_Reserve(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142478490

// @f4 0x142478500
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::BundleEntry *,Scaleform::AllocatorLH<Scaleform::Render::BundleEntry *,2>,Scaleform::ArrayDefaultPolicy> >::RemoveAt   sf_array.h:578
namespace f4m_142478510 {
struct ArrayData
{
    uint64_t* elements;
    uint64_t count;
    uint64_t unknown010;
};

struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern void* memmove_f(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                Allocator* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_f(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace f4m_142478510

// @f4 0x142478580
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::RemoveAt   render_containers.h:1261
namespace f4m_142478590 {
void* memmove_f(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

class SysAllocator
{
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
    virtual void v11();
    virtual void Free(void* apMemory);
};
extern SysAllocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
class RefCountVImpl;
}
void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* p);   // Scaleform::RefCountVImpl::Release

namespace Scaleform
{

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release((RefCountVImpl*)pObject);
    }
    C* pObject;
};

namespace Render
{

struct TextLayerPrimitive;

template <class T, int N>
class ArrayReserveLH_Mov
{
public:
    void Render_ArrayReserveLH_Mov_RemoveAt(unsigned __int64 index);

    struct AllocData
    {
        T* pData;
        T* pHeapSave;   // second word of the inline buffer
    };

    unsigned __int64 Size;
    AllocData AD;

    T* GetDataPtr() { return (Size <= N) ? (T*)&AD : (T*)AD.pData; }
};

// src: PC_PDB_2019 0x142478590
template <class T, int N>
void ArrayReserveLH_Mov<T, N>::Render_ArrayReserveLH_Mov_RemoveAt(unsigned __int64 index)
{
    T* data;
    if (Size > N)
        data = AD.pData;
    else
        data = (T*)&AD;
    T* p = data + index;
    p->~T();
    memmove_f(p, p + 1, (Size - index - 1) * sizeof(T));
    --Size;
    if (Size == N)
    {
        AllocData* heap = (AllocData*)AD.pData;
        AD = *heap;
        Scaleform_Memory_pGlobalHeap->Free(heap);
    }
}

template class ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>, 2>;

}
}
}   // namespace f4m_142478590

// @f4 0x1424787f0
// Scaleform::Render::TextLayerPrimitive::RemoveEntry   render_textprimitivebundle.cpp:348
namespace f4m_142478800 {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* memmove_f(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove_f(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace Render
    {
        class BundleEntry;

        enum TextLayerType
        {
            TextLayer_Background
        };

        class Primitive
        {
        public:
            void Remove(unsigned index, unsigned count);

            void* unk00[12];
        };

        struct TextLayerPrimitive : public Primitive
        {
            bool RemoveEntry(BundleEntry* e);

            TextLayerType Type;
            ArrayLH<BundleEntry*> Entries;
        };

        // src: PC_PDB_2019 0x142478800
        bool TextLayerPrimitive::RemoveEntry(BundleEntry* e)
        {
            for (UPInt i = 0; i < Entries.GetSize(); i++)
            {
                if (Entries[i] == e)
                {
                    Entries.RemoveAt(i);
                    Remove((unsigned)i, 1);
                    i--;
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_142478800

// @f4 0x1424788f0
// Scaleform::Render::TextPrepareBuffer::StartPrimitive   render_textprimitivebundle.cpp:159
namespace f4m_142478900 {
struct Source_142478900
{
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03(); virtual void unk04();
    virtual void unk05(); virtual void unk06(); virtual void unk07(); virtual void unk08(); virtual void unk09();
    virtual void unk0A(); virtual void unk0B(); virtual void unk0C(); virtual void unk0D(); virtual void unk0E();
    virtual void unk0F(); virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17(); virtual void unk18();
    virtual void unk19(); virtual void unk1A(); virtual void unk1B(); virtual void unk1C(); virtual void unk1D();
    virtual void unk1E(); virtual void unk1F(); virtual void unk20(); virtual void unk21(); virtual void unk22();
    virtual void unk23(); virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B(); virtual void unk2C();
    virtual void unk2D(); virtual void unk2E(); virtual void unk2F(); virtual void unk30(); virtual void unk31();
    virtual void unk32(); virtual void unk33(); virtual void unk34(); virtual void unk35(); virtual void unk36();
    virtual void unk37(); virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D();
    virtual void* GetData(); // slot 62
};

struct Request_142478900
{
    void Render_TextPrepareBuffer_StartPrimitive(void* a, void* c, void* d, void* b, Source_142478900* source);
    void Render_TextPrepareBuffer_addTextFieldLayers(bool start); // starts the request

    void*             a;      // 0x00
    void*             b;      // 0x08
    Source_142478900* source; // 0x10
    void*             data;   // 0x18
    void*             c;      // 0x20
    uint64_t          unk28;  // 0x28
    uint16_t          unk30;  // 0x30
    uint8_t           unk32[6];
    void*             d;      // 0x38
    uint64_t          unk40;  // 0x40
};

// Sets up the request from the arguments and the source's data, then starts it.
void Request_142478900::Render_TextPrepareBuffer_StartPrimitive(void* a, void* c, void* d, void* b, Source_142478900* source)
{
    this->a = a;
    this->b = b;
    this->source = source;
    data = source->GetData();
    this->c = c;
    unk28 = 0;
    unk30 = 0;
    this->d = d;
    unk40 = 0;
    Render_TextPrepareBuffer_addTextFieldLayers(true);
}
}   // namespace f4m_142478900

// @f4 0x142478970
// Scaleform::Render::TextLayerPrimitive::UnpinEntryBatches   render_textprimitivebundle.cpp:383
namespace f4m_142478980 {
// Scaleform::Render::TreeCacheText::GetMeshProvider  // src: PDB 1.10.155
extern "C" struct TextMeshProvider* Render_TreeCacheText_GetMeshProvider(void* pSourceNode);

// Scaleform::Render::TextMeshProvider  // src: PDB 1.10.155
struct TextMeshProvider {
    char pad_00[0x88];
    unsigned __int64 PinCount;  // 0x88  // src: PDB 1.10.155
};

// Scaleform::Render::BundleEntry  // src: PDB 1.10.155
struct BundleEntry {
    char pad_00[0x38];
    void* pSourceNode;  // 0x38  // src: PDB 1.10.155
};

// Scaleform::ArrayData  // src: PDB 1.10.155
struct ArrayData {
    BundleEntry** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

// Scaleform::ArrayLH  // src: PDB 1.10.155
struct ArrayLH {
    ArrayData Data;
};

// Scaleform::Render::TextLayerPrimitive  // src: PDB 1.10.155
struct TextLayerPrimitive {
    char pad_00[0x68];
    ArrayLH Entries;  // 0x68  // src: PDB 1.10.155
};

// Scaleform::Render::TextLayerPrimitive::UnpinEntryBatches  // src: PDB 1.10.155
void Render_TextLayerPrimitive_UnpinEntryBatches(TextLayerPrimitive* thisPtr)
{
    unsigned __int64 i = 0;
    while (i < thisPtr->Entries.Data.Size)
    {
        TextMeshProvider* meshProvider = Render_TreeCacheText_GetMeshProvider(thisPtr->Entries.Data.Data[i++]->pSourceNode);
        --meshProvider->PinCount;
    }
}
}   // namespace f4m_142478980

// @f4 0x1424789c0
// Scaleform::Render::SKI_TextPrimitive::UpdateBundleEntry   render_textprimitivebundle.cpp:668
namespace f4m_1424789d0 {
struct Target_1424789d0 {
    uint8_t unk00[0x28];
    void* field28;
};

struct Manager_1424789d0 {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* create(void* arg, uint32_t size, uint32_t* type);
};

extern Manager_1424789d0* Scaleform_Memory_pGlobalHeap;

void* Render_TextPrimitiveBundle_ctor(void* object);
void Render_BundleEntry_SetBundle(Target_1424789d0* target, void* value, uint32_t flags);
void Scaleform_RefCountNTSImpl_Release(void* object);

bool Render_SKI_TextPrimitive_UpdateBundleEntry(void* unused, void* arg, Target_1424789d0* target, void* param)
{
    if (target->field28 == 0)
    {
        uint32_t type = 0x43;
        void* created = Scaleform_Memory_pGlobalHeap->create(param, 0x60, &type);
        void* value;
        if (created)
            value = Render_TextPrimitiveBundle_ctor(created);
        else
            value = 0;

        Render_BundleEntry_SetBundle(target, value, 0);

        if (value)
            Scaleform_RefCountNTSImpl_Release(value);
    }

    return target->field28 != 0;
}
}   // namespace f4m_1424789d0

// @f4 0x142478a50
// Scaleform::Render::TextPrimitiveBundle::UpdateMesh   render_textprimitivebundle.cpp:434
namespace f4m_142478a60 {
struct LinkManager;
struct LinkHandle;
struct LinkEntry;

// Per-item link state; the pair at 0x90 is cleared once the link is released.
struct LinkState
{
    uint8_t headerData[0x90];
    void* linkedObject;  // 0x90
    void* linkedData;    // 0x98
};

// Data block the item points at.
struct LinkData
{
    uint8_t headerData[0x70];
    LinkHandle* handle;  // 0x70
};

struct LinkItem
{
    uint8_t headerData[0x38];
    LinkData* data;  // 0x38
};

bool Render_Bundle_findEntryIndex(LinkManager* manager, LinkEntry** entry, LinkItem* item);
LinkState* Render_TreeCacheText_GetMeshProvider(LinkData* data);
void Render_TextPrimitiveBundle_removeEntryFromLayers(LinkManager* manager, LinkHandle** handle);

// Releases the item's link if the manager knows the item and the link is still held.
void Render_TextPrimitiveBundle_UpdateMesh(LinkManager* manager, LinkItem* item)
{
    LinkEntry* entry;
    if (Render_Bundle_findEntryIndex(manager, &entry, item))
    {
        LinkData* data = item->data;
        LinkState* state = Render_TreeCacheText_GetMeshProvider(data);
        if (state && state->linkedObject)
        {
            Render_TextPrimitiveBundle_removeEntryFromLayers(manager, &data->handle);
            state->linkedObject = 0;
            state->linkedData = 0;
        }
    }
}
}   // namespace f4m_142478a60

// @f4 0x142478de0
// Scaleform::Render::TextPrepareBuffer::addTextFieldLayers   render_textprimitivebundle.cpp:179
namespace f4m_142478df0 {
namespace Scaleform {
namespace Render {

class TextMeshProvider
{
public:
    void AddToInUseList();

    char pad[0x90];
    void* bundle;   // 0x90
    void* source;   // 0x98
};

class TreeCacheText;
class TextPrimitiveBundle;

class TreeCacheText
{
public:
    TextMeshProvider* GetMeshProvider();
    TextMeshProvider* CreateMeshProvider();

    char pad[0x70];
    char sourceData[0x48];  // 0x70
    TreeCacheText* pNext;   // 0xb8
};

class TextPrimitiveBundle
{
    friend class TextBundleOwner_142478df0;

private:
    void pinLayerBatches();
    bool addAndPinBatchLayers(TreeCacheText* pCache, TextMeshProvider* pProvider);
};

class TextBundleOwner_142478df0
{
public:
    void Render_TextPrepareBuffer_addTextFieldLayers(bool keep);

    char pad[0x20];
    TextPrimitiveBundle* pBundle;   // 0x20
    char pad2[8];
    bool pinned;                    // 0x30
    TreeCacheText* pCache;          // 0x38
};

void TextBundleOwner_142478df0::Render_TextPrepareBuffer_addTextFieldLayers(bool keep)
{
    TreeCacheText* pStart = pCache;
    while (pCache)
    {
        TreeCacheText* pNext = pCache->pNext;
        if (!pinned)
        {
            pBundle->pinLayerBatches();
            pinned = true;
        }
        TextMeshProvider* pProvider = pCache->GetMeshProvider();
        if (!pProvider)
        {
            pProvider = pCache->CreateMeshProvider();
            if (!pProvider)
                break;
        }
        pProvider->AddToInUseList();
        if (pBundle->addAndPinBatchLayers(pCache, pProvider))
        {
            void* pSource = pCache->sourceData;
            pProvider->bundle = pBundle;
            pProvider->source = pSource;
        }
        pCache->pNext = 0;
        pCache = pNext;
    }
    if (!keep && pStart == pCache)
        pCache = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142478df0

// @f4 0x142478ed0
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::allocInsertCopy   render_containers.h:1147
namespace f4m_142478ee0 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

int64_t Render_ArrayReserveLH_Mov_allocInsertCopy(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5)
{
  int64_t value1;

  value1 = ((Callback4R)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x70)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1), (uint64_t)(argument5 * 8), (uint64_t)(0));
  if (value1 != 0) {
    if (argument2 != 0) {
      memcpy((void *)(value1), (const void *)(argument3), (size_t)(argument2 * 8));
    }
    if (argument2 < argument4) {
      memcpy((void *)(value1 + (argument2 + 1) * 8), (const void *)(argument3 + argument2 * 8), (size_t)((argument4 - argument2) * 8));
    }
  }
  return value1;
}
}   // namespace f4m_142478ee0

// @f4 0x142478f70
// Scaleform::Render::TextPrimitiveBundle::clearBatchLayers   render_textprimitivebundle.cpp:634
namespace f4m_142478f80 {
// src: PC_PDB_2019 0x142478f80
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* apMem); // slot 12 (+0x60)
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

class RefCountVImpl
{
public:
    void Scaleform_RefCountImpl_Release(); // Scaleform::RefCountVImpl::Release
};

template <class C> class Ptr
{
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    void Clear() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); pObject = 0; }
    C* pObject;
};

template <class T, int N> class ArrayStaticBuff_142478f80
{
public:
    static void DestructArray(T* apItems, UPInt auiCount)
    {
        for (UPInt i = 0; i < auiCount; ++i, ++apItems)
            apItems->~T();
    }
    T* GetData() { return Size > N ? pData : (T*)Static; }
    void Clear()
    {
        DestructArray(GetData(), Size);
        if (Size > N)
            Scaleform_Memory_pGlobalHeap->Free(pData);
        Size = 0;
    }
    UPInt Size;
    union
    {
        T* pData;
        UPInt Static[N * sizeof(T) / sizeof(UPInt)];
    };
};

namespace Render {

class TextMeshProvider
{
public:
    char pad00[0x90];
    void* pBundle;  // +0x90
    void* pEntry;   // +0x98
};

class TreeCacheNode {};
class TreeCacheText : public TreeCacheNode
{
public:
    TextMeshProvider* GetMeshProvider();
};

struct BundleEntry
{
    char pad00[0x38];
    TreeCacheNode* pSourceNode; // +0x38
};

class TextMeshLayer_142478f80 : public RefCountVImpl {};

class TextPrimitiveBundle
{
    void clearBatchLayers();
    char pad00[0x10];
    BundleEntry** pEntries;        // +0x10
    UPInt uiEntryCount;            // +0x18
    char pad20[0x20];
    ArrayStaticBuff_142478f80<Ptr<TextMeshLayer_142478f80>, 2> Layers; // +0x40
    Ptr<TextMeshLayer_142478f80> pMask;                                // +0x58
};

void TextPrimitiveBundle::clearBatchLayers()
{
    for (UPInt i = 0; i < uiEntryCount; ++i)
    {
        TreeCacheText* pTextNode = (TreeCacheText*)pEntries[i]->pSourceNode;
        TextMeshProvider* pProvider = pTextNode->GetMeshProvider();
        if (pProvider)
        {
            pProvider->pBundle = 0;
            pProvider->pEntry = 0;
        }
    }
    Layers.Clear();
    pMask.Clear();
}

} }
}   // namespace f4m_142478f80

// @f4 0x142479070
// Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>,2>::insertSpot   render_containers.h:1167
namespace f4m_142479080 {
extern "C" void* memmove_f(void* d, const void* s, unsigned long long n);   // memmove, src: reasoned

// src: PC_PDB_2019 0x142479080 Scaleform::Render::ArrayReserveLH_Mov<Ptr<TextLayerPrimitive>,2>::insertSpot
class SysHeapLike {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern SysHeapLike* Scaleform_Memory_pGlobalHeap;   // src: reasoned

struct MeshArr {
    unsigned long long Size;
    union {
        void* Data[2];
        struct { void** pData; unsigned long long Cap; };
    };
};

void** Render_ArrayReserveLH_Mov_allocInsertCopy(MeshArr* self, unsigned long long idx, void** old, unsigned long long oldSize, unsigned long long newCap);

void** Render_ArrayReserveLH_Mov_insertSpot(MeshArr* self, unsigned long long index)
{
    unsigned long long n = self->Size;
    void** p;
    if (n < 2) {
        void** base = self->Data;
        if (index < n)
            memmove_f(base + index + 1, base + index, (n - index) * 8);
        p = (void**)self + (index + 1);
    } else if (n == 2) {
        void** r = Render_ArrayReserveLH_Mov_allocInsertCopy(self, index, self->Data, 2, 4);
        if (!r) return 0;
        p = r + index;
        self->pData = r;
        self->Cap = 4;
    } else if (n < self->Cap) {
        void** d = self->pData;
        if (index < n)
            memmove_f(d + index + 1, d + index, (n - index) * 8);
        p = self->pData + index;
    } else {
        unsigned long long newCap = (n + 4) & ~3ULL;
        void** r = Render_ArrayReserveLH_Mov_allocInsertCopy(self, index, self->pData, n, newCap);
        if (!r) return 0;
        p = r + index;
        Scaleform_Memory_pGlobalHeap->Free(self->pData);
        self->pData = r;
        self->Cap = newCap;
    }
    ++self->Size;
    return p;
}
}   // namespace f4m_142479080

// @f4 0x142479180
// Scaleform::Render::TextPrimitiveBundle::pinLayerBatches   render_textprimitivebundle.h:103
namespace f4m_142479190 {
struct Counter_142479190 {
    uint8_t pad00[0x88];
    uint64_t count;             // 0x88
};

struct Target_142479190 {
    uint8_t pad00[0x38];
    void* handle;               // 0x38
};

struct Group_142479190 {
    uint8_t pad00[0x68];
    Target_142479190** items;   // 0x68
    uint64_t size;              // 0x70
};

Counter_142479190* Render_TreeCacheText_GetMeshProvider(void* handle);

struct Owner_142479190 {
    uint8_t pad00[0x40];
    uint64_t size;                      // 0x40
    union {
        Group_142479190* inlineData[2]; // 0x48
        Group_142479190** heapData;
    };

    void Render_TextPrimitiveBundle_pinLayerBatches();
};

void Owner_142479190::Render_TextPrimitiveBundle_pinLayerBatches()
{
    for (uint64_t i = 0; i < size; ++i) {
        Group_142479190* group = (size > 2 ? heapData : inlineData)[i];
        for (uint64_t j = 0; j < group->size; ++j)
            ++Render_TreeCacheText_GetMeshProvider(group->items[j]->handle)->count;
    }
}
}   // namespace f4m_142479190

// @f4 0x142479340
// Scaleform::Render::TextPrimitiveBundle::startPrimitive   render_textprimitivebundle.cpp:481
namespace f4m_142479350 {
namespace Scaleform {
namespace Render {

class RenderQueueItem;
class MeshCache;
class TextPrimitiveBundle;

class HAL {
    struct VTable {
        void* preMeshCacheMethods[62];
        MeshCache& (*GetMeshCache)(HAL* hal);
    };
    const VTable* pMethods;

public:
    MeshCache& GetMeshCache() { return pMethods->GetMeshCache(this); }
};

class TextMeshProvider {
    unsigned char meshState[0x90];
    TextPrimitiveBundle* pBundle;

public:
    TextPrimitiveBundle* GetBundle() const { return pBundle; }
    void AddToInUseList();
};

class TreeCacheText {
    unsigned char cacheState[0xb8];

public:
    TreeCacheText* pNextPending;
    TextMeshProvider* GetMeshProvider();
};

class BundleEntry {
    unsigned char sortState[0x38];

public:
    TreeCacheText* pSource;
};

class RenderQueueItem;
class RenderQueueEmitBuffer {
    RenderQueueItem* pItem;
};

class RenderQueueProcessor {
    HAL* pHAL;
    unsigned char processingState[0x100];
    RenderQueueEmitBuffer EmitBuffer;

public:
    HAL* GetHAL() const { return pHAL; }
    RenderQueueEmitBuffer& GetEmitBuffer() { return EmitBuffer; }
};

class PrimitivePrepareBuffer;
class TextPrepareBuffer {
    friend class TextPrimitiveBundle;
    RenderQueueItem* pItem;
    RenderQueueEmitBuffer* pEmitBuffer;
    HAL* pHAL;
    MeshCache* pMeshCache;
    TextPrimitiveBundle* pBundle;
    size_t LayerIndex;
    bool LayersPinned;
    bool LayersNeedRebuild;
    TreeCacheText* pPendingText;
    PrimitivePrepareBuffer* pLayerPrepareBuffer;

    void addTextFieldLayers(bool start);
};

class TextPrimitiveBundle {
    unsigned char bundleState[0x10];
    BundleEntry** Entries;
    size_t EntryCount;

    void startPrimitive(RenderQueueItem& item, TextPrepareBuffer* prepare, RenderQueueProcessor& processor);
};

// src: PC_PDB_2019 0x142479350
void TextPrimitiveBundle::startPrimitive(RenderQueueItem& item, TextPrepareBuffer* prepare,
                                         RenderQueueProcessor& processor)
{
    TreeCacheText* pending = nullptr;
    for (size_t index = 0; index < EntryCount; ++index) {
        TreeCacheText* text = Entries[index]->pSource;
        TextMeshProvider* mesh = text->GetMeshProvider();
        if (mesh && mesh->GetBundle() == this) {
            mesh->AddToInUseList();
        } else {
            text->pNextPending = pending;
            pending = text;
        }
    }

    HAL* hal = processor.GetHAL();
    prepare->pItem = &item;
    prepare->pHAL = hal;
    prepare->pEmitBuffer = &processor.GetEmitBuffer();
    MeshCache* meshCache = &hal->GetMeshCache();
    prepare->pBundle = this;
    prepare->pPendingText = pending;
    prepare->LayerIndex = 0;
    prepare->pMeshCache = meshCache;
    prepare->LayersPinned = false;
    prepare->LayersNeedRebuild = false;
    prepare->pLayerPrepareBuffer = nullptr;
    prepare->addTextFieldLayers(true);
}

}
}
}   // namespace f4m_142479350

// @f4 0x142479430
// Scaleform::Render::TextPrimitiveBundle::unpinLayerBatches   render_textprimitivebundle.h:108
namespace f4m_142479440 {
// No real name is bound to 0x142479440 in the shared symbol map, so the
// address placeholder is kept.  // src: unknown (no RTTI or string binding)

struct ReleaseTarget {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t slot08;
    uint64_t slot09;
    uint64_t slot10;
    uint64_t slot11;
    uint64_t slot12;
    uint64_t slot13;
    uint64_t slot14;
    uint64_t slot15;
    uint64_t slot16;
    uint64_t refCount;              // 0x88
};

extern "C" ReleaseTarget* Render_TreeCacheText_GetMeshProvider(void* source);

struct GroupItem {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    void* source;                   // 0x38
};

struct ItemGroup {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t slot08;
    uint64_t slot09;
    uint64_t slot10;
    uint64_t slot11;
    uint64_t slot12;
    GroupItem** items;              // 0x68
    uint64_t itemCount;             // 0x70
};

struct GroupOwner {
    uint64_t slot00;
    uint64_t slot01;
    uint64_t slot02;
    uint64_t slot03;
    uint64_t slot04;
    uint64_t slot05;
    uint64_t slot06;
    uint64_t slot07;
    uint64_t groupCount;            // 0x40
    void* groupsOrInline;           // 0x48
};

void Render_TextPrimitiveBundle_unpinLayerBatches(GroupOwner* self)
{
    for (uint64_t i = 0; i < self->groupCount; ++i) {
        ItemGroup** groups;
        if (self->groupCount > 2)
            groups = static_cast<ItemGroup**>(self->groupsOrInline);
        else
            groups = reinterpret_cast<ItemGroup**>(&self->groupsOrInline);
        ItemGroup* group = groups[i];

        for (uint64_t j = 0; j < group->itemCount; ++j) {
            GroupItem* item = group->items[j];
            ReleaseTarget* target = Render_TreeCacheText_GetMeshProvider(item->source);
            --target->refCount;
        }
    }
}
}   // namespace f4m_142479440

// @f4 0x142b380a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b380b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b380b0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b380b0

// @f4 0x142b380e0
// `dynamic initializer for 'Scaleform::Render::SKI_TextPrimitive::Instance3D''   render_textprimitivebundle.cpp:691
namespace f4m_142b380f0 {
void destroy_Instance3D();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance3D()
{
    atexit_f(destroy_Instance3D);
}
}   // namespace f4m_142b380f0

// @f4 0x142b380f0
// `dynamic initializer for 'Scaleform::Render::SKI_TextPrimitive::Instance''   render_textprimitivebundle.cpp:690
namespace f4m_142b38100 {
void destroy_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance()
{
    atexit_f(destroy_Instance);
}
}   // namespace f4m_142b38100

// @f4 0x142c01c10
// `dynamic atexit destructor for 'Scaleform::Render::SKI_TextPrimitive::Instance3D''
namespace f4m_142c01c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* Render_SKI_TextPrimitive_Instance3D;

void destroy_Instance3D()
{
    Render_SKI_TextPrimitive_Instance3D = &DAT_142f008a0;
}
}   // namespace f4m_142c01c20

// @f4 0x142c01c20
// `dynamic atexit destructor for 'Scaleform::Render::SKI_TextPrimitive::Instance''
namespace f4m_142c01c30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* Render_SKI_TextPrimitive_Instance;

void destroy_Instance()
{
    Render_SKI_TextPrimitive_Instance = &DAT_142f008a0;
}
}   // namespace f4m_142c01c30
