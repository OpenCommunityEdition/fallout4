#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <atomic>
#include <type_traits>
#include <xmmintrin.h>
#include <math.h>
#include <stdlib.h>
#include <stdarg.h>
#include <float.h>
#include <cstdint>
#include "BSTArray.h"

// @f4 0x14205b090
// Scaleform::HashNode<Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key,Scaleform::GFx::AS3::ClassTraits::Traits *,Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx   sf_hash.h:1147
namespace f4m_14205b0a0 {
struct A_14205b0a0
{
    char pad00[0x18];
    uint32_t refCount;      // 0x18
};

struct B_14205b0a0
{
    char pad00[0x20];
    uint32_t flags;         // 0x20
};

struct Handle_14205b0a0
{
    A_14205b0a0* first;     // 0x00
    B_14205b0a0* second;    // 0x08
    void* third;            // 0x10

    Handle_14205b0a0* Scaleform_HashNode_ctor_7(const Handle_14205b0a0* other);
};

Handle_14205b0a0* Handle_14205b0a0::Scaleform_HashNode_ctor_7(const Handle_14205b0a0* other)
{
    first = other->first;
    ++first->refCount;
    second = other->second;
    if (second)
        second->flags = (second->flags + 1) & 0x8fbfffff;
    third = other->third;
    return this;
}
}   // namespace f4m_14205b0a0

// @f4 0x14205ba40
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key,Scaleform::GFx::AS3::ClassTraits::Traits *,Scaleform::GFx:   sf_hash.h:1232
namespace f4m_14205ba50 {
struct FUN_14205ba50_Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct FUN_14205ba50_Ref {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" FUN_14205ba50_Src* Scaleform_HashsetCachedNodeEntry_ctor(FUN_14205ba50_Src* self, FUN_14205ba50_Src* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    FUN_14205ba50_Ref* ref = reinterpret_cast<FUN_14205ba50_Ref*>(self->unk10);
    ++ref->unk18;
    self->unk18 = src->unk18;
    if (self->unk18 != 0) {
        FUN_14205ba50_Ref* ref2 = reinterpret_cast<FUN_14205ba50_Ref*>(self->unk18);
        ref2->unk20 = (ref2->unk20 + 1) & 0x8FBFFFFF;
    }
    self->unk20 = src->unk20;
    return self;
}
}   // namespace f4m_14205ba50

// @f4 0x1420604f0
// Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key::Key   as3_vm.h:187
namespace f4m_142060500 {
struct RefCounted_142060500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;   
};

struct FlaggedObject_142060500 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;    
};

struct Pair_142060500 {
    RefCounted_142060500* first;  
    FlaggedObject_142060500* second; 
};

Pair_142060500* MultinameHash_Key_ctor(Pair_142060500* dest, const Pair_142060500* src)
{
    RefCounted_142060500* first = src->first;
    dest->first = first;
    ++first->refCount;

    FlaggedObject_142060500* second = src->second;
    dest->second = second;
    if (second != 0) {
        uint32_t flags = second->flags + 1;
        second->flags = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace f4m_142060500

// @f4 0x142068b60
// Scaleform::HashNode<Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key,Scaleform::GFx::AS3::ClassTraits::Traits *,Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx
namespace f4m_142068b70 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject142068b70 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject142068b70* object);

struct Owner142068b70 {
    char pad00[0x18];
    int32_t users;  // 18
};
// Release the owner once its last user is gone.
void GFx_ASStringNode_ReleaseNode(Owner142068b70* owner);

// A value holding an object pointer; bit 0 set marks a tagged (unowned) pointer.
struct Value142068b70 {
    Owner142068b70* owner;  // 00
    uintptr_t object;       // 08

    void Scaleform_HashNode_dtor_3();
};

// Release the held object and the owner.
void Value142068b70::Scaleform_HashNode_dtor_3()
{
    uintptr_t held = object;
    if (held != 0)
    {
        if (held & 1)
        {
            object = held - 1;
        }
        else
        {
            GcObject142068b70* gcObject = reinterpret_cast<GcObject142068b70*>(held);
            uint32_t count = gcObject->refCount;
            if (count & 0x3fffff)
            {
                gcObject->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(gcObject);
            }
        }
    }
    Owner142068b70* valueOwner = owner;
    if (--valueOwner->users == 0)
    {
        GFx_ASStringNode_ReleaseNode(valueOwner);
    }
}
}   // namespace f4m_142068b70

// @f4 0x1420756d0
// Scaleform::HashNode<Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key,Scaleform::GFx::AS3::ClassTraits::Traits *,Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx
namespace f4m_1420756e0 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void op_delete(void* ptr);

struct Cls_1420756e0 {
    void* unk00;
    void* unk08;
};

extern "C" Cls_1420756e0* Scaleform_HashNode_scalar_deleting_destructor_6(Cls_1420756e0* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
    void* q = self->unk00;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(q);
    }
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1420756e0

// @f4 0x142084800
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key,Scaleform::GFx::AS3::ClassTraits::Traits *,Scaleform::GFx:   sf_hash.h:1244
namespace f4m_142084810 {
struct RefCounted_142084670;
struct RefTarget_1420813c0;

struct OtherObject_142084810
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    int32_t refCount;               
};

struct TaggedObject_142084810
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint32_t refCount;              
};

struct Context_142084810
{
    int64_t state;                  
    uint64_t unk08;                 
    OtherObject_142084810* other;   
    uintptr_t taggedPtr;            
};
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_142084670*);
void GFx_ASStringNode_ReleaseNode(RefTarget_1420813c0*);

void Scaleform_HashsetCachedNodeEntry_Clear(Context_142084810* self)
{
    uintptr_t tagged = self->taggedPtr;
    if (tagged != 0)
    {
        if ((tagged & 1) != 0)
        {
            self->taggedPtr = tagged - 1;
        }
        else
        {
            TaggedObject_142084810* object = reinterpret_cast<TaggedObject_142084810*>(tagged);
            if ((object->refCount & 0x3fffff) != 0)
            {
                --object->refCount;
                AS3_RefCountBaseGC_ReleaseInternal((RefCounted_142084670*)object);
            }
        }
    }

    OtherObject_142084810* other = self->other;
    if (--other->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefTarget_1420813c0*)other);

    self->state = -2;
}
}   // namespace f4m_142084810

// @f4 0x1420b3980
// Scaleform::HashsetCachedNodeEntry<Scaleform::HashNode<Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Key,Scaleform::GFx::AS3::ClassTraits::Traits *,Scaleform::GFx:   sf_hash.h:1239
namespace f4m_1420b3990 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEndOfChain_3(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1420b3990

// @f4 0x1420c6bd0
// Scaleform::GFx::AS3::MultinameHash<Scaleform::GFx::AS3::ClassTraits::Traits *,329>::Remove   as3_vm.h:243
namespace f4m_1420c6be0 {
struct Counter_1420c65c0;
struct RefCounted_1420c65f0;

struct RefCounted_1420c6be0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;          
};

struct Holder_1420c6be0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;            
};

struct Object_1420c6be0 {
    RefCounted_1420c6be0* object;
    Holder_1420c6be0* holder;
};

void Scaleform_HashSetBase_RemoveAlt_2(void* self, Object_1420c6be0* pair);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1420c65f0*);
void GFx_ASStringNode_ReleaseNode(Counter_1420c65c0*);

void AS3_MultinameHash_Remove(void* self, RefCounted_1420c6be0** objectPtr, Holder_1420c6be0* holder)
{
    RefCounted_1420c6be0* object = *objectPtr;
    ++object->refCount;

    Object_1420c6be0 pair;
    pair.object = object;
    pair.holder = holder;

    if (holder != 0)
        holder->flags = (holder->flags + 1) & 0x8fbfffff;

    Scaleform_HashSetBase_RemoveAlt_2(self, &pair);

    if (holder != 0 && (reinterpret_cast<uintptr_t>(holder) & 1) == 0)
    {
        uint32_t flags = holder->flags;
        if ((flags & 0x3fffff) != 0)
        {
            holder->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal((RefCounted_1420c65f0*)holder);
        }
    }

    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((Counter_1420c65c0*)object);
}
}   // namespace f4m_1420c6be0
