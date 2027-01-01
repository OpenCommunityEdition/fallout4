#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x1423aaae0
// Scaleform::GFx::AS3::UnboxArgV2<long,long,Scaleform::GFx::ASString const &>::UnboxArgV2<long,long,Scaleform::GFx::ASString const &>   as3_marshalling.h:2342
namespace f4m_1423aaaf0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* AS3_Value_Convert2String(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        AS3_Value_Convert2String(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<long, long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1423aaaf0
}   // namespace f4m_1423aaaf0

// @f4 0x1423ab380
// Scaleform::GFx::AS3::Instances::fl_text::Font::Font   as3_obj_text_font.cpp:51
namespace f4m_1423ab390 {
struct SharedRefBase
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t refCount;          
};

struct Subsystem208
{
    uint8_t unk000[0x208];
    SharedRefBase* shared;      
};

struct ParentNode
{
    uint8_t unk00[0x10];
    Subsystem208* subsystem;    
};

struct OwnerObject
{
    uint8_t unk00[0x80];
    ParentNode* parent;         
};

struct ContextObject
{
    void* vtable;               
    uint8_t unk08[0x38];
    SharedRefBase* ref40;       
    SharedRefBase* ref48;       
    SharedRefBase* ref50;       
    SharedRefBase* ref58;       
};

void fl_Object_ctor_3(ContextObject* context, OwnerObject* owner, void* unused);
extern void* DAT_142f03c70[];

ContextObject* fl_text_Font_ctor_4(ContextObject* context, OwnerObject* owner, void* unused)
{
    fl_Object_ctor_3(context, owner, unused);
    context->vtable = DAT_142f03c70;
    (&context->ref40)[0] = 0;

    SharedRefBase* ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref48 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref50 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref58 = ref;
    ref->refCount++;

    return context;
}
}   // namespace f4m_1423ab390

// @f4 0x1423ac0b0
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::~ConstPtr<Scaleform::Render::Text::ParagraphFormat>
namespace f4m_1423ac0c0 {
// src: reasoned name. Decrements a reference count and releases through a global manager.
void Text_ParagraphFormat_dtor(void* obj);

struct RefObj
{
    uint8_t pad[8];    // 0x00
    int32_t refCount;  // 0x08
};
struct Self { RefObj* obj; };
struct Manager { void** vtbl; };
extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstPtr_dtor(Self* self)
{
    RefObj* o = self->obj;
    if (!o)
        return;
    if (--o->refCount != 0)
        return;
    Text_ParagraphFormat_dtor(o);
    Manager* m = Scaleform_Memory_pGlobalHeap;
    ((void(*)(Manager*, RefObj*))m->vtbl[12])(m, o);
}
}   // namespace f4m_1423ac0c0

// @f4 0x1423ac0f0
// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::~ConstPtr<Scaleform::Render::Text::TextFormat>
namespace f4m_1423ac100 {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void Text_TextFormat_dtor(void* pObject); // Scaleform::Render::Text::TextFormat::~TextFormat // src: PDB 1.10.155

struct TextFormat
{
    void* vtable;   // 0x00
    int refCount;   // 0x08
};

// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::~ConstPtr // src: PDB 1.10.155
void Scaleform_ConstPtr_dtor_2(TextFormat** thisptr)
{
    TextFormat* object = *thisptr;
    if (object != nullptr && --object->refCount == 0)
    {
        Text_TextFormat_dtor(object);
        void** heap = (void**)Scaleform_Memory_pGlobalHeap;
        void** vtable = (void**)*heap;
        ((void(*)(void*, void*))vtable[0xC])(heap, object);
    }
}
}   // namespace f4m_1423ac100

// @f4 0x1423ac580
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>
namespace f4m_1423ac590 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423ac590

// @f4 0x1423ac620
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rect
namespace f4m_1423ac630 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor_2(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423ac630

// @f4 0x1423ac6c0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx
namespace f4m_1423ac6d0 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor_3(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423ac6d0

// @f4 0x1423ac760
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Tex
namespace f4m_1423ac770 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor_4(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423ac770

// @f4 0x1423ac800
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text
namespace f4m_1423ac810 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV1_dtor_5(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423ac810

// @f4 0x1423acc40
// Scaleform::GFx::AS3::AvmTextField::CSSHolder::~CSSHolder
namespace f4m_1423acc50 {
uint64_t Scaleform_ArrayDataBase_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

extern unsigned char DAT_142f04b50[];

uint64_t AvmTextField_CSSHolder_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1 - 0x1;
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
            return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
            return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
        return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
    return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
}
}   // namespace f4m_1423acc50

// @f4 0x1423acd30
// Scaleform::GFx::AS3::Instances::fl_text::Font::~Font
namespace f4m_1423acd40 {
extern void GFx_ASStringNode_ReleaseNode(void* object);
extern void Scaleform_RefCountImpl_Release(void* object);
extern void AS3_Instance_dtor(void* object);
inline void ReleaseOwnedResource(void* object)
{
    unsigned int* references = reinterpret_cast<unsigned int*>(static_cast<char*>(object) + 0x18);
    if (--*references == 0)
        GFx_ASStringNode_ReleaseNode(object);
}
// src: reasoned name; releases three retained resources and an optional owned object before base cleanup.
void DestroyThreeResourceOwner(void* object)
{
    char* state = static_cast<char*>(object);
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x58));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x50));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x48));
    void* owned = *reinterpret_cast<void**>(state + 0x40);
    if (owned)
        Scaleform_RefCountImpl_Release(owned);
    AS3_Instance_dtor(object);
}
}   // namespace f4m_1423acd40

// @f4 0x1423ad850
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::operator=
namespace f4m_1423ad860 {
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::operator= // src: PDB 1.10.155

struct Scaleform_Render_Text_ParagraphFormat // src: PDB 1.10.155
{
    void *vtable;       // +0x0
    int RefCount;       // +0x8
};

struct ConstPtr_ParagraphFormat // src: PDB 1.10.155
{
    Scaleform_Render_Text_ParagraphFormat *pObject;
};

typedef void (__fastcall *FreeFunc)(void *heap, void *pObj);

struct Scaleform_Memory_Heap // src: reasoned
{
    void *vtable;
};

extern void __fastcall Text_ParagraphFormat_dtor(Scaleform_Render_Text_ParagraphFormat *pObj);
extern Scaleform_Memory_Heap *Scaleform_Memory_pGlobalHeap;

ConstPtr_ParagraphFormat *__fastcall Scaleform_ConstPtr_op_assign(
    ConstPtr_ParagraphFormat *thisPtr,
    const ConstPtr_ParagraphFormat *__that)
{
    if (__that->pObject != nullptr)
        ++__that->pObject->RefCount;
    Scaleform_Render_Text_ParagraphFormat *pObject = thisPtr->pObject;
    if (thisPtr->pObject != nullptr && --pObject->RefCount == 0)
    {
        Text_ParagraphFormat_dtor(pObject);
        FreeFunc freeFn = (FreeFunc)((void **)Scaleform_Memory_pGlobalHeap->vtable)[0x60 / 8];
        freeFn(Scaleform_Memory_pGlobalHeap, pObject);
    }
    thisPtr->pObject = __that->pObject;
    return thisPtr;
}
}   // namespace f4m_1423ad860

// @f4 0x1423ad8b0
// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::operator=
namespace f4m_1423ad8c0 {
struct Heap_1423ad8c0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

struct Object_1423ad8c0
{
    uint64_t pad;
    uint32_t refCount;
};

extern Heap_1423ad8c0* Scaleform_Memory_pGlobalHeap;

void Text_TextFormat_dtor(Object_1423ad8c0* object);

struct Ref_1423ad8c0
{
    Object_1423ad8c0* ptr;
    Ref_1423ad8c0* Scaleform_ConstPtr_op_assign_2(Ref_1423ad8c0* other);
};

Ref_1423ad8c0* Ref_1423ad8c0::Scaleform_ConstPtr_op_assign_2(Ref_1423ad8c0* other)
{
    Object_1423ad8c0* p = other->ptr;
    if (p)
        ++p->refCount;
    Object_1423ad8c0* old = ptr;
    if (old && --old->refCount == 0) {
        Text_TextFormat_dtor(old);
        Scaleform_Memory_pGlobalHeap->Free(old);
    }
    ptr = other->ptr;
    return this;
}
}   // namespace f4m_1423ad8c0

// @f4 0x1423adfe0
// Scaleform::GFx::AS3::AvmTextField::CSSHolder::`scalar deleting destructor'
namespace f4m_1423adff0 {
// Releases the pointed-to shared object.  src: reasoned name
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* p);

// Destroys the member at +8.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_dtor(void* member);

// Vtable installed by this destructor.  src: RTTI (class key)
extern "C" char DAT_142f04b50[];

// Allocator singleton used for the deleting destructor.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Allocator vtable: the release slot is at +0x60.  src: reasoned name
struct ManagerVtbl {
    void* pad000[12];
    void (*release)(void* self, void* obj);     // +0x60
};

struct Manager {
    ManagerVtbl* vtable;
};

// Object destroyed here.  src: reasoned name
struct Obj {
    void* vtable;       // +0
    char pad008[0x20];
    void* ptr28;        // +0x28
};

// Scalar deleting destructor.  src: reasoned name
void* AvmTextField_CSSHolder_scalar_deleting_destructor(Obj* self, uint32_t flags)
{
    void* p = self->ptr28;
    if (p) {
        if ((uintptr_t)p & 1) {
            self->ptr28 = (char*)p - 1;
        } else {
            uint32_t count = *(uint32_t*)((char*)p + 0x20);
            if (count & 0x3fffff) {
                *(uint32_t*)((char*)p + 0x20) = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }

    *(void**)self = DAT_142f04b50;
    Scaleform_ArrayDataBase_dtor((char*)self + 8);

    if (flags & 1) {
        Manager* mgr = (Manager*)Scaleform_Memory_pGlobalHeap;
        mgr->vtable->release(mgr, self);
    }
    return self;
}
}   // namespace f4m_1423adff0

// @f4 0x1423ae1a0
// Scaleform::GFx::AS3::Instances::fl_text::Font::`scalar deleting destructor'
namespace f4m_1423ae1b0 {
class MemoryHeap_1423ae1b0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap_1423ae1b0* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad00[0x18];
    int32_t RefCount;           // 0x18
};

struct ASString
{
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

} }

using Scaleform::GFx::ASString;

struct RenderFont_1423ae1b0;
void Scaleform_RefCountImpl_Release(RenderFont_1423ae1b0* font);   // Scaleform::RefCountVImpl::Release

// Stand-in for Instances::fl::Object; its destructor is AS3_Instance_dtor.
class Object_FUN_14206c290
{
public:
    ~Object_FUN_14206c290() throw();
    char pad00[0x40];
};

struct FontPtr_1423ae1b0
{
    ~FontPtr_1423ae1b0() throw()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
    RenderFont_1423ae1b0* pObject;
};

class Font_1423ae1b0 : public Object_FUN_14206c290
{
public:

    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* fl_text_Font_scalar_deleting_destructor_3(uint32_t flags);

    FontPtr_1423ae1b0 pFont;        // 0x40
    ASString fontName;              // 0x48
    ASString fontStyle;             // 0x50
    ASString fontType;              // 0x58
};

void* Font_1423ae1b0::fl_text_Font_scalar_deleting_destructor_3(uint32_t flags)
{
    this->Font_1423ae1b0::~Font_1423ae1b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1423ae1b0

// @f4 0x1423ae380
// `Scaleform::GFx::AS3::Classes::fl_text::Font::enumerateFonts'::`2'::FontsVisitor::`scalar deleting destructor'
namespace f4m_1423ae390 {
extern void* DAT_142eca150[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** f_2_FontsVisitor_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eca150;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae390

// @f4 0x1423aef50
// Scaleform::GFx::AS3::TextSnapshotGlyphVisitor::`scalar deleting destructor'
namespace f4m_1423aef60 {
extern void* DAT_142f042e0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** AS3_TextSnapshotGlyphVisitor_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f042e0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423aef60

// @f4 0x1423af6e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::CreateStageObject   as3_obj_text_textfield.cpp:1245
namespace f4m_1423af6f0 {
namespace Scaleform {
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

protected:
    long RefCount;
};

class WeakPtrProxy;
class RefCountWeakSupportImpl : public RefCountNTSImpl {
    WeakPtrProxy* pWeakProxy;
};

template <class T> class Ptr {
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

template <class T, unsigned PageShift, unsigned PagePoolSize, unsigned Stat> class ArrayPagedCC {
public:
    size_t GetSize() const { return Size; }
    const T& Back() const
    {
        const size_t index = Size - 1;
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

namespace GFx {
class ASIMEManager;
class MemoryContext;
struct MemoryParams;
class InteractiveObject;
class MovieDefImpl;
class Resource;
class CharacterDef;
class AvmDisplayObjBase;
struct CharacterCreateInfo;

class ResourceId {
public:
    enum IdType {
        Id_EmptyTextField = 0x10002
    };

    explicit ResourceId(IdType id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned Id;
};

class CharacterDef {
public:
    enum CharacterDefType { Character_Unknown };
};

struct CharacterCreateInfo {
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char movieState[0x48];
    MovieDefImpl* pMovieDef;
};

template <class T> class LogBase {
public:
    virtual ~LogBase();
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};

class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
public:
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                    sizeof(uint32_t) * AvmObjOffset);
    }

private:
    unsigned char displayState[0x4d];
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase {};

class ASSupport {
public:
    virtual ~ASSupport();
    virtual MovieImpl* CreateMovie(MemoryContext*);
    virtual Ptr<ASIMEManager> CreateASIMEManager();
    virtual MemoryContext* CreateMemoryContext(const char*, const MemoryParams&, bool);
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*,
                                                       ResourceId, CharacterDef::CharacterDefType);
};

namespace AS3 {
class VMAppDomain;
class VMAbcFile;
class AvmDisplayObj;
namespace Instances { namespace fl_display { class DisplayObject; } }

class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    ASSupport* GetASSupport() const { return pASSupport; }

private:
    unsigned char rootState[0x10];
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace Abc {
class File {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char fileState[0x170];
    MovieDefImpl* pMovieDef;
};
}

class VMAbcFile {
public:
    const Abc::File& GetAbcFile() const { return *pFile; }

private:
    unsigned char vmFileState[0x98];
    Abc::File* pFile;
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const { return *pFile; }

private:
    unsigned char frameState[0x28];
    VMAbcFile* pFile;
    unsigned char executionState[0x58];
};

class VM {
public:
    typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;
    const CallStackType& GetCallStack() const { return CallStack; }

private:
    unsigned char vmState[0xe8];
    CallStackType CallStack;
    unsigned char runtimeState[0x1c0];
};

class ASVM : public VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

private:
    MovieRoot* pMovieRoot;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VMAppDomain& GetAppDomain() const;

private:
    unsigned char traitsState[0x80];
    VM* pVM;
};

class AvmDisplayObj : public AvmDisplayObjBase {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* object);
    void SetAppDomain(VMAppDomain& domain);
};

inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* object)
{
    if (!object)
        return nullptr;
    return static_cast<AvmDisplayObj*>(object->GetAvmObj());
}

namespace Instances {
namespace fl_display {
class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();

protected:
    const Traits& GetTraits() const { return *pTraits; }

    unsigned char objectState[0x20];
    const Traits* pTraits;
    unsigned char displayState[0x30];
    Ptr<GFx::DisplayObject> pDispObj;
};
}

namespace fl_text {
class TextField : public fl_display::DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

// src: PC_PDB_2019 0x1423af6f0
GFx::DisplayObject* TextField::CreateStageObject()
{
    if (!pDispObj) {
        MovieRoot* root = static_cast<ASVM&>(GetTraits().GetVM()).GetMovieRoot();
        CharacterCreateInfo info = root->GetMovieImpl()->GetMovieDefImpl()->GetCharacterCreateInfo(
            ResourceId(ResourceId::Id_EmptyTextField));
        if (GetTraits().GetVM().GetCallStack().GetSize() > 0)
            info.pBindDefImpl = GetTraits().GetVM().GetCallStack().Back().GetFile().GetAbcFile().GetMovieDefImpl();
        pDispObj.Pick(static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
            root->GetMovieImpl(), info, nullptr, ResourceId(ResourceId::Id_EmptyTextField),
            CharacterDef::Character_Unknown)));
        AvmDisplayObj* avm = ToAvmDisplayObj(pDispObj);
        avm->AssignAS3Obj(this);
        avm->SetAppDomain(GetTraits().GetAppDomain());
    }
    return pDispObj;
}
}
}
}
}
}
}   // namespace f4m_1423af6f0

// @f4 0x1423af8b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::ForEachChild_GC   as3_obj_text_textformat.cpp:402
namespace f4m_1423af8c0 {
// src: PC_PDB_2019 0x1423af8c0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x38];     // +0x08
            };

            namespace Instances
            {
                namespace fl_text
                {
                    class TextFormat : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        Value                      mAlign;          // +0x40
                        Value                      mBlockIndent;    // +0x60
                        Value                      mBullet;         // +0x80
                        Value                      mBold;           // +0xa0
                        Value                      mColor;          // +0xc0
                        Value                      mFont;           // +0xe0
                        Value                      mItalic;         // +0x100
                        Value                      mIndent;         // +0x120
                        Value                      mKerning;        // +0x140
                        Value                      mLeading;        // +0x160
                        Value                      mLeftMargin;     // +0x180
                        Value                      mRightMargin;    // +0x1a0
                        Value                      mLetterSpacing;  // +0x1c0
                        Value                      mSize;           // +0x1e0
                        const RefCountBaseGC<328>* m_pTabStops;     // +0x200
                        Value                      mTarget;         // +0x208
                        Value                      mUnderline;      // +0x228
                        Value                      mUrl;            // +0x248
                    };
                }
            }
        }
    }
}

// Hands the object references this format owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_text::TextFormat::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (mAlign.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mAlign, pfnForEach);

    if (mBlockIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBlockIndent, pfnForEach);

    if (mBullet.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBullet, pfnForEach);

    if (mBold.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBold, pfnForEach);

    if (mColor.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mColor, pfnForEach);

    if (mFont.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mFont, pfnForEach);

    if (mItalic.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mItalic, pfnForEach);

    if (mIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mIndent, pfnForEach);

    if (mKerning.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mKerning, pfnForEach);

    if (mLeading.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeading, pfnForEach);

    if (mLeftMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeftMargin, pfnForEach);

    if (mRightMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mRightMargin, pfnForEach);

    if (mLetterSpacing.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLetterSpacing, pfnForEach);

    if (mSize.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mSize, pfnForEach);

    if (m_pTabStops)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pTabStops);

    if (mTarget.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mTarget, pfnForEach);

    if (mUnderline.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUnderline, pfnForEach);

    if (mUrl.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUrl, pfnForEach);
}
}   // namespace f4m_1423af8c0

// @f4 0x1423aff20
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTextFormat   as3_obj_text_textformat.cpp:482
namespace f4m_1423aff30 {
extern const float DAT_142c5b754;
extern const float DAT_142edf9e8;
extern const double DAT_142f05810;
extern const double DAT_142f05818;

struct ASStringNode {
    const char* pData;
    char metadata[0x10];
    unsigned RefCount;
};

struct StringManager {
    char storage[0x40];
    ASStringNode EmptyStringNode;
};

struct AS3StringManager {
    char builtins[0x208];
    StringManager* pStringManager;
};

struct TextVM {
    char header[0x10];
    AS3StringManager* StringManagerRef;
};

struct TextTraits {
    char header[0x80];
    TextVM* pVM;
};

struct TextValue {
    unsigned Flags;
    char details[0xc];
    void* object;
    char extra[8];

    bool HasValue() const
    {
        unsigned kind = Flags & 31;
        return kind != 0 && ((kind - 12 > 3 && kind != 10) || object != nullptr);
    }
};

struct ParagraphFormat {
    char tabStopsAndMetrics[0x18];
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin, RightMargin, PresentMask;
};

struct RenderTextFormat {
    char fontListAndHandle[0x20];
    void* Url;
    char fontData[0x18];
    unsigned Color;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

struct SparseTabStops {
    size_t Length;
};

struct TabStopsArray {
    char objectHeader[0x40];
    SparseTabStops values;
};

struct TextFormat {
    char objectHeader[0x28];
    TextTraits* pTraits;
    char instanceData[0x10];
    TextValue mAlign, mBlockIndent, mBullet, mBold, mColor, mFont, mItalic;
    TextValue mIndent, mKerning, mLeading, mLeftMargin, mRightMargin, mLetterSpacing, mSize;
    TabStopsArray* mTabStops;
    TextValue mTarget, mUnderline, mUrl;
};

struct CheckResult {
    bool success;
};

extern bool AS3_Value_Convert2Boolean(const TextValue*);
extern void AS3_Value_Convert2Int32(const TextValue*, CheckResult*, int*);
extern void AS3_Value_Convert2Number(const TextValue*, CheckResult*, double*);
extern void AS3_Value_Convert2String(const TextValue*, CheckResult*, ASStringNode**);
extern void AS3_Value_Convert2UInt32(const TextValue*, CheckResult*, unsigned*);
extern void Scaleform_String_Clear(void**);
extern const TextValue* Impl_SparseArray_At(const SparseTabStops*, size_t);
extern void GFx_ASStringNode_ReleaseNode(ASStringNode*);
extern void Text_ParagraphFormat_AllocTabStops(ParagraphFormat*, unsigned);
extern void Text_ParagraphFormat_FreeTabStops(ParagraphFormat*);
extern void Text_TextFormat_SetBold(RenderTextFormat*, bool);
extern void Text_TextFormat_SetFontList(RenderTextFormat*, const char*, size_t);
extern void Text_TextFormat_SetItalic(RenderTextFormat*, bool);
extern void Text_TextFormat_SetKerning(RenderTextFormat*, bool);
extern void Text_ParagraphFormat_SetTabStopsElement(ParagraphFormat*, unsigned, size_t);
extern void Text_TextFormat_SetUnderline(RenderTextFormat*, bool);
extern void Text_TextFormat_SetUrl(RenderTextFormat*, const char*, size_t);

// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTextFormat
// src: PC_PDB_2019 0x1423aff30
void fl_text_TextFormat_GetTextFormat(TextFormat* format, ParagraphFormat* parafmt, RenderTextFormat* fmt)
{
    size_t tabIndex = 0;
    AS3StringManager* strings = format->pTraits->pVM->StringManagerRef;
    CheckResult result;
    if (format->mAlign.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        AS3_Value_Convert2String(&format->mAlign, &result, &value);
        ASStringNode* node = value;
        const char* text = node->pData;
        if (strcmp(text, "left") == 0) {
            parafmt->PresentMask &= 0xf9ff;
            parafmt->PresentMask |= 1;
        } else if (strcmp(text, "right") == 0) {
            parafmt->PresentMask &= 0xfbff;
            parafmt->PresentMask |= 0x201;
        } else if (strcmp(text, "center") == 0) {
            parafmt->PresentMask |= 0x601;
        } else if (strcmp(text, "justify") == 0) {
            parafmt->PresentMask &= 0xfdff;
            parafmt->PresentMask |= 0x401;
        } else {
            parafmt->PresentMask &= 0xf9fe;
        }
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    }

    const int maximumIndent = 720;
    const int minimumIndent = -720;
    if (format->mBlockIndent.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mBlockIndent, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 2;
        parafmt->BlockIndent = static_cast<unsigned short>(clamped);
    } else {
        parafmt->PresentMask &= 0xfffd;
        parafmt->BlockIndent = 0;
    }

    if (format->mBold.HasValue())
        Text_TextFormat_SetBold(fmt, AS3_Value_Convert2Boolean(&format->mBold));
    else {
        fmt->FormatFlags &= 0xfe;
        fmt->PresentMask &= 0xffef;
    }
    if (format->mItalic.HasValue())
        Text_TextFormat_SetItalic(fmt, AS3_Value_Convert2Boolean(&format->mItalic));
    else {
        fmt->FormatFlags &= 0xfd;
        fmt->PresentMask &= 0xffdf;
    }
    if (format->mUnderline.HasValue())
        Text_TextFormat_SetUnderline(fmt, AS3_Value_Convert2Boolean(&format->mUnderline));
    else {
        fmt->FormatFlags &= 0xfb;
        fmt->PresentMask &= 0xffbf;
    }
    if (format->mBullet.HasValue()) {
        if (AS3_Value_Convert2Boolean(&format->mBullet))
            parafmt->PresentMask |= 0x8000;
        else
            parafmt->PresentMask &= 0x7fff;
        parafmt->PresentMask |= 0x80;
    } else {
        parafmt->PresentMask &= 0x7f7f;
    }
    if (format->mColor.HasValue()) {
        unsigned value;
        AS3_Value_Convert2UInt32(&format->mColor, &result, &value);
        fmt->Color &= 0xff000000;
        fmt->Color |= value & 0xffffff;
        fmt->PresentMask |= 1;
    } else {
        fmt->Color = 0xff000000;
        fmt->PresentMask &= 0xfffe;
    }
    if (format->mFont.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        AS3_Value_Convert2String(&format->mFont, &result, &value);
        Text_TextFormat_SetFontList(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    } else {
        fmt->PresentMask &= 0xeffb;
    }
    if (format->mIndent.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mIndent, &result, &value);
        const int clamped = value < minimumIndent ? minimumIndent : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 4;
        parafmt->Indent = static_cast<short>(clamped);
    } else {
        parafmt->Indent = 0;
        parafmt->PresentMask &= 0xfffb;
    }
    if (format->mLeading.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mLeading, &result, &value);
        int leading = minimumIndent;
        if (value >= minimumIndent)
            leading = value > maximumIndent ? maximumIndent : value;
        parafmt->PresentMask |= 8;
        parafmt->Leading = static_cast<short>(leading);
    } else {
        parafmt->PresentMask &= 0xfff7;
        parafmt->Leading = 0;
    }
    if (format->mLeftMargin.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mLeftMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x10;
        parafmt->LeftMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->LeftMargin = 0;
        parafmt->PresentMask &= 0xffef;
    }
    if (format->mRightMargin.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mRightMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x20;
        parafmt->RightMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->RightMargin = 0;
        parafmt->PresentMask &= 0xffdf;
    }
    if (format->mSize.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mSize, &result, &value);
        if (value >= 0) {
            if (value < 128) {
                float pixels = static_cast<float>(static_cast<unsigned>(value));
                __int64 twips = pixels < DAT_142edf9e8 ? static_cast<__int64>(pixels * 20.0f) : 65535;
                fmt->PresentMask |= 8;
                fmt->FontSize = static_cast<unsigned short>(twips);
            } else {
                fmt->PresentMask |= 8;
                fmt->FontSize = 127 * 20;
            }
        }
    } else {
        fmt->FontSize = 0;
        fmt->PresentMask &= 0xfff7;
    }
    if (format->mUrl.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        AS3_Value_Convert2String(&format->mUrl, &result, &value);
        Text_TextFormat_SetUrl(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    } else {
        Scaleform_String_Clear(&fmt->Url);
        fmt->PresentMask &= 0xfeff;
    }
    if (format->mLetterSpacing.HasValue()) {
        double value;
        AS3_Value_Convert2Number(&format->mLetterSpacing, &result, &value);
        const double minimum = DAT_142f05818;
        double pixels = value;
        if (minimum > pixels)
            pixels = minimum;
        else if (pixels > DAT_142f05810)
            pixels = DAT_142f05810;
        fmt->PresentMask |= 2;
        fmt->LetterSpacing = static_cast<short>(static_cast<float>(pixels) * DAT_142c5b754);
    } else {
        fmt->LetterSpacing = 0;
        fmt->PresentMask &= 0xfffd;
    }
    if (format->mKerning.HasValue())
        Text_TextFormat_SetKerning(fmt, AS3_Value_Convert2Boolean(&format->mKerning));
    else {
        fmt->FormatFlags &= 0xf7;
        fmt->PresentMask &= 0xff7f;
    }
    if (format->mTabStops) {
        size_t length = format->mTabStops->values.Length;
        Text_ParagraphFormat_AllocTabStops(parafmt, static_cast<unsigned>(length));
        parafmt->PresentMask |= 0x40;
        for (; tabIndex < length; ++tabIndex) {
            double value;
            AS3_Value_Convert2Number(Impl_SparseArray_At(&format->mTabStops->values, tabIndex), &result, &value);
            Text_ParagraphFormat_SetTabStopsElement(parafmt, static_cast<unsigned>(tabIndex), static_cast<__int64>(value));
        }
    } else {
        Text_ParagraphFormat_FreeTabStops(parafmt);
        parafmt->PresentMask &= 0xffbf;
    }
}
}   // namespace f4m_1423aff30

// @f4 0x1423b07c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::InitInstance   as3_obj_text_textfield.cpp:1233
namespace f4m_1423b07d0 {
void fl_text_TextField_CreateStageObject(void* self);
void GFx_TextField_SetTextValue(void* target, const char* name, uint8_t flag, uint8_t value);
extern const char DAT_142c4bb83[];
extern double DAT_142c68008;

struct Node_1423b07d0
{
    unsigned char unk00[0x60];
    struct Target_1423b07d0* target;
};

struct Target_1423b07d0
{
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(double value) = 0;
    virtual void unk170();
    virtual void unk178(double value) = 0;
};

void fl_text_TextField_InitInstance(Node_1423b07d0* node, uint8_t flag)
{
    if (flag != 0)
        return;
    fl_text_TextField_CreateStageObject(node);
    Target_1423b07d0* target = node->target;
    target->unk168(DAT_142c68008);
    target->unk178(DAT_142c68008);
    GFx_TextField_SetTextValue(target, DAT_142c4bb83, 1, 1);
}
}   // namespace f4m_1423b07d0

// @f4 0x1423b30a0
// Scaleform::GFx::AS3::ToAvmTextField   as3_avmtextfield.h:191
namespace f4m_1423b30b0 {
class DispatchInterface1423b30b0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t GFx_AS3_ToAvmTextField(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6d);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423b30b0_f*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4))->Invoke();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0xffffffffffffffc8ULL);
    }
    return callResult1;
}
}   // namespace f4m_1423b30b0

// @f4 0x1423b30d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::UpdateAutosizeSettings   as3_obj_text_textfield.cpp:1274
namespace f4m_1423b30e0 {
namespace Scaleform {
namespace Render { namespace Text { class DocView; } }
extern "C" void Text_DocView_SetAutoSizeX(Render::Text::DocView*);
extern "C" void Text_DocView_SetAutoSizeY(Render::Text::DocView*);

namespace Render { namespace Text {
class DocView {
public:
    unsigned char& FormatFlags() { return *(reinterpret_cast<unsigned char*>(this) + 0x148); }
    bool IsWordWrap() { return (FormatFlags() & 8) != 0; }
};
} }

namespace GFx {
class TextField {
public:
    Render::Text::DocView* Document() {
        return *reinterpret_cast<Render::Text::DocView**>(reinterpret_cast<char*>(this) + 0xe0);
    }
    unsigned& Flags() { return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0xfc); }
    void SetAutoSizeX(bool enable) {
        if (enable) Text_DocView_SetAutoSizeX(Document());
        else Document()->FormatFlags() &= ~1;
    }
    void SetAutoSizeY(bool enable) {
        if (enable) Text_DocView_SetAutoSizeY(Document());
        else Document()->FormatFlags() &= ~2;
    }
    void SetDirtyFlag();
};

namespace AS3 { namespace Instances { namespace fl_text {
class TextField {
protected:
    void UpdateAutosizeSettings();
    GFx::TextField* DisplayField() {
        return *reinterpret_cast<GFx::TextField**>(reinterpret_cast<char*>(this) + 0x60);
    }
};

// src: PC_PDB_2019 0x1423b30e0
void TextField::UpdateAutosizeSettings() {
    GFx::TextField* field = DisplayField();
    bool autosize = (field->Flags() & 1) != 0;
    // Q14: Fetch the horizontal setter receiver separately from the flag checks.
    DisplayField()->SetAutoSizeX(autosize && !field->Document()->IsWordWrap());
    field->SetAutoSizeY(autosize);
    field->Flags() |= 0x2000;
    field->SetDirtyFlag();
}
} } }
} }
}   // namespace f4m_1423b30e0

// @f4 0x1423b3160
// `Scaleform::GFx::AS3::Classes::fl_text::Font::enumerateFonts'::`2'::FontsVisitor::Visit   as3_obj_text_font.cpp:246
namespace f4m_1423b3170 {
// The interface the kind is read from.  src: reasoned name
struct KindSourceVtable;

struct KindSource
{
    KindSourceVtable* m_pVtable;  // +0x00
    char pad08[0x10];        // +0x08
    unsigned long long m_uiField18;  // +0x18
};

// The part of the vtable this function uses.  src: reasoned name
struct KindSourceVtable
{
    void* m_pUnused[0x10 / 8];
    unsigned int (*m_pGetKind)(KindSource* aSelf);
};

// The owner whose field is forwarded.  src: reasoned name
struct KindOwner
{
    char pad0[8];
    void* m_pField8;  // +0x08
};

void Scaleform_HashSetBase_Set(void* aTarget, void* aTarget2, unsigned long long* aValue);

// Forwards the value when the source reports the expected kind.
// src: reasoned name
void f_2_FontsVisitor_Visit(KindOwner* aOwner, void* aArg2, KindSource* aSource)
{
    if ((aSource->m_pVtable->m_pGetKind(aSource) & 0xFF00) != 0x200)
        return;

    unsigned long long value = aSource->m_uiField18;
    Scaleform_HashSetBase_Set(aOwner->m_pField8, aOwner->m_pField8, &value);
}
}   // namespace f4m_1423b3170

// @f4 0x1423b31b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::alignGet   as3_obj_text_textformat.cpp:142
namespace f4m_1423b31c0 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }


    void ReleaseNode();
};

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_text
{
class TextFormat
{
public:
    void alignGet(ASString& result);

private:
    unsigned char objectState[0x40];
    Value Align;
};

// src: PC_PDB_2019 0x1423b31c0
void TextFormat::alignGet(ASString& result)
{
    result = Align;
}
} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b31c0

// @f4 0x1423b3220
// Scaleform::GFx::AS3::Instances::fl_text::TextField::alwaysShowSelectionGet   as3_obj_text_textfield.cpp:260
namespace f4m_1423b3230 {
struct Data_1423b3230 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3230 { unsigned char unknown[0x60]; Data_1423b3230* data; };

void fl_text_TextField_alwaysShowSelectionGet(const Binding_1423b3230* self, unsigned char* result)
{
    *result = (self->data->flags & 0x200u) != 0;
}
}   // namespace f4m_1423b3230

// @f4 0x1423b3240
// Scaleform::GFx::AS3::Instances::fl_text::TextField::alwaysShowSelectionSet   as3_obj_text_textfield.cpp:266
namespace f4m_1423b3250 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b3250;
struct Object2_1423b3250;

struct Object_1423b3250
{
    uint8_t pad0[0x60];
    Object2_1423b3250* m60; // +0x60
};

struct Object2_1423b3250
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* fl_text_TextField_alwaysShowSelectionSet(Object_1423b3250* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x200;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x201;
    return value2;
}
}   // namespace f4m_1423b3250

// @f4 0x1423b32f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::antiAliasTypeSet   as3_obj_text_textfield.cpp:280
namespace f4m_1423b3300 {
struct Flags_1423b3300 {
    char pad[0x148];
    uint8_t flags;
};

struct Target_1423b3300 {
    char pad[0xe0];
    Flags_1423b3300* data;
};

struct Owner_1423b3300 {
    char pad[0x60];
    Target_1423b3300* target;
};

struct StrRef_1423b3300 {
    const char* str;
};

void GFx_TextField_SetDirtyFlag(Target_1423b3300* t);

void fl_text_TextField_antiAliasTypeSet(Owner_1423b3300* self, void* unused, StrRef_1423b3300** name)
{
    Target_1423b3300* t = self->target;
    const char* s = (*name)->str;
    if (strcmp(s, "normal") == 0) {
        t->data->flags &= 0xbf;
    } else if (strcmp(s, "advanced") == 0) {
        t->data->flags |= 0x40;
    }
    GFx_TextField_SetDirtyFlag(t);
}
}   // namespace f4m_1423b3300

// @f4 0x1423b3370
// Scaleform::GFx::AS3::Instances::fl_text::TextField::appendText   as3_obj_text_textfield.cpp:885
namespace f4m_1423b3380 {
extern "C" bool GFx_TextField_HasStyleSheet(void* self);
extern "C" void Text_DocView_AppendText(void* self, void* ptr, int64_t count);
extern "C" void GFx_TextField_SetDirtyFlag(void* self);

struct Cls_1423b3380 {
    uint8_t unk00[0x60];
    void* field60;
};

extern "C" void fl_text_TextField_appendText(Cls_1423b3380* self, void* arg2, void** arg3)
{
    void* rbx = self->field60;
    void** rdi = arg3;
    if (!GFx_TextField_HasStyleSheet(rbx)) {
        void* rdx = *rdi;
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0xe0);
        rdx = *reinterpret_cast<void**>(rdx);
        Text_DocView_AppendText(rcx, rdx, -1);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0xfc) |= 0x10000U;
        GFx_TextField_SetDirtyFlag(rbx);
    }
}
}   // namespace f4m_1423b3380

// @f4 0x1423b33c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::autoSizeGet   as3_obj_text_textfield.cpp:292
namespace f4m_1423b33d0 {
struct RefObj_1423b33d0 {
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Heap_1423b33d0 {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Env_1423b33d0 {
    uint8_t unk00[0x10];
    Heap_1423b33d0* unk10;
};

struct Owner_1423b33d0 {
    uint8_t unk00[0x80];
    Env_1423b33d0* unk80;
};

struct Style_1423b33d0 {
    uint8_t unk00[0x149];
    uint8_t unk149;
};

struct Source_1423b33d0 {
    uint8_t unk00[0xe0];
    Style_1423b33d0* unkE0;
};

struct Node_1423b33d0 {
    uint8_t unk00[0xe0];
    Style_1423b33d0* unkE0;
    uint8_t unkE8[0x14];
    uint8_t unkFC;
};

struct Widget_1423b33d0 {
    uint8_t unk00[0x28];
    Owner_1423b33d0* unk28;
    uint8_t unk30[0x30];
    Node_1423b33d0* unk60;
};

RefObj_1423b33d0* GFx_ASStringManager_CreateConstStringNode(void* heap, const char* text, uint32_t length, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(RefObj_1423b33d0* object);

static inline RefObj_1423b33d0* MakeText_1423b33d0(Widget_1423b33d0* widget, const char* text, uint32_t length)
{
    Heap_1423b33d0* heap = widget->unk28->unk80->unk10;
    void* pool = heap->unk208;
    return GFx_ASStringManager_CreateConstStringNode(pool, text, length, 0);
}
struct TextRef_1423b33d0 {
    RefObj_1423b33d0* object;
};

static inline void AssignText_1423b33d0(Widget_1423b33d0* widget, RefObj_1423b33d0** out, const char* text, uint32_t length)
{
    TextRef_1423b33d0 result;
    result.object = MakeText_1423b33d0(widget, text, length);
    result.object->refCount += 2;
    RefObj_1423b33d0* previous = *out;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);
    *out = result.object;
    if (--result.object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(result.object);
}

void fl_text_TextField_autoSizeGet(Widget_1423b33d0* widget, RefObj_1423b33d0** out)
{
    if (!(widget->unk60->unkFC & 1)) {
        AssignText_1423b33d0(widget, out, "none", 4);
        return;
    }
    switch (widget->unk60->unkE0->unk149 & 3) {
    case 0:
        AssignText_1423b33d0(widget, out, "left", 4);
        break;
    case 1:
        AssignText_1423b33d0(widget, out, "right", 5);
        break;
    case 2:
        AssignText_1423b33d0(widget, out, "center", 6);
        break;
    }
}
}   // namespace f4m_1423b33d0

// @f4 0x1423b3490
// Scaleform::GFx::AS3::Instances::fl_text::TextField::autoSizeSet   as3_obj_text_textfield.cpp:316
namespace f4m_1423b34a0 {
namespace Scaleform {
namespace Render {
namespace Text {
class DocView {
    enum {
        Flag_AutoSizeX = 1,
        Flag_AutoSizeY = 2,
        Flag_WordWrap = 8,
        AlignmentMask = 3,
        Reformat_Required = 1
    };

    unsigned char reserved[0x148];
    unsigned char layoutFlags;
    unsigned char alignmentFlags;
    unsigned char reservedTextFlags;
    unsigned char reformatFlags;

public:
    enum ViewAlignment { Align_Left, Align_Right, Align_Center };

    ViewAlignment GetAlignment() const
    {
        return static_cast<ViewAlignment>(alignmentFlags & AlignmentMask);
    }
    void SetAlignment(ViewAlignment alignment)
    {
        alignmentFlags = (alignmentFlags & ~AlignmentMask) | alignment;
        reformatFlags |= Reformat_Required;
    }
    bool IsWordWrap() const { return (layoutFlags & Flag_WordWrap) != 0; }
    void ClearAutoSizeX() { layoutFlags &= ~Flag_AutoSizeX; }
    void ClearAutoSizeY() { layoutFlags &= ~Flag_AutoSizeY; }
    void Text_DocView_SetAutoSizeX();
    void Text_DocView_SetAutoSizeY();
};
}
}

namespace GFx {
struct ASStringNode {
    const char* pData;
};

class ASString {
    ASStringNode* pNode;

public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* other) const { return strcmp(ToCStr(), other) == 0; }
};

class TextField {
    enum {
        Flag_AutoSize = 1,
        Flag_NeedUpdateLayout = 0x2000
    };

    unsigned char reserved[0xe0];

public:
    Render::Text::DocView* pDocument;

private:
    unsigned char reservedAfterDocument[0x14];
    unsigned int flags;

public:
    bool IsAutoSize() const { return (flags & Flag_AutoSize) != 0; }
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    void SetAutoSize(bool enable)
    {
        if (enable)
            flags |= Flag_AutoSize;
        else
            flags &= ~Flag_AutoSize;
    }
    void SetAutoSizeX(bool enable)
    {
        if (enable)
            pDocument->Text_DocView_SetAutoSizeX();
        else
            pDocument->ClearAutoSizeX();
    }
    void SetDirtyFlag();
    void SetNeedUpdateLayoutFlag() { flags |= Flag_NeedUpdateLayout; }
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_text {
class TextField {
    unsigned char reserved[0x60];
    GFx::TextField* pTextField;

protected:
    void UpdateAutosizeSettings();

public:
    void autoSizeSet(const Value& result, const ASString& value);
};

// src: symbol map, Scaleform AS3 TextField autoSize setter
void TextField::autoSizeSet(const Value&, const ASString& value)
{
    typedef Render::Text::DocView DocView;
    GFx::TextField* field = pTextField;
    const bool oldAutoSize = field->IsAutoSize();
    const DocView::ViewAlignment oldAlignment = field->pDocument->GetAlignment();

    if (value == "none") {
        field->SetAutoSize(false);
        field->pDocument->SetAlignment(DocView::Align_Left);
    } else {
        field->SetAutoSize(true);
        if (value == "left")
            field->pDocument->SetAlignment(DocView::Align_Left);
        else if (value == "right")
            field->pDocument->SetAlignment(DocView::Align_Right);
        else if (value == "center")
            field->pDocument->SetAlignment(DocView::Align_Center);
    }

    if (oldAlignment != field->pDocument->GetAlignment() || oldAutoSize != field->IsAutoSize())
        UpdateAutosizeSettings();
    field->SetDirtyFlag();
}

inline void TextField::UpdateAutosizeSettings()
{
    GFx::TextField* field = pTextField;
    const bool autoSize = field->IsAutoSize();
    pTextField->SetAutoSizeX(autoSize && !field->IsWordWrap());
    if (autoSize)
        field->pDocument->Text_DocView_SetAutoSizeY();
    else
        field->pDocument->ClearAutoSizeY();
    field->SetNeedUpdateLayoutFlag();
    field->SetDirtyFlag();
}
}
}
}
}
}
}   // namespace f4m_1423b34a0

// @f4 0x1423b3670
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundColorGet   as3_obj_text_textfield.cpp:356
namespace f4m_1423b3680 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    uint32_t backgroundColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "backgroundColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundColorGet(UInt32& result)
{
    result = pTextField->pDocument->backgroundColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace f4m_1423b3680

// @f4 0x1423b3690
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundColorSet   as3_obj_text_textfield.cpp:362
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b36a0 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b36a0 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_backgroundColorSet(Binding_1423b36a0* self, void*, unsigned long color)
{
    self->field->SetBackgroundColor(color);
}
}   // namespace f4m_1423b36a0
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b36a0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundGet   as3_obj_text_textfield.cpp:343
namespace f4m_1423b36b0 {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBackgroundColor() const { return backgroundColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    Color backgroundColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "background" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundGet(bool& result)
{
    result = pField->pDocument->GetBackgroundColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b36b0

// @f4 0x1423b36c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundSet   as3_obj_text_textfield.cpp:349
namespace f4m_1423b36d0 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBackground(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "background" (property setter of the ActionScript class flash.text.TextField)
void TextField::backgroundSet(const Value&, bool value)
{
    pTextField->SetBackground(value);
}

}
}
}
}
}
}   // namespace f4m_1423b36d0

// @f4 0x1423b3720
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderColorGet   as3_obj_text_textfield.cpp:382
namespace f4m_1423b3730 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t borderColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "borderColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderColorGet(UInt32& result)
{
    result = pTextField->pDocument->borderColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace f4m_1423b3730

// @f4 0x1423b3740
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderColorSet   as3_obj_text_textfield.cpp:388
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b3750 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b3750 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_borderColorSet(Binding_1423b3750* self, void*, unsigned long color)
{
    self->field->SetBorderColor(color);
}
}   // namespace f4m_1423b3750
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b3750
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderGet   as3_obj_text_textfield.cpp:369
namespace f4m_1423b3760 {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBorderColor() const { return borderColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    Color borderColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "border" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderGet(bool& result)
{
    result = pField->pDocument->GetBorderColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b3760

// @f4 0x1423b3770
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderSet   as3_obj_text_textfield.cpp:375
namespace f4m_1423b3780 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBorder(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "border" (property setter of the ActionScript class flash.text.TextField)
void TextField::borderSet(const Value&, bool value)
{
    pTextField->SetBorder(value);
}

}
}
}
}
}
}   // namespace f4m_1423b3780

// @f4 0x1423b3780
// Scaleform::GFx::AS3::Instances::fl_text::TextField::bottomScrollVGet   as3_obj_text_textfield.cpp:395
namespace f4m_1423b3790 {
extern "C" {
    uint32_t Text_DocView_GetBottomVScroll(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void fl_text_TextField_bottomScrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = Text_DocView_GetBottomVScroll(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b3790

// @f4 0x1423b37e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::caretIndexGet   as3_obj_text_textfield.cpp:401
namespace f4m_1423b37f0 {
extern "C" {
    int32_t GFx_TextField_GetCaretIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_caretIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetCaretIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b37f0

// @f4 0x1423b3860
// Scaleform::GFx::AS3::Instances::fl_text::TextField::condenseWhiteGet   as3_obj_text_textfield.cpp:407
namespace f4m_1423b3870 {
struct Data_1423b3870 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3870 { unsigned char unknown[0x60]; Data_1423b3870* data; };

void fl_text_TextField_condenseWhiteGet(const Binding_1423b3870* self, unsigned char* result)
{
    *result = (self->data->flags & 0x10u) != 0;
}
}   // namespace f4m_1423b3870

// @f4 0x1423b3880
// Scaleform::GFx::AS3::Instances::fl_text::TextField::condenseWhiteSet   as3_obj_text_textfield.cpp:413
namespace f4m_1423b3890 {
struct Flags_1423b3890 { unsigned char unknown[0xfc]; unsigned bits; };
struct Owner_1423b3890 { unsigned char unknown[0x60]; Flags_1423b3890* flags; };

void fl_text_TextField_condenseWhiteSet(Owner_1423b3890* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_1423b3890

// @f4 0x1423b38d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::defaultTextFormatGet   as3_obj_text_textfield.cpp:1196
namespace f4m_1423b38e0 {
struct Arg1;
struct Object;
struct Type2_60;
struct Type3_e0;
struct Type4_10;
struct Type5_28;
struct Type6_80;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x28];
	Type5_28* p28;
	char pad30[0x30];
	Type2_60* p60;
};

struct Type2_60
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x10];
	Type4_10* p10;
};

struct Type4_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type5_28
{
	char pad00[0x80];
	Type6_80* p80;
};

struct Type6_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

void AS3_ASVM_constructInstance(Type6_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void fl_text_TextFormat_SetTextFormat(unsigned __int64, unsigned __int64, unsigned __int64);

Arg1* fl_text_TextField_defaultTextFormatGet(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 0;
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	AS3_ASVM_constructInstance(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	fl_text_TextFormat_SetTextFormat(apArg1->u0, v1, v0);
	return apArg1;
}
}   // namespace f4m_1423b38e0

// @f4 0x1423b3950
// Scaleform::GFx::AS3::Instances::fl_text::TextField::defaultTextFormatGet   as3_obj_text_textfield.cpp:427
namespace f4m_1423b3960 {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Type3_10;
struct Type4_28;
struct Type5_80;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type4_28* p28;
	char pad30[0x30];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type4_28
{
	char pad00[0x80];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void AS3_ASVM_constructInstance(Type5_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void fl_text_TextFormat_SetTextFormat(unsigned __int64, unsigned __int64, unsigned __int64);

void fl_text_TextField_defaultTextFormatGet_2(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	AS3_ASVM_constructInstance(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	fl_text_TextFormat_SetTextFormat(apArg1->u0, v1, v0);
}
}   // namespace f4m_1423b3960

// @f4 0x1423b3b00
// Scaleform::GFx::AS3::Instances::fl_text::TextField::displayAsPasswordGet   as3_obj_text_textfield.cpp:462
namespace f4m_1423b3b10 {
struct Data_1423b3b10 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3b10 { unsigned char unknown[0x60]; Data_1423b3b10* data; };

void fl_text_TextField_displayAsPasswordGet(const Binding_1423b3b10* self, unsigned char* result)
{
    *result = (self->data->flags & 0x4u) != 0;
}
}   // namespace f4m_1423b3b10

// @f4 0x1423b3b20
// Scaleform::GFx::AS3::Instances::fl_text::TextField::displayAsPasswordSet   as3_obj_text_textfield.cpp:468
namespace f4m_1423b3b30 {
namespace Scaleform {
namespace GFx {

// Layout and look of the text.
class TextDocView
{
public:
    enum { Mode_Password = 0x10 };
    enum { Change_Reformat = 0x02 };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t modeFlags;
    uint8_t unk149, unk14A;
    uint8_t changeFlags;
};

class TextField
{
public:
    enum { Flag_Password = 0x04 };

    void SetDirtyFlag();
    bool IsPassword() const { return (flags >> 2) & 1; }
    void SetPassword(bool password)
    {
        TextDocView* const document = pDocument;
        if (password)
        {
            flags |= Flag_Password;
            document->modeFlags |= TextDocView::Mode_Password;
        }
        else
        {
            flags &= ~Flag_Password;
            document->modeFlags &= ~TextDocView::Mode_Password;
        }
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
    uint64_t unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void displayAsPasswordSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "displayAsPassword" (property setter of the ActionScript class flash.text.TextField)
void TextField::displayAsPasswordSet(const Value&, bool value)
{
    GFx::TextField* const field = pField;
    if (field->IsPassword() != value)
    {
        field->SetPassword(value);
        field->pDocument->changeFlags |= TextDocView::Change_Reformat;
    }
    field->SetDirtyFlag();
}

}
}
}
}
}
}   // namespace f4m_1423b3b30

// @f4 0x1423b3b80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::embedFontsGet   as3_obj_text_textfield.cpp:486
namespace f4m_1423b3b90 {
struct Style_1423b3b90 { unsigned char unknown[0x148]; unsigned char value; };
struct Field_1423b3b90 { unsigned char unknown[0xe0]; Style_1423b3b90* style; };
struct Entry_1423b3b90 { unsigned char unknown[0x60]; Field_1423b3b90* field; };

void fl_text_TextField_embedFontsGet(const Entry_1423b3b90* self, bool* result)
{
    *result = (self->field->style->value & 32) == 0;
}
}   // namespace f4m_1423b3b90

// @f4 0x1423b3ba0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::embedFontsSet   as3_obj_text_textfield.cpp:492
namespace f4m_1423b3bb0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b3bb0;
struct Object2_1423b3bb0;
struct Object3_1423b3bb0;

struct Object_1423b3bb0
{
    uint8_t pad0[0x60];
    Object2_1423b3bb0* m60; // +0x60
};

struct Object2_1423b3bb0
{
    uint8_t pad0[0xe0];
    Object3_1423b3bb0* me0; // +0xe0
};

struct Object3_1423b3bb0
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};


void* fl_text_TextField_embedFontsSet(Object_1423b3bb0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->me0->m148 &= -0x21;
        return value;
    }
    void* value3 = apArg1->m60;
    apArg1->m60->me0->m148 |= 0x20;
    return value3;
}
}   // namespace f4m_1423b3bb0

// @f4 0x1423b40e0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::findText   as3_obj_text_textsnapshot.cpp:169
namespace f4m_1423b40f0 {
// Scaleform AS3 text snapshot: findText over the snapshot's recorded string.
// The 8-byte Scaleform::String holds a pointer to a refcounted block whose text
// follows the header at offset 0xC; the low two bits of the pointer are flags.
// src: PDB 1.10.155

struct StringDataDesc
{
    unsigned __int64 Size;
    long RefCount;
    char Data[1];
};

struct String
{
    union
    {
        StringDataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    StringDataDesc* GetData() const { return (StringDataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct ASStringNode
{
    const char* pData;
    void* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct ASString
{
    ASStringNode* pNode;
};

class MemoryHeap
{
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

// Scaleform::GFx::StaticTextSnapshotData, only used here by reference.
struct StaticTextSnapshotData
{
    void* StaticTextCharRefs[3];
    unsigned __int64 SnapshotString;
    unsigned int SelectColor;
};

// AS3 instance base of TextSnapshot; the snapshot data follows it.
struct TextSnapshotBase
{
    unsigned char Object[0x40];
};

struct TextSnapshot : TextSnapshotBase
{
    StaticTextSnapshotData SnapshotData;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap

extern void Scaleform_String_ctor(String* self, const char* pstr, unsigned int size);
extern int GFx_StaticTextSnapshotData_FindTextA(StaticTextSnapshotData* self, unsigned __int64 beginIndex, const char* ptext,
                         bool caseSensitive);

// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::findText  // src: PDB 1.10.155
void fl_text_TextSnapshot_findText(TextSnapshot* self, int* result, int beginIndex, const ASString* textToFind, bool caseSensitive)
{
    String query;
    Scaleform_String_ctor(&query, textToFind->pNode->pData, textToFind->pNode->Size);
    int found = GFx_StaticTextSnapshotData_FindTextA(&self->SnapshotData, (unsigned __int64)beginIndex, query.ToCStr(), caseSensitive);
    *result = found;

    StringDataDesc* pdata = query.GetData();
    if (_InterlockedDecrement(&pdata->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pdata);
}
}   // namespace f4m_1423b40f0

// @f4 0x1423b4160
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::fontGet   as3_obj_text_textformat.cpp:212
namespace f4m_1423b4170 {
// Stores the object held by the AS3 value at +0xe0 into the counted pointer `result`; when the value is an object
// kind (10, or 12..15) without an object, the fallback object embedded at +0x68 of the current result's owner (+8) is
// used instead. The new object is referenced before the old one is released (GFx_ASStringNode_ReleaseNode on the last release).
// Real names unknown. src: Scaleform SDK (AS3::Value kinds in the low 5 bits).

struct Owner1423b4170;

struct GCObject1423b4170
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            GFx_ASStringNode_ReleaseNode();
    }
    void GFx_ASStringNode_ReleaseNode() throw();

    void* vtable;              // 00
    Owner1423b4170* owner;     // 08
    char unk10[0x18 - 0x10];
    int32_t RefCount;          // 18
};

struct Owner1423b4170
{
    char unk00[0x68];
    GCObject1423b4170 fallback;   // 68
};

struct ObjectRef1423b4170
{
    ObjectRef1423b4170& operator=(GCObject1423b4170* p)
    {
        p->AddRef();
        pObject->Release();
        pObject = p;
        return *this;
    }

    GCObject1423b4170* pObject;
};

struct Holder1423b4170
{
    void GetObject(ObjectRef1423b4170& result);

    char unk00[0xe0];
    uint32_t valueFlags;            // e0: kind in the low 5 bits
    char unke4[0xf0 - 0xe4];
    GCObject1423b4170* valueObject; // f0
};

void Holder1423b4170::GetObject(ObjectRef1423b4170& result)
{
    uint32_t kind = valueFlags & 0x1f;
    if ((kind - 12 <= 3 || kind == 10) && !valueObject)
        result = &result.pObject->owner->fallback;
    else
        result = valueObject;
}
}   // namespace f4m_1423b4170

// @f4 0x1423b41c0
// Scaleform::GFx::AS3::Instances::fl_text::Font::fontNameGet   as3_obj_text_font.cpp:57
namespace f4m_1423b41d0 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pLowerOrNext;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct ASString
{
    ASStringNode* pNode;
};

struct RenderFont
{
    virtual void Reserved() = 0;
    virtual const char* GetName() = 0;
};

struct FontTraits
{
    char pad0[0x80];
    void* pVM;
};

struct FontVM
{
    char pad0[0x10];
    void* pStringManagerRef;
};

struct StringManagerRefObj
{
    char pad0[0x208];
    void* pStringManager;
};

struct Font
{
    char pad0[0x28];
    FontTraits* pTraits;
    char pad1[0x10];
    RenderFont* pFont;
    ASString fontName;
};

union ValueRef
{
    void* VObj;
    const void* pTraits;
};

struct ScratchRef
{
    ValueRef padding;
    ValueRef ref;
    ScratchRef() {}
};

struct ValueStruct
{
    void* VStr;
    ValueRef V2;
};

struct Value
{
    int Flags;
    char pad0[4];
    void* Bonus;
    union
    {
        double VNumber;
        ValueStruct VS;
    } value;
};

extern "C"
{
    void AS3_Value_Assign_2(Value* result, const ASString* value);
    void AS3_Value_ReleaseInternal(Value* result);
    void AS3_Value_ReleaseWeakRef(Value* result);
    ASStringNode* GFx_ASStringManager_CreateStringNode(void* pStringManager, const char* name);
    unsigned int GFx_ASConstString_GetLength(const ASString* str);
    void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
}

// Scaleform::GFx::AS3::Instances::fl_text::Font::fontNameGet  // src: PDB 1.10.155
void fl_text_Font_fontNameGet(Font* self, Value* result)
{
    RenderFont* pFont = self->pFont;
    ScratchRef scratch;
    ValueRef* scratchRef = &scratch.ref;
    if (pFont != nullptr)
    {
        StringManagerRefObj* manager = (StringManagerRefObj*)((FontVM*)self->pTraits->pVM)->pStringManagerRef;
        const char* name = pFont->GetName();
        ASString node;
        node.pNode = GFx_ASStringManager_CreateStringNode(manager->pStringManager, name);
        ++node.pNode->RefCount;
        AS3_Value_Assign_2(result, &node);
        ASStringNode* allocated = node.pNode;
        if (--allocated->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(allocated);
    }
    else
    {
        ASString* fontName = &self->fontName;
        if (GFx_ASConstString_GetLength(fontName) != 0)
        {
            AS3_Value_Assign_2(result, fontName);
            return;
        }
        ValueRef saved = *scratchRef;
        int flags = result->Flags;
        if ((flags & 0x1F) > 9)
        {
            unsigned char weak = (unsigned char)((unsigned int)flags >> 9);
            if (weak & 1)
                AS3_Value_ReleaseWeakRef(result);
            else
                AS3_Value_ReleaseInternal(result);
        }
        ValueStruct emptyString;
        emptyString.VStr = nullptr;
        emptyString.V2 = saved;
        result->Flags &= 0xFFFFFFEC;
        result->Flags |= 0xC;
        result->value.VS = emptyString;
    }
}
}   // namespace f4m_1423b41d0

// @f4 0x1423b4770
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getFirstCharInParagraph   as3_obj_text_textfield.cpp:925
namespace f4m_1423b4780 {
struct Inner_1423b4780
{
    char pad0[0xe0];
    void* lookup;       // 0xe0
};

struct Owner_1423b4780
{
    void fl_text_TextField_getFirstCharInParagraph(int* result, int index);

    char pad0[0x60];
    Inner_1423b4780* inner;     // 0x60
};

int64_t Text_DocView_GetFirstCharInParagraph(void* lookup, int index);

void Owner_1423b4780::fl_text_TextField_getFirstCharInParagraph(int* result, int index)
{
    if (index < 0) { *result = -1; return; }
    void* lookup = inner->lookup;
    int64_t found = Text_DocView_GetFirstCharInParagraph(lookup, index);
    *result = (found != -1) ? (int)found : -1;
}
}   // namespace f4m_1423b4780

// @f4 0x1423b4820
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineIndexAtPoint   as3_obj_text_textfield.cpp:946
namespace f4m_1423b4830 {
namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1423b4830
class DocView {
public:
    unsigned GetLineIndexAtPoint(float x, float y);
};
}
}

namespace GFx {
// src: reasoned (field offset only)
class TextField {
public:
    char pad[0xe0];
    Render::Text::DocView* pDocument;
    Render::Text::DocView* GetDocument() const { return pDocument; }
};

namespace AS3 {
namespace Instances {
namespace fl_text {

// src: PC_PDB_2019 0x1423b4830
class TextField {
public:
    void getLineIndexAtPoint(long& result, double x, double y);

    char pad[0x60];
    GFx::TextField* pDispObj;
    GFx::TextField* GetTextField() const { return pDispObj; }
};

static inline double PixelsToTwips(double v) { return v * 20.0; } // src: reasoned

void TextField::getLineIndexAtPoint(long& result, double x, double y)
{
    GFx::TextField* ptxtDisp = GetTextField();
    unsigned i = ptxtDisp->GetDocument()->GetLineIndexAtPoint(float(PixelsToTwips(x)), float(PixelsToTwips(y)));
    result = (i != ~0u) ? (long)i : -1;
}

}
}
}
}
}
}   // namespace f4m_1423b4830

// @f4 0x1423b4870
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineIndexOfChar   as3_obj_text_textfield.cpp:956
namespace f4m_1423b4880 {
extern "C" int32_t Text_DocView_GetLineIndexOfChar(void* self, uint32_t index);

extern "C" void fl_text_TextField_getLineIndexOfChar(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFFU;
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xE0);
    int32_t r = Text_DocView_GetLineIndexOfChar(q, static_cast<uint32_t>(index));
    uint32_t v = 0xFFFFFFFFU;
    if (r != -1) {
        v = static_cast<uint32_t>(r);
    }
    *out = v;
}
}   // namespace f4m_1423b4880

// @f4 0x1423b48b0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineLength   as3_obj_text_textfield.cpp:970
namespace f4m_1423b48c0 {
extern "C" uint64_t Text_DocView_GetLineLength(void* self, uint32_t index, uint32_t unused);

extern "C" void fl_text_TextField_getLineLength(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFF;
        return;
    }
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0xE0);
    uint64_t result = Text_DocView_GetLineLength(target, static_cast<uint32_t>(index), 0);
    *out = (result != 0xFFFFFFFFFFFFFFFFULL) ? static_cast<uint32_t>(result) : 0xFFFFFFFF;
}
}   // namespace f4m_1423b48c0

// @f4 0x1423b4c30
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineOffset   as3_obj_text_textfield.cpp:1006
namespace f4m_1423b4c40 {
extern "C" uint64_t Text_DocView_GetLineOffset(void* self, uint32_t index);

extern "C" void fl_text_TextField_getLineOffset(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFFU;
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xE0);
    uint64_t r = Text_DocView_GetLineOffset(q, static_cast<uint32_t>(index));
    uint32_t v = 0xFFFFFFFFU;
    if (r != 0xFFFFFFFFFFFFFFFFULL) {
        v = static_cast<uint32_t>(r);
    }
    *out = v;
}
}   // namespace f4m_1423b4c40

// @f4 0x1423b4dc0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getParagraphLength   as3_obj_text_textfield.cpp:1036
namespace f4m_1423b4dd0 {
uint64_t Text_DocView_GetParagraphLength(uint64_t, int64_t);

uint64_t fl_text_TextField_getParagraphLength(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetParagraphLength(value2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1423b4dd0

// @f4 0x1423b4e20
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getSelectedText   as3_obj_text_textsnapshot.cpp:194
namespace f4m_1423b4e30 {
struct Counted_1423b4e30
{
    char pad00[0x18];
    int32_t refCount;               // 0x18
};

struct Allocator_1423b4e30
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* block);     // 0x60
};

struct Buffer_1423b4e30
{
    uint64_t length;                // 0x00 (top bit is a flag)
    volatile long refCount;         // 0x08
    char data[1];                   // 0x0c
};

struct Pool_1423b4e30
{
    char pad00[0x208];
    void* strings;                  // 0x208
};

struct Level2_1423b4e30
{
    char pad00[0x10];
    Pool_1423b4e30* pool;           // 0x10
};

struct Level1_1423b4e30
{
    char pad00[0x80];
    Level2_1423b4e30* inner;        // 0x80
};

struct Owner_1423b4e30
{
    char pad00[0x28];
    Level1_1423b4e30* context;      // 0x28
    char pad30[0x10];
    char source[1];                 // 0x40
};

extern Allocator_1423b4e30* Scaleform_Memory_pGlobalHeap;

// StaticTextSnapshotData::GetSelectedText (returns a Scaleform::String by hidden pointer)
void GFx_StaticTextSnapshotData_GetSelectedText(void* source, uint64_t* result, bool includeLineEndings);
Counted_1423b4e30* GFx_ASStringManager_CreateStringNode_2(void* strings, const char* data, uint64_t length);
void GFx_ASStringNode_ReleaseNode(Counted_1423b4e30* object);

// TextSnapshot::getSelectedText(ASString& result, bool includeLineEndings) (PC_PDB_2019 0x1423b4e30)
void fl_text_TextSnapshot_getSelectedText(Owner_1423b4e30* self, Counted_1423b4e30** dst, bool includeLineEndings)
{
    uint64_t tagged;
    GFx_StaticTextSnapshotData_GetSelectedText(self->source, &tagged, includeLineEndings);
    void* strings = self->context->inner->pool->strings;
    Buffer_1423b4e30* buf = (Buffer_1423b4e30*)(tagged & ~3ull);
    Counted_1423b4e30* created = GFx_ASStringManager_CreateStringNode_2(strings, buf->data, buf->length & 0x7fffffffffffffffull);
    created->refCount += 2;
    Counted_1423b4e30* old = *dst;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(old);
    *dst = created;
    if (--created->refCount == 0)
        GFx_ASStringNode_ReleaseNode(created);
    buf = (Buffer_1423b4e30*)(tagged & ~3ull);
    if (_InterlockedDecrement(&buf->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(buf);
}
}   // namespace f4m_1423b4e30

// @f4 0x1423b62f0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getText   as3_obj_text_textsnapshot.cpp:204
namespace f4m_1423b6300 {
struct RefObj_1423b33d0;

struct IntermediateC_1423b6300;
struct IntermediateB_1423b6300;
struct IntermediateA_1423b6300;

struct Manager_1423b6300 {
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
    virtual void unk60(void* handle);
};

extern Manager_1423b6300* Scaleform_Memory_pGlobalHeap;

struct IntermediateC_1423b6300 {
    uint8_t unk00[0x208];                
    void* unk208;                        
};

struct IntermediateB_1423b6300 {
    uint8_t unk00[0x10];                 
    IntermediateC_1423b6300* unk10;      
};

struct IntermediateA_1423b6300 {
    uint8_t unk00[0x80];                 
    IntermediateB_1423b6300* unk80;      
};

struct Context_1423b6300 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    IntermediateA_1423b6300* unk28;      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint8_t unk40;                       
};

struct HandleData_1423b6300 {
    uint64_t value;                      
    long refCount;                       
    uint8_t unk0c;                       
};

struct LocalState_1423b6300 {
    uint64_t handle;                     
};

struct RefObject_1423b6300 {
    uint8_t unk00[0x18];                 
    long refCount;                       
};

void GFx_StaticTextSnapshotData_GetSubString(void* arg, LocalState_1423b6300* state, int64_t index, int64_t maxIndex, uint8_t flag);

RefObject_1423b6300* GFx_ASStringManager_CreateStringNode_2(void* arg1, void* arg2, uint64_t arg3);
void GFx_ASStringNode_ReleaseNode(RefObj_1423b33d0*);

void fl_text_TextSnapshot_getText(Context_1423b6300* context, RefObject_1423b6300** slot, int index1, int index2, uint8_t flag)
{
    int adjusted = index2 > index1 ? index2 : index1 + 1;

    LocalState_1423b6300 state;
    GFx_StaticTextSnapshotData_GetSubString(&context->unk40, &state, (int64_t)index1, (int64_t)adjusted, flag);

    HandleData_1423b6300* base = (HandleData_1423b6300*)(state.handle & ~3ull);
    void* target = context->unk28->unk80->unk10->unk208;
    RefObject_1423b6300* result = GFx_ASStringManager_CreateStringNode_2(target, &base->unk0c, base->value & 0x7FFFFFFFFFFFFFFFULL);

    result->refCount += 2;

    RefObject_1423b6300* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObj_1423b33d0*)previous);

    *slot = result;
    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObj_1423b33d0*)result);

    HandleData_1423b6300* finalHandle = (HandleData_1423b6300*)(state.handle & ~3ull);
    if (_InterlockedDecrement(&finalHandle->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(finalHandle);
}
}   // namespace f4m_1423b6300

// @f4 0x1423b6710
// Scaleform::GFx::AS3::Instances::fl_text::Font::hasGlyphs   as3_obj_text_font.cpp:110
namespace f4m_1423b6720 {
namespace Scaleform {
namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }
namespace Render {
class Font {
public:
    virtual ~Font();
    virtual void v1();
    virtual int GetGlyphIndex(uint16_t code);
};
}
template <class C> class Ptr {
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    C* pObject;
};
namespace GFx {
struct ASStringNode {
    const char* pData;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t Size;       // 20
};
class ASString {
public:
    const char* ToCStr() const { return pNode->pData; }
    uint32_t GetSize() const { return pNode->Size; }
    ASStringNode* pNode;
};
namespace AS3 { namespace Instances { namespace fl_text {
class Font {
public:
    void hasGlyphs(bool& result, const ASString& str);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Ptr<Render::Font> pFont;   // 40
};
}}}
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1423b6720
void Scaleform::GFx::AS3::Instances::fl_text::Font::hasGlyphs(bool& result, const ASString& str) {
    if (pFont) {
        const char* pstr = str.ToCStr();
        const char* pend = pstr + str.GetSize();
        result = true;
        while (pstr < pend) {
            unsigned long ch = UTF8Util::DecodeNextChar_Advance0(&pstr);
            if (ch == 0)
                --pstr;
            if (pFont->GetGlyphIndex(static_cast<uint16_t>(ch)) < 0) {
                result = false;
                return;
            }
        }
    } else {
        result = false;
    }
}
}   // namespace f4m_1423b6720

// @f4 0x1423b6810
// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextGet   as3_obj_text_textfield.cpp:516
namespace f4m_1423b6820 {
// ASStringNode: ref-counted string node // src: PDB 1.10.155
struct ASStringNode {
    int32_t pad0;       // 0x00
    int32_t pad4;       // 0x04
    int32_t pad8;       // 0x08
    int32_t padC;       // 0x0C
    int32_t pad10;      // 0x10
    int32_t pad14;      // 0x14
    int32_t RefCount;   // 0x18
};

// ASString: holds pointer to ASStringNode // src: PDB 1.10.155
struct ASString {
    ASStringNode *pNode;
};

// Forward declarations of callees
ASString * __fastcall GFx_TextField_GetHtml(void *pDispObj, ASString *outStr);  // TextField::GetHtml // src: PDB 1.10.155
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode *pNode);  // ASStringNode::ReleaseNode // src: PDB 1.10.155

// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextGet // src: PDB 1.10.155
void __fastcall fl_text_TextField_htmlTextGet(void *pTextField, ASString *result) {
    ASString tempStr;
    ASString *htmlStr = GFx_TextField_GetHtml(*(void **)((uint8_t *)pTextField + 0x60), &tempStr);
    ASStringNode *pNode = htmlStr->pNode;
    pNode->RefCount++;
    ASStringNode *oldNode = result->pNode;
    if (--oldNode->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(oldNode);
    }
    result->pNode = pNode;
    ASStringNode *tempNode = tempStr.pNode;
    if (--tempNode->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(tempNode);
    }
}
}   // namespace f4m_1423b6820

// @f4 0x1423b6860
// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextSet   as3_obj_text_textfield.cpp:522
namespace f4m_1423b6870 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class TextField
{
public:
    enum { Flag_Html = 0x02 };

    bool SetTextValue(const char* text, bool html, bool notifyVariable);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void htmlTextSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "htmlText" (property setter of the ActionScript class flash.text.TextField)
void TextField::htmlTextSet(const Value&, const ASString& value)
{
    GFx::TextField* const field = pField;
    field->flags |= GFx::TextField::Flag_Html;
    field->SetTextValue(value.ToCStr(), true, true);
}

}
}
}
}
}
}   // namespace f4m_1423b6870

// @f4 0x1423b6970
// Scaleform::GFx::AS3::Instances::fl_text::TextField::lengthGet   as3_obj_text_textfield.cpp:531
namespace f4m_1423b6980 {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Arg1;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned int u0;
};

unsigned int Text_StyledText_GetLength(unsigned __int64);

void fl_text_TextField_lengthGet(Object* apThis, Arg1* apArg1)
{
	Type1_60* v0 = apThis->p60;
	unsigned int r0 = Text_StyledText_GetLength(apThis->p60->pe0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
}
}   // namespace f4m_1423b6980

// @f4 0x1423b69d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxCharsGet   as3_obj_text_textfield.cpp:537
namespace f4m_1423b69e0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b69e0;
struct Object2_1423b69e0;
struct Object3_1423b69e0;
struct Object4_1423b69e0;

struct Object_1423b69e0
{
    uint8_t pad0[0x60];
    Object3_1423b69e0* m60; // +0x60
};

struct Object2_1423b69e0
{
    int m0; // +0x0
};

struct Object3_1423b69e0
{
    uint8_t pad0[0xe0];
    Object4_1423b69e0* me0; // +0xe0
};

struct Object4_1423b69e0
{
    uint8_t pad0[0xc8];
    int mc8; // +0xc8
};


void fl_text_TextField_maxCharsGet(Object_1423b69e0* apArg1, Object2_1423b69e0* apArg2)
{
    Object3_1423b69e0* value = apArg1->m60;
    apArg2->m0 = 0;
    if (value->me0->mc8 != 0)
    {
        apArg2->m0 = value->me0->mc8;
    }
}
}   // namespace f4m_1423b69e0

// @f4 0x1423b69f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxCharsSet   as3_obj_text_textfield.cpp:546
namespace f4m_1423b6a00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b6a00;
struct Object2_1423b6a00;
struct Object3_1423b6a00;

struct Object_1423b6a00
{
    uint8_t pad0[0x60];
    Object2_1423b6a00* m60; // +0x60
};

struct Object2_1423b6a00
{
    uint8_t pad0[0xe0];
    Object3_1423b6a00* me0; // +0xe0
};

struct Object3_1423b6a00
{
    uint8_t pad0[0xc8];
    int mc8; // +0xc8
};


void fl_text_TextField_maxCharsSet(Object_1423b6a00* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 >= 0)
    {
        apArg1->m60->me0->mc8 = apArg3;
    }
}
}   // namespace f4m_1423b6a00

// @f4 0x1423b6a10
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxScrollHGet   as3_obj_text_textfield.cpp:554
namespace f4m_1423b6a20 {
uint64_t Text_DocView_GetMaxHScroll(uint64_t);

extern double DAT_142d46b20;

int32_t fl_text_TextField_maxScrollHGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetMaxHScroll(value2);
    const double value4 = DAT_142d46b20;
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4)));
    return static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4));
}
}   // namespace f4m_1423b6a20

// @f4 0x1423b6a50
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxScrollVGet   as3_obj_text_textfield.cpp:560
namespace f4m_1423b6a60 {
extern "C" {
    uint32_t Text_DocView_GetMaxVScroll(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void fl_text_TextField_maxScrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = Text_DocView_GetMaxVScroll(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b6a60

// @f4 0x1423b6a80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::mouseWheelEnabledGet   as3_obj_text_textfield.cpp:566
namespace f4m_1423b6a90 {
struct Data_1423b6a90 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b6a90 { unsigned char unknown[0x60]; Data_1423b6a90* data; };

void fl_text_TextField_mouseWheelEnabledGet(const Binding_1423b6a90* self, unsigned char* result)
{
    *result = (self->data->flags & 0x80u) != 0;
}
}   // namespace f4m_1423b6a90

// @f4 0x1423b6aa0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::mouseWheelEnabledSet   as3_obj_text_textfield.cpp:572
namespace f4m_1423b6ab0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b6ab0;
struct Object2_1423b6ab0;

struct Object_1423b6ab0
{
    uint8_t pad0[0x60];
    Object2_1423b6ab0* m60; // +0x60
};

struct Object2_1423b6ab0
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* fl_text_TextField_mouseWheelEnabledSet(Object_1423b6ab0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x80;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x81;
    return value2;
}
}   // namespace f4m_1423b6ab0

// @f4 0x1423b6ac0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::multilineGet   as3_obj_text_textfield.cpp:579
namespace f4m_1423b6ad0 {
namespace Scaleform {
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    enum { Flag_Multiline = 0x04 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t flags;
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void multilineGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "multiline" (property getter of the ActionScript class flash.text.TextField)
void TextField::multilineGet(bool& result)
{
    result = (pTextField->pDocument->flags & TextDocumentView::Flag_Multiline) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b6ad0

// @f4 0x1423b6ae0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::multilineSet   as3_obj_text_textfield.cpp:585
namespace f4m_1423b6af0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423b6af0 (declaration types; members are read and written at byte offsets)

void GFx_TextField_SetDirtyFlag(uint8_t*);
void fl_text_TextField_UpdateAutosizeSettings(uint8_t*);

struct Vol1423b6af0_148_uint8_t
{
    uint8_t pad0[0x148];
    uint8_t volatile f;
};

void fl_text_TextField_multilineSet(uint8_t* self, uint8_t* a1, bool a2)
{
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0x60);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xe0);
    if (((uint8_t)((uint8_t)((uint8_t)((Vol1423b6af0_148_uint8_t*)((uint8_t*)(uint8_t*)t1))->f >> (uint8_t)0x2) & (uint8_t)0x1) != (uint8_t)a2)) {
        if (((uint8_t)a2 != (uint8_t)0x0)) {
            *(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) | (uint8_t)0x4);
            fl_text_TextField_UpdateAutosizeSettings(self);
            GFx_TextField_SetDirtyFlag((uint8_t*)t0);
            return;
        } else {
            *(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) & (uint8_t)0xfb);
            fl_text_TextField_UpdateAutosizeSettings(self);
            GFx_TextField_SetDirtyFlag((uint8_t*)t0);
            return;
        }
    } else {
        GFx_TextField_SetDirtyFlag((uint8_t*)t0);
        return;
    }
}
}   // namespace f4m_1423b6af0

// @f4 0x1423b6b40
// Scaleform::GFx::AS3::Instances::fl_text::TextField::numLinesGet   as3_obj_text_textfield.cpp:602
namespace f4m_1423b6b50 {
uint64_t Text_DocView_GetLinesCount(uint64_t);

uint64_t fl_text_TextField_numLinesGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetLinesCount(value2);
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1423b6b50

// @f4 0x1423b6b70
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::parseCSS   as3_obj_text_stylesheet.cpp:455
namespace f4m_1423b6b80 {
uint64_t Text_StyleManager_ParseCSS(uint64_t, uint64_t, uint32_t);

uint64_t fl_text_StyleSheet_parseCSS(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = Text_StyleManager_ParseCSS((arg1 + 0x58), value3, value2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 2;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x80);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0x10);
        *reinterpret_cast<uint32_t*>(value9 + 0x2f80) = (*reinterpret_cast<const uint32_t*>(value9 + 0x2f80) | 0x80000);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 3;
    return callResult1;
}
}   // namespace f4m_1423b6b80

// @f4 0x1423b6e60
// Scaleform::GFx::AS3::CSSTextFormatLoader::processSub   as3_obj_text_stylesheet.cpp:119
namespace f4m_1423b6e70 {
long strtol(const char* str, char** endPtr, int base);
int strncmp(const char* a, const char* b, size_t n);

extern void* Scaleform_Memory_pGlobalHeap;

struct ASStringNode {
    const char* pData;
};

struct ASString {
    ASStringNode* pNode;
};

struct StringBuffer {
    const char* pData;
    size_t size;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ASValue {
    struct ValueUnion {
        union {
            uint32_t u32;
            uint64_t raw0;
        };
        uint64_t raw1;

        ValueUnion() {}
        explicit ValueUnion(uint32_t v) : u32(v) {}
    };

    uint32_t flags;
    uint32_t pad04;
    uint64_t field08;
    ValueUnion value;

    void Release();
    void SetUInt32(uint32_t v);
};

void Scaleform_StringBuffer_ctor(StringBuffer* buf, void* heap);
void Scaleform_StringBuffer_dtor(StringBuffer* buf);
void AS3_Value_Convert2String_2(const ASValue* val, bool* ok, StringBuffer* outBuf);
void AS3_Value_ReleaseWeakRef(ASValue* val);
void AS3_Value_ReleaseInternal(ASValue* val);
void AS3_Value_Assign(ASValue* dst, const ASValue* src);
double Scaleform_SFstrtod(const char* str, char** endPtr);
void AS3_Value_SetBool(ASValue* dst, bool v);
void AS3_Value_SetNumber(ASValue* dst, double v);

inline void ASValue::Release() {
    uint32_t f = flags;
    if (static_cast<int32_t>(f & 0x1f) > 9) {
        if (static_cast<uint8_t>(f >> 9) & 1) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

inline void ASValue::SetUInt32(uint32_t v) {
    Release();
    flags = (flags & ~0x1fu) | 3u;
    ValueUnion vu(v);
    value = vu;
}

struct TextFormat {
    ASValue field00;
    ASValue field20;
    ASValue textAlign;      // +0x40
    ASValue field60;
    ASValue field80;
    ASValue bold;           // +0xa0
    ASValue color;          // +0xc0
    ASValue fontFamily;     // +0xe0
    ASValue italic;         // +0x100
    ASValue textIndent;     // +0x120
    ASValue kerning;        // +0x140
    ASValue leading;        // +0x160
    ASValue marginLeft;     // +0x180
    ASValue marginRight;    // +0x1a0
    ASValue letterSpacing;  // +0x1c0
    ASValue fontSize;       // +0x1e0
    ASValue field200;
    uint64_t field220;
    ASValue underline;      // +0x228

    void AS3_CSSTextFormatLoader_processSub(const ASString* propName, const ASValue* val);
};

static inline size_t MinSize(size_t a, size_t b) {
    return (a < b) ? a : b;
}

void TextFormat::AS3_CSSTextFormatLoader_processSub(const ASString* propName, const ASValue* val) {
    StringBuffer strBuf;
    Scaleform_StringBuffer_ctor(&strBuf, Scaleform_Memory_pGlobalHeap);
    bool ok;
    AS3_Value_Convert2String_2(val, &ok, &strBuf);

    const char* str = strBuf.pData ? strBuf.pData : "";
    size_t len = strBuf.size;
    char* endPtr = 0;
    const char* name = propName->pNode->pData;

    if (strcmp(name, "color") == 0) {
        uint32_t rgb = static_cast<uint32_t>(strtol(str + 1, &endPtr, 16));
        color.SetUInt32(rgb);
    } else if (strcmp(name, "display") == 0) {
    } else if (strcmp(name, "fontFamily") == 0) {
        AS3_Value_Assign(&fontFamily, val);
    } else if (strcmp(name, "fontSize") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&fontSize, v);
    } else if (strcmp(name, "fontStyle") == 0) {
        if (strncmp("normal", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&italic, false);
        } else if (strncmp("italic", str, MinSize(len, 9)) == 0) {
            AS3_Value_SetBool(&italic, true);
        }
    } else if (strcmp(name, "fontWeight") == 0) {
        if (strncmp("normal", str, MinSize(len, 6)) == 0) {
            AS3_Value_SetBool(&bold, false);
        } else if (strncmp("bold", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&bold, true);
        }
    } else if (strcmp(name, "kerning") == 0) {
        if (strncmp("false", str, MinSize(len, 5)) == 0) {
            AS3_Value_SetBool(&kerning, false);
        } else if (strncmp("true", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&kerning, true);
        }
    } else if (strcmp(name, "leading") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&leading, v);
    } else if (strcmp(name, "letterSpacing") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&letterSpacing, v);
    } else if (strcmp(name, "marginLeft") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&marginLeft, v);
    } else if (strcmp(name, "marginRight") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&marginRight, v);
    } else if (strcmp(name, "textAlign") == 0) {
        AS3_Value_Assign(&textAlign, val);
    } else if (strcmp(name, "textDecoration") == 0) {
        if (strncmp("none", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&underline, false);
        } else if (strncmp("underline", str, MinSize(len, 9)) == 0) {
            AS3_Value_SetBool(&underline, true);
        }
    } else if (strcmp(name, "textIndent") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&textIndent, v);
    }

    Scaleform_StringBuffer_dtor(&strBuf);
}
}   // namespace f4m_1423b6e70

// @f4 0x1423b7b10
// Scaleform::GFx::AS3::Instances::fl_text::TextField::restrictSet   as3_obj_text_textfield.cpp:618
namespace f4m_1423b7b20 {
namespace Scaleform {
namespace GFx {

class ASStringManager
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t emptyNode;
};
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
};

class ASString
{
public:
    bool IsEmpty() const { return pNode == reinterpret_cast<const ASStringNode*>(&pNode->pManager->emptyNode); }

    ASStringNode* pNode;
};

class TextField
{
public:
    void GFx_TextField_ClearRestrict();       // no restriction: every character may be entered
    bool SetRestrict(const ASString& characters);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void restrictSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "restrict" (property setter of the ActionScript class flash.text.TextField)
void TextField::restrictSet(const Value&, const ASString& value)
{
    if (value.IsEmpty())
        pField->GFx_TextField_ClearRestrict();
    else
        pField->SetRestrict(value);
}

}
}
}
}
}
}   // namespace f4m_1423b7b20

// @f4 0x1423b7b60
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollHGet   as3_obj_text_textfield.cpp:629
namespace f4m_1423b7b70 {
uint64_t Text_DocView_GetHScrollOffset(uint64_t);

extern double DAT_142d46b20;

int32_t fl_text_TextField_scrollHGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetHScrollOffset(value2);
    const double value4 = DAT_142d46b20;
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4)));
    return static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4));
}
}   // namespace f4m_1423b7b70

// @f4 0x1423b7ba0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollHSet   as3_obj_text_textfield.cpp:635
namespace f4m_1423b7bb0 {
struct Movie_1423b7bb0
{
    char pad000[0xe0];
    void* timeline;             // 0xE0
};

struct Player_1423b7bb0
{
    char pad00[0x60];
    Movie_1423b7bb0* movie;     // 0x60
};

void Text_DocView_SetHScrollOffset(void* timeline, __int64 ticks);
void GFx_TextField_SetDirtyFlag(Movie_1423b7bb0* movie);

// Seeks the movie to the given frame (negative clamps to 0; 20 ticks per frame) and refreshes it.
void fl_text_TextField_scrollHSet(Player_1423b7bb0* player, void* unused, int frame)
{
    Movie_1423b7bb0* movie = player->movie;
    if (frame < 0)
        frame = 0;
    Text_DocView_SetHScrollOffset(movie->timeline, (__int64)(frame * 20.0));
    GFx_TextField_SetDirtyFlag(movie);
}
}   // namespace f4m_1423b7bb0

// @f4 0x1423b7bf0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollVGet   as3_obj_text_textfield.cpp:645
namespace f4m_1423b7c00 {
extern "C" {
    uint32_t Text_DocView_GetVScrollOffset(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void fl_text_TextField_scrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = Text_DocView_GetVScrollOffset(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b7c00

// @f4 0x1423b7c20
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollVSet   as3_obj_text_textfield.cpp:651
namespace f4m_1423b7c30 {
extern "C" void Text_DocView_SetVScrollOffset(void* self, int index);
extern "C" void GFx_TextField_SetDirtyFlag(void* self);

extern "C" void fl_text_TextField_scrollVSet(void* self, int unused, int count)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    if (count < 1) {
        count = 1;
    }
    Text_DocView_SetVScrollOffset(target, count - 1);
    GFx_TextField_SetDirtyFlag(obj);
}
}   // namespace f4m_1423b7c30

// @f4 0x1423b7c60
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectableGet   as3_obj_text_textfield.cpp:661
namespace f4m_1423b7c70 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char GFx_TextField_IsSelectable(unsigned __int64);

void fl_text_TextField_selectableGet(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = GFx_TextField_IsSelectable(apThis->u60);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned char)v0;
}
}   // namespace f4m_1423b7c70

// @f4 0x1423b7c80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectableSet   as3_obj_text_textfield.cpp:667
namespace f4m_1423b7c90 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetSelectable(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void selectableSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "selectable" (property setter of the ActionScript class flash.text.TextField)
void TextField::selectableSet(const Value&, bool value)
{
    pTextField->SetSelectable(value);
}

}
}
}
}
}
}   // namespace f4m_1423b7c90

// @f4 0x1423b7c90
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectionBeginIndexGet   as3_obj_text_textfield.cpp:674
namespace f4m_1423b7ca0 {
extern "C" {
    int32_t GFx_TextField_GetBeginIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_selectionBeginIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetBeginIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b7ca0

// @f4 0x1423b7cb0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectionEndIndexGet   as3_obj_text_textfield.cpp:681
namespace f4m_1423b7cc0 {
extern "C" {
    int32_t GFx_TextField_GetEndIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_selectionEndIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetEndIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b7cc0

// @f4 0x1423b7d30
// Scaleform::GFx::AS3::Instances::fl_text::TextField::setSelection   as3_obj_text_textfield.cpp:1163
namespace f4m_1423b7d40 {
namespace Scaleform { namespace GFx { class TextField { public: void SetSelection(int64_t, int64_t); }; }}
struct Record_1423b7d40 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_setSelection(Record_1423b7d40* self, void*, int start, int end)
{
    self->field->SetSelection(start, end);
}
}   // namespace f4m_1423b7d40

// @f4 0x1423b7d40
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::setStyle   as3_obj_text_stylesheet.cpp:487
namespace f4m_1423b7d50 {
// Global heap interface (virtual slots in table order).
struct MemoryHeap
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Reference-counted UTF-8 string; the low two bits of the data pointer are flags.
struct StringData
{
    uint64_t size;
    long refCount;
    char data[1];
};

struct String
{
    uintptr_t dataPointer;

    String() { Scaleform_String_ctor_2(); }
    String* Scaleform_String_ctor_2();
    void Scaleform_String_AppendChar(uint32_t ch);
    void Scaleform_String_AppendString(const char* text, intptr_t length);

    StringData* GetData() const { return reinterpret_cast<StringData*>(dataPointer & ~static_cast<uintptr_t>(3)); }
    const char* ToCStr() const { return GetData()->data; }
    size_t GetSize() const { return static_cast<size_t>(GetData()->size & 0x7fffffffffffffffULL); }
    void Release()
    {
        StringData* data = GetData();
        long count = _InterlockedExchangeAdd(&data->refCount, -1);
        if (--count == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

// Interned script string node.
struct ASStringNode
{
    const char* text;
    void* manager;
    void* nextAlloc;
    uint32_t refCount;
    uint32_t hashFlags;
    uint32_t size;
};

struct ASString
{
    ASStringNode* node;

    const char* ToCStr() const { return node->text; }
    uint32_t GetSize() const { return node->size; }
};

struct ScriptObject;

// Script value: kind in the low five bits of the flags word.
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    ScriptObject* object;

    uint32_t GetKind() const { return flags & 0x1f; }
    bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
    bool IsNull() const { return (IsObject() || GetKind() == 10) && object == 0; }
};

void AS3_CSSStringBuilder_Process(String& out, ScriptObject* object);

struct TextWriter
{
    void Text_StyleManager_ClearStyle(int member, const char* text, intptr_t length);
    bool Text_StyleManager_ParseCSS(const char* text, size_t length);
};

struct MemberWriter
{
    uint8_t unk00[0x58];
    TextWriter writer;

    void fl_text_StyleSheet_setStyle(const void* owner, const ASString& name, const Value& value);
};

// Writes one named member: a null value as its bare name (names starting with '.' are
// marked), an object value as "name{...}" with the object's contents in braces.
void MemberWriter::fl_text_StyleSheet_setStyle(const void* owner, const ASString& name, const Value& value)
{
    if (name.GetSize() == 0)
        return;
    if (value.IsNull())
    {
        if (name.GetSize() > 0)
        {
            if (name.ToCStr()[0] == '.')
                writer.Text_StyleManager_ClearStyle(1, name.ToCStr(), -1);
            else
                writer.Text_StyleManager_ClearStyle(0, name.ToCStr(), -1);
        }
        return;
    }

    if (value.IsObject())
    {
        ScriptObject* object = value.object;
        String text;
        text.Scaleform_String_AppendString(name.ToCStr(), -1);
        text.Scaleform_String_AppendChar('{');
        AS3_CSSStringBuilder_Process(text, object);
        text.Scaleform_String_AppendChar('}');
        writer.Text_StyleManager_ParseCSS(text.ToCStr(), text.GetSize());
        text.Release();
    }
}
}   // namespace f4m_1423b7d50

// @f4 0x1423b7e70
// Scaleform::GFx::AS3::Instances::fl_text::TextField::setTextFormat   as3_obj_text_textfield.cpp:1170
namespace f4m_1423b7e80 {
// src: PC_PDB_2019 0x1423b7e80 (declaration types; members are read and written at byte offsets)

void Text_TextFormat_ctor(uint8_t*, uint8_t*);
void Text_ParagraphFormat_dtor(uint8_t*);
void Text_TextFormat_dtor(uint8_t*);
void Text_DocView_SetParagraphFormat(uint8_t*, uint8_t*, uint64_t, uint64_t);
void Text_DocView_SetTextFormat(uint8_t*, uint8_t*, uint64_t, uint64_t);
void GFx_TextField_SetDirtyFlag(uint8_t*);
void fl_text_TextFormat_GetTextFormat(uint8_t*, uint8_t*, uint8_t*);

void fl_text_TextField_setTextFormat(uint8_t* self, uint8_t* a1, uint8_t* a2, int32_t a3, int32_t a4)
{
    uint64_t l88[6];
    uint64_t l58[10];
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    if (((uint64_t)a2 != (uint64_t)0)) {
        if (((int32_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3) <= (int32_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4))) {
            t0 = *(uint64_t*)(self + 0x28);
            t1 = *(uint64_t*)(self + 0x60);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x80);
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x2d0);
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10);
            t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t4);
            r6 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x180))(t4);
            Text_TextFormat_ctor(((uint8_t*)l58), (uint8_t*)r6);
            *(uint64_t*)((uint8_t*)l88) = (uint64_t)0;
            *(uint32_t*)((uint8_t*)l88 + 0x8) = 1;
            *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
            *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0;
            *(uint32_t*)((uint8_t*)l88 + 0x20) = 0;
            fl_text_TextFormat_GetTextFormat(a2, ((uint8_t*)l88), ((uint8_t*)l58));
            Text_DocView_SetTextFormat((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0xe0), ((uint8_t*)l58), (uint64_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3), (uint64_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4));
            Text_DocView_SetParagraphFormat((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0xe0), ((uint8_t*)l88), (uint64_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3), (uint64_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4));
            GFx_TextField_SetDirtyFlag((uint8_t*)t1);
            Text_ParagraphFormat_dtor(((uint8_t*)l88));
            Text_TextFormat_dtor(((uint8_t*)l58));
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1423b7e80

// @f4 0x1423b82c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet   as3_obj_text_textfield.cpp:1202
namespace f4m_1423b82d0 {
// The virtual interface the lookup goes through.
// src: reasoned name
struct LookupInterface
{
    virtual void Unused();     // vtable slot 0
    virtual void* GetEntry();  // vtable slot 1
};

// The map that carries the interface index.
// src: reasoned name
struct LookupMap
{
    char pad0[0x6D];
    unsigned char m_ucInterfaceIndex;  // +0x6D
};

// The owner of the map.
// src: reasoned name
struct LookupOwner
{
    char pad0[0x60];
    LookupMap* m_pField60;  // +0x60
};

// The object the interface resolves to (base sub-object at +0x38).
// src: reasoned name
struct LookupTarget
{
    char pad0[0x18];
    void* m_pField18;  // +0x18
};

// The record returned by GFx_TextField_GetCSSData.
// src: reasoned name
struct LookupRecord
{
    char pad0[0x28];
    void* m_pField28;  // +0x28
};

// The result handed back to the caller.
// src: reasoned name
struct LookupResult
{
    void* m_pField0;  // +0x00
};

// Resolves the record from the object.  src: reasoned name
extern "C" void* GFx_TextField_GetCSSData(void* aSource);

// Stores the record in the result.  src: reasoned name
extern "C" void AS3_SPtr_op_assign(LookupResult* aResult, void** aField);

// Resolves and stores the lookup record for the object.
// src: reasoned name
LookupResult* fl_text_TextField_styleSheetGet(LookupOwner* self, LookupResult* out)
{
    out->m_pField0 = NULL;

    LookupMap* map = self->m_pField60;
    LookupInterface* iface = (LookupInterface*)((char*)map + (size_t)map->m_ucInterfaceIndex * 4);
    void* entry = iface->GetEntry();

    LookupTarget* target = NULL;
    if (entry)
        target = (LookupTarget*)((char*)entry - 0x38);

    if (GFx_TextField_GetCSSData(target->m_pField18) != NULL &&
        ((LookupRecord*)GFx_TextField_GetCSSData(target->m_pField18))->m_pField28 != NULL)
    {
        LookupRecord* record = (LookupRecord*)GFx_TextField_GetCSSData(target->m_pField18);
        AS3_SPtr_op_assign(out, &record->m_pField28);
    }
    return out;
}
}   // namespace f4m_1423b82d0

// @f4 0x1423b8330
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet   as3_obj_text_textfield.cpp:702
namespace f4m_1423b8340 {
// src: PC_PDB_2019 0x1423b8340
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet (the AS3 TextField.styleSheet getter):
// hands out the style sheet object kept with the text field's CSS data, if there is one.

namespace Scaleform { namespace GFx {

    class DisplayObject
    {
    public:
        virtual ~DisplayObject();
    };

    class TextField : public DisplayObject
    {
    public:
        struct CSSHolderBase
        {
            virtual ~CSSHolderBase();
        };

        CSSHolderBase* GetCSSData() const;
    };

namespace AS3 {

    template <class T>
    class SPtr
    {
    public:
        SPtr& operator=(const SPtr& other);

        T* pObject;    // 00
    };

    namespace Instances { namespace fl_text {
        class StyleSheet;
    } }

    // CSS data of an AS3 text field: keeps the AS3 StyleSheet object it came from.
    struct CSSHolder : public GFx::TextField::CSSHolderBase
    {
        char unk08[0x28 - 0x08];
        SPtr<Instances::fl_text::StyleSheet> pASStyleSheet;    // 28
    };

    class AvmTextFieldBase
    {
    public:
        virtual ~AvmTextFieldBase();
    };

    class AvmDisplayObjBase
    {
    public:
        virtual ~AvmDisplayObjBase();
        virtual AvmTextFieldBase* ToAvmTextFieldBase();
    };

    class AvmDisplayObj : public AvmDisplayObjBase
    {
    public:
        char unk08[0x18 - 0x08];
        DisplayObject* pDispObj;    // 18
        char unk20[0x38 - 0x20];
    };

    class AvmTextField : public AvmDisplayObj, public AvmTextFieldBase
    {
    public:
        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj); }
    };

    // the AVM part of a display object lives AvmObjOffset * 4 bytes into it
    class DisplayObjectBaseView
    {
    public:
        AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }

        char unk00[0x6d];
        unsigned char AvmObjOffset;    // 6d
    };

    namespace Instances { namespace fl_text {
        class TextField
        {
        public:
            AvmTextField* GetAvmTextField() const
            {
                return static_cast<AvmTextField*>(pDispObj->GetAvmObjImpl()->ToAvmTextFieldBase());
            }

            void styleSheetGet(SPtr<StyleSheet>& result);

            char unk00[0x60];
            DisplayObjectBaseView* pDispObj;    // 60
        };

        void TextField::styleSheetGet(SPtr<StyleSheet>& result)
        {
            AvmTextField* ptxtDisp = GetAvmTextField();
            if (ptxtDisp->GetTextField()->GetCSSData() && static_cast<CSSHolder*>(ptxtDisp->GetTextField()->GetCSSData())->pASStyleSheet.pObject)
                result = static_cast<CSSHolder*>(ptxtDisp->GetTextField()->GetCSSData())->pASStyleSheet;
        }
    } }
}
} }
}   // namespace f4m_1423b8340

// @f4 0x1423b83a0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetSet   as3_obj_text_textfield.cpp:722
namespace f4m_1423b83b0 {
namespace Scaleform {
extern "C" const void* const DAT_142f04e80[];

class MemoryHeap {
public:
    struct AllocInfo;

private:
    struct VirtualMethods {
        void (*precedingMethods[10])();
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
    };
    const VirtualMethods* methods;

public:
    void* Alloc(size_t size, const AllocInfo* info) { return methods->Alloc(this, size, info); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx { namespace Text {
class EditorKit {
    unsigned char editorState[0xa0];
    unsigned short Flags;

public:
    void SetReadOnly() { Flags |= 1; }
};
class StyleManager;
}}

namespace Render { namespace Text {
class DocView {
    unsigned char documentState[0xd8];
    GFx::Text::EditorKit* pEditorKit;

public:
    GFx::Text::EditorKit* GetEditorKit() const { return pEditorKit; }
};
}}

namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};

class TextField {
public:
    struct CSSHolderBase {
        struct UrlZone;

        CSSHolderBase(const void* vt) : UrlZones(), Mice() { vftable = vt; }

    private:
        const void* vftable;
        struct UrlZoneArray {
            UrlZone* Data;
            size_t Size;
            size_t Capacity;

            UrlZoneArray() : Data(nullptr), Size(0), Capacity(0) {}
        };

        UrlZoneArray UrlZones;
        struct MouseState {
            unsigned Zone;
            bool Hovered;
            bool Pressed;

            MouseState() : Zone(0), Hovered(false), Pressed(false) {}
        };
        MouseState Mice[1];
    };

    CSSHolderBase* GetCSSData() const;
    void SetCSSData(CSSHolderBase* holder);
    void SetDirtyFlag();
    void CollectUrlZones();
    void UpdateUrlStyles();
    Render::Text::DocView* GetDocument() const { return pDocument; }
    void SetStyleSheetChanged() { TextFlags |= StyleSheetChanged; }

    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                     AvmObjOffset * sizeof(uint32_t));
    }

private:
    enum { StyleSheetChanged = 0x10000 };
    unsigned char characterState[0x6d];
    unsigned char AvmObjOffset;
    unsigned char textState[0x72];
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    unsigned TextFlags;
};

namespace AS3 {
template <int Stat> class RefCountBaseGC {
    unsigned char gcState[0x20];
    mutable unsigned long RefCount;
    void ReleaseInternal() const;

public:
    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T> class SPtr {
    T* pObject;

public:
    SPtr() : pObject(nullptr) {}
    ~SPtr() { Clear(); }
    SPtr& SetPtr(T* next);
    void Clear()
    {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

class AvmDisplayObj : public AvmDisplayObjBase {
    unsigned char avatarState[0x10];

protected:
    GFx::TextField* pDispObj;
};

class AvmInteractiveObj : public AvmDisplayObj {
    unsigned char interactiveState[0x18];
};

class AvmTextField : public AvmInteractiveObj, public AvmInteractiveObjBase {
public:
    GFx::TextField* GetTextField() const { return pDispObj; }
};

class Value;
namespace Instances { namespace fl_text {
class StyleSheet : public RefCountBaseGC<328> {};

struct CSSHolder : GFx::TextField::CSSHolderBase {
    SPtr<StyleSheet> pStyleSheet;

    CSSHolder() : GFx::TextField::CSSHolderBase(DAT_142f04e80) {}
};

class TextField {
    unsigned char objectState[0x60];
    GFx::TextField* pTextField;

public:
    void styleSheetSet(const Value&, StyleSheet* styleSheet);
};

// src: PC_PDB_2019 0x1423b83b0
void TextField::styleSheetSet(const Value&, StyleSheet* styleSheet)
{
    GFx::TextField* field = pTextField;
    AvmTextField* avm = static_cast<AvmTextField*>(field->GetAvmObj()->ToAvmInteractiveObjBase());
    if (styleSheet) {
        if (!field->GetCSSData()) {
            void* storage = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(CSSHolder), nullptr);
            CSSHolder* holder = storage ? new (storage) CSSHolder : nullptr;
            field->SetCSSData(holder);
        }
        static_cast<CSSHolder*>(avm->GetTextField()->GetCSSData())->pStyleSheet.SetPtr(styleSheet);
        GFx::Text::EditorKit* editor = field->GetDocument()->GetEditorKit();
        if (editor)
            editor->SetReadOnly();
        avm->GetTextField()->SetDirtyFlag();
    } else if (avm->GetTextField()->GetCSSData()) {
        static_cast<CSSHolder*>(avm->GetTextField()->GetCSSData())->pStyleSheet.Clear();
    }
    field->CollectUrlZones();
    field->UpdateUrlStyles();
    field->SetStyleSheetChanged();
}
}}
}
}
}
}   // namespace f4m_1423b83b0

// @f4 0x1423b8510
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::tabStopsGet   as3_obj_text_textformat.cpp:338
namespace f4m_1423b8520 {
// Releases one reference on a refcounted object.  src: reasoned name
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* object);

// A refcounted object: the count and flag bits share the word at +0x20.
// src: reasoned name
struct TaggedObject
{
    uint8_t unknown000[0x20];   // 0x000
    uint32_t countAndFlags;     // 0x020
};

// The object that owns a tagged reference slot at +0x200.  src: reasoned name
struct TaggedOwner
{
    uint8_t unknown000[0x200];  // 0x000
    void* slot;                 // 0x200
};

// Copies the owner's tagged slot into another slot, taking one reference on the
// new object and releasing the slot's old value.  src: reasoned name
void fl_text_TextFormat_tabStopsGet(TaggedOwner* self, void** other)
{
    if (&self->slot != other) {
        void* current = self->slot;
        if (current != NULL) {
            TaggedObject* object = (TaggedObject*)current;
            object->countAndFlags = (object->countAndFlags + 1) & 0x8fbfffff;
        }

        void* value = *other;
        if (value != NULL) {
            if (((uintptr_t)value & 1) != 0) {
                *other = (void*)((uintptr_t)value - 1);
            } else {
                TaggedObject* object = (TaggedObject*)value;
                if ((object->countAndFlags & 0x3fffff) != 0) {
                    object->countAndFlags = object->countAndFlags - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }

        *other = self->slot;
    }
}
}   // namespace f4m_1423b8520

// @f4 0x1423b8610
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textColorGet   as3_obj_text_textfield.cpp:777
namespace f4m_1423b8620 {
extern "C" {
    int32_t GFx_TextField_GetTextColor32(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_textColorGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetTextColor32(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b8620

// @f4 0x1423b8630
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textColorSet   as3_obj_text_textfield.cpp:783
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b8640 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b8640 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_textColorSet(Binding_1423b8640* self, void*, unsigned long color)
{
    self->field->SetTextColor(color);
}
}   // namespace f4m_1423b8640
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b8640
// Scaleform::GFx::AS3::Instances::fl_text::StaticText::textGet   as3_obj_text_statictext.cpp:48
namespace f4m_1423b8650 {
struct Block_1423b8650
{
    uint64_t handle;
    long refCount;
    uint32_t unk0c;
};

struct RefObject_1423b8650
{
    uint8_t unk00[0x18];
    long refCount;
};

struct LocalRef_1423b8650
{
    uintptr_t tag;
};

struct Record_1423b8650
{
    uint8_t unk00[0x18];
    uintptr_t blockTag;
};

struct Provider_1423b8650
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
    virtual void* find(uint32_t code, uint32_t flags) = 0;
};

struct SubC_1423b8650
{
    uint8_t unk00[0x208];
    void* factory;
};

struct SubB_1423b8650
{
    uint8_t unk00[0x10];
    SubC_1423b8650* subC;
    uint8_t unk18[0x18];
    Provider_1423b8650* provider;
};

struct SubA_1423b8650
{
    uint8_t unk00[0x80];
    SubB_1423b8650* subB;
};

struct Context_1423b8650
{
    uint8_t unk00[0x28];
    SubA_1423b8650* subA;
    uint8_t unk30[0x30];
    void* data60;
};

struct Allocator_1423b8650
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
    virtual void Deallocate(void* ptr) = 0;
};

extern Allocator_1423b8650* Scaleform_Memory_pGlobalHeap;

Record_1423b8650* GFx_StaticTextSnapshotData_ctor(void* source);
void GFx_StaticTextSnapshotData_Add(Record_1423b8650* record, void* data);
void* GFx_StaticTextSnapshotData_GetCharCount(Record_1423b8650* record);
LocalRef_1423b8650* GFx_StaticTextSnapshotData_GetSubString(Record_1423b8650* record, LocalRef_1423b8650* out, uint32_t flags, void* context, bool cached);
RefObject_1423b8650* GFx_ASStringManager_CreateStringNode_2(void* factory, void* target, uint64_t handle);
void GFx_ASStringNode_ReleaseNode(RefObject_1423b8650* ref);
void Scaleform_ArrayDataBase_dtor_2(Record_1423b8650* record);

void fl_text_StaticText_textGet(Context_1423b8650* self, RefObject_1423b8650** out)
{
    SubA_1423b8650* subA = self->subA;
    void* data60 = self->data60;
    Context_1423b8650* savedSelf = self;
    SubB_1423b8650* subB = subA->subB;
    RefObject_1423b8650** outSlot = out;

    Provider_1423b8650* provider = subB->provider;
    void* found = provider->find(0x28, 0);

    Record_1423b8650* record;
    if (found != 0)
        record = GFx_StaticTextSnapshotData_ctor(found);
    else
        record = 0;

    GFx_StaticTextSnapshotData_Add(record, data60);
    void* context = GFx_StaticTextSnapshotData_GetCharCount(record);

    SubB_1423b8650* subB2 = savedSelf->subA->subB;
    SubC_1423b8650* subC = subB2->subC;
    LocalRef_1423b8650 local;
    LocalRef_1423b8650* result = GFx_StaticTextSnapshotData_GetSubString(record, &local, 0, context, true);

    void* factory = subC->factory;
    Block_1423b8650* block = (Block_1423b8650*)(result->tag & ~3ull);
    RefObject_1423b8650* fresh = GFx_ASStringManager_CreateStringNode_2(factory, &block->unk0c, block->handle & 0x7fffffffffffffffULL);

    fresh->refCount += 2;
    RefObject_1423b8650* previous = *outSlot;
    if (--previous->refCount != 0)
    {
    }
    else
        GFx_ASStringNode_ReleaseNode(previous);
    *outSlot = fresh;
    if (--fresh->refCount != 0)
    {
    }
    else
        GFx_ASStringNode_ReleaseNode(fresh);

    Block_1423b8650* localBlock = (Block_1423b8650*)(local.tag & ~3ull);
    if (_InterlockedDecrement(&localBlock->refCount) != 0)
    {
    }
    else
        Scaleform_Memory_pGlobalHeap->Deallocate(localBlock);

    if (record != 0)
    {
        Block_1423b8650* recordBlock = (Block_1423b8650*)(record->blockTag & ~3ull);
        if (_InterlockedDecrement(&recordBlock->refCount) != 0)
        {
        }
        else
            Scaleform_Memory_pGlobalHeap->Deallocate(recordBlock);
        Scaleform_ArrayDataBase_dtor_2(record);
        Scaleform_Memory_pGlobalHeap->Deallocate(record);
    }
}
}   // namespace f4m_1423b8650

// @f4 0x1423b8780
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textGet   as3_obj_text_textfield.cpp:762
namespace f4m_1423b8790 {
// AS3 text field string node: data at 0x00, manager 0x08,
// lower|next at 0x10, refcount at 0x18 // src: PDB 1.10.155
struct ASStringNode {
    const char     *data;
    void           *manager;
    union {
        ASStringNode *lower;
        ASStringNode *next;
    };
    unsigned int   refCount;
};

// Scaleform::GFx::ASString holds the wrapped node at pNode // src: PDB 1.10.155
struct ASString {
    ASStringNode *pNode;
};

// game functions called by the unit // src: PDB 1.10.155
ASString *GFx_TextField_GetText(void *pDispObj, ASString *outStr, bool ignoreFlag);
void GFx_ASStringNode_ReleaseNode(ASStringNode *pNode);

// Scaleform::GFx::AS3::Instances::fl_text::TextField::textGet // src: PDB 1.10.155
void __fastcall fl_text_TextField_textGet(void *pTextField, ASString *result)
{
    ASString textLocal;
    ASString *textOut =
        GFx_TextField_GetText(*(void **)((uint8_t *)pTextField + 0x60), &textLocal, false);
    ASStringNode *pNode = textOut->pNode;
    ++pNode->refCount;
    ASStringNode *oldNode = result->pNode;
    if (--oldNode->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(oldNode);
    }
    result->pNode = pNode;
    ASStringNode *tempNode = textLocal.pNode;
    if (--tempNode->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(tempNode);
    }
}
}   // namespace f4m_1423b8790

// @f4 0x1423b87d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textHeightGet   as3_obj_text_textfield.cpp:790
namespace f4m_1423b87e0 {
extern "C" {
    double GFx_TextField_GetTextHeight(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t unk_0x28;
    uint64_t unk_0x30;
    uint64_t unk_0x38;
    uint64_t unk_0x40;
    uint64_t unk_0x48;
    uint64_t unk_0x50;
    uint64_t unk_0x58;
    void* member_0x60;
};

void fl_text_TextField_textHeightGet(TargetObject* self, double* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    double result = GFx_TextField_GetTextHeight(target);
    out_ptr[0] = result;
}
}   // namespace f4m_1423b87e0

// @f4 0x1423b87f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textSet   as3_obj_text_textfield.cpp:768
namespace f4m_1423b8800 {
namespace Scaleform {
namespace GFx {

// src: ASStringNode::ReleaseNode symbols and the string reference count.
class ASStringNode
{
public:
    const char* pData;
    const void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1423b8800
class ASConstString
{
protected:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 0x1423b8800
class ASString : public ASConstString
{
public:
    ASString(const ASString& string)
    {
        pNode = string.pNode;
        ++pNode->RefCount;
    }

    ~ASString() throw();

    const char* ToCStr() const
    {
        return pNode->pData;
    }
};

void GFx_ASStringNode_ReleaseNode(ASStringNode* node) throw();

inline ASString::~ASString() throw()
{
    if (--pNode->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(pNode);
    }
}

// src: SetTextValue symbols and the HTML flag cleared for plain text.
class TextField
{
    // Unrecovered members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    unsigned long TextFlags;

    enum
    {
        Html = 1 << 1
    };
};

bool GFx_TextField_SetTextValue(TextField* field, const char* text, bool html, bool notify) throw();

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x1423b8800
class InteractiveObject
{
    // Unrecovered members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

protected:
    // src: Native text field used to update the displayed text.
    GFx::TextField* pDispObj;
};

} // namespace fl_display

namespace fl_text {

// src: PC_PDB_2019 0x1423b8800
class TextField : public fl_display::InteractiveObject
{
public:
    void textSet(const Value& result, const ASString& value);
};

// src: PC_PDB_2019 0x1423b8800
void TextField::textSet(const Value&, const ASString& value)
{
    GFx::TextField* field = pDispObj;
    field->TextFlags &= ~GFx::TextField::Html;

    ASString text(value);
    unsigned long flags = field->TextFlags;
    const char* contents = text.ToCStr();
    unsigned char html = static_cast<unsigned char>(flags >> 1) & 1;
    if (html == 1) {
        field->TextFlags = flags & ~(static_cast<unsigned long>(html) << 1);
    }
    GFx_TextField_SetTextValue(field, contents, false, true);
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b8800

// @f4 0x1423b8850
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textWidthGet   as3_obj_text_textfield.cpp:796
namespace f4m_1423b8860 {
extern "C" {
    double GFx_TextField_GetTextWidth(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t unk_0x28;
    uint64_t unk_0x30;
    uint64_t unk_0x38;
    uint64_t unk_0x40;
    uint64_t unk_0x48;
    uint64_t unk_0x50;
    uint64_t unk_0x58;
    void* member_0x60;
};

void fl_text_TextField_textWidthGet(TargetObject* self, double* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    double result = GFx_TextField_GetTextWidth(target);
    out_ptr[0] = result;
}
}   // namespace f4m_1423b8860

// @f4 0x1423b88f0
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::transform   as3_obj_text_stylesheet.cpp:541
namespace f4m_1423b8900 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

    void Release() const {
        unsigned int rc = RefCount;
        if (rc & 0x3FFFFFu) {
            RefCount = rc - 1;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
};

template<class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    ~SPtr() {
        if (pObject) {
            if ((unsigned __int64)pObject & 1) {
                pObject = (T*)((unsigned __int64)pObject - 1);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr& operator=(const SPtr& other) {
        T* p = other.pObject;
        if (&other != this) {
            if (p) {
                ++p->RefCount;
                p->RefCount &= 0x8FBFFFFFu;
                p = other.pObject;
            }
            if (pObject) {
                if ((unsigned __int64)pObject & 1) {
                    pObject = (T*)((unsigned __int64)pObject - 1);
                } else {
                    pObject->Release();
                    p = other.pObject;
                }
            }
            pObject = p;
        }
        return *this;
    }
};

namespace Instances {
namespace fl_text {
class TextFormat : public Object {
};
}
}

class CheckResult {
public:
    bool Result;
};

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Object* VObj;
    void* VObj2;
};

struct StyleSheet_1423b8900;

class VM {
    friend struct StyleSheet_1423b8900;
    CheckResult constructBuiltinObject(SPtr<Object>& result, const char* name, unsigned int argc, const Value* argv) throw();
};

class CSSTextFormatLoader {
public:
    static void Process(Instances::fl_text::TextFormat* tf, Object* styleObject) throw();
};

struct Traits_1423b8900 {
    char pad00[0x80];
    VM* pVM;
};

struct StyleSheet_1423b8900 {
    char pad00[0x28];
    Traits_1423b8900* pTraits;

    void transform_1423b8900(SPtr<Object>& result, const Value& styleObject);
};

void StyleSheet_1423b8900::transform_1423b8900(SPtr<Object>& result, const Value& styleObject) {
    unsigned int kind = styleObject.Flags & 0x1Fu;
    if (kind < 12u || kind > 15u) {
        return;
    }
    Object* obj = styleObject.VObj;
    if (!obj) {
        return;
    }
    SPtr<Object> tf;
    pTraits->pVM->constructBuiltinObject(tf, "flash.text.TextFormat", 0, 0);
    CSSTextFormatLoader::Process(static_cast<Instances::fl_text::TextFormat*>(tf.pObject), obj);
    result = tf;
}

}
}
}
}   // namespace f4m_1423b8900

// @f4 0x1423b89e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::typeGet   as3_obj_text_textfield.cpp:816
namespace f4m_1423b89f0 {
struct Obj_1423b89f0
{
    char pad00[0x18];
    int refCount;
};

struct Pool_1423b89f0
{
    char pad00[0x208];
    void* factory;                  // 0x208
};

struct Inner_1423b89f0
{
    char pad00[0x10];
    Pool_1423b89f0* pool;           // 0x10
};

struct Mid_1423b89f0
{
    char pad00[0x80];
    Inner_1423b89f0* inner;         // 0x80
};

void GFx_ASStringNode_ReleaseNode(Obj_1423b89f0* obj);
Obj_1423b89f0* GFx_ASStringManager_CreateConstStringNode(void* factory, const char* name, size_t length, int flags);
bool GFx_TextField_IsReadOnly(void* source);

struct Owner_1423b89f0
{
    void fl_text_TextField_typeGet(Obj_1423b89f0** out);

    char pad00[0x28];
    Mid_1423b89f0* mid;             // 0x28
    char pad30[0x30];
    void* source;                   // 0x60
};

void Owner_1423b89f0::fl_text_TextField_typeGet(Obj_1423b89f0** out)
{
    Pool_1423b89f0* pool = mid->inner->pool;
    const char* name = GFx_TextField_IsReadOnly(source) ? "dynamic" : "input";
    Obj_1423b89f0* result = GFx_ASStringManager_CreateConstStringNode(pool->factory, name, strlen(name), 0);
    result->refCount += 2;
    Obj_1423b89f0* old = *out;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(old);
    *out = result;
    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode(result);
}
}   // namespace f4m_1423b89f0

// @f4 0x1423b8a70
// Scaleform::GFx::AS3::Instances::fl_text::TextField::typeSet   as3_obj_text_textfield.cpp:823
namespace f4m_1423b8a80 {
struct Flags_1423b8a80
{
    char pad00[0xa0];
    uint16_t flags;                 // 0xa0
};

struct Part_1423b8a80
{
    char pad00[0xd8];
    Flags_1423b8a80* flagsOwner;    // 0xd8
    char pad0e0[0x14b - 0xe0];
    uint8_t stateFlags;             // 0x14b
};

struct Target_1423b8a80
{
    char pad00[0xe0];
    Part_1423b8a80* part;           // 0xe0
};

struct Temp_1423b8a80
{
    void* object;                   // 0x00
};

struct Message_1423b8a80
{
    const char* name;
};

bool GFx_TextField_HasStyleSheet(Target_1423b8a80* target) throw();
Flags_1423b8a80** GFx_TextField_CreateEditorKit(Target_1423b8a80* target, Temp_1423b8a80* temp) throw();
void Scaleform_RefCountImpl_Release(void* object) throw();

struct Handler_1423b8a80
{
    void fl_text_TextField_typeSet(void* unused, Message_1423b8a80** message);

    char pad00[0x60];
    Target_1423b8a80* target;       // 0x60
};

void Handler_1423b8a80::fl_text_TextField_typeSet(void* unused, Message_1423b8a80** message)
{
    const char* name = (*message)->name;
    Target_1423b8a80* t = target;
    if (strcmp(name, "dynamic") == 0)
    {
        Flags_1423b8a80* f = t->part->flagsOwner;
        if (f)
            f->flags |= 1;
    }
    else if (strcmp(name, "input") == 0)
    {
        if (!GFx_TextField_HasStyleSheet(t))
        {
            Temp_1423b8a80 temp;
            Flags_1423b8a80* f = *GFx_TextField_CreateEditorKit(t, &temp);
            if (temp.object)
                Scaleform_RefCountImpl_Release(temp.object);
            f->flags &= 0xfffe;
        }
    }
    t->part->stateFlags |= 1;
}
}   // namespace f4m_1423b8a80

// @f4 0x1423b8b70
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::urlGet   as3_obj_text_textformat.cpp:380
namespace f4m_1423b8b80 {
namespace Scaleform { namespace GFx {
class ASStringManager;
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    const char* pData;          // 00
    ASStringManager* pManager;  // 08
    uint64_t unk10;
    int RefCount;               // 18
};
class ASStringManager {
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    uint8_t pad[0x68];
    ASStringNode NullStringNode;   // 68
};
class ASString {
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* node) {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    unsigned GetKindRaw() const { return Flags & 0x1f; }
    bool IsNullObject() const {
        unsigned k = GetKindRaw();
        return (k - 12 <= 3 || k == 10) && pNode == 0;
    }
    uint32_t Flags;     // 00
    void* Bonus;        // 08
    ASStringNode* pNode;   // 10 (string node / object pointer)
    void* v2;           // 18
};
namespace Instances { namespace fl_text {
class TextFormat {
public:
    void urlGet(ASString& result);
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    Value url;   // 248
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1423b8b80
void Instances::fl_text::TextFormat::urlGet(ASString& result) {
    if (url.IsNullObject())
        result.AssignNode(result.GetManager()->GetNullStringNode());
    else
        result.AssignNode(url.pNode);
}
}   // namespace f4m_1423b8b80

// @f4 0x1423b8be0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::useRichTextClipboardGet   as3_obj_text_textfield.cpp:841
namespace f4m_1423b8bf0 {
struct Data_1423b8bf0 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b8bf0 { unsigned char unknown[0x60]; Data_1423b8bf0* data; };

void fl_text_TextField_useRichTextClipboardGet(const Binding_1423b8bf0* self, unsigned char* result)
{
    *result = (self->data->flags & 0x100u) != 0;
}
}   // namespace f4m_1423b8bf0

// @f4 0x1423b8c00
// Scaleform::GFx::AS3::Instances::fl_text::TextField::useRichTextClipboardSet   as3_obj_text_textfield.cpp:847
namespace f4m_1423b8c10 {
namespace Scaleform {
namespace GFx {

class EditorKit
{
public:
    enum { Flag_RichClipboard = 0x04 };

    void SetRichClipboard(bool enabled)
    {
        if (enabled)
            flags |= Flag_RichClipboard;
        else
            flags &= ~Flag_RichClipboard;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    uint16_t flags;
};

// Layout and look of the text.
class TextDocView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0;
    EditorKit* pEditorKit;
};

class TextField
{
public:
    enum { Flag_RichClipboard = 0x100 };

    bool UsesRichClipboard() const { return (flags >> 8) & 1; }
    void SetUseRichClipboard(bool enabled)
    {
        if (enabled)
            flags |= Flag_RichClipboard;
        else
            flags &= ~Flag_RichClipboard;
        if (pDocument->pEditorKit)
            pDocument->pEditorKit->SetRichClipboard(UsesRichClipboard());
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
    uint64_t unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void useRichTextClipboardSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "useRichTextClipboard" (property setter of the ActionScript class flash.text.TextField)
void TextField::useRichTextClipboardSet(const Value&, bool value)
{
    pField->SetUseRichClipboard(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8c10

// @f4 0x1423b8c60
// Scaleform::GFx::AS3::Instances::fl_text::TextField::wordWrapGet   as3_obj_text_textfield.cpp:862
namespace f4m_1423b8c70 {
namespace Scaleform {
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    enum { Flag_WordWrap = 0x08 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t flags;
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void wordWrapGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "wordWrap" (property getter of the ActionScript class flash.text.TextField)
void TextField::wordWrapGet(bool& result)
{
    result = (pTextField->pDocument->flags & TextDocumentView::Flag_WordWrap) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b8c70

// @f4 0x1423b8c80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::wordWrapSet   as3_obj_text_textfield.cpp:868
namespace f4m_1423b8c90 {
uint64_t GFx_TextField_SetDirtyFlag(uint64_t);
uint64_t Text_DocView_ClearWordWrap(uint64_t);
uint64_t fl_text_TextField_UpdateAutosizeSettings(uint64_t);
uint64_t Text_DocView_SetWordWrap(uint64_t);

uint64_t fl_text_TextField_wordWrapSet(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x148);
    if (!(((static_cast<uint8_t>(static_cast<uint32_t>(value3)) >> 3) & 1) == static_cast<uint8_t>(arg3))) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            const uint64_t callResult1 = Text_DocView_SetWordWrap(value2);
            const uint64_t callResult2 = fl_text_TextField_UpdateAutosizeSettings(arg1);
            return GFx_TextField_SetDirtyFlag(value1);
        }
        const uint64_t callResult1 = Text_DocView_ClearWordWrap(value2);
        const uint64_t callResult2 = fl_text_TextField_UpdateAutosizeSettings(arg1);
        return GFx_TextField_SetDirtyFlag(value1);
    }
    return GFx_TextField_SetDirtyFlag(value1);
}
}   // namespace f4m_1423b8c90

// @f4 0x142b31ac0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b31ad0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31ad0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31ad0
