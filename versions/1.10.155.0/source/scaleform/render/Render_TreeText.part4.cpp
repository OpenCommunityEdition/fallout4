#include "f4_common.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x1423f1740
// Scaleform::ConstructAlt<Scaleform::Render::TreeText::NodeData,Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData> >   sf_allocator.h:80
namespace f4m_1423f1750 {
uint64_t TreeText_NodeData_ctor(uint64_t, uint64_t);

uint64_t Scaleform_ConstructAlt(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    if (!(arg1 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
        outputValue1 = value1;
        const uint64_t callResult1 = TreeText_NodeData_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1423f1750

// @f4 0x1423f1780
// Scaleform::Render::ContextImpl::Context::CreateEntry<Scaleform::Render::TreeText,Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeText::NodeData> >   render_context.h:755
namespace f4m_1423f1790 {
struct Factory;

// The factory's virtual interface; the allocation entry point is at +0x50.
// src: reasoned name
struct FactoryVtable {
    void* unused00[10];
    void* (*allocate)(Factory* self, uint32_t size, uint32_t flags);  // +0x50
};

// A factory object.  src: reasoned name
struct Factory {
    FactoryVtable* vtable;  // +0x00
};

// An owner whose first member is the factory.  src: reasoned name
struct FactoryOwner {
    Factory* factory;  // +0x00
};

// The argument record the new object is initialised from.  src: reasoned name
struct CreationArg {
    void* value;  // +0x00
};

// Initialises the newly allocated object from the argument.  src: reasoned name
extern "C" void TreeText_NodeData_ctor(void* created, void** value);

// Finishes the creation through the owner.  src: reasoned name
extern "C" void ContextImpl_Context_createEntryHelper(FactoryOwner* self, void* created);

// Allocates a 0xb0-byte object and initialises it.  src: reasoned name
void CreateObject(FactoryOwner* self, CreationArg* arg)
{
    Factory* factory = self->factory;
    void* created = factory->vtable->allocate(factory, 0xB0, 0);

    if (created != NULL) {
        void* value = arg->value;
        TreeText_NodeData_ctor(created, &value);
    }

    ContextImpl_Context_createEntryHelper(self, created);
}
}   // namespace f4m_1423f1790

// @f4 0x1423f17e0
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scalefor
namespace f4m_1423f17f0 {
// Scaleform copy constructor: calls base ctor, sets vftable, returns this // src: PDB 1.10.155

struct TreeNode_NodeData { // src: PDB 1.10.155
    void *vftable;
};

void *TreeNode_NodeData_ctor(void *thisptr, const void *that); // TreeNode::NodeData::NodeData // src: PDB 1.10.155

extern const unsigned char DAT_142f0f850[];

void *ContextImpl_ContextData_ImplMixin_ctor(void *thisptr, const void *that) { // ContextData_ImplMixin copy ctor // src: PDB 1.10.155
    TreeNode_NodeData_ctor(thisptr, that);
    *(void **)thisptr = (void *)&DAT_142f0f850;
    return thisptr;
}
}   // namespace f4m_1423f17f0

// @f4 0x1423f1810
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scalefor   render_context.h:962
namespace f4m_1423f1820 {
uint64_t TreeNode_NodeData_ctor_2(uint64_t, uint64_t);

extern unsigned char DAT_142f0f850[];

uint64_t ContextImpl_ContextData_ImplMixin_ctor_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value1;
    TreeNode_NodeData_ctor_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0f850);
    return arg1;
}
}   // namespace f4m_1423f1820

// @f4 0x1423f1840
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scalefor   render_context.h:960
namespace f4m_1423f1850 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void TreeNode_NodeData_ctor_3(ConstructedObject* object);

extern const char DAT_142f0f850;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* ContextImpl_ContextData_ImplMixin_ctor_3(ConstructedObject* object)
{
    TreeNode_NodeData_ctor_3(object);
    object->vtable = &DAT_142f0f850;
    return object;
}
}   // namespace f4m_1423f1850

// @f4 0x1423f18a0
// Scaleform::Ptr<Scaleform::Render::Text::DocView>::Ptr<Scaleform::Render::Text::DocView>   sf_refcount.h:402
namespace f4m_1423f18b0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423f18b0

// @f4 0x1423f18e0
// Scaleform::Ptr<Scaleform::Render::TextLayout>::Ptr<Scaleform::Render::TextLayout>   sf_refcount.h:402
namespace f4m_1423f18f0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor_2(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor_2(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423f18f0

// @f4 0x1423f1930
// Scaleform::Render::TreeText::NodeData::NodeData
namespace f4m_1423f1940 {
// A reference-counted object: the base subobject, two smart pointers and a flag.
// src: reasoned name
struct RefCountedThing {
    void** m_pVtable;           // 0x00
    uint8_t m_pad08[0x88];      // 0x08
    void* m_pRef90;             // 0x90
    void* m_pRef98;             // 0x98
    uint8_t m_bFlagA0;          // 0xa0
};

// Copies the base subobject.  src: traced callee
extern "C" void TreeNode_NodeData_ctor(void* self, const void* other);

// Takes a reference on the object.  src: traced callee
extern "C" void Scaleform_RefCountImpl_AddRef(void* object);

// The vtable of the copy.  src: RTTI
extern "C" char DAT_142f0f8a0[];

// Copies the object, keeping references on the two smart pointers.
// src: reasoned name
RefCountedThing* TreeText_NodeData_ctor_2(RefCountedThing* self, const RefCountedThing* other)
{
    TreeNode_NodeData_ctor(self, other);
    self->m_pVtable = (void**)DAT_142f0f8a0;

    if (other->m_pRef90)
        Scaleform_RefCountImpl_AddRef(other->m_pRef90);
    self->m_pRef90 = other->m_pRef90;

    if (other->m_pRef98)
        Scaleform_RefCountImpl_AddRef(other->m_pRef98);
    self->m_pRef98 = other->m_pRef98;

    self->m_bFlagA0 = other->m_bFlagA0;
    return self;
}
}   // namespace f4m_1423f1940

// @f4 0x1423f19b0
// Scaleform::Render::TreeText::NodeData::NodeData   render_treetext.cpp:38
namespace f4m_1423f19c0 {
uint64_t TreeNode_NodeData_ctor_2(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

extern unsigned char DAT_142f0f8a0[];

uint64_t TreeText_NodeData_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    uint64_t result;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value151;
    TreeNode_NodeData_ctor_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1), arg3, arg4);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0f8a0);
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value491 + 0x90);
    if (!(value521 == 0)) {
        Scaleform_RefCountImpl_AddRef(value521);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value491 + 0x90);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = value691;
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value831 + 0x98);
    if (!(value861 == 0)) {
        Scaleform_RefCountImpl_AddRef(value861);
    }
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value831 + 0x98);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = value1031;
    const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value1251 = *reinterpret_cast<const uint8_t*>(value1171 + 0xa0);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = static_cast<uint8_t>(static_cast<uint32_t>(value1251));
    result = arg1;
    return result;
}
}   // namespace f4m_1423f19c0

// @f4 0x1423f1a50
// Scaleform::Render::TreeText::NodeData::NodeData   render_treetext.cpp:32
namespace f4m_1423f1a60 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

extern char DAT_142f0f8a0[];
void TreeNode_NodeData_ctor_3(Object*, unsigned int);

Object* TreeText_NodeData_ctor_3(Object* apThis)
{
	TreeNode_NodeData_ctor_3(apThis, 5);
	apThis->p0 = DAT_142f0f8a0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	return apThis;
}
}   // namespace f4m_1423f1a60

// @f4 0x1423f1a90
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::~ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scalefo
namespace f4m_1423f1aa0 {
extern "C" {
    void Render_StateData_destroyBag_NotEmpty(void* param);
    void ContextImpl_EntryData_dtor(void* param);
}

void ContextImpl_ContextData_ImplMixin_dtor(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        Render_StateData_destroyBag_NotEmpty(rcx_ptr);
    }
    ContextImpl_EntryData_dtor(param);
}
}   // namespace f4m_1423f1aa0

// @f4 0x1423f1ad0
// Scaleform::Render::TreeText::NodeData::~NodeData   render_treetext.cpp:43
namespace f4m_1423f1ae0 {
extern "C" void* DAT_142f0f8a0;
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void ContextImpl_EntryData_dtor(void* self);

struct Cls_1423f1ae0 {
    void* vtable;
    uint8_t unk08[0x38];
    void* ptr40;
    uint8_t unk48[0x48];
    void* ptr90;
    void* ptr98;
};

extern "C" void TreeText_NodeData_dtor(Cls_1423f1ae0* self)
{
    self->vtable = &DAT_142f0f8a0;
    if (self->ptr98 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr98);
    }
    if (self->ptr90 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr90);
    }
    if (self->ptr40 != nullptr) {
        Render_StateData_destroyBag_NotEmpty(&self->ptr40);
    }
    ContextImpl_EntryData_dtor(self);
}
}   // namespace f4m_1423f1ae0

// @f4 0x1423f1b30
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::operator=
namespace f4m_1423f1b40 {
void TreeNode_NodeData_op_assign(void* apThis);

void* ContextImpl_ContextData_ImplMixin_op_assign(void* apThis)
{
	TreeNode_NodeData_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_1423f1b40

// @f4 0x1423f1b50
// Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=   sf_refcount.h:447
namespace f4m_1423f1b60 {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_op_assign(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1423f1b60

// @f4 0x1423f1b90
// Scaleform::Ptr<Scaleform::Render::Text::DocView>::operator=   sf_refcount.h:455
namespace f4m_1423f1ba0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_2(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1423f1ba0

// @f4 0x1423f1bd0
// Scaleform::Ptr<Scaleform::Render::TextLayout>::operator=   sf_refcount.h:462
namespace f4m_1423f1be0 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_3(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_3(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1423f1be0

// @f4 0x1423f1c10
// Scaleform::Ptr<Scaleform::Render::TextLayout>::operator=   sf_refcount.h:447
namespace f4m_1423f1c20 {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_4(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1423f1c20

// @f4 0x1423f1c50
// Scaleform::Render::TreeText::NodeData::operator=
namespace f4m_1423f1c60 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

void TreeNode_NodeData_op_assign();
void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

Object* TreeText_NodeData_op_assign(Object* apThis, Arg1* apArg1)
{
	TreeNode_NodeData_op_assign();
	unsigned __int64 v0 = apArg1->u90;
	if (v0)
	{
	Scaleform_RefCountImpl_AddRef(v0);
	}
	unsigned __int64 v1 = apThis->u90;
	if (v1)
	{
	Scaleform_RefCountImpl_Release(v1);
	}
	apThis->u90 = apArg1->u90;
	unsigned __int64 v2 = apArg1->u98;
	if (v2)
	{
	Scaleform_RefCountImpl_AddRef(v2);
	}
	unsigned __int64 v3 = apThis->u98;
	if (v3)
	{
	Scaleform_RefCountImpl_Release(v3);
	}
	apThis->u98 = apArg1->u98;
	apThis->ua0 = (unsigned char)apArg1->ua0;
	return apThis;
}
}   // namespace f4m_1423f1c60

// @f4 0x1423f1d10
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::`scalar deleting destructor'
namespace f4m_1423f1d20 {
extern "C" void Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void ContextImpl_EntryData_dtor(void* self);
extern "C" void op_delete(void* ptr);

struct Cls_1420fb200 {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls_1420fb200* ContextImpl_ContextData_ImplMixin_scalar_deleting_destructor(Cls_1420fb200* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Render_StateData_destroyBag_NotEmpty(&self->unk40);
    }
    ContextImpl_EntryData_dtor(self);
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1423f1d20

// @f4 0x1423f1d60
// Scaleform::Render::TreeText::NodeData::`scalar deleting destructor'
namespace f4m_1423f1d70 {
struct ReferenceCounted;
struct ObjectContainer;

struct ManagedValue
{
    uintptr_t payload;
    void* owner;
};

extern const void* const DAT_142f0f8a0[];
void Scaleform_RefCountImpl_Release(ReferenceCounted* value);
void Render_StateData_destroyBag_NotEmpty(ManagedValue* value);
void ContextImpl_EntryData_dtor(ObjectContainer* object);
void op_delete(void* memory);

struct ObjectContainer
{
    const void* const* vtable;
    uintptr_t baseState[7];
    ManagedValue managedValue;
    uintptr_t containerState[8];
    ReferenceCounted* source;
    ReferenceCounted* destination;

    ObjectContainer* TreeText_NodeData_scalar_deleting_destructor(unsigned int destructionFlags);
};

ObjectContainer* ObjectContainer::TreeText_NodeData_scalar_deleting_destructor(unsigned int destructionFlags)
{
    vtable = DAT_142f0f8a0;
    if (destination)
        Scaleform_RefCountImpl_Release(destination);
    if (source)
        Scaleform_RefCountImpl_Release(source);
    if (managedValue.payload)
        Render_StateData_destroyBag_NotEmpty(&managedValue);
    ContextImpl_EntryData_dtor(this);

    if (destructionFlags & 1)
        op_delete(this);
    return this;
}
}   // namespace f4m_1423f1d70

// @f4 0x1423f1dd0
// Scaleform::Render::TreeText::ClearFilters   render_treetext.cpp:742
namespace f4m_1423f1de0 {
extern "C" void TreeText_Filter_InitByDefaultValues(void* self);
extern "C" void Render_TreeText_SetFilters(void* self, void* ptr, uint32_t flag);

extern "C" void Render_TreeText_ClearFilters(void* self)
{
    uint8_t local[0x20];
    *reinterpret_cast<uint32_t*>(local) = 0;
    TreeText_Filter_InitByDefaultValues(local);
    Render_TreeText_SetFilters(self, local, 1);
}
}   // namespace f4m_1423f1de0

// @f4 0x1423f1e70
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::ConstructCopy   render_context.h:966
namespace f4m_1423f1e80 {
extern uint32_t Render_ContextImpl_ConstructCopyCalls;

void* Render_LinearHeap_Alloc(void*, int);
void TreeText_NodeData_ctor_2(void*, void*);

void ContextImpl_ContextData_ImplMixin_ConstructCopy(void* object, void* object2)
{
    Render_ContextImpl_ConstructCopyCalls++;
    void* result = Render_LinearHeap_Alloc(object2, 176);
    if (result != 0) {
        TreeText_NodeData_ctor_2(result, object);
    }
}
}   // namespace f4m_1423f1e80

// @f4 0x1423f1eb0
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::CopyTo   render_context.h:971
namespace f4m_1423f1ec0 {
extern uint32_t Render_ContextImpl_CopyCalls;

void TreeText_NodeData_op_assign(void*, void*);

void ContextImpl_ContextData_ImplMixin_CopyTo(void* object, void* object2)
{
    TreeText_NodeData_op_assign(object2, object);
    Render_ContextImpl_CopyCalls++;
}
}   // namespace f4m_1423f1ec0

// @f4 0x1423f1ed0
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeText::NodeData,Scaleform::Render::TreeNode::NodeData>::Destroy   render_context.h:976
namespace f4m_1423f1ee0 {
class Object;

class Object
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int Render_ContextImpl_DestroyCalls;

void ContextImpl_ContextData_ImplMixin_Destroy(Object* apThis)
{
	++Render_ContextImpl_DestroyCalls;
	apThis->V0(0);
}
}   // namespace f4m_1423f1ee0

// @f4 0x1423f1ee0
// Scaleform::Render::TreeText::GetAAMode   render_treetext.cpp:607
namespace f4m_1423f1ef0 {
struct Node_1423f1ef0;

struct ChunkHeader_1423f1ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable_1423f1ef0* table;
};

struct ChunkTable_1423f1ef0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node_1423f1ef0* slots[1];
};

struct Config_1423f1ef0
{
    uint8_t unk00[0x148];
    uint8_t flags148;
};

struct Node_1423f1ef0
{
    uint8_t unk00[0x38];
    uint8_t unk38[0x58];
    Config_1423f1ef0* config;
};

bool Render_TreeText_GetAAMode(Node_1423f1ef0* node)
{
    uintptr_t address = (uintptr_t)node;
    ChunkHeader_1423f1ef0* chunk = (ChunkHeader_1423f1ef0*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    Node_1423f1ef0* entry = chunk->table->slots[(uint32_t)index];
    Config_1423f1ef0* config = entry->config;
    if (config != 0)
        return ((config->flags148 >> 6) & 1) != 0;
    return false;
}
}   // namespace f4m_1423f1ef0

// @f4 0x1423f2020
// Scaleform::Render::TreeText::GetBackgroundColor   render_treetext.cpp:582
namespace f4m_1423f2030 {
uint32_t * Render_TreeText_GetBackgroundColor(uint64_t argument1,uint32_t *argument2)



{

  int64_t value1;

  

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    *argument2 = *(uint32_t *)(value1 + 0x13c);

    return argument2;

  }

  *argument2 = 0;

  return argument2;

}
}   // namespace f4m_1423f2030

// @f4 0x1423f2080
// Scaleform::Render::TreeText::GetBorderColor   render_treetext.cpp:555
namespace f4m_1423f2090 {
struct HeapPageLookup_1423f2090;

struct HeapRegion_1423f2090 {
    uint8_t unk00[0x20];
    HeapPageLookup_1423f2090* lookup;  
};

struct HeapPageLookup_1423f2090 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1423f2090 {
    uint8_t unk00[0x90];
    struct HeapSlotInfo_1423f2090* info; 
};

struct HeapSlotInfo_1423f2090 {
    uint8_t unk00[0x138];
    uint32_t value;                    
};

uint32_t* Render_TreeText_GetBorderColor(void* block, uint32_t* result)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1423f2090* region = (HeapRegion_1423f2090*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1423f2090* owner = (HeapSlotOwner_1423f2090*)region->lookup->slots[(uint32_t)(index)];
    if (owner->info != 0)
        *result = owner->info->value;
    else
        *result = 0;
    return result;
}
}   // namespace f4m_1423f2090

// @f4 0x1423f20e0
// Scaleform::Render::TextLayout::GetBounds   render_textlayout.h:284
namespace f4m_1423f20f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* Render_TextLayout_GetBounds(UnkObject* self) {
    return &self->unk50;
}
}   // namespace f4m_1423f20f0

// @f4 0x1423f20f0
// Scaleform::Render::TreeText::GetBounds   render_treetext.cpp:269
namespace f4m_1423f2100 {
// A record slot inside a page-backed table; the object it describes hangs off 0x90.
struct Slot {
    char pad0[0x90];
    void* object;   // 0x90
};

// Per-page bookkeeping: the page's table of record slots.
struct PageInfo {
    char pad0[0x28];
    Slot* records[1];   // 0x28
};

// A page of memory; the page header points at the page's record table.
struct Page {
    char pad0[0x20];
    PageInfo* info;   // 0x20
};

// A four-component value copied out by the getter.
struct Quad {
    int x;   // 0x00
    int y;   // 0x04
    int z;   // 0x08
    int w;   // 0x0c
};

void* Text_DocView_GetViewRect(void* object);

// Finds the record slot that holds the given page-relative address and copies the record's value out.
// src: reasoned name
Quad* Page_GetValue(void* field, Quad* out)
{
    Page* page = (Page*)((uintptr_t)field & ~(uintptr_t)0xfff);
    unsigned int index = (unsigned int)(((char*)field - (char*)page - 0x38) / 56);
    void* object = page->info->records[index]->object;
    if (object != 0) {
        Quad* value = (Quad*)Text_DocView_GetViewRect(object);
        out->x = value->x;
        out->y = value->y;
        int z = value->z;
        out->w = value->w;
        out->z = z;
        return out;
    }
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->w = 0;
    return out;
}
}   // namespace f4m_1423f2100

// @f4 0x1423f2180
// Scaleform::Render::TreeText::GetDocView   render_treetext.cpp:171
namespace f4m_1423f2190 {
struct PageTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* entries[1];   // +0x28
};

struct Page {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PageTable* table;   // +0x20
};

struct Entry {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    void* value;        // +0x90
};

// src: reasoned name - finds the page-table entry for an address
void* Render_TreeText_GetDocView(uintptr_t address) {
    Page* page = (Page*)(address & ~(uintptr_t)0xfff);
    int64_t offset = (int64_t)(address - (uintptr_t)page - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    PageTable* table = page->table;
    Entry* entry = (Entry*)table->entries[index];
    return entry->value;
}
}   // namespace f4m_1423f2190

// @f4 0x1423f21c0
// Scaleform::Render::Text::DocView::GetFilters   text_docview.h:550
namespace f4m_1423f21d0 {
struct Obj { char m_pad[1]; };
Obj* Text_DocView_GetFilters(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace f4m_1423f21d0

// @f4 0x1423f21d0
// Scaleform::Render::TreeText::GetFilters   render_treetext.cpp:693
namespace f4m_1423f21e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeText.cpp, TreeText::GetFilters
// src: PC_PDB_2019 0x1423f21e0




namespace Scaleform {
namespace Render {

namespace Text {

struct TextFilter
{
    float BlurX;
    float BlurY;
    float BlurStrength;
    unsigned char pad0[0x104 - 0xfc];
    float ShadowBlurX;
    float ShadowBlurY;
    unsigned char pad1[0x114 - 0x10c];
    float ShadowStrength;
    uint32_t ShadowColor;
    unsigned char pad2[0x120 - 0x11c];
    unsigned char ShadowFlags;
    unsigned char pad3[3];
    float ShadowAngle;
    float ShadowDistance;
    unsigned char ShadowAlpha;
};

struct DocView
{
    unsigned char reserved[0xf0];
    TextFilter filters;
};

} // namespace Text

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* docView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText
{
    unsigned char reserved[0x38];

    enum FilterType { Filter_Blur = 1 };

    struct Filter
    {
        int Type;
        float BlurX;
        float BlurY;
        float Strength;
        uint32_t Color;
        unsigned char Flags;
        unsigned char pad[3];
        float Angle;
        float Distance;
    };

    unsigned __int64 GetFilters(Filter* filtersBuf, unsigned __int64 filtersCntInBuf);
};

unsigned __int64 TreeText::GetFilters(Filter* filtersBuf, unsigned __int64 filtersCntInBuf)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    Text::DocView* docView = page->table->records[index]->docView;
    if (docView)
    {
        const Text::TextFilter& tf = docView->filters;
        unsigned __int64 i = 0;
        if ((tf.BlurX != 0 || tf.BlurY != 0) && i < filtersCntInBuf)
        {
            filtersBuf[i].Type = 2;
            filtersBuf[i].BlurX = tf.BlurX * 0.05f;
            filtersBuf[i].BlurY = tf.BlurY * 0.05f;
            filtersBuf[i].Strength = tf.BlurStrength * 100.f;
            ++i;
        }
        if ((tf.ShadowBlurX != 0 || tf.ShadowBlurY != 0) && i < filtersCntInBuf)
        {
            if (tf.ShadowAngle != 0 || tf.ShadowDistance != 0)
            {
                filtersBuf[i].Type = 1;
                filtersBuf[i].Flags = tf.ShadowFlags;
                filtersBuf[i].BlurX = tf.ShadowBlurX * 0.05f;
                filtersBuf[i].BlurY = tf.ShadowBlurY * 0.05f;
                filtersBuf[i].Strength = tf.ShadowStrength * 100.f;
                filtersBuf[i].Color = (tf.ShadowColor & 0xFFFFFF) | (((uint32_t)tf.ShadowAlpha) << 24);
                filtersBuf[i].Angle = float(tf.ShadowAngle * 180.0 / 3.14159265358979323846);
                filtersBuf[i].Distance = tf.ShadowDistance * 0.05f;
                ++i;
            }
            else
            {
                filtersBuf[i].Type = 3;
                filtersBuf[i].Flags = tf.ShadowFlags;
                filtersBuf[i].BlurX = tf.ShadowBlurX * 0.05f;
                filtersBuf[i].BlurY = tf.ShadowBlurY * 0.05f;
                filtersBuf[i].Strength = tf.ShadowStrength * 100.f;
                filtersBuf[i].Color = (tf.ShadowColor & 0xFFFFFF) | (((uint32_t)tf.ShadowAlpha) << 24);
                ++i;
            }
        }
        return i;
    }
    return 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f21e0

// @f4 0x1423f2430
// Scaleform::Render::TreeText::GetHtmlText   render_treetext.cpp:249
namespace f4m_1423f2440 {
extern unsigned char DAT_142c4bb83[];

struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries[1];
};

struct Page
{
    uint8_t unknown000[0x20];
    Table* table;
};

void Text_DocView_GetHtml(void* value, void* entry);
void Scaleform_String_ctor(void* entry, unsigned char* name);

void* Render_TreeText_GetHtmlText(void* object, void* entry)
{
    uint64_t base = (uint64_t)object & 0xfffffffffffff000ull;
    int64_t offset = (int64_t)((uint64_t)object - base - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    Page* page = (Page*)base;
    Table* table = page->table;
    Entry* found = table->entries[index];
    void* value = found->unknown090;
    if (value != NULL)
    {
        Text_DocView_GetHtml(value, entry);
        return entry;
    }
    Scaleform_String_ctor(entry, DAT_142c4bb83);
    return entry;
}
}   // namespace f4m_1423f2440

// @f4 0x1423f24f0
// Scaleform::Render::TreeText::GetText   render_treetext.cpp:207
namespace f4m_1423f2500 {
extern unsigned char DAT_142c4bb83[];

struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries[1];
};

struct Page
{
    uint8_t unknown000[0x20];
    Table* table;
};

void Text_DocView_GetText(void* value, void* entry);
void Scaleform_String_ctor(void* entry, unsigned char* name);

void* Render_TreeText_GetText(void* object, void* entry)
{
    uint64_t base = (uint64_t)object & 0xfffffffffffff000ull;
    int64_t offset = (int64_t)((uint64_t)object - base - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    Page* page = (Page*)base;
    Table* table = page->table;
    Entry* found = table->entries[index];
    void* value = found->unknown090;
    if (value != NULL)
    {
        Text_DocView_GetText(value, entry);
        return entry;
    }
    Scaleform_String_ctor(entry, DAT_142c4bb83);
    return entry;
}
}   // namespace f4m_1423f2500

// @f4 0x1423f2570
// Scaleform::Render::TreeText::GetTextSize   render_treetext.cpp:755
namespace f4m_1423f2580 {
struct HeapPageLookup_1423f2580;

struct HeapRegion_1423f2580 {
    uint8_t unk00[0x20];
    HeapPageLookup_1423f2580* lookup;  
};

struct HeapPageLookup_1423f2580 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotInfo_1423f2580 {
    uint8_t unk00[0x138];
    uint32_t value;                    
};

struct HeapSlotOwner_1423f2580 {
    uint8_t unk00[0x90];
    HeapSlotInfo_1423f2580* info; 
};

struct Result_1423f2580 {
    float unk00;
    float unk04;
};

float Text_DocView_GetTextHeight(HeapSlotInfo_1423f2580* info);
float Text_DocView_GetTextWidth(HeapSlotInfo_1423f2580* info);

Result_1423f2580* Render_TreeText_GetTextSize(void* block, Result_1423f2580* result)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1423f2580* region = (HeapRegion_1423f2580*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1423f2580* owner = (HeapSlotOwner_1423f2580*)region->lookup->slots[(uint32_t)index];
    HeapSlotInfo_1423f2580* info = owner->info;
    if (info != 0) {
        float first = Text_DocView_GetTextHeight(info);
        float second = Text_DocView_GetTextWidth(info);
        result->unk04 = first + 80.0f;
        result->unk00 = second + 80.0f;
    } else {
        result->unk00 = 0.0f;
        result->unk04 = 0.0f;
    }
    return result;
}
}   // namespace f4m_1423f2580

// @f4 0x1423f2620
// Scaleform::Render::TreeText::GetVAlignment   render_treetext.cpp:519
namespace f4m_1423f2630 {
struct Sub90 {
    uint8_t unk00[0x149];
    uint8_t flags;
};

struct Elem {
    uint8_t unk00[0x90];
    Sub90* sub;
};

struct PageHeader {
    uint8_t unk00[0x20];
    struct {
        uint8_t unk00[0x28];
        Elem* arr[1];
    } *table;
    uint8_t unk28[0x10];
};

struct Slot38 {
    uint8_t unk00[0x38];
};

// src: reasoned from disassembly
uint32_t Render_TreeText_GetVAlignment(Slot38* slot) {
    PageHeader* hdr = (PageHeader*)((uintptr_t)slot & ~0xFFFULL);
    ptrdiff_t idx = slot - (Slot38*)((uint8_t*)hdr + sizeof(PageHeader));
    Elem* e = hdr->table->arr[(uint32_t)idx];
    Sub90* s = e->sub;
    if (s) {
        switch ((s->flags >> 2) & 3) {
        case 2:
            return 2;
        case 3:
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_1423f2630

// @f4 0x1423f2690
// Scaleform::Render::TreeText::GetWritableData   render_treetext.h:73
namespace f4m_1423f26a0 {
void ContextImpl_Entry_getWritableData();

void Render_TreeText_GetWritableData(void)
{
    ContextImpl_Entry_getWritableData();
    return;
}
}   // namespace f4m_1423f26a0

// @f4 0x1423f26a0
// Scaleform::Render::TreeText::Init   render_treetext.cpp:140
namespace f4m_1423f26b0 {
struct Allocator_1423f26b0;
struct FontManager_1423f26b0;
struct Log_1423f26b0;
struct TextFormat_1423f26b0;
struct ParagraphFormat_1423f26b0;

struct StyledText_1423f26b0
{
    void Text_StyledText_SetDefaultTextFormat(const TextFormat_1423f26b0* format);
    void Text_StyledText_SetDefaultParagraphFormat(const ParagraphFormat_1423f26b0* format);
};

struct DocView_1423f26b0
{
    uint8_t unk00[0x10];              
    StyledText_1423f26b0* styledText; 
    uint8_t unk18[0x130];             
    uint8_t flag148;                  

    void Scaleform_RefCountImpl_Release();
};

struct EntryData_1423f26b0
{
    uint8_t unk00[0x90];              
    DocView_1423f26b0* docView;       
    uint8_t unk98[0x08];              
    uint8_t flagA0;                   
};

struct Entry_1423f26b0
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   

    EntryData_1423f26b0* ContextImpl_Entry_getWritableData(uint32_t selector);
    void ContextImpl_Entry_addToPropagateImpl();
};

struct EntryTable_1423f26b0;

struct PageHeader_1423f26b0
{
    uint8_t unk00[0x20];              
    EntryTable_1423f26b0* table;      
};

struct EntryTable_1423f26b0
{
    uint8_t unk00[0x28];              
    EntryData_1423f26b0* entries[1];  
};

struct GlobalAllocator_1423f26b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void* unk70(void* context, uint32_t size, uint32_t* info) = 0;
    virtual void* unk78(void* context) = 0;
};

struct TextFormat_1423f26b0
{
    uint8_t unk00[0x50];              

    void Text_TextFormat_ctor(void* heap);
    void Text_TextFormat_InitByDefaultValues();
    void Text_TextFormat_dtor();
};

struct ParagraphFormat_1423f26b0
{
    uint64_t unk00;                   
    uint32_t value08;                 
    uint32_t unk0c;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint32_t unk20;                   

    void Text_ParagraphFormat_InitByDefaultValues();
    void Text_ParagraphFormat_dtor();
};

extern GlobalAllocator_1423f26b0* Scaleform_Memory_pGlobalHeap;

DocView_1423f26b0* Text_DocView_ctor(void* memory, Allocator_1423f26b0* allocator,
                                 FontManager_1423f26b0* fontManager, Log_1423f26b0* log);

void Render_TreeText_Init(Entry_1423f26b0* entry, Allocator_1423f26b0* allocator,
                   FontManager_1423f26b0* fontManager, Log_1423f26b0* log)
{
    EntryData_1423f26b0* data = entry->ContextImpl_Entry_getWritableData(0x400);
    if (data->docView != 0)
        return;

    uint32_t allocationInfo = 0x4a;
    ParagraphFormat_1423f26b0 paragraph;
    TextFormat_1423f26b0 textFormat;

    void* memory = Scaleform_Memory_pGlobalHeap->unk70(entry, 0x150, &allocationInfo);
    DocView_1423f26b0* newView = memory != 0 ? Text_DocView_ctor(memory, allocator, fontManager, log) : 0;

    DocView_1423f26b0* previousView = data->docView;
    if (previousView != 0)
        previousView->Scaleform_RefCountImpl_Release();
    data->docView = newView;

    textFormat.Text_TextFormat_ctor(Scaleform_Memory_pGlobalHeap->unk78(entry));
    textFormat.Text_TextFormat_InitByDefaultValues();
    data->docView->styledText->Text_StyledText_SetDefaultTextFormat(&textFormat);

    paragraph.unk00 = 0;
    paragraph.value08 = 1;
    paragraph.unk10 = 0;
    paragraph.unk18 = 0;
    paragraph.unk20 = 0;
    paragraph.Text_ParagraphFormat_InitByDefaultValues();
    data->docView->styledText->Text_StyledText_SetDefaultParagraphFormat(&paragraph);

    uintptr_t entryAddress = reinterpret_cast<uintptr_t>(entry);
    uintptr_t pageAddress = entryAddress & 0xfffffffffffff000ULL;
    int64_t slotOffset = static_cast<int64_t>(entryAddress - pageAddress) - 0x38;
    int64_t quotient = slotOffset / 56;
    EntryTable_1423f26b0* table = reinterpret_cast<PageHeader_1423f26b0*>(pageAddress)->table;
    uint32_t index = static_cast<uint32_t>(quotient);
    EntryData_1423f26b0* otherData = table->entries[index];
    DocView_1423f26b0* otherView = otherData->docView;
    if (otherView != 0)
        otherView->flag148 &= 0xbf;

    entry->ContextImpl_Entry_getWritableData(0x400)->flagA0 |= 1;
    if (entry->unk28 == 0)
        entry->ContextImpl_Entry_addToPropagateImpl();

    paragraph.Text_ParagraphFormat_dtor();
    textFormat.Text_TextFormat_dtor();
}
}   // namespace f4m_1423f26b0

// @f4 0x1423f2860
// Scaleform::Render::TreeText::Init   render_treetext.cpp:165
namespace f4m_1423f2870 {
extern "C" void* ContextImpl_Entry_getWritableData(void* self, uint32_t size);
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Cls_1423f2870 {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" void Render_TreeText_Init_2(Cls_1423f2870* self, void* arg)
{
    void* obj = ContextImpl_Entry_getWritableData(self, 0x400);
    Cls_1423f2870* p = static_cast<Cls_1423f2870*>(obj);
    if (arg != nullptr) {
        Scaleform_RefCountImpl_AddRef(arg);
    }
    void* old = p->ptr90;
    if (old != nullptr) {
        Scaleform_RefCountImpl_Release(old);
    }
    p->ptr90 = arg;
}
}   // namespace f4m_1423f2870

// @f4 0x1423f29c0
// Scaleform::Render::TreeText::IsMultiline   render_treetext.cpp:416
namespace f4m_1423f29d0 {
uint8_t Render_TreeText_IsMultiline(uint64_t argument1)



{

  int64_t value1;

  

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    return *(uint8_t *)(value1 + 0x148) >> 2 & 1;

  }

  return 0;

}
}   // namespace f4m_1423f29d0

// @f4 0x1423f2a20
// Scaleform::Render::TreeText::IsWordWrap   render_treetext.cpp:443
namespace f4m_1423f2a30 {
uint8_t Render_TreeText_IsWordWrap(uint64_t argument1)



{

  int64_t value1;

  

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    return *(uint8_t *)(value1 + 0x148) >> 3 & 1;

  }

  return 0;

}
}   // namespace f4m_1423f2a30

// @f4 0x1423f2a80
// Scaleform::Render::TreeText::NotifyLayoutChanged   render_treetext.cpp:748
namespace f4m_1423f2a90 {
extern "C" void* ContextImpl_Entry_getWritableData(void* self, uint32_t flags);
extern "C" void ContextImpl_Entry_addToPropagateImpl(void* self);

extern "C" void Render_TreeText_NotifyLayoutChanged(void* self)
{
    uint8_t* obj = static_cast<uint8_t*>(ContextImpl_Entry_getWritableData(self, 0x400));
    obj[0xA0] |= 1;
    if (*reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x28) == nullptr) {
        ContextImpl_Entry_addToPropagateImpl(self);
    }
}
}   // namespace f4m_1423f2a90

// @f4 0x1423f2d80
// Scaleform::Render::TreeText::SetAAMode   render_treetext.cpp:592
namespace f4m_1423f2d90 {
extern void ContextImpl_Entry_addToPropagateImpl(uint64_t);
extern uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);

void Render_TreeText_SetAAMode(uint64_t argument1,int argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    if (argument2 == 1) {
      *(uint8_t *)(value1 + 0x148) = *(uint8_t *)(value1 + 0x148) | 0x40;
    }
    else {
      *(uint8_t *)(value1 + 0x148) = *(uint8_t *)(value1 + 0x148) & 0xbf;
    }
  }
  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1), (uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    ContextImpl_Entry_addToPropagateImpl((uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_1423f2d90

// @f4 0x1423f2f50
// Scaleform::Render::TreeText::SetBackgroundColor   render_treetext.cpp:565
namespace f4m_1423f2f60 {
void Render_TreeText_SetBackgroundColor(void* block, uint32_t value);

// Forwards the value pointed to by the second argument to the block handler.
void Render_TreeText_SetBackgroundColor_2(void* block, uint32_t* value)
{
    Render_TreeText_SetBackgroundColor(block, *value);
}
}   // namespace f4m_1423f2f60

// @f4 0x1423f2f60
// Scaleform::Render::TreeText::SetBackgroundColor   render_treetext.cpp:570
namespace f4m_1423f2f70 {
struct ChunkHeader_1423f2f70;

struct PageHeader_1423f2f70 {
    uint8_t unk00[0x20];
    struct ChunkTable_1423f2f70* table;
};

struct ChunkTable_1423f2f70 {
    uint8_t unk00[0x28];
    struct PoolSlot_1423f2f70* slots[1];
};

struct PoolSlot_1423f2f70 {
    uint8_t unk00[0x90];
    uint32_t* counter;
};

struct Node_1423f2f70 {
    uint8_t unk00[0x28];
    void* payload;
};

extern "C" {
    void* ContextImpl_Entry_getWritableData(void* object, uint32_t size);
    void ContextImpl_Entry_addToPropagateImpl(void* object);
}

void Render_TreeText_SetBackgroundColor(Node_1423f2f70* node, uint32_t index)
{
    int64_t address = (int64_t)node;
    PageHeader_1423f2f70* page = (PageHeader_1423f2f70*)(address & 0xFFFFFFFFFFFFF000LL);
    int64_t offset = address - (int64_t)page - 0x38;
    int64_t slotIndex = offset / 0x38;
    PoolSlot_1423f2f70* slot = page->table->slots[(uint32_t)slotIndex];

    if (slot->counter != 0)
        *(uint32_t*)((uint8_t*)slot->counter + 0x13C) = index;

    uint8_t* block = (uint8_t*)ContextImpl_Entry_getWritableData(node, 0x400);
    block[0xA0] |= 1;

    if (node->payload == 0)
        ContextImpl_Entry_addToPropagateImpl(node);
}
}   // namespace f4m_1423f2f70

// @f4 0x1423f2ff0
// Scaleform::Render::TreeText::SetBorderColor   render_treetext.cpp:538
namespace f4m_1423f3000 {
extern void Render_TreeText_SetBorderColor(void* context, unsigned int value);
void Render_TreeText_SetBorderColor_2(void* context, const unsigned int* value)
{
    Render_TreeText_SetBorderColor(context, *value);
}
}   // namespace f4m_1423f3000

// @f4 0x1423f3000
// Scaleform::Render::TreeText::SetBorderColor   render_treetext.cpp:543
namespace f4m_1423f3010 {
extern void ContextImpl_Entry_addToPropagateImpl(uint64_t);
extern uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);

void Render_TreeText_SetBorderColor(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x138) = argument2;
  }
  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1), (uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    ContextImpl_Entry_addToPropagateImpl((uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_1423f3010

// @f4 0x1423f3090
// Scaleform::Render::TreeText::SetBounds   render_treetext.cpp:257
namespace f4m_1423f30a0 {
extern "C" void Text_DocView_SetViewRect(void* self, void* a, uint32_t b);
extern "C" void* ContextImpl_Entry_getWritableData(void* self, uint32_t flags);
extern "C" void ContextImpl_Entry_addToPropagateImpl(void* self);

struct Cls_1423f30a0 {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void Render_TreeText_SetBounds(Cls_1423f30a0* self, void* a)
{
    uint64_t r9 = reinterpret_cast<uint64_t>(self) & 0xfffffffffffff000ULL;
    uint64_t r8 = reinterpret_cast<uint64_t>(self) - r9 - 0x38;
    int64_t idx = static_cast<int64_t>(r8) / 0x38;
    uint32_t ecx = static_cast<uint32_t>(idx);
    uint8_t* table = *reinterpret_cast<uint8_t**>(r9 + 0x20);
    void* entry = *reinterpret_cast<void**>(table + static_cast<uint64_t>(ecx) * 8 + 0x28);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x90);
    if (target != nullptr) {
        Text_DocView_SetViewRect(target, a, 1);
    }
    uint8_t* obj = static_cast<uint8_t*>(ContextImpl_Entry_getWritableData(self, 0x400));
    obj[0xa0] |= 1;
    if (self->unk28 == nullptr) {
        ContextImpl_Entry_addToPropagateImpl(self);
    }
}
}   // namespace f4m_1423f30a0

// @f4 0x1423f3b90
// Scaleform::Render::TreeText::SetHtmlText   render_treetext.cpp:239
namespace f4m_1423f3ba0 {
struct Target_1423f3ba0
{
    char pad00[0xa0];
    uint8_t flags;                      // 0xa0
};

struct Slot_1423f3ba0
{
    char pad00[0x90];
    void* handler;                      // 0x90
};

struct Owner_1423f3ba0
{
    char pad00[0x28];
    Slot_1423f3ba0* slots[1];           // 0x28
};

struct PageHeader_1423f3ba0
{
    char pad00[0x20];
    Owner_1423f3ba0* owner;             // 0x20
};

struct Text_1423f3ba0
{
    uint64_t bits;                      // 0x00, low 2 bits are flags
};

class Object_1423f3ba0
{
public:
    void Render_TreeText_SetHtmlText(Text_1423f3ba0* text, void* arg);

    char pad00[0x28];
    void* field28;                      // 0x28
    char pad30[8];
};

void* Scaleform_String_GetLength(Text_1423f3ba0* text);
void Text_DocView_ParseHtml(void* handler, void* text, void* a, void* b, void* c, void* d, void* e, void* f);
Target_1423f3ba0* ContextImpl_Entry_getWritableData(Object_1423f3ba0* self, uint32_t value);
void ContextImpl_Entry_addToPropagateImpl(Object_1423f3ba0* self);

void Object_1423f3ba0::Render_TreeText_SetHtmlText(Text_1423f3ba0* text, void* arg)
{
    PageHeader_1423f3ba0* page = (PageHeader_1423f3ba0*)((uintptr_t)this & ~(uintptr_t)0xfff);
    int64_t offset = (char*)this - (char*)page - 0x38;
    uint32_t index = (uint32_t)(offset / 0x38);
    void* handler = page->owner->slots[index]->handler;
    if (handler)
    {
        char* data = (char*)(text->bits & ~(uint64_t)3);
        Text_DocView_ParseHtml(handler, data + 0xc, Scaleform_String_GetLength(text), 0, arg, 0, 0, 0);
    }
    ContextImpl_Entry_getWritableData(this, 0x400)->flags |= 1;
    if (!field28)
        ContextImpl_Entry_addToPropagateImpl(this);
}
}   // namespace f4m_1423f3ba0

// @f4 0x1423f3c70
// Scaleform::Render::TreeText::SetHtmlText   render_treetext.cpp:217
namespace f4m_1423f3c80 {
void Text_DocView_ParseHtml(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
void ContextImpl_Entry_addToPropagateImpl(uint64_t);

void Render_TreeText_SetHtmlText_2(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)

{
  int64_t value1;
  
  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    Text_DocView_ParseHtml((uint64_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(0),(uint64_t)(argument4),(uint64_t)(0),(uint64_t)(0),(uint64_t)(0));
  }
  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1),(uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    ContextImpl_Entry_addToPropagateImpl((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1423f3c80

// @f4 0x1423f3d20
// Scaleform::Render::TreeText::SetHtmlText   render_treetext.cpp:229
namespace f4m_1423f3d30 {
void Text_DocView_ParseHtml_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
void ContextImpl_Entry_addToPropagateImpl(uint64_t);

void Render_TreeText_SetHtmlText_3(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)

{
  int64_t value1;
  
  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    Text_DocView_ParseHtml_2((uint64_t)(value1),(uint64_t)(argument2),(uint64_t)(argument3),(uint64_t)(0),(uint64_t)(argument4),(uint64_t)(0),(uint64_t)(0),(uint64_t)(0));
  }
  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1),(uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(argument1 + 0x28) == 0) {
    ContextImpl_Entry_addToPropagateImpl((uint64_t)(argument1));
  }
  return;
}
}   // namespace f4m_1423f3d30

// @f4 0x1423f3dd0
// Scaleform::Render::TreeText::SetLayout   render_treetext.cpp:133
namespace f4m_1423f3de0 {
struct Local8;
class Type_146577eb0;
struct Result0;
struct Object;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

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
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

struct Result0
{
	char pad00[0x98];
	unsigned __int64 u98;
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
Result0* ContextImpl_Entry_getWritableData(Object*, unsigned int);
unsigned __int64 Render_TextLayout_ctor(unsigned __int64, unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void ContextImpl_Entry_addToPropagateImpl(Object*);

void Render_TreeText_SetLayout(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	Result0* r0 = ContextImpl_Entry_getWritableData(apThis, 0x400);
	Type_146577eb0* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x4a;
	unsigned __int64 r1 = v0->V14(apThis, 0xc0, &kLocal8);
	unsigned __int64 v1;
	if (r1)
	{
	unsigned __int64 r2 = Render_TextLayout_ctor(r1, auiArg1);
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = r0->u98;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	r0->u98 = v1;
	if (!apThis->u28)
	{
	ContextImpl_Entry_addToPropagateImpl(apThis);
	}
}
}   // namespace f4m_1423f3de0

// @f4 0x1423f3e70
// Scaleform::Render::TreeText::SetLetterSpacing   render_treetext.cpp:371
namespace f4m_1423f3e80 {
// Scaleform render tree, text setters. The tree keeps its entries in 4 KB pages and the
// snapshot of a page maps an entry slot to the data of the node that owns the entry.

namespace Scaleform
{
class MemoryHeap;

struct MemoryHeapVtbl
{
    unsigned char reserved00[0x78];                                          // destructor, arena, heap and allocation slots
    MemoryHeap* (*pGetAllocHeap)(MemoryHeap* pthis, const void* pallocated);  // 0x78
};

class MemoryHeap
{
public:
    MemoryHeapVtbl* pVtbl;               // 0x00
};

// src: reasoned
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;        // pGlobalHeap

namespace Render
{
namespace Text
{
class StyledText;
class TextAllocator;
class TextFormat;

class TextFormatPtr
{
public:
    TextFormat* operator->() const
    {
        return pObject;
    }

    TextFormat* pObject;
};

class TextFormat
{
public:
    TextFormat Merge(const TextFormat& other) const;

    enum
    {
        Present_LetterSpacing = 0x2,
    };

    void* pAllocator;                    // 0x00
    unsigned int RefCount;               // 0x08
    unsigned int reserved0C;             // 0x0C
    unsigned char TextSources[0x34];     // 0x10 font list, url, image tag, font handle, color
    __int16 LetterSpacing;               // 0x44
    unsigned __int16 FontSize;           // 0x46
    unsigned __int8 FormatFlags;         // 0x48
    unsigned __int8 reserved49;          // 0x49
    unsigned __int16 PresentMask;        // 0x4A
};

class DocView
{
public:
    void SetTextFormat(const TextFormat& fmt, unsigned __int64 startPos, unsigned __int64 endPos);

    unsigned char reserved00[0x10];      // reference counted base
    StyledText* pText;                   // 0x10
};

// Text::Allocator: the format store a styled text borrows
class TextAllocator
{
public:
    unsigned char reserved00[0x30];      // format stores and counters
    MemoryHeap* pHeap;                   // 0x30
};

class StyledText
{
public:
    void SetDefaultTextFormat(const TextFormat& fmt);

    MemoryHeap* GetHeap() const
    {
        if (!pTextAllocator)
            return Scaleform_Memory_pGlobalHeap->pVtbl->pGetAllocHeap(Scaleform_Memory_pGlobalHeap, this);
        return pTextAllocator->pHeap;
    }

    unsigned char reserved00[0x10];      // reference counted base
    TextAllocator* pTextAllocator;       // 0x10
    unsigned char reserved18[0x20];      // paragraph array and the default paragraph format
    TextFormatPtr pDefaultTextFormat;    // 0x38
};
}

namespace ContextImpl
{
class EntryData;
struct SnapshotPage;

struct PropagateNode
{
    PropagateNode* pPrev;                // 0x00
    PropagateNode* pNext;                // 0x08
};

class Entry
{
public:
    Entry* pPrev;                        // 0x00
    Entry* pNext;                        // 0x08
    EntryData* pNative;                  // 0x10
    void* pRenderer;                     // 0x18
    Entry* pParent;                      // 0x20
    PropagateNode PNode;                 // 0x28

protected:
    EntryData* getWritableData(unsigned int flags);
    void addToPropagateImpl();
};

struct EntryPageBase
{
    EntryPageBase* pPrev;                // 0x00
    EntryPageBase* pNext;                // 0x08
    unsigned int UseCount;               // 0x10
    unsigned int reserved14;             // 0x14
    void* pSnapshot;                     // 0x18
    SnapshotPage* pSnapshotPage;         // 0x20
    void* pDisplaySnapshotPage;          // 0x28
    void* pTempPage;                     // 0x30
};

struct SnapshotPage
{
    SnapshotPage* pPrev;                 // 0x00
    SnapshotPage* pNext;                 // 0x08
    void* pEntryPage;                    // 0x10
    SnapshotPage* pOlderSnapshotPage;    // 0x18
    SnapshotPage* pNewerSnapshotPage;    // 0x20
    EntryData* pData[72];                // 0x28
};

struct EntryPage : EntryPageBase
{
    Entry Entries[72];                   // 0x38
};
}

class TreeNode : public ContextImpl::Entry
{
};

class TreeText : public TreeNode
{
public:
    class NodeData
    {
    public:
        enum
        {
            TextFlags_RebuildLayout = 0x1,
        };

        unsigned char reserved00[0x90];  // transform, state bag, cxform and bounds of the node data
        Text::DocView* pDocView;         // 0x90
        void* pLayout;                   // 0x98
        unsigned __int8 TextFlags;       // 0xA0
    };

    void SetLetterSpacing(float letterSpacing, unsigned __int64 startPos, unsigned __int64 endPos);
};
}
}

extern "C" void Text_TextFormat_ctor(Scaleform::Render::Text::TextFormat* fmt, Scaleform::MemoryHeap* pheap);  // TextFormat::TextFormat
extern "C" void Text_TextFormat_dtor(Scaleform::Render::Text::TextFormat* fmt);                                 // TextFormat::~TextFormat
// TextFormat::Merge, returning the merged format it wrote
extern "C" Scaleform::Render::Text::TextFormat* Text_TextFormat_Merge(Scaleform::Render::Text::TextFormat* pthis,
                                                             Scaleform::Render::Text::TextFormat* pmerged,
                                                             const Scaleform::Render::Text::TextFormat* pother);

// src: PC_PDB_2019 0x1423f3e80
void Scaleform::Render::TreeText::SetLetterSpacing(float letterSpacing, unsigned __int64 startPos, unsigned __int64 endPos)
{
    ContextImpl::EntryPage* ppage = (ContextImpl::EntryPage*)((uintptr_t)this & ~(uintptr_t)0xFFF);
    unsigned int index = (unsigned int)((ContextImpl::Entry*)this - ppage->Entries);
    NodeData* pnode = (NodeData*)ppage->pSnapshotPage->pData[index];

    if (pnode->pDocView)
    {
        Text::TextFormat fmt;
        Text_TextFormat_ctor(&fmt, pnode->pDocView->pText->GetHeap());

        fmt.PresentMask |= Text::TextFormat::Present_LetterSpacing;
        fmt.LetterSpacing = (__int16)(letterSpacing * 20.0f);
        pnode->pDocView->SetTextFormat(fmt, startPos, endPos);
        Text::DocView* pdocView = pnode->pDocView;
        Text::TextFormat result;
        pdocView->pText->SetDefaultTextFormat(
            *Text_TextFormat_Merge(pdocView->pText->pDefaultTextFormat.operator->(), &result, &fmt));

        Text_TextFormat_dtor(&result);
        Text_TextFormat_dtor(&fmt);
    }

    NodeData* pdata = (NodeData*)getWritableData(0x400);
    pdata->TextFlags |= NodeData::TextFlags_RebuildLayout;
    if (!PNode.pPrev)
        addToPropagateImpl();
}
}   // namespace f4m_1423f3e80

// @f4 0x1423f3fc0
// Scaleform::Render::TreeText::SetMultiline   render_treetext.cpp:401
namespace f4m_1423f3fd0 {
// src: RTTI / symbols in the executable
extern "C" void* ContextImpl_Entry_getWritableData(void* self, uint32_t flags);
extern "C" void ContextImpl_Entry_addToPropagateImpl(void* self);

void Render_TreeText_SetMultiline(void* self, bool multiline)
{
    char* page = (char*)((uintptr_t)self & ~(uintptr_t)0xfff);
    int64_t off = (char*)self - page - 0x38;
    uint32_t idx = (uint32_t)(off / 56);
    void** table = *(void***)(page + 0x20);
    void* entry = *((void**)((char*)table + (uint64_t)idx * 8 + 0x28));
    void* data = *(void**)((char*)entry + 0x90);
    if (data) {
        if (multiline)
            *(uint8_t*)((char*)data + 0x148) |= 4;
        else
            *(uint8_t*)((char*)data + 0x148) &= ~4;
    }
    void* writable = ContextImpl_Entry_getWritableData(self, 0x400);
    *(uint8_t*)((char*)writable + 0xa0) |= 1;
    if (*(void**)((char*)self + 0x28) == 0)
        ContextImpl_Entry_addToPropagateImpl(self);
}
}   // namespace f4m_1423f3fd0

// @f4 0x1423f4060
// Scaleform::Render::TreeText::SetText   render_treetext.cpp:197
namespace f4m_1423f4070 {
struct Source_1423f4070 {
    uint64_t value;               
};

struct Block_1423f4070 {
    uint8_t unk00[0x90];          
    void* unk90;                  
};

struct BlockTable_1423f4070 {
    uint8_t unk00[0x28];          
    Block_1423f4070* blocks[1];   
};

struct PageHeader_1423f4070 {
    uint8_t unk00[0x20];          
    BlockTable_1423f4070* table;  
};

struct Object_1423f4070 {
    uint8_t unk00[0x28];          
    uint64_t unk28;               
};

struct Result_1423f4070 {
    uint8_t unk00[0xa0];          
    uint8_t unkA0;                
};

void* Scaleform_String_GetLength(Source_1423f4070* source);
void Text_DocView_SetText(void* target, uint8_t* data, void* value);
Result_1423f4070* ContextImpl_Entry_getWritableData(Object_1423f4070* object, uint32_t flags);
Result_1423f4070* ContextImpl_Entry_addToPropagateImpl(Object_1423f4070* object);

Result_1423f4070* Render_TreeText_SetText(Object_1423f4070* object, Source_1423f4070* source)
{
    PageHeader_1423f4070* page = (PageHeader_1423f4070*)((uintptr_t)object & ~(uintptr_t)0xfff);
    uint32_t index = (uint32_t)(((char*)object - (char*)page - 0x38) / 0x38);
    void* allocator = page->table->blocks[index]->unk90;

    if (allocator != 0) {
        uint8_t* aligned = (uint8_t*)(source->value & ~(uint64_t)3);
        void* extra = Scaleform_String_GetLength(source);
        Text_DocView_SetText(allocator, aligned + 0xc, extra);
    }

    Result_1423f4070* result = ContextImpl_Entry_getWritableData(object, 0x400);
    result->unkA0 |= 1;
    if (object->unk28 == 0)
        return ContextImpl_Entry_addToPropagateImpl(object);
    return result;
}
}   // namespace f4m_1423f4070

// @f4 0x1423f4120
// Scaleform::Render::TreeText::SetText   render_treetext.cpp:177
namespace f4m_1423f4130 {
// src: PC_PDB_2019 0x1423f4130
// void Scaleform::Render::TreeText::SetText(char const* putf8Str, unsigned __int64 lengthInBytes)
// (Scaleform/Render/Render_TreeText.cpp): hands the text to the node's document view, then marks the text layout
// as changed and queues the node for propagation.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        namespace Text
        {
            class DocView;
        }
    }
}

// src: PC_PDB_2019 (Scaleform::Render::Text::DocView::SetText; not bound in the symbol map yet)
void Text_DocView_SetText(Scaleform::Render::Text::DocView* apView, const char* putf8Str, Scaleform::UPInt lengthInBytes);

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::DocView)
            class DocView
            {
            public:
                void SetText(const char* putf8Str, UPInt lengthInBytes) { Text_DocView_SetText(this, putf8Str, lengthInBytes); }
            };
        }

        namespace ContextImpl
        {
            // src: Scaleform SDK (ContextImpl::EntryData, reduced)
            class EntryData
            {
            };

            // src: Scaleform SDK (ContextImpl::SnapshotPage, reduced: the entries' data pointers of the snapshot)
            struct SnapshotPage
            {
                char unk00[0x28];
                EntryData* pData[1];    // 28
            };

            class Entry;

            // src: Scaleform SDK (ContextImpl::EntryPage, reduced: 4 KB aligned page of 0x38-byte entries)
            struct EntryPage
            {
                enum { PageSize = 0x1000 };

                char unk00[0x20];
                SnapshotPage* pSnapshotPage;    // 20
                char unk28[0x38 - 0x28];
            };

            // src: Scaleform SDK (ContextImpl::Entry, reduced)
            class Entry
            {
            public:
                EntryPage* GetEntryPage() const
                {
                    return (EntryPage*)((UPInt)this & ~(UPInt)(EntryPage::PageSize - 1));
                }
                unsigned GetEntryIndex() const
                {
                    return (unsigned)(this - (const Entry*)(GetEntryPage() + 1));
                }
                const EntryData* GetDisplayDataBase() const
                {
                    return GetEntryPage()->pSnapshotPage->pData[GetEntryIndex()];
                }

            protected:
                EntryData* getWritableData(unsigned changeBits);
                void addToPropagateImpl();

                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                char unk00[0x28];
                Entry* pPropagateNext;      // 28
                char unk30[0x38 - 0x30];
            };
        }

        // src: Scaleform SDK (Render::Change_TextLayout)
        enum { Change_TextLayout = 0x400 };

        // src: PC_PDB_2019 (Scaleform::Render::TreeNode)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PC_PDB_2019 (Scaleform::Render::TreeText)
        class TreeText : public TreeNode
        {
        public:
            // src: Scaleform SDK (TreeText::NodeData, reduced)
            struct NodeData : public ContextImpl::EntryData
            {
                enum { Flag_LayoutChanged = 1 };

                char unk00[0x90];
                Text::DocView* pDocView;    // 90
                char unk98[0xa0 - 0x98];
                unsigned char LayoutFlags;  // a0
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
            NodeData* GetWritableData(unsigned changeBits) { return (NodeData*)getWritableData(changeBits); }

            void NotifyLayoutChanged()
            {
                NodeData* pdata = GetWritableData(Change_TextLayout);
                pdata->LayoutFlags |= NodeData::Flag_LayoutChanged;
                AddToPropagate();
            }

            void SetText(const char* putf8Str, UPInt lengthInBytes);
        };

        void TreeText::SetText(const char* putf8Str, UPInt lengthInBytes)
        {
            const NodeData* pdata = GetDisplayData();
            if (pdata->pDocView)
                pdata->pDocView->SetText(putf8Str, lengthInBytes);
            NotifyLayoutChanged();
        }
    }
}
}   // namespace f4m_1423f4130

// @f4 0x1423f41b0
// Scaleform::Render::TreeText::SetText   render_treetext.cpp:187
namespace f4m_1423f41c0 {
struct Target_1423f41c0
{
    char pad00[0xa0];
    uint8_t flags;                      // 0xa0
};

struct Slot_1423f41c0
{
    char pad00[0x90];
    void* handler;                      // 0x90
};

struct Owner_1423f41c0
{
    char pad00[0x28];
    Slot_1423f41c0* slots[1];           // 0x28
};

struct PageHeader_1423f41c0
{
    char pad00[0x20];
    Owner_1423f41c0* owner;             // 0x20
};

class Object_1423f41c0
{
public:
    void Render_TreeText_SetText_2(void* arg, void* arg2);

    char pad00[0x28];
    void* field28;                      // 0x28
    char pad30[8];
};

void Text_DocView_SetText_2(void* handler, void* arg, void* arg2);
Target_1423f41c0* ContextImpl_Entry_getWritableData(Object_1423f41c0* self, uint32_t value);
void ContextImpl_Entry_addToPropagateImpl(Object_1423f41c0* self);

void Object_1423f41c0::Render_TreeText_SetText_2(void* arg, void* arg2)
{
    PageHeader_1423f41c0* page = (PageHeader_1423f41c0*)((uintptr_t)this & ~(uintptr_t)0xfff);
    int64_t offset = (char*)this - (char*)page - 0x38;
    uint32_t index = (uint32_t)(offset / 0x38);
    void* handler = page->owner->slots[index]->handler;
    if (handler)
        Text_DocView_SetText_2(handler, arg, arg2);
    ContextImpl_Entry_getWritableData(this, 0x400)->flags |= 1;
    if (!field28)
        ContextImpl_Entry_addToPropagateImpl(this);
}
}   // namespace f4m_1423f41c0

// @f4 0x1423f4390
// Scaleform::Render::TreeText::SetVAlignment   render_treetext.cpp:500
namespace f4m_1423f43a0 {
// src: PC_PDB_2019 0x1423f43a0
namespace Scaleform { namespace Render {
struct TextDocument {
    char layoutState[0x149];
    unsigned char format;
    unsigned char state;
    unsigned char dirty;
};
namespace ContextImpl {
class EntryData {
public:
    char renderState[0x90];
    TextDocument* document;
    char layout[8];
    unsigned char flags;
};
struct DataPage { char header[0x28]; EntryData* entries[72]; };
class Entry {
    char nodeState[0x28];
protected:
    Entry* propagate;
    uintptr_t references;
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
};
struct EntryPage {
    char listState[0x20];
    DataPage* data;
    char pageState[16];
    Entry entries[72];
};
}
class TreeText : public ContextImpl::Entry {
public:
    enum VAlignment { Top, Center, Bottom };
    void SetVAlignment(VAlignment alignment);
};
void TreeText::SetVAlignment(VAlignment alignment) {
    using namespace ContextImpl;
    EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    unsigned index = static_cast<unsigned>(static_cast<Entry*>(this) - page->entries);
    TextDocument* doc = page->data->entries[index]->document;
    if (doc) {
        unsigned value;
        switch (alignment) {
        case Center: value = 3; break;
        case Bottom: value = 2; break;
        default: value = 1; break;
        }
        doc->format &= ~12;
        doc->format |= (value & 3) << 2;
        doc->dirty |= 1;
    }
    getWritableData(0x400)->flags |= 1;
    if (!propagate) addToPropagateImpl();
}
} }
}   // namespace f4m_1423f43a0

// @f4 0x1423f4450
// Scaleform::Render::TreeText::SetWordWrap   render_treetext.cpp:427
namespace f4m_1423f4460 {
// src: PDB 1.10.155

namespace Scaleform {
namespace Render {

namespace ContextImpl {

class EntryData
{
public:
    unsigned char reserved[0xa0];
    unsigned char flags;
};

struct Entry
{
protected:
    EntryData* getWritableData(unsigned int mask);
    void addToPropagateImpl();
};

} // namespace ContextImpl

namespace Text {

struct DocView
{
    void SetWordWrap();
    void ClearWordWrap();
};

} // namespace Text

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* docView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText : ContextImpl::Entry
{
    unsigned char reserved[0x28];
    void* propagationLink;

public:
    void SetWordWrap(bool set);
};

void TreeText::SetWordWrap(bool set)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    NodeRecord* record = page->table->records[index];
    Text::DocView* docView = record->docView;

    if (docView)
    {
        if (set)
            docView->SetWordWrap();
        else
            docView->ClearWordWrap();
    }

    ContextImpl::EntryData* data = getWritableData(0x400);
    data->flags |= 1;

    if (!propagationLink)
        addToPropagateImpl();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f4460

// @f4 0x1423f44f0
// Scaleform::Render::TreeText::UpdateDefaultParagraphFormat   render_treetext.cpp:287
namespace f4m_1423f4500 {
extern "C" void* Text_ParagraphFormat_Merge(void* self, void* out);
extern "C" void Text_StyledText_SetDefaultParagraphFormat(void* self, void* in);
extern "C" void Text_ParagraphFormat_dtor(void* self);

struct Cls_1423f4500 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void Render_TreeText_UpdateDefaultParagraphFormat(void* self, Cls_1423f4500* arg)
{
    uint8_t buf[0x30];
    void* p = arg->ptr10;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x30);
    void* r = Text_ParagraphFormat_Merge(q, buf);
    Text_StyledText_SetDefaultParagraphFormat(arg->ptr10, r);
    Text_ParagraphFormat_dtor(buf);
}
}   // namespace f4m_1423f4500

// @f4 0x1423f4530
// Scaleform::Render::TreeText::UpdateDefaultTextFormat   render_treetext.cpp:281
namespace f4m_1423f4540 {
extern "C" void* Text_TextFormat_Merge(void* self, void* out);
extern "C" void Text_StyledText_SetDefaultTextFormat(void* self, void* in);
extern "C" void Text_TextFormat_dtor(void* self);

struct Cls_1423f4540 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void Render_TreeText_UpdateDefaultTextFormat(void* self, Cls_1423f4540* arg)
{
    uint8_t buf[0x50];
    void* p = arg->ptr10;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x38);
    void* r = Text_TextFormat_Merge(q, buf);
    Text_StyledText_SetDefaultTextFormat(arg->ptr10, r);
    Text_TextFormat_dtor(buf);
}
}   // namespace f4m_1423f4540

// @f4 0x142b364e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b364f0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b364f0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b364f0
