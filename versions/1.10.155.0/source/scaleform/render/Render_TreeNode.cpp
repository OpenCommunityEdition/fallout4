#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <new>
#include <math.h>

// @f4 0x1421cc190
// Scaleform::Render::ContextImpl::Context::CreateEntry<Scaleform::Render::TreeContainer,Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeContainer::NodeData> >   render_context.h:755
namespace f4m_1421cc1a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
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
    virtual Object4* vf10(int, int);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char DAT_142eb44e0[];
void ContextImpl_Context_createEntryHelper(void*, Object4*);
void* TreeNode_NodeData_ctor(Object4*, void*);

void ContextImpl_Context_CreateEntry(Object* apArg1, Object3* apArg2)
{
    Object4* result = (Object4*)(apArg1->m0->vf10(0xa0, 0));
    {
        void* tmp;
        if (result != 0)
        {
            tmp = apArg2->m0;
            TreeNode_NodeData_ctor(result, &tmp);
            result->m0 = DAT_142eb44e0;
            result->m98 = 0;
            result->m90 = 0;
        }
    }
    ContextImpl_Context_createEntryHelper(apArg1, result);
}
}   // namespace f4m_1421cc1a0

// @f4 0x1421cc400
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeData,Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin<Scaleform::Render::TreeContainer::NodeDat   render_context.h:962
namespace f4m_1421cc410 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eb4490[];
void TreeNode_NodeData_ctor(void*, void*);

void* ContextImpl_ContextData_ImplMixin_ctor(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    tmp = apArg2->m0;
    TreeNode_NodeData_ctor(apArg1, &tmp);
    apArg1->m0 = DAT_142eb4490;
    return apArg1;
}
}   // namespace f4m_1421cc410

// @f4 0x1421cc4b0
// Scaleform::Render::Matrix3x4Ref<float>::Matrix3x4Ref<float>
namespace f4m_1421cc4c0 {
// src: PC_PDB_2019 0x1421cc4c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ec9540[];
void memset_f(uint64_t, uint32_t, uint32_t);

struct Vol1421cc4c0_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t Render_Matrix3x4Ref_ctor(uint64_t a0)
{
    memset_f((a0 + (uint64_t)0x10), 0, (0 + 0x30));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x10) = 0x3f800000;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x24))[0] = 0x3f800000;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x38))[0] = 0x3f800000;
    ((Vol1421cc4c0_0_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)DAT_142d274a0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x8) = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_142ec9540;
    return a0;
}
}   // namespace f4m_1421cc4c0

// @f4 0x1421cc580
// Scaleform::Render::Matrix4x4Ref<float>::Matrix4x4Ref<float>
namespace f4m_1421cc590 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1421cc590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ec9550[];
void memset_f(uint64_t, uint32_t, uint32_t);

struct Vol1421cc590_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t Render_Matrix4x4Ref_ctor(uint64_t a0)
{
    memset_f((a0 + (uint64_t)0x10), 0, (0 + 0x40));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x10) = 0x3f800000;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x24) = 0x3f800000;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x38) = 0x3f800000;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x4c) = 0x3f800000;
    ((Vol1421cc590_0_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)DAT_142d274a0;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x8))[0] = 1;
    ((Vol1421cc590_0_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)DAT_142ec9550;
    return a0;
}
}   // namespace f4m_1421cc590

// @f4 0x1421cc640
// Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::Ptr<Scaleform::Render::UserDataState::Data>   sf_refcount.h:397
namespace f4m_1421cc650 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421cc650

// @f4 0x1421cc7c0
// Scaleform::Render::UserDataState::Data::Data   render_states.h:185
namespace f4m_1421cc7d0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1421cc7d0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ec9560[];
uint8_t* Scaleform_StringLH_ctor(uint8_t*);

struct Vol1421cc7d0_0_uint32_t
{
    uint32_t volatile f;
};

uint64_t UserDataState_Data_ctor(uint64_t a0)
{
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142d274a0;
    ((Vol1421cc7d0_0_uint32_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x8))->f = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142ec9560;
    Scaleform_StringLH_ctor((uint8_t*)(a0 + (uint64_t)0x10));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = 0;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x1c) = (uint8_t)0x0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = 0;
    return a0;
}
}   // namespace f4m_1421cc7d0

// @f4 0x1421cc840
// Scaleform::Render::TreeContainer::NodeData::NodeData   render_treenode.h:518
namespace f4m_1421cc850 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char DAT_142eb44e0[];
void TreeNode_NodeData_ctor(void*, void*);

void* TreeContainer_NodeData_ctor(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    tmp = apArg2->m0;
    TreeNode_NodeData_ctor(apArg1, &tmp);
    apArg1->m0 = DAT_142eb44e0;
    apArg1->m98 = 0;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace f4m_1421cc850

// @f4 0x1421cc880
// Scaleform::Render::TreeNode::NodeData::NodeData   render_treenode.h:74
namespace f4m_1421cc890 {
// The two render vtables the clone ctor installs: the entry data's first, then the
// node data's own. They are written into the vtable slot explicitly (the class
// stand-ins below are not polymorphic, so the compiler emits no vtable of its own).
extern "C" char DAT_142eafc40[];
extern "C" char DAT_142eafdc0[];

namespace Scaleform {
namespace Render {

// A 2D rectangle: x1, y1, x2, y2.
template <class T>
struct RectData
{
    RectData() {}
    RectData(T a, T b, T c, T d) : x1(a), y1(b), x2(c), y2(d) {}

    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(const Rect& r) : RectData<T>(r.x1, r.y1, r.x2, r.y2) {}
};

// A 3x4 row-major affine matrix (12 floats).
template <class T>
struct Matrix3x4Data
{
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() {}
    Matrix3x4(const Matrix3x4& m) : Matrix3x4Data<T>(m) {}
};

// A color transform: two rows of four floats, copied as four 8-byte words.
class Cxform
{
public:
    union
    {
        float M[2][4];
        unsigned long long Q[4];
    };
};

// The reference-counted payload a StateBag holds.
class StateData
{
public:
    StateData() : ArraySize(0), DataValue(0) {}

    union
    {
        void* pInterface;
        unsigned long long ArraySize;
    };
    union
    {
        void* pData;
        unsigned long long DataValue;
    };
};

class StateBag : public StateData
{
public:
    StateBag() : StateData() {}
};

namespace ContextImpl {

// A by-value wrapper that marks its argument as cloned rather than shared.
template <class T>
struct NonlocalCloneArg
{
    NonlocalCloneArg(const T& c) : pC(&c) {}
    NonlocalCloneArg(const NonlocalCloneArg& o) : pC(o.pC) {}
    template <class U>
    operator NonlocalCloneArg<U>() const { return NonlocalCloneArg<U>(*pC); }

    const T* operator->() const { return pC; }

    const T* pC;
};

// What the renderer keeps for one context entry: the class vtable, the entry type
// and the entry flags. The vtable slot is volatile so that a clone ctor keeps both
// of its vtable stores.
class EntryData
{
public:
    EntryData() : pVftable(0), Type(0), Flags(0) {}
    EntryData(const NonlocalCloneArg<EntryData>& src)
        : pVftable((void*)&DAT_142eafc40), Type(src->Type), Flags(src->Flags & 0xffcf)
    {
        pVftable = (void*)&DAT_142eafdc0;
    }

    volatile void* pVftable;    // 0x00
    unsigned short Type;        // 0x08
    unsigned short Flags;       // 0x0a
};

}  // namespace ContextImpl

using ContextImpl::NonlocalCloneArg;

// The per-node render data the render tree stores beside each node.
class TreeNode
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        NodeData(const NonlocalCloneArg<NodeData>& src);

        Matrix3x4<float> M34;              // 0x10
        StateBag States;                   // 0x40
        Cxform Cx;                         // 0x50
        Rect<float> AproxLocalBounds;      // 0x70
        Rect<float> AproxParentBounds;     // 0x80
    };
};

// src: PC_PDB_2019 0x1421cc890
TreeNode::NodeData::NodeData(const NonlocalCloneArg<NodeData>& src)
    : EntryData(src), M34(src->M34), States(), Cx(src->Cx),
      AproxLocalBounds(src->AproxLocalBounds), AproxParentBounds(src->AproxParentBounds)
{
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1421cc890

// @f4 0x1421cc9c0
// Scaleform::Render::Scale9GridRect::Scale9GridRect
namespace f4m_1421cc9d0 {
// src: PC_PDB_2019 0x1421cc9d0
struct Core {
    void* volatile vptr;
    volatile int refCount;
    void CoreCtor();
};
struct S : Core {
    uint64_t scale9a;
    uint64_t scale9b;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ec9530[];

inline void Core::CoreCtor()
{
    vptr = DAT_142d274a0;
    refCount = 1;
}

// src: PC_PDB_2019 0x1421cc9d0
S* Render_Scale9GridRect_ctor(S* self)
{
    ((Core*)self)->Core::CoreCtor();
    self->vptr = DAT_142ec9530;
    self->scale9a = 0;
    self->scale9b = 0;
    return self;
}
}   // namespace f4m_1421cc9d0

// @f4 0x1421cc9f0
// Scaleform::Render::TreeCacheContainer::TreeCacheContainer   render_treecachenode.h:442
namespace f4m_1421cca00 {
// Render::TreeCacheContainer vftable
extern const void* const DAT_142ec9570[];


namespace Scaleform
{
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }
        // stand-in: copying gives an empty list (lets the ctors store their vftable first)
        List(const List&) { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeNode;
        class TreeShape;
        class Renderer2DImpl;
        class BundleEntry;

        class BundleEntryRange
        {
        public:
            BundleEntryRange() : pFirst(0), pLast(0), Length(0x80000000) {}

            BundleEntry* pFirst;
            BundleEntry* pLast;
            unsigned long Length;
        };

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            TreeCacheNode(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags);
            virtual ~TreeCacheNode();

            // stand-in fields (the class is 112 bytes)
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
        };

        // The game's TreeCacheContainer vftable (DAT_142ec9570) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) TreeCacheContainer : public TreeCacheNode
        {
        public:
            TreeCacheContainer(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags);

            List<TreeCacheNode, TreeCacheNode> Children;
            BundleEntryRange CachedChildPattern;
        };

        // src: PC_PDB_2019 0x1421cca00
        TreeCacheContainer::TreeCacheContainer(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags)
            : TreeCacheNode(pnode, prenderer2D, flags),
              Children((*reinterpret_cast<const void* const**>(this) = DAT_142ec9570, List<TreeCacheNode, TreeCacheNode>()))
        {
        }
    }
}
}   // namespace f4m_1421cca00

// @f4 0x1421cca50
// Scaleform::Render::TreeNodeArray::TreeNodeArray   render_treenode.cpp:602
namespace f4m_1421cca60 {
struct RefBlock_1421cca60
{
    long refCount;   
};

struct Handle_1421cca60
{
    uintptr_t ptr;   
    uint64_t unk08;  
};

Handle_1421cca60* Render_TreeNodeArray_ctor(Handle_1421cca60* dest, const Handle_1421cca60* src)
{
    dest->ptr = src->ptr;
    dest->unk08 = src->unk08;

    if (*(uint8_t*)&src->ptr & 1)
    {
        uintptr_t raw = src->ptr;
        RefBlock_1421cca60* block = (RefBlock_1421cca60*)(raw & ~(uintptr_t)1);
        _InterlockedExchangeAdd(&block->refCount, 1);
        dest->unk08 = 0;
    }

    return dest;
}
}   // namespace f4m_1421cca60

// @f4 0x1421cca80
// Scaleform::Render::Matrix3x4Ref<float>::~Matrix3x4Ref<float>
namespace f4m_1421cca90 {
void Scaleform_RefCountImplCore_dtor();

void Render_Matrix3x4Ref_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421cca90

// @f4 0x1421cca90
// Scaleform::Render::Matrix4x4Ref<float>::~Matrix4x4Ref<float>
namespace f4m_1421ccaa0 {
void Scaleform_RefCountImplCore_dtor();

void Render_Matrix4x4Ref_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccaa0

// @f4 0x1421ccaa0
// Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::~Ptr<Scaleform::Render::UserDataState::Data>   sf_refcount.h:422
namespace f4m_1421ccab0 {
struct Object_1421ccab0 {
    void* pTarget;
};

void Scaleform_RefCountImpl_Release(void* target);

void Scaleform_Ptr_dtor(Object_1421ccab0* object)
{
    void* target = object->pTarget;
    if (target != 0)
        Scaleform_RefCountImpl_Release(target);
}
}   // namespace f4m_1421ccab0

// @f4 0x1421ccab0
// Scaleform::Ptr<Scaleform::Render::Scale9GridRect>::~Ptr<Scaleform::Render::Scale9GridRect>   sf_refcount.h:422
namespace f4m_1421ccac0 {
struct Object_1421ccac0 {
    void* pTarget;
};

void Scaleform_RefCountImpl_Release(void* target);

void Scaleform_Ptr_dtor_2(Object_1421ccac0* object)
{
    void* target = object->pTarget;
    if (target != 0)
        Scaleform_RefCountImpl_Release(target);
}
}   // namespace f4m_1421ccac0

// @f4 0x1421ccac0
// Scaleform::Ptr<Scaleform::Render::Matrix3x4Ref<float> >::~Ptr<Scaleform::Render::Matrix3x4Ref<float> >   sf_refcount.h:422
namespace f4m_1421ccad0 {
struct Holder_1421ccad0 {
    void* pTarget;
};

void Scaleform_RefCountImpl_Release(void* target);

void Scaleform_Ptr_dtor_3(Holder_1421ccad0* holder)
{
    void* target = holder->pTarget;
    if (target != 0)
        Scaleform_RefCountImpl_Release(target);
}
}   // namespace f4m_1421ccad0

// @f4 0x1421ccad0
// Scaleform::Ptr<Scaleform::Render::Matrix4x4Ref<float> >::~Ptr<Scaleform::Render::Matrix4x4Ref<float> >   sf_refcount.h:422
namespace f4m_1421ccae0 {
struct Holder_1421ccae0 {
    void* pTarget;
};

void Scaleform_RefCountImpl_Release(void* target);

void Scaleform_Ptr_dtor_4(Holder_1421ccae0* holder)
{
    void* target = holder->pTarget;
    if (target != 0)
        Scaleform_RefCountImpl_Release(target);
}
}   // namespace f4m_1421ccae0

// @f4 0x1421ccae0
// Scaleform::Ptr<Scaleform::Render::RectRef<float> >::~Ptr<Scaleform::Render::RectRef<float> >   sf_refcount.h:422
namespace f4m_1421ccaf0 {
struct Holder_1421ccaf0 {
    void* pTarget;
};

void Scaleform_RefCountImpl_Release(void* target);

void Scaleform_Ptr_dtor_5(Holder_1421ccaf0* holder)
{
    void* target = holder->pTarget;
    if (target != 0)
        Scaleform_RefCountImpl_Release(target);
}
}   // namespace f4m_1421ccaf0

// @f4 0x1421ccaf0
// Scaleform::Render::RectRef<float>::~RectRef<float>
namespace f4m_1421ccb00 {
void Scaleform_RefCountImplCore_dtor();

void Render_RectRef_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccb00

// @f4 0x1421ccb00
// Scaleform::RefCountBase<Scaleform::Render::UserDataState::Data,2>::~RefCountBase<Scaleform::Render::UserDataState::Data,2>
namespace f4m_1421ccb10 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccb10

// @f4 0x1421ccb10
// Scaleform::RefCountBase<Scaleform::Render::Scale9GridRect,71>::~RefCountBase<Scaleform::Render::Scale9GridRect,71>
namespace f4m_1421ccb20 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor_2(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccb20

// @f4 0x1421ccb20
// Scaleform::RefCountBase<Scaleform::Render::Matrix3x4<float>,2>::~RefCountBase<Scaleform::Render::Matrix3x4<float>,2>
namespace f4m_1421ccb30 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor_3(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccb30

// @f4 0x1421ccb30
// Scaleform::RefCountBase<Scaleform::Render::Matrix4x4<float>,2>::~RefCountBase<Scaleform::Render::Matrix4x4<float>,2>
namespace f4m_1421ccb40 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor_4(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccb40

// @f4 0x1421ccb40
// Scaleform::RefCountBase<Scaleform::Render::Rect<float>,2>::~RefCountBase<Scaleform::Render::Rect<float>,2>
namespace f4m_1421ccb50 {
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_dtor_5(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}
}   // namespace f4m_1421ccb50

// @f4 0x1421ccb50
// Scaleform::Render::UserDataState::Data::~Data
namespace f4m_1421ccb60 {
struct RefCountedBlock_1421ccb60
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1421ccb60
{
    uint8_t unk00[0x10];
    uint64_t block;
};

struct Allocator_1421ccb60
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
    virtual void unk60(void* block);
};

extern Allocator_1421ccb60* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(Owner_1421ccb60* owner);

void UserDataState_Data_dtor(Owner_1421ccb60* owner)
{
    RefCountedBlock_1421ccb60* block = (RefCountedBlock_1421ccb60*)(owner->block & 0xfffffffffffffffcu);
    if (_InterlockedDecrement((long*)&block->unk08) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
    Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_1421ccb60

// @f4 0x1421ccba0
// Scaleform::NewOverrideBase<71>::operator new   sf_memory.h:238
namespace f4m_1421ccbb0 {
struct Object;

struct Object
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x47;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421ccbb0

// @f4 0x1421ccbd0
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,2>::operator new   sf_refcount.h:223
namespace f4m_1421ccbe0 {
struct Object;

struct Object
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 2;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421ccbe0

// @f4 0x1421ccc00
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,71>::operator new   sf_refcount.h:223
namespace f4m_1421ccc10 {
struct Object;

struct Object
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new_2(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x47;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421ccc10

// @f4 0x1421ccd00
// Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator=   sf_refcount.h:462
namespace f4m_1421ccd10 {
// src: PC_PDB_2019 0x1421ccd10
namespace Scaleform
{
	class Unnamed_1421ccd10;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421ccd10>;
}
}   // namespace f4m_1421ccd10

// @f4 0x1421ccd40
// Scaleform::Ptr<Scaleform::Render::UserDataState::Data>::operator=   sf_refcount.h:455
namespace f4m_1421ccd50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421ccd50

// @f4 0x1421ccda0
// Scaleform::Render::TreeNodeArray::operator=   render_treenode.cpp:615
namespace f4m_1421ccdb0 {
struct Manager_1421c5040;
struct Object_1421ccdb0;
struct Object2_1421ccdb0;
struct Object3_1421ccdb0;
struct Object4_1421ccdb0;
struct Object5_1421ccdb0;

struct Object_1421ccdb0
{
    void* m0; 
    void* m8; 
};

struct Object2_1421ccdb0
{
    unsigned char m0; 
    uint8_t pad1[0x7];
    void* m8; 
};

struct Object3_1421ccdb0
{
    int m0; 
};

struct Object4_1421ccdb0
{
    int m0; 
};

struct Object5_1421ccdb0
{
    virtual void unk0();
    virtual void unk8();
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
    virtual void unk60(Object4_1421ccdb0*);
};

extern Manager_1421c5040* Scaleform_Memory_pGlobalHeap;

void* Render_TreeNodeArray_op_assign(Object_1421ccdb0* apArg1, Object2_1421ccdb0* apArg2)
{
    void* value6 = apArg1->m0;
    void* value5 = apArg2->m8;
    if ((apArg2->m0 & 1) != 0)
    {
        Object3_1421ccdb0* sub = (Object3_1421ccdb0*)(((unsigned __int64)(*(void**)&apArg2->m0)) & 0xfffffffffffffffe);
        void* value2 = apArg1->m0;
        _InterlockedExchangeAdd((long*)&sub->m0, 1);
        value5 = 0;
        value6 = value2;
    }
    if ((((unsigned __int64)value6) & 1) != 0)
    {
        Object4_1421ccdb0* sub2 = (Object4_1421ccdb0*)(((unsigned __int64)value6) & 0xfffffffffffffffe);
        if (_InterlockedDecrement((long*)&sub2->m0) == 0)
        {
            (*reinterpret_cast<Object5_1421ccdb0**>(&Scaleform_Memory_pGlobalHeap))->unk60(sub2);
        }
    }
    void* value8 = (*(void**)&apArg2->m0);
    apArg1->m8 = value5;
    apArg1->m0 = value8;
    return value8;
}
}   // namespace f4m_1421ccdb0

// @f4 0x1421ccf80
// Scaleform::Render::Matrix3x4Ref<float>::`scalar deleting destructor'
namespace f4m_1421ccf90 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Render_Matrix3x4Ref_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ccf90

// @f4 0x1421ccfc0
// Scaleform::Render::Matrix4x4Ref<float>::`scalar deleting destructor'
namespace f4m_1421ccfd0 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Render_Matrix4x4Ref_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ccfd0

// @f4 0x1421cd000
// Scaleform::Render::RectRef<float>::`scalar deleting destructor'
namespace f4m_1421cd010 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Render_RectRef_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd010

// @f4 0x1421cd040
// Scaleform::RefCountBase<Scaleform::Render::UserDataState::Data,2>::`scalar deleting destructor'
namespace f4m_1421cd050 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd050

// @f4 0x1421cd080
// Scaleform::RefCountBase<Scaleform::Render::Scale9GridRect,71>::`scalar deleting destructor'
namespace f4m_1421cd090 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd090

// @f4 0x1421cd0c0
// Scaleform::RefCountBase<Scaleform::Render::Matrix3x4<float>,2>::`scalar deleting destructor'
namespace f4m_1421cd0d0 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd0d0

// @f4 0x1421cd100
// Scaleform::RefCountBase<Scaleform::Render::Matrix4x4<float>,2>::`scalar deleting destructor'
namespace f4m_1421cd110 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd110

// @f4 0x1421cd140
// Scaleform::RefCountBase<Scaleform::Render::Rect<float>,2>::`scalar deleting destructor'
namespace f4m_1421cd150 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd150

// @f4 0x1421cd180
// Scaleform::Render::UserDataState::Data::`scalar deleting destructor'
namespace f4m_1421cd190 {
struct Manager_1421c5040;
struct Object_1421169e0;
struct Owner_1421169e0;

struct RefObj_1421cd190
{
    uint64_t unk00;
    long refCount;           
};

struct AllocManager_1421cd190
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
    virtual void Release(void* object); 
};

struct SmartPtr_1421cd190
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t object;         
};

extern Manager_1421c5040* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Owner_1421169e0*);

SmartPtr_1421cd190* UserDataState_Data_scalar_deleting_destructor(SmartPtr_1421cd190* ptr, uint32_t flags)
{
    RefObj_1421cd190* object = (RefObj_1421cd190*)(ptr->object & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        AllocManager_1421cd190* manager = (*reinterpret_cast<AllocManager_1421cd190**>(reinterpret_cast<Object_1421169e0**>(&Scaleform_Memory_pGlobalHeap)));
        manager->Release(object);
    }

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Owner_1421169e0*>(ptr));

    if (flags & 1)
    {
        AllocManager_1421cd190* manager = (*reinterpret_cast<AllocManager_1421cd190**>(reinterpret_cast<Object_1421169e0**>(&Scaleform_Memory_pGlobalHeap)));
        manager->Release(ptr);
    }

    return ptr;
}
}   // namespace f4m_1421cd190

// @f4 0x1421cd1e0
// Scaleform::Render::Scale9GridRect::`scalar deleting destructor'
namespace f4m_1421cd1f0 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Render_Scale9GridRect_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd1f0

// @f4 0x1421cd220
// Scaleform::Render::TreeCacheContainer::`scalar deleting destructor'
namespace f4m_1421cd230 {
struct Object;

struct Object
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

extern Object* Scaleform_Memory_pGlobalHeap;
void Render_TreeCacheContainer_dtor(void*, int);

void* Render_TreeCacheContainer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_TreeCacheContainer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd230

// @f4 0x1421cd440
// Scaleform::Render::TreeNode::ClearProjectionMatrix3D   render_treenode.cpp:367
namespace f4m_1421cd450 {
extern uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
extern void Render_StateBag_RemoveState(uint64_t, uint64_t);

void Render_TreeNode_ClearProjectionMatrix3D(uint64_t argument1)
{
  int64_t value1;

  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1), (uint64_t)(0x100000));
  Render_StateBag_RemoveState((uint64_t)(value1 + 0x40), (uint64_t)(6));
  *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) & 0xefff;
  return;
}
}   // namespace f4m_1421cd450

// @f4 0x1421cd470
// Scaleform::Render::TreeNode::ClearViewMatrix3D   render_treenode.cpp:350
namespace f4m_1421cd480 {
extern uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
extern void Render_StateBag_RemoveState(uint64_t, uint64_t);

void Render_TreeNode_ClearViewMatrix3D(uint64_t argument1)
{
  int64_t value1;

  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1), (uint64_t)(0x80000));
  Render_StateBag_RemoveState((uint64_t)(value1 + 0x40), (uint64_t)(5));
  *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) & 0xf7ff;
  return;
}
}   // namespace f4m_1421cd480

// @f4 0x1421cd4a0
// Scaleform::Render::TreeNode::Clone   render_treenode.cpp:211
namespace f4m_1421cd4b0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int64_t Render_TreeNode_Clone(uint64_t argument1,uint64_t argument2)
{
  int64_t *value1;
  int64_t value2;

  value1 = *(int64_t **)
            (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
            ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
            8);
  value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x40)))((uint64_t)(value1), (uint64_t)(argument2));
  if (value2 != 0) {
    ((Callback3V)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(argument2));
  }
  return value2;
}
}   // namespace f4m_1421cd4b0

// @f4 0x1421cd520
// Scaleform::Render::TreeContainer::NodeData::CloneCreate   render_treenode.cpp:1087
namespace f4m_1421cd530 {
struct Heap_1421cd530 {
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
    virtual void* unk50(uint64_t size, void* info);
};

struct Context_1421cd530 {
    Heap_1421cd530* pHeap;
};

struct TreeNode_1421cd530;

struct NodeData_1421cd530;

struct CloneArg_1421cd530 {
    const NodeData_1421cd530* pSource;

    explicit CloneArg_1421cd530(const NodeData_1421cd530& source) : pSource(&source) {}
    CloneArg_1421cd530(const CloneArg_1421cd530& other) : pSource(other.pSource) {}
};

void TreeNode_NodeData_ctor(NodeData_1421cd530* self, CloneArg_1421cd530 arg);
TreeNode_1421cd530* ContextImpl_Context_createEntryHelper(Context_1421cd530* context, NodeData_1421cd530* data);
extern const void* const DAT_142eb44e0[];

struct NodeData_1421cd530 {
    const void* vtable;
    char pad[0x88];
    void* ChildrenData;
    void* ChildrenSize;

};

// src: PC_PDB_2019 0x1421cd530
TreeNode_1421cd530* TreeContainer_NodeData_CloneCreate(const NodeData_1421cd530* self, Context_1421cd530* context)
{
    CloneArg_1421cd530 arg(*self);
    NodeData_1421cd530* data = static_cast<NodeData_1421cd530*>(context->pHeap->unk50(sizeof(NodeData_1421cd530), 0));
    if (data) {
        TreeNode_NodeData_ctor(data, arg);
        data->vtable = DAT_142eb44e0;
        data->ChildrenSize = 0;
        data->ChildrenData = 0;
    }
    return ContextImpl_Context_createEntryHelper(context, data);
}
}   // namespace f4m_1421cd530

// @f4 0x1421cd5a0
// Scaleform::Render::TreeNode::NodeData::CloneCreate   render_treenode.cpp:166
namespace f4m_1421cd5b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int TreeNode_NodeData_CloneCreate();
};

int BGSActionData::TreeNode_NodeData_CloneCreate() {
    return 0;
}
}   // namespace f4m_1421cd5b0

// @f4 0x1421cd5b0
// Scaleform::Render::TreeContainer::NodeData::CloneInit   render_treenode.cpp:1092
namespace f4m_1421cd5c0 {
namespace Scaleform {
namespace Render {

typedef unsigned long long UPInt;

namespace ContextImpl {

class Context {};

class Entry;

struct EntryData {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual Entry* CloneCreate(Context* context) const;       // +0x40 (index 8)
    virtual bool CloneInit(Entry* node, Context* context) const; // +0x48 (index 9)
};

struct EntryTable {
    unsigned char pad[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    unsigned char pad[0x20];
    EntryTable* pTable;
    unsigned char pad28[0x10];
    // Entries start at +0x38, sizeof(Entry) == 0x38
};

class Entry {
protected:
    void destroyHelper();
public:
    unsigned char pad0[8];
    UPInt RefCount;
    unsigned char pad10[0x28]; // total sizeof(Entry) == 0x38

    const EntryData* GetReadOnlyData() const {
        UPInt addr = reinterpret_cast<UPInt>(this);
        EntryPage* page = reinterpret_cast<EntryPage*>(addr & ~0xfffull);
        UPInt idx = static_cast<unsigned int>((reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page) - 0x38) / 0x38);
        return page->pTable->Entries[idx];
    }

    void Release() {
        if (--RefCount == 0)
            destroyHelper();
    }
};

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;
    };
};

class TreeContainer : public TreeNode {
public:
    bool Add(TreeNode* pchild);

    struct ArrayData {
        UPInt pad0;
        UPInt Size;
        TreeNode* Data[1];
    };

    struct ChildrenArray {
        union {
            TreeNode* Items[2];
            ArrayData* pArray;
            unsigned char FlagByte;
        };

        bool IsIndirect() const { return (FlagByte & 1) != 0; }

        UPInt GetSize() const {
            if (!Items[0])
                return 0;
            if (IsIndirect())
                return reinterpret_cast<ArrayData*>(reinterpret_cast<UPInt>(pArray) & ~1ull)->Size;
            return (Items[1] != 0) ? 2 : 1;
        }

        TreeNode* At(UPInt idx) const {
            TreeNode* const* arr = IsIndirect()
                ? reinterpret_cast<ArrayData*>(reinterpret_cast<UPInt>(pArray) & ~1ull)->Data
                : Items;
            return arr[idx];
        }
    };

    class NodeData : public TreeNode::NodeData {
    public:
        unsigned char pad8[0x88];
        ChildrenArray Children; // +0x90

        virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;
    };
};

bool TreeContainer::NodeData::CloneInit(TreeNode* node, ContextImpl::Context* context) const {
    if (!TreeNode::NodeData::CloneInit(node, context))
        return false;

    UPInt count = Children.GetSize();
    for (UPInt i = 0; i < count; ++i) {
        TreeNode* child = Children.At(i);
        const ContextImpl::EntryData* childData = child->GetReadOnlyData();
        TreeNode* cloned = static_cast<TreeNode*>(childData->CloneCreate(context));
        if (cloned)
            childData->CloneInit(cloned, context);
        static_cast<TreeContainer*>(node)->Add(cloned);
        if (cloned)
            cloned->Release();
    }
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cd5c0

// @f4 0x1421cd6f0
// Scaleform::Render::TreeNode::NodeData::CloneInit   render_treenode.cpp:172
namespace f4m_1421cd700 {
void ContextImpl_Entry_destroyHelper(void*);
void* ContextImpl_Entry_getWritableData(void*, int);
void* Render_StateBag_GetAt(void*, uint64_t);
uint64_t* Render_StateBag_GetState(void*, int);
void Render_StateBag_SetStateVoid(void*, void*, void*);
void Render_TreeNode_SetMaskNode(void*, void*);

struct NodeData
{
    uint8_t pad0[0x40];
    uint64_t m40;
};

struct StateData
{
    void* vtable;
    int Type;
};

typedef void* (__fastcall *CloneFn)(void*, void*);
typedef void (__fastcall *SetFn)(void*, void*, void*);

template<class T> inline T QLoad(const T& v) { return v; }

bool TreeNode_NodeData_CloneInit(NodeData* states, void* node, void* context)
{
    uint8_t* data = (uint8_t*)ContextImpl_Entry_getWritableData(node, 0xff0000);
    uint64_t count;
    if ((*(uint8_t*)&states->m40) & 1)
        count = 1;
    else
        count = states->m40 >> 1;
    bool found = false;
    uint64_t i = 0;
    if (count != 0)
    {
        do
        {
            uint64_t* entry = (uint64_t*)Render_StateBag_GetAt(&states->m40, i);
            StateData* pdata = (StateData*)(entry[0] & 0xfffffffffffffffeULL);
            int type = pdata ? QLoad(pdata->Type) : 0;
            if (type != 4)
            {
                if (type != 9)
                {
                    Render_StateBag_SetStateVoid((void*)(data + 0x40), pdata, (void*)entry[1]);
                }
            }
            else
            {
                found = true;
            }
            i = i + 1;
        } while (i < count);
        if (found)
        {
            uint64_t* st = (uint64_t*)Render_StateBag_GetState(&states->m40, 4);
            uint64_t v = st[1];
            uint64_t base = v & 0xfffffffffffff000ULL;
            int64_t diff = (int64_t)(v - base) - 0x38;
            uint32_t idx32 = (uint32_t)(diff / 0x38);
            uint64_t table = *(uint64_t*)(base + 0x20);
            void* obj = *(void**)(table + (uint64_t)idx32 * 8 + 0x28);
            void* ret = ((CloneFn)(*(void***)obj)[8])(obj, context);
            if (ret != 0)
            {
                ((SetFn)(*(void***)obj)[9])(obj, ret, context);
            }
            Render_TreeNode_SetMaskNode(node, ret);
            if (ret != 0)
            {
                if (--*(int64_t*)((uint8_t*)ret + 8) == 0)
                {
                    ContextImpl_Entry_destroyHelper(ret);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1421cd700

// @f4 0x1421cd850
// Scaleform::Render::TreeNode::NodeData::CopyGeomData   render_treenode.cpp:119
namespace f4m_1421cd860 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp, TreeNode::NodeData::CopyGeomData
// src: PC_PDB_2019 0x1421cd860

namespace Scaleform { namespace Render {

template<class T> class Matrix2x4 {
public:
    T M[2][4];
    Matrix2x4& operator=(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        return *this;
    }
};
template<class T> class Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    Matrix3x4& operator=(const Matrix3x4& m) { memcpy(M, &m.M[0][0], 12 * sizeof(T)); return *this; }
};
template<class T> class Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1; }
};
typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

template<class T> class Rect { public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
};
typedef Rect<float> RectF;

class Cxform { public: float M[2][4]; Cxform& operator=(const Cxform& c) { const unsigned long long* s = (const unsigned long long*)(const void*)c.M; unsigned long long* d = (unsigned long long*)(void*)M; d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; return *this; } };

enum StateType { State_None = 0, State_BlendMode = 1 };
enum BlendMode { Blend_None = 0 };

class StateData { public: class Interface; };
class State {
public:
    void* pInterface;
    void* DataValue;
    BlendMode GetBlendMode() const { return (BlendMode)(size_t)DataValue; }
};

class StateBag {
public:
    void* pData;
    void* pad;
    const State* GetState(StateType type) const;
    void SetStateVoid(StateData::Interface* iface, void* data);
    bool RemoveState(StateType type);
};

extern StateData::Interface Render_BlendState_InterfaceImpl;

class ContextImpl {
public:
    class Entry;
    class EntryData {
    public:
        virtual void v00();
        short Type;
        unsigned short Flags;
        int pad;
        Matrix3F M34;
    };
    class Entry {
    public:
        char pad0[0x20];
        Entry* pParent;
        void* pPrev;
        char pad1[0x38 - 0x30];
    protected:
        void addToPropagateImpl();
        EntryData* getWritableData(unsigned changeBits);
    public:
        void AddToPropagate() { if (!pPrev) addToPropagateImpl(); }
        Entry* GetParent() const { return pParent; }
    };
    struct SnapshotPage { void* l0; void* l1; void* pEntryPage; void* pOlder; void* pNewer; EntryData* pData[1]; };
    struct EntryPage { void* l0; void* l1; unsigned UseCount; void* pSnapshot; SnapshotPage* pSnapshotPage; void* d; void* t; Entry Entries[1]; };
    struct EntryRef {
        EntryPage* pPage;
        unsigned Index;
        EntryRef(const Entry* pentry)
        {
            pPage = (EntryPage*)(((size_t)pentry) & ~(size_t)0xfff);
            Index = unsigned(pentry - &pPage->Entries[0]);
        }
        EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    };
};

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        StateBag States;
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;

        bool IsVisible() const { return (Flags & 1) != 0; }
        bool Is3D() const { return (Flags & 0x200) != 0; }
        const Matrix3F& M3D() const { return M34; }
        const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
        void SetMatrix(const Matrix2F& mat) { *(Matrix2F*)(void*)&M34 = mat; }
        void SetMatrix3D(const Matrix3F& mat) { M34 = mat; Flags |= 0x200; }

        virtual void CopyGeomData(TreeNode* destNode, const TreeNode& srcNode);
    };

    const NodeData* GetReadOnlyData() const
    {
        return (const NodeData*)ContextImpl::EntryRef(this).GetData();
    }
    NodeData* GetWritableData(unsigned changeBits)
    {
        return (NodeData*)getWritableData(changeBits);
    }
    bool IsVisible() const { return GetReadOnlyData()->IsVisible(); }
    void SetVisible(bool visible);
    bool GetProjectionMatrix3D(Matrix4F* m) const;
    void SetProjectionMatrix3D(const Matrix4F& m);
    bool GetViewMatrix3D(Matrix3F* m) const;
    void SetViewMatrix3D(const Matrix3F& m);
    RectF GetScale9Grid() const;
    void SetScale9Grid(const RectF& rect);

    const State* GetState(StateType state) const { return GetReadOnlyData()->States.GetState(state); }
    BlendMode GetBlendMode() const
    {
        const State* state = GetState(State_BlendMode);
        return state ? state->GetBlendMode() : Blend_None;
    }
    void SetBlendMode(BlendMode mode)
    {
        NodeData* pdata = GetWritableData(0x20000);
        if (mode != Blend_None)
            pdata->States.SetStateVoid(&Render_BlendState_InterfaceImpl, (void*)mode);
        else
            pdata->States.RemoveState(State_BlendMode);
        AddToPropagate();
    }
};

void TreeNode::NodeData::CopyGeomData(TreeNode* destNode, const TreeNode& srcNode)
{
    if (destNode == &srcNode)
        return;

    const NodeData& srcData = *srcNode.GetReadOnlyData();

    if (IsVisible() != srcNode.IsVisible())
    {
        destNode->SetVisible(srcNode.IsVisible());
        if (destNode->GetParent())
            destNode->GetParent()->AddToPropagate();
    }
    if (srcData.Is3D())
    {
        SetMatrix3D(srcData.M3D());

        {
            Matrix4F m4;
            if (srcNode.GetProjectionMatrix3D(&m4))
                destNode->SetProjectionMatrix3D(m4);
        }
        {
            Matrix3F m3;
            if (srcNode.GetViewMatrix3D(&m3))
                destNode->SetViewMatrix3D(m3);
        }
    }
    else
        SetMatrix(srcData.M2D());

    Cx = srcData.Cx;

    destNode->SetBlendMode(srcNode.GetBlendMode());

    RectF s9g = srcNode.GetScale9Grid();
    if (!s9g.IsEmpty())
    {
        destNode->SetScale9Grid(s9g);
    }
}

}}
}   // namespace f4m_1421cd860

// @f4 0x1421cdad0
// Scaleform::Render::TreeNode::CopyGeomData   render_treenode.cpp:493
namespace f4m_1421cdae0 {
namespace Scaleform
{
	namespace Render
	{
		class TreeNode;

		namespace ContextImpl
		{
			class Entry;

			class EntryData
			{
			public:
				virtual void Unk00();
				virtual void Unk01();
				virtual void Unk02();
				virtual void Unk03();
				virtual void Unk04();
				virtual void Unk05();
				virtual void Unk06();
				virtual void CopyGeomData(Entry* thisEntry, const TreeNode& src);  // 38
			};

			class Entry
			{
			protected:
				EntryData* getWritableData(unsigned changeBits);
			};
		}

		class TreeNode : public ContextImpl::Entry
		{
		public:
			enum { Change_Matrix = 1, Change_CxForm = 2 };
			void CopyGeomData(const TreeNode& src);
		};

		// src: PC_PDB_2019 0x1421cdae0
		void TreeNode::CopyGeomData(const TreeNode& src)
		{
			getWritableData(Change_Matrix | Change_CxForm)->CopyGeomData(this, src);
		}
	}
}
}   // namespace f4m_1421cdae0

// @f4 0x1421cdb10
// Scaleform::Render::TreeNode::DisableBatching   render_treenode.cpp:556
namespace f4m_1421cdb20 {
struct Allocator_t;
struct Obj_t;

struct Table_t { uint8_t pad[0x28]; void* entries[1]; };
struct Page_t  { uint8_t pad[0x20]; Table_t* table; };

struct Obj_t {
    void* vptr;
    volatile unsigned int refCount;
    uint8_t pad0c[4];
    void* pData;
    uint32_t f18;
    uint8_t f1c;
    uint8_t pad1d[3];
    uint32_t flags;
};
struct Result_t { void* unk; Obj_t* value; };

struct Allocator_t {
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
    virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
    virtual void v8()=0; virtual void v9()=0; virtual void v10()=0; virtual void v11()=0;
    virtual void v12()=0; virtual void v13()=0;
    virtual Obj_t* create(void*, uint32_t, int*) = 0;
};

struct Spill {
    void* volatile base;
    volatile uint32_t index;
};

extern "C" {
extern Allocator_t* Scaleform_Memory_pGlobalHeap;
extern uint8_t Render_UserDataState_InterfaceImpl;
extern void* DAT_142ec9560;
extern void* DAT_142d274a0;
void* ContextImpl_Entry_getWritableData(void*, int);
void* Render_StateBag_GetState(void*, int);
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_StringLH_ctor(void*);
void Render_StateBag_SetStateVoid(void*, void*, Obj_t*);
void Scaleform_RefCountImpl_Release(Obj_t*);
}

void Render_TreeNode_DisableBatching(void* source, uint8_t flag)
{
    void* context = ContextImpl_Entry_getWritableData(source, 0x400000);
    uintptr_t src = (uintptr_t)source;
    uintptr_t base = src & ~((uintptr_t)0xfff);
    int64_t delta = (int64_t)(src - base) - 0x38;
    uint32_t index = (uint32_t)(delta / 0x38);

    Spill spill;
    spill.base = (void*)base;
    spill.index = index;

    Page_t* page = (Page_t*)base;
    void* slot = page->table->entries[index];
    void* key = (uint8_t*)slot + 0x40;

    Result_t* result = (Result_t*)Render_StateBag_GetState(key, 7);
    Obj_t* object;
    if (result != 0) {
        object = result->value;
        if (object != 0) Scaleform_RefCountImpl_AddRef(object);
    } else {
        Allocator_t* alloc = Scaleform_Memory_pGlobalHeap;
        int state = 2;
        object = alloc->create(source, 0x28, &state);
        if (object != 0) {
            object->vptr = &DAT_142d274a0;
            object->refCount = 1;
            object->vptr = &DAT_142ec9560;
            Scaleform_StringLH_ctor(&object->pData);
            object->f18 = 0;
            object->f1c = 0;
            object->flags = 0;
        } else object = 0;
    }
    object->flags |= 4;
    object->f1c = flag;
    Render_StateBag_SetStateVoid((uint8_t*)context + 0x40, &Render_UserDataState_InterfaceImpl, object);
    Scaleform_RefCountImpl_Release(object);
}
}   // namespace f4m_1421cdb20

// @f4 0x1421cdc50
// Scaleform::Render::TreeNode::GetBlendMode   render_treenode.h:256
namespace f4m_1421cdc60 {
struct HeapPageLookup_1421cdc60;

struct HeapRegion_1421cdc60 {
    uint8_t unk00[0x20];
    HeapPageLookup_1421cdc60* lookup;  
};

struct HeapPageLookup_1421cdc60 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1421cdc60 {
    uint8_t unk00[0x40];
    uint8_t handle;                    
};

struct HandleResult_1421cdc60 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;                    
};

HandleResult_1421cdc60* Render_StateBag_GetState(void* handle, int flag);

uint32_t Render_TreeNode_GetBlendMode(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421cdc60* region = (HeapRegion_1421cdc60*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421cdc60* owner = (HeapSlotOwner_1421cdc60*)region->lookup->slots[(uint32_t)index];
    HandleResult_1421cdc60* result = Render_StateBag_GetState(&owner->handle, 1);
    if (result != 0)
        return result->value;
    return 0;
}
}   // namespace f4m_1421cdc60

// @f4 0x1421cdd40
// Scaleform::Render::TreeNode::GetProjectionMatrix3D   render_treenode.h:196
namespace f4m_1421cdd50 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4
{
public:
    T M[4][4];
};

enum StateType
{
    State_ProjectionMatrix3D = 6
};

class RefCountedData
{
public:
    virtual ~RefCountedData();
    int m_refCount;
};

class Matrix3DData : public RefCountedData
{
public:
    Matrix4x4<float> m_matrix;

    Matrix4x4<float> GetMatrix() const { return m_matrix; }
};

class State
{
public:
    const void* m_interface;
    const Matrix3DData* m_data;
};

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

class NodeData
{
public:
    void* m_header[8];
    StateBag m_states;
};

class EntryContext
{
public:
    void* m_header[5];
    NodeData* m_nodeData[1];
};

class TreeNode
{
public:
    bool GetProjectionMatrix3D(Matrix4x4<float>* mat) const;

    void* m_fields[7];
};

class EntryPage
{
public:
    void* m_header[4];
    const EntryContext* m_context;
    void* m_reserved[2];
    TreeNode m_entries[1];
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421cdd50
bool Scaleform::Render::TreeNode::GetProjectionMatrix3D(Matrix4x4<float>* mat) const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xFFF));
    unsigned index = static_cast<unsigned>(this - page->m_entries);
    const State* state = page->m_context->m_nodeData[index]->m_states.GetState(State_ProjectionMatrix3D);
    if (!state)
        return false;
    *mat = state->m_data->GetMatrix();
    return true;
}
}   // namespace f4m_1421cdd50

// @f4 0x1421cdf20
// Scaleform::Render::TreeNode::GetRendererFloat   render_treenode.cpp:545
namespace f4m_1421cdf30 {
namespace Scaleform { namespace Render
{
    typedef size_t UPInt;

    enum StateType
    {
        State_Renderer = 7
    };

    class RendererData
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        float    FloatValue;
    };

    class State
    {
    public:
        void*         pInterface;
        RendererData* pData;
    };

    class StateBag
    {
    public:
        const State* GetState(StateType state) const;
    };

    namespace ContextImpl
    {
        class Entry;
        struct EntryPage;

        class EntryData
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            StateBag States;
        };

        struct SnapshotPage
        {
            uint64_t   unk00;
            uint64_t   unk08;
            uint64_t   unk10;
            uint64_t   unk18;
            uint64_t   unk20;
            EntryData* pData[1];
        };

        class Entry
        {
        public:
            enum { Page_Size = 4096 };

            EntryPage* getEntryPage() const
            {
                return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~UPInt(Page_Size - 1));
            }

            const EntryData* GetDisplayData() const;

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
        };

        struct EntryPage
        {
            uint64_t      unk00;
            uint64_t      unk08;
            uint64_t      unk10;
            uint64_t      unk18;
            SnapshotPage* pSnapshotPage;
            uint64_t      unk28;
            uint64_t      unk30;
            Entry         Entries[1];
        };

        inline const EntryData* Entry::GetDisplayData() const
        {
            EntryPage* page = getEntryPage();
            unsigned index = static_cast<unsigned>(this - page->Entries);
            return page->pSnapshotPage->pData[index];
        }
    }

    class TreeNode : public ContextImpl::Entry
    {
    public:
        float GetRendererFloat() const;
    };

    // src: PC_PDB_2019 0x1421cdf30
    float TreeNode::GetRendererFloat() const
    {
        const State* state = GetDisplayData()->States.GetState(State_Renderer);
        if (state)
            return state->pData->FloatValue;
        return 0.0f;
    }
} }
}   // namespace f4m_1421cdf30

// @f4 0x1421cdf90
// Scaleform::Render::TreeNode::GetRendererString   render_treenode.cpp:516
namespace f4m_1421cdfa0 {
namespace Scaleform {
namespace Render {

enum StateType {
    State_None = 0,
    State_UserData = 7
};

class State {
public:
    uintptr_t pInterface;
    void* pData;
};

class StateBag {
public:
    const State* GetState(StateType type) const;
};

namespace ContextImpl {

struct EntryData {
    uint8_t pad00[0x40];
    StateBag States;
};

struct SnapshotPage {
    uint8_t pad00[0x28];
    EntryData* pData[1];
};

class Entry;

struct EntryPageBase {
    uint8_t pad00[0x20];
    SnapshotPage* pDisplayPage;
    uint8_t pad28[0x10];
};

class Entry {
public:
    uint8_t data[0x38];

    const EntryData* GetReadOnlyData() const {
        uintptr_t pageAddr = reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF);
        const EntryPageBase* page = reinterpret_cast<const EntryPageBase*>(pageAddr);
        const Entry* entries = reinterpret_cast<const Entry*>(pageAddr + sizeof(EntryPageBase));
        uint32_t idx = static_cast<uint32_t>(this - entries);
        return page->pDisplayPage->pData[idx];
    }
};

} // namespace ContextImpl

struct UserDataStateData {
    uint8_t pad00[0x10];
    uintptr_t RendererString;
};

class TreeNode : public ContextImpl::Entry {
public:
    const char* GetRendererString() const;
};

// src: PC_PDB_2019 0x1421cdfa0
const char* TreeNode::GetRendererString() const {
    const State* state = GetReadOnlyData()->States.GetState(State_UserData);
    if (state) {
        const UserDataStateData* data = static_cast<const UserDataStateData*>(state->pData);
        uintptr_t strNode = data->RendererString & ~static_cast<uintptr_t>(3);
        return reinterpret_cast<const char*>(strNode + 0x0C);
    }
    return 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cdfa0

// @f4 0x1421ce0f0
// Scaleform::Render::TreeNode::GetState   render_treenode.cpp:317
namespace f4m_1421ce100 {
extern void Render_StateBag_GetState(uint64_t, uint64_t);

void Render_TreeNode_GetState(uint64_t argument1,uint32_t argument2)
{
  Render_StateBag_GetState((uint64_t)(*(int64_t *)
                 (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
                 ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 &
                 0xffffffffU) * 8) + 0x40), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1421ce100

// @f4 0x1421ce140
// Scaleform::Render::StateData::Interface::GetType   render_statebag.h:79
namespace f4m_1421ce150 {
namespace Scaleform {
namespace Render {

enum StateType {
    StateType_Unknown = 0,
    StateType_Blend,
    StateType_Filter,
    StateType_Transform
};

namespace StateData {

class Interface {
public:
    virtual void GetTypeSlot() = 0;  // vtable entry keeps Type at offset 8
    StateType Type;                  // offset 8

    StateType GetType() const;
};

} // namespace StateData
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ce150
Scaleform::Render::StateType Scaleform::Render::StateData::Interface::GetType() const
{
    return Type;
}
}   // namespace f4m_1421ce150

// @f4 0x1421ce150
// Scaleform::Render::State::GetType   render_statebag.h:196
namespace f4m_1421ce160 {
struct TaggedPtr_1421ce160
{
    uint64_t unk00;
    uint32_t unk08;
};

uint32_t Render_State_GetType(const uint64_t* holder)
{
    uint64_t tagged = *holder;
    TaggedPtr_1421ce160* ptr = (TaggedPtr_1421ce160*)(tagged & ~(uint64_t)1);
    if (ptr != 0)
        return ptr->unk08;
    return 0;
}
}   // namespace f4m_1421ce160

// @f4 0x1421ce160
// Scaleform::Render::BlendState::GetType_Static   render_states.h:80
namespace f4m_1421ce170 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Render_BlendState_GetType_Static()
{
    return 1;
}
}   // namespace f4m_1421ce170

// @f4 0x1421ce170
// Scaleform::Render::FilterState::GetType_Static   render_states.h:240
namespace f4m_1421ce180 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Render_FilterState_GetType_Static()
{
    return 3;
}
}   // namespace f4m_1421ce180

// @f4 0x1421ce180
// Scaleform::Render::MaskNodeState::GetType_Static   render_states.h:127
namespace f4m_1421ce190 {
// Fixed result: always reports four.
int Render_MaskNodeState_GetType_Static()
{
    return 4;
}
}   // namespace f4m_1421ce190

// @f4 0x1421ce190
// Scaleform::Render::OrigNodeBoundsState::GetType_Static   render_states.h:258
namespace f4m_1421ce1a0 {
// Returns the immutable state-type discriminator for the scale-9 state.
// src: PC_PDB_2019 0x1421ce1a0
int Render_OrigNodeBoundsState_GetType_Static()
{
    return 10;
}
}   // namespace f4m_1421ce1a0

// @f4 0x1421ce1a0
// Scaleform::Render::ProjectionMatrix3DState::GetType_Static   render_states.h:159
namespace f4m_1421ce1b0 {
// Returns the static StateType for ProjectionMatrix3DState.
int Render_ProjectionMatrix3DState_GetType_Static()
{
    return 6;
}
}   // namespace f4m_1421ce1b0

// @f4 0x1421ce1b0
// Scaleform::Render::Scale9State::GetType_Static   render_states.h:99
namespace f4m_1421ce1c0 {
namespace Scaleform { namespace Render {
enum StateType { ViewMatrix3D = 2 };
class ViewMatrix3DState { public: static StateType GetType_Static(); };
// src: PC_PDB_2019 0x1421ce1c0
StateType ViewMatrix3DState::GetType_Static() { return ViewMatrix3D; }
} }
}   // namespace f4m_1421ce1c0

// @f4 0x1421ce1c0
// Scaleform::Render::UserDataState::GetType_Static   render_states.h:189
namespace f4m_1421ce1d0 {
// src: PC_PDB_2019 0x1421ce1d0
namespace Scaleform {
namespace Render {
enum StateType {
    StateType_None = 0
};
} // namespace Render
} // namespace Scaleform

Scaleform::Render::StateType Render_UserDataState_GetType_Static()
{
    return (Scaleform::Render::StateType)7;
}
}   // namespace f4m_1421ce1d0

// @f4 0x1421ce1d0
// Scaleform::Render::ViewMatrix3DState::GetType_Static   render_states.h:143
namespace f4m_1421ce1e0 {
namespace Scaleform {
namespace Render {

enum StateType {
    StateType_Color = 1,
    StateType_ViewMatrix3D = 5,
};

class ViewMatrix3DState {
public:
    static StateType Render_ViewMatrix3DState_GetType_Static();
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ce1e0
Scaleform::Render::StateType Scaleform::Render::ViewMatrix3DState::Render_ViewMatrix3DState_GetType_Static()
{
    return StateType_ViewMatrix3D;
}
}   // namespace f4m_1421ce1e0

// @f4 0x1421ce1e0
// Scaleform::Render::UserDataState::GetUserData   render_states.h:194
namespace f4m_1421ce1f0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Render_UserDataState_GetUserData();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Render_UserDataState_GetUserData()
{
    return form;
}
}   // namespace f4m_1421ce1f0

// @f4 0x1421ce1f0
// Scaleform::Render::TreeNode::GetViewMatrix3D   render_treenode.h:185
namespace f4m_1421ce200 {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix3x4 {
public:

    T M[3][4];
};

enum StateType {
    State_None,
    State_1,
    State_2,
    State_3,
    State_4,
    State_ViewMatrix3D
};

// A matrix shared by count.
class Matrix3FRef {
public:
    virtual ~Matrix3FRef();

    int RefCount;
    int unk0C;
    Matrix3x4<float> M;
};

class State {
public:
    virtual ~State();
};

// The state holding the view matrix of a 3D subtree.
class ViewMatrix3DState : public State {
public:
    const Matrix3FRef* GetViewMatrix3D() const { return ViewMatrix3D; }

    Matrix3FRef* ViewMatrix3D;
};

class StateBag {
public:
    const State* GetState(StateType type) const;
};

namespace ContextImpl {

class EntryData {
public:
    virtual ~EntryData();
};

struct SnapshotPage {
    char unk00[0x28];
    EntryData* pData[1];
};

struct EntryPage;

// An item managed by a render context; items live in page-aligned blocks.
class Entry {
public:
    inline const EntryData* getReadOnlyData() const;

    char unk00[0x38];
};

struct EntryPage {
    char unk00[0x20];
    SnapshotPage* pSnapshotPage;
    char unk28[0x10];
    Entry Entries[1];
};

inline const EntryData* Entry::getReadOnlyData() const
{
    EntryPage* ppage = reinterpret_cast<EntryPage*>(reinterpret_cast<size_t>(this) & ~static_cast<size_t>(0xFFF));
    return ppage->pSnapshotPage->pData[static_cast<unsigned>(this - ppage->Entries)];
}

}

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        char unk08[0x38];
        StateBag States;
    };

    const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(getReadOnlyData()); }

    template <class S>
    const S* GetState() const
    {
        return static_cast<const S*>(GetReadOnlyData()->States.GetState(State_ViewMatrix3D));
    }

    bool GetViewMatrix3D(Matrix3x4<float>* mat) const;
};

// src: PC_PDB_2019 0x1421ce200
bool TreeNode::GetViewMatrix3D(Matrix3x4<float>* mat) const
{
    const ViewMatrix3DState* state = GetState<ViewMatrix3DState>();
    if (!state) {
        return false;
    }
    *mat = Matrix3x4<float>(state->GetViewMatrix3D()->M);
    return true;
}

}
}
}   // namespace f4m_1421ce200

// @f4 0x1421ce360
// Scaleform::Render::TreeContainer::Insert   render_treenode.cpp:869
namespace f4m_1421ce370 {
struct Context_1421ce370 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct State_1421ce370 {
    uint8_t unk00[0x08];
    uint64_t counter;
    uint8_t unk10[0x10];
    void* owner;
};

void* ContextImpl_Entry_getWritableData(Context_1421ce370* context, int type);
bool Render_TreeNodeArray_Insert(void* target, void* arg, State_1421ce370* state);
void ContextImpl_Entry_addToPropagateImpl(Context_1421ce370* context);

bool Render_TreeContainer_Insert(Context_1421ce370* context, void* arg, State_1421ce370* state)
{
    void* object = ContextImpl_Entry_getWritableData(context, 0x100);
    bool result = Render_TreeNodeArray_Insert((uint8_t*)object + 0x90, arg, state);
    if (result)
    {
        ++state->counter;
        state->owner = context;
        if (context->unk28 == 0)
            ContextImpl_Entry_addToPropagateImpl(context);
    }
    return result;
}
}   // namespace f4m_1421ce370

// @f4 0x1421ce3d0
// Scaleform::Render::TreeNodeArray::Insert   render_treenode.cpp:661
namespace f4m_1421ce3e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp, TreeNodeArray::Insert
// src: PC_PDB_2019 0x1421ce3e0

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
    virtual void* v0d();
    virtual void* AllocAutoHeap(void* owner, size_t size, void* info);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {

typedef size_t UPInt;

class TreeNode;

class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple - 1
    };

    struct ArrayData
    {
        int RefCount;
        UPInt        Size;
        TreeNode*    pNodes[FirstNodeSize];

        void Release()
        {
            if ((_InterlockedExchangeAdd((long*)&RefCount, -1) - 1) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    union {
        TreeNode* pNodes[FixedStoreSize];
        UPInt     pData[FixedStoreSize];
    };

    static bool       hasArrayDataBit(UPInt data) { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)     { return (ArrayData*)(data & ~(UPInt)1); }

    bool       hasArrayData() const { return hasArrayDataBit(pData[0]); }
    ArrayData* getArrayData() const { return toArrayData(pData[0]); }
    UPInt      getCapacity() const  { return pData[1]; }

    void setArrayData(ArrayData* data, UPInt capacity = 0)
    {
        pData[0] = ((UPInt)data) | 1;
        pData[1] = capacity;
    }

    UPInt roundUpSize(UPInt size)
    {
        return FirstNodeSize + ((size - FirstNodeSize + RoundMask) & ~((UPInt)RoundMask));
    }
    UPInt calcIncreasedCapacity(UPInt oldSize)
    { return roundUpSize(oldSize + (oldSize >> 1)); }

    ArrayData* allocByCapacity(UPInt capacity, UPInt size)
    {
        UPInt allocSize = sizeof(ArrayData) + sizeof(TreeNode*) * (capacity - FirstNodeSize);
        ArrayData* pdata = (ArrayData*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, allocSize, 0);
        if (pdata)
        {
            pdata->RefCount = 1;
            pdata->Size = size;
        }
        return pdata;
    }

    bool Insert(UPInt index, TreeNode* node);
};

bool TreeNodeArray::Insert(UPInt index, TreeNode* node)
{
    if (!pNodes[0])
    {
        pNodes[0] = node;
        return true;
    }
    if (!hasArrayData())
    {
        if (pNodes[1] == 0)
        {
            if (index == 0)
                pNodes[1] = pNodes[0];
            pNodes[index] = node;
        }
        else
        {
            UPInt      capacity = calcIncreasedCapacity(2);
            ArrayData* data = allocByCapacity(capacity, 3);
            if (!data)
                return false;

            switch (index)
            {
            case 0:
                data->pNodes[1] = pNodes[0];
                *(((TreeNode**)data->pNodes) + 2) = pNodes[1];
                break;
            case 1:
                data->pNodes[0] = pNodes[0];
                *(((TreeNode**)data->pNodes) + 2) = pNodes[1];
                break;
            case 2:
                data->pNodes[0] = pNodes[0];
                data->pNodes[1] = pNodes[1];
            default:
                break;
            }
            data->pNodes[index] = node;
            setArrayData(data, capacity);
        }
        return true;
    }

    ArrayData* data = getArrayData();
    if (((data->Size + 1) <= getCapacity()))
    {
        for (UPInt j = data->Size; j > index; j--)
            data->pNodes[j] = data->pNodes[j - 1];
        data->pNodes[index] = node;
        data->Size++;
    }
    else
    {
        UPInt      newCapacity = calcIncreasedCapacity(data->Size);
        ArrayData* newData = allocByCapacity(newCapacity, data->Size + 1);
        if (!newData)
            return false;

        if (index > 0)
            memcpy(newData->pNodes, data->pNodes, index * sizeof(TreeNode*));
        newData->pNodes[index] = node;
        if (index < data->Size)
            memcpy(newData->pNodes + index + 1, data->pNodes + index,
                   (data->Size - index) * sizeof(TreeNode*));

        data->Release();
        setArrayData(newData, newCapacity);
    }

    return true;
}

}}
}   // namespace f4m_1421ce3e0

// @f4 0x1421ce5f0
// Scaleform::Render::TreeNode::IsBatchingDisabled   render_treenode.cpp:574
namespace f4m_1421ce600 {
struct HandleResult_1421cdc60;

struct HeapPageLookup_1421ce600;

struct HeapRegion_1421ce600 {
    uint8_t unk00[0x20];
    HeapPageLookup_1421ce600* lookup;  
};

struct HeapPageLookup_1421ce600 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct SlotOwner_1421ce600 {
    uint8_t unk00[0x40];
    uint8_t container[1];              
};

struct LookupResult_1421ce600 {
    uint8_t unk00[8];
    struct LookupInner_1421ce600* inner; 
};

struct LookupInner_1421ce600 {
    uint8_t unk00[0x1c];
    uint8_t value;                     
};
HandleResult_1421cdc60* Render_StateBag_GetState(void*,int);

uint8_t Render_TreeNode_IsBatchingDisabled(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421ce600* region = (HeapRegion_1421ce600*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    SlotOwner_1421ce600* owner = (SlotOwner_1421ce600*)region->lookup->slots[(uint32_t)index];
    LookupResult_1421ce600* result = (LookupResult_1421ce600*)Render_StateBag_GetState(owner->container, 7);
    if (result != 0)
        return result->inner->value;
    return 0;
}
}   // namespace f4m_1421ce600

// @f4 0x1421cea20
// Scaleform::Render::TreeContainer::NodeData::ReleaseNodes   render_treenode.cpp:913
namespace f4m_1421cea30 {
namespace Scaleform {
namespace Render {

namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}

class TreeContainer;

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData
    {
    public:
        virtual void ReleaseNodes() const;
        char pad08[0x90 - 0x08];
    };

    char pad10[0x20 - 0x10];
    TreeNode* pParent;                  // 0x20
};

class TreeNodeArray
{
public:
    struct HeapData
    {
        uint64_t pad;
        uint64_t Size;
        TreeNode* Items[1];
    };

    bool IsHeap() const { return (Value & 1) != 0; }
    HeapData* GetHeap() const { return (HeapData*)(Value & ~(uint64_t)1); }

    uint64_t GetSize() const
    {
        if (!Value)
            return 0;
        if (IsHeap())
            return GetHeap()->Size;
        return (uint64_t)(Second != 0) + 1;
    }
    TreeNode* const* GetData() const
    {
        if (IsHeap())
            return GetHeap()->Items;
        return (TreeNode* const*)&Value;
    }

    uint64_t Value;
    TreeNode* Second;
};

class TreeContainer
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        virtual void ReleaseNodes() const;

        TreeNodeArray Children;         // 0x90
    };
};

// src: PC_PDB_2019 0x1421cea30
void TreeContainer::NodeData::ReleaseNodes() const
{
    uint64_t count = Children.GetSize();
    if (count)
    {
        TreeNode* const* data = Children.GetData();
        while (count--)
        {
            (*data)->pParent = 0;
            (*data)->Release();
            ++data;
        }
    }
    TreeNode::NodeData::ReleaseNodes();
}

}
}
}   // namespace f4m_1421cea30

// @f4 0x1421cead0
// Scaleform::Render::TreeNode::NodeData::ReleaseNodes   render_treenode.cpp:29
namespace f4m_1421ceae0 {
struct Context_1421ce370;
struct HandleResult_1421cdc60;
HandleResult_1421cdc60* Render_StateBag_GetState(void*,int);
void* ContextImpl_Entry_getWritableData(Context_1421ce370*,int);
void Render_StateBag_RemoveState(void *object, int value);
void Render_StateBag_ReleaseNodes(void *object);

struct Node_1421ceae0
{
    uint8_t unk00[0x0a];
    uint16_t flags;
    uint8_t unk0c[0x34];
    uint8_t payload[1];
};

void TreeNode_NodeData_ReleaseNodes(Node_1421ceae0 *node)
{
    uint8_t bits = (uint8_t)(node->flags >> 4);
    if (bits & 1)
    {
        Node_1421ceae0 *child = (Node_1421ceae0 *)Render_StateBag_GetState(node->payload, 4);
        if (child)
        {
            void *owner = *(void **)((uint8_t *)child + 8);
            Node_1421ceae0 *result = (Node_1421ceae0 *)ContextImpl_Entry_getWritableData((Context_1421ce370*)owner, 0x80);
            *(uint64_t *)(*(uint8_t **)((uint8_t *)child + 8) + 0x20) = 0;
            result->flags &= 0xffdf;
            Render_StateBag_RemoveState(result->payload, 9);
        }
    }
    Render_StateBag_ReleaseNodes(node->payload);
}
}   // namespace f4m_1421ceae0

// @f4 0x1421ceb50
// Scaleform::Render::TreeContainer::Remove   render_treenode.cpp:887
namespace f4m_1421ceb60 {
// src: PC_PDB_2019 0x1421ceb60 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        class TreeNode;

        // src: PDB 1.10.155 (class, members pData, GetMultipleAt, Remove)
        class TreeNodeArray
        {
        public:
            struct ArrayData
            {
                int RefCount;
                size_t Size;
                TreeNode* pNodes[2];
            };

            union
            {
                TreeNode* pNodes[2];
                size_t pData[2];
            };

            static bool hasArrayDataBit(size_t data) { return (data & 1) != 0; }
            static ArrayData* toArrayData(size_t data) { return (ArrayData*)(data & ~(size_t)1); }

            bool hasArrayData() const { return hasArrayDataBit(pData[0]); }
            ArrayData* getArrayData() const { return toArrayData(pData[0]); }

            TreeNode* const* GetMultipleAt(size_t index) const;
            bool Remove(size_t index, size_t count);
        };

        TreeNode* const* TreeNodeArray::GetMultipleAt(size_t index) const
        {
            TreeNode* const* nodes;

            if (!pNodes[0])
            {
                if (index == 0)
                    return 0;
            }

            if (hasArrayData())
            {
                ArrayData* data = getArrayData();
                nodes = data->pNodes;
            }
            else
            {
                nodes = pNodes;
            }
            return nodes + index;
        }

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class, member DataTail; getWritableData)
            class EntryData
            {
            public:
                unsigned char unknown000[0x90];
            };

            // src: PDB 1.10.155 (class, members RefCount, pParent, PNode; AddToPropagate, SetParent, Release)
            class Entry
            {
            public:
                struct PropagateNode
                {
                    PropagateNode* pPrev;
                    PropagateNode* pNext;

                    bool IsAdded() const { return pPrev != 0; }
                };

                void AddToPropagate() { if (!PNode.IsAdded()) addToPropagateImpl(); }
                Entry* GetParent() const { return pParent; }
                void SetParent(Entry* parent) { pParent = parent; }
                void Release() { if (--RefCount == 0) destroyHelper(); }

            protected:
                void destroyHelper();
                void addToPropagateImpl();
                EntryData* getWritableData(unsigned changeBits);

                void* pPrev;
                size_t RefCount;
                void* pNative;
                void* pRenderer;
                Entry* pParent;
                PropagateNode PNode;
            };
        }

        // src: PDB 1.10.155 (class, base Entry)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (enumeration, the value this function uses)
        enum ChangeBits
        {
            Change_ChildRemove = 0x00000200
        };

        // src: PDB 1.10.155 (class, base TreeNode, nested NodeData with Children, Remove)
        class TreeContainer : public TreeNode
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                TreeNodeArray Children;
            };

            void Remove(size_t index, size_t count);

        private:
            NodeData* GetWritableData(unsigned cb) { return (NodeData*)getWritableData(cb); }
        };

        void TreeContainer::Remove(size_t index, size_t count)
        {
            if (count == 0)
                return;
            NodeData* pdata = GetWritableData(Change_ChildRemove);

            TreeNode* const* pn = pdata->Children.GetMultipleAt(index);
            size_t c = count;
            while (c--)
            {
                (*pn)->SetParent(0);
                (*pn)->Release();
                pn++;
            }
            AddToPropagate();
            pdata->Children.Remove(index, count);
        }
    }
}
}   // namespace f4m_1421ceb60

// @f4 0x1421cec20
// Scaleform::Render::TreeNodeArray::Remove   render_treenode.cpp:751
namespace f4m_1421cec30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421cec30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
        TreeNode*       pNodes[FirstNodeSize];
        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
    UPInt       getCapacity() const   { return pData[1]; }
    void        setArrayData(ArrayData* data, UPInt capacity = 0)
    {
        pData[0] = ((UPInt)data) | 1;
        pData[1] = capacity;
    }
    void       setCapacity(UPInt capacity) { pData[1] = capacity; }
    UPInt       roundUpSize(UPInt size)
    {
        return FirstNodeSize + ((size - FirstNodeSize + RoundMask) & ~((UPInt)RoundMask));
    }
    UPInt       calcRemoveCapacity(UPInt oldCapacity, UPInt newSize)
    {
        if ((oldCapacity/2 < newSize) || (oldCapacity <= (FirstNodeSize + RoundMultiple*2)))
            return oldCapacity;
        return roundUpSize(newSize);
    }
    ArrayData*  allocByCapacity(UPInt capacity, UPInt size);
public:
    bool        Remove(UPInt index, UPInt count = 1);
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
bool TreeNodeArray::Remove(UPInt index, UPInt count)
{
    if (count == 0)
        return true;
    if (!hasArrayData())
    {
        typedef char assertion_failed___FILE___766[2*!!(FixedStoreSize == 2)-1] ;;
        if (pNodes[1] == 0)
        {
            pNodes[0] = 0;
        }
        else
        {
            if (count == 2)
            {
                pNodes[0] = 0;
                pNodes[1] = 0;
            }
            else
            {
                if (index == 0)
                {
                    pNodes[0] = pNodes[1];
                    pNodes[1] = 0;
                }
                else
                {
                    pNodes[1] = 0;
                }
            }
        }
        return true;
    }
    ArrayData* data = getArrayData();
    UPInt      newSize = data->Size - count;
    if (newSize <= 1)
    {
        if (newSize == 1)
        {
            if (index != 0)
                pNodes[0] = data->pNodes[0];
            else
                pNodes[0] = data->pNodes[index+count];
        }
        else
        {
            pNodes[0] = 0;
        }
        pNodes[1] = 0;
        data->Release();
        return true;
    }
    UPInt newCapacity;
    if (getCapacity())
    {
        newCapacity = calcRemoveCapacity(getCapacity(), newSize);
    }
    else
    {
        newCapacity = roundUpSize(newSize);
    }
    if (newCapacity != getCapacity())
    {
        ArrayData* newData = allocByCapacity(newCapacity, newSize);
        if (!newData)
            return false;
        if (index > 0)
            memcpy(newData->pNodes, data->pNodes, index * sizeof(TreeNode*));
        if ((index+count) < data->Size)
            memcpy(newData->pNodes + index, data->pNodes + index + count,
                   (data->Size - index - count) * sizeof(TreeNode*));
        data->Release();
        setArrayData(newData, newCapacity);
    }
    else
    {
        for(UPInt j = index; j < newSize; j++)
            data->pNodes[j] = data->pNodes[j+count];
        data->Size = newSize;
        setCapacity(newCapacity);
    }
    return true;
}
}}
}   // namespace f4m_1421cec30

// @f4 0x1421cee10
// Scaleform::Render::TreeNode::SetBlendMode   render_treenode.cpp:374
namespace f4m_1421cee20 {
namespace Scaleform { namespace Render
{
    typedef size_t UPInt;

    enum StateType
    {
        State_BlendMode = 1
    };

    class State;

    namespace StateData
    {
        class Interface;
    }

    class StateBag
    {
    public:
        void SetStateVoid(StateData::Interface* pi, void* data);
        bool RemoveState(StateType state);
    };

    namespace ContextImpl
    {
        class Entry;
        struct EntryPage;

        class EntryData
        {
        public:
            uint64_t unk00;
            uint16_t unk08;
            uint16_t Flags;
            uint32_t unk0C;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            StateBag States;
        };

        struct SnapshotPage
        {
            uint64_t   unk00;
            uint64_t   unk08;
            uint64_t   unk10;
            uint64_t   unk18;
            uint64_t   unk20;
            EntryData* pData[1];
        };

        class Entry
        {
        public:
            enum { Page_Size = 4096 };

            EntryPage* getEntryPage() const
            {
                return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~UPInt(Page_Size - 1));
            }

            const EntryData* GetDisplayData() const;

            void addToPropagate()
            {
                if (!PNode.pNext)
                    addToPropagateImpl();
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
            void addToPropagateImpl();

        public:
            struct PropagateNode
            {
                Entry* pNext;
                Entry* pPrev;
            };

            Entry*        pPrev;
            Entry*        pNext;
            EntryData*    pNative;
            void*         pRenderer;
            Entry*        pParent;
            PropagateNode PNode;
        };

        struct EntryPage
        {
            uint64_t      unk00;
            uint64_t      unk08;
            uint64_t      unk10;
            uint64_t      unk18;
            SnapshotPage* pSnapshotPage;
            uint64_t      unk28;
            uint64_t      unk30;
            Entry         Entries[1];
        };

        inline const EntryData* Entry::GetDisplayData() const
        {
            EntryPage* page = getEntryPage();
            unsigned index = static_cast<unsigned>(this - page->Entries);
            return page->pSnapshotPage->pData[index];
        }
    }

    enum ChangeBits
    {
        Change_Visible = 0x4,
        Change_State_BlendMode = 0x20000
    };

    enum BlendMode
    {
        Blend_None = 0
    };

    // BlendState's StateData::Interface, not yet named in the shared symbol map.
    extern StateData::Interface Render_BlendState_InterfaceImpl;

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
            enum { NF_Visible = 0x1 };

            bool IsVisible() const { return (Flags & NF_Visible) != 0; }
            void SetVisible(bool visible) { Flags &= ~NF_Visible; Flags |= visible ? NF_Visible : 0; }
        };

        const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(GetDisplayData()); }

        template<class D>
        D* GetWritableData(unsigned changeBits)
        {
            return static_cast<D*>(getWritableData(changeBits));
        }

        void SetVisible(bool visible);
        void SetBlendMode(BlendMode mode);
    };

    // src: PC_PDB_2019 0x1421cee20
    void TreeNode::SetBlendMode(BlendMode mode)
    {
        NodeData* data = GetWritableData<NodeData>(Change_State_BlendMode);
        if (mode != Blend_None)
            data->States.SetStateVoid(&Render_BlendState_InterfaceImpl, reinterpret_cast<void*>(static_cast<UPInt>(mode)));
        else
            data->States.RemoveState(State_BlendMode);
        addToPropagate();
    }
} }
}   // namespace f4m_1421cee20

// @f4 0x1421cee80
// Scaleform::Render::TreeNode::SetEdgeAAMode   render_treenode.cpp:307
namespace f4m_1421cee90 {
extern uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);

void Render_TreeNode_SetEdgeAAMode(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  if ((*(uint16_t *)
        (*(int64_t *)
          (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
          ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8)
        + 10) & 0xc) != argument2) {
    value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument1), (uint64_t)(0x20));
    *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) & 0xfff3;
    *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) | (uint16_t)argument2;
  }
  return;
}
}   // namespace f4m_1421cee90

// @f4 0x1421ceff0
// Scaleform::Render::TreeNode::SetMaskNode   render_treenode.cpp:385
namespace f4m_1421cf000 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x34];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

extern unsigned char Render_MaskNodeState_InterfaceImpl[];
extern unsigned char Render_Internal_MaskOwnerState_InterfaceImpl[];
void ContextImpl_Entry_addToPropagateImpl(void*);
Object2* ContextImpl_Entry_getWritableData(void*, int);
Object3* Render_StateBag_GetState(void*, int);
void* Render_StateBag_RemoveState(void*, int);
void* Render_StateBag_SetStateVoid(void*, void*, void*);

void Render_TreeNode_SetMaskNode(Object5* apArg1, Object* apArg2)
{
    Object2* result = (Object2*)(ContextImpl_Entry_getWritableData(apArg1, 0x40000));
    if (apArg2 != 0)
    {
        Object2* result2 = (Object2*)(ContextImpl_Entry_getWritableData(apArg2, 0x80));
        apArg2->m20 = apArg1;
        result2->ma |= 0x20;
        Render_StateBag_SetStateVoid(&result2->m40, Render_Internal_MaskOwnerState_InterfaceImpl, apArg1);
        result->ma |= 0x10;
        Render_StateBag_SetStateVoid(&result->m40, Render_MaskNodeState_InterfaceImpl, apArg2);
    }
    else
    {
        Object3* result5 = (Object3*)(Render_StateBag_GetState(&result->m40, 4));
        if (result5 != 0)
        {
            Object2* result6 = (Object2*)(ContextImpl_Entry_getWritableData(result5->m8, 0x80));
            result5->m8->m20 = 0;
            result6->ma &= 0xffdf;
            Render_StateBag_RemoveState(&result6->m40, 9);
            Render_StateBag_RemoveState(&result->m40, 4);
            result->ma &= 0xffef;
        }
    }
    if (apArg1->m28 == 0)
    {
        ContextImpl_Entry_addToPropagateImpl(apArg1);
        return;
    }
}
}   // namespace f4m_1421cf000

// @f4 0x1421cf150
// Scaleform::Render::TreeNode::SetMatrix3D   render_treenode.cpp:246
namespace f4m_1421cf160 {
// src: PC_PDB_2019 0x1421cf160 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (base, Set, assignment)
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            void Set(const T* values, int count) { memcpy(this->M, values, count * sizeof(T)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }
        };

        class TreeCacheNode;

        namespace ContextImpl
        {
            struct EntryPage;

            // src: PDB 1.10.155 (slot 0, members)
            class EntryData
            {
            public:
                virtual ~EntryData();

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, nested type, helpers)
            class Entry
            {
            public:
                struct PropagateNode : public ListNode<PropagateNode>
                {
                    bool IsAdded() const { return pPrev != 0; }
                };

                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;

            protected:
                void addToPropagateImpl();
                EntryData* getWritableData(unsigned int changeBits);
                inline const EntryData* GetReadOnlyDataBase() const;

            public:
                void AddToPropagate()
                {
                    if (!PNode.IsAdded())
                    {
                        addToPropagateImpl();
                    }
                }
                Entry* GetParent() const { return pParent; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                struct SnapshotPage* pSnapshotPage;
                struct SnapshotPage* pDisplaySnapshotPage;
                struct SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetReadOnlyDataBase() const
            {
                return EntryRef(this).GetData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, members, Is3D, SetMatrix3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                bool Is3D() const { return (Flags & 0x200) != 0; }   // the node's 3D bit
                void SetMatrix3D(const Matrix3x4<float>& matrix)
                {
                    M34 = matrix;
                    Flags |= 0x200;
                }

                Matrix3x4<float> M34;
                uint8_t unknown040[0x50];
            };

            NodeData* GetWritableData(unsigned int changeBits) { return (NodeData*)Entry::getWritableData(changeBits); }
            const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
            TreeNode* GetParent() const { return static_cast<TreeNode*>(Entry::GetParent()); }
            bool Is3D() const { return GetReadOnlyData()->Is3D(); }

            void SetMatrix3D(const Matrix3x4<float>& m);
        };

        void TreeNode::SetMatrix3D(const Matrix3x4<float>& m)
        {
            // the matrix changes; a node that was 2D also reports the switch to 3D
            unsigned int flags = 0x1;
            if (!GetReadOnlyData()->Is3D())
            {
                flags |= 0x2000;
            }

            NodeData* data = GetWritableData(flags);
            data->SetMatrix3D(m);

            // mark every ancestor up to the first 3D one as having a 3D child
            if ((flags & 0x2000) && GetParent())
            {
                TreeNode* node = GetParent();
                do
                {
                    NodeData* parentData = node->GetWritableData(flags);
                    parentData->Flags |= 0x4000;
                    node->AddToPropagate();
                    node = node->GetParent();
                } while (node && !node->Is3D());
            }

            AddToPropagate();
        }
    }
}
}   // namespace f4m_1421cf160

// @f4 0x1421cf300
// Scaleform::Render::TreeNode::SetMatrix   render_treenode.cpp:235
namespace f4m_1421cf310 {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4& operator=(const Matrix2x4& other)
            {
                for (int row = 0; row < 2; ++row)
                    for (int col = 0; col < 4; ++col)
                        this->M[row][col] = other.M[row][col];
                return *this;
            }
        };

        class ContextImpl
        {
        public:
            class EntryData
            {
            public:
                virtual ~EntryData();

                uint64_t unk08;
            };

            class Entry
            {
            protected:
                EntryData* getWritableData(unsigned int changeBits);
                void addToPropagateImpl();

            public:
                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                uint8_t unk00[0x28];
                Entry* pPropagateNext;  // +0x28
                uint64_t unk30;
            };
        };

        class TreeNode : public ContextImpl::Entry
        {
        public:
            enum { Change_Matrix = 1 };

            class NodeData : public ContextImpl::EntryData
            {
            public:
                Matrix2x4<float> M2D;  // +0x10
            };

            NodeData* GetWritableData(unsigned int changeBits) { return static_cast<NodeData*>(getWritableData(changeBits)); }
            void SetMatrix(const Matrix2x4<float>& m);
        };

        // src: PC_PDB_2019 0x1421cf310
        void TreeNode::SetMatrix(const Matrix2x4<float>& m)
        {
            NodeData* data = GetWritableData(Change_Matrix);
            data->M2D = m;
            AddToPropagate();
        }
    }
}
}   // namespace f4m_1421cf310

// @f4 0x1421cf370
// Scaleform::Render::TreeNode::SetOrigScale9Parent   render_treenode.cpp:430
namespace f4m_1421cf380 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct TreeNode;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x34];
    unsigned char m40; // +0x40
};

struct TreeNode
{
    void SetOrigScale9Parent(void* origParent);
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

extern unsigned char Render_OrigScale9ParentState_InterfaceImpl[];
void* ContextImpl_Entry_addToPropagateImpl(void*);
Object* ContextImpl_Entry_getWritableData(void*, int);
void* Render_StateBag_RemoveState(void*, int);
void* Render_StateBag_SetStateVoid(void*, void*, void*);

// src: PC_PDB_2019 0x1421cf380
void TreeNode::SetOrigScale9Parent(void* origParent)
{
    Object* result = (Object*)(ContextImpl_Entry_getWritableData(this, 0x10000));
    if (origParent != 0)
    {
        Render_StateBag_SetStateVoid(&result->m40, Render_OrigScale9ParentState_InterfaceImpl, origParent);
        result->ma |= 0x2000;
    }
    else
    {
        Render_StateBag_RemoveState(&result->m40, 8);
        result->ma &= 0xdfff;
    }
    if (this->m28 == 0)
    {
        ContextImpl_Entry_addToPropagateImpl(this);
    }
}
}   // namespace f4m_1421cf380

// @f4 0x1421cf400
// Scaleform::Render::TreeNode::SetProjectionMatrix3D   render_treenode.cpp:357
namespace f4m_1421cf410 {
void memset_f(void* dst, int val, size_t count);   // memset
void Scaleform_RefCountImpl_Release(void* object);                       // RefCountVImpl::Release
void* ContextImpl_Entry_getWritableData(void* entry, unsigned changeMask);  // Entry::getWritableData
void Render_StateBag_SetStateVoid(void* pstateBag, const void* pstateType, void* pdata);   // StateBag::SetStateVoid

extern const unsigned char DAT_142d274a0[];   // RefCountImplCore vftable
extern const unsigned char DAT_142ec9550[];   // Matrix4x4Ref<float> vftable
extern unsigned char Render_ProjectionMatrix3DState_InterfaceImpl[];         // ProjectionMatrix3DState::InterfaceImpl

// src: PDB 1.10.155
struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}

    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;             // Scaleform::Memory::pGlobalHeap

class StateBag
{
    unsigned char Opaque[0x10];
};

// src: PDB 1.10.155
class EntryData
{
public:
    void* vftable;                 // +0x00
    unsigned short Type;           // +0x08
    unsigned short Flags;          // +0x0a
    unsigned char pad0c[0x34];     // +0x0c
    StateBag stateBag;             // +0x40
};

namespace Scaleform
{
namespace Render
{

template <class T>
class Matrix4x4
{
public:
    void SetIdentity();

    T M[4][4];
};

template <class T>
void Matrix4x4<T>::SetIdentity()
{
    memset_f(&M[0][0], 0, sizeof(M));
    M[0][0] = 1.0f;
    M[1][1] = 1.0f;
    M[2][2] = 1.0f;
    M[3][3] = 1.0f;
}

class RefCountImplCore
{
public:
    const void* volatile vftable; // +0x00
    volatile int RefCount;        // +0x08
};

template <class T>
class Matrix4x4Ref : public RefCountImplCore
{
public:
    Matrix4x4<T> Mat;             // +0x10
};

class TreeNode
{
public:
    void SetProjectionMatrix3D(const Matrix4x4<float>& mat3D);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421cf410
void Scaleform::Render::TreeNode::SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float>& mat3D)
{
    using namespace Scaleform::Render;

    EntryData* pdata = (EntryData*)ContextImpl_Entry_getWritableData(this, 0x100000);
    AllocInfo allocInfo(2);
    Matrix4x4Ref<float>* pmat = (Matrix4x4Ref<float>*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(
        this, sizeof(Matrix4x4Ref<float>), &allocInfo);
    if (pmat)
    {
        pmat->Mat.SetIdentity();
        pmat->vftable = DAT_142d274a0;
        pmat->RefCount = 1;
        pmat->vftable = DAT_142ec9550;
    }
    else
        pmat = 0;

    pmat->Mat = mat3D;
    Render_StateBag_SetStateVoid(&pdata->stateBag, Render_ProjectionMatrix3DState_InterfaceImpl, pmat);
    pdata->Flags |= 0x1000;
    Scaleform_RefCountImpl_Release(pmat);
}
}   // namespace f4m_1421cf410

// @f4 0x1421cf7b0
// Scaleform::Render::TreeNode::SetScale9Grid   render_treenode.cpp:322
namespace f4m_1421cf7c0 {
namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    __declspec(dllexport) virtual ~RefCountImplCore();
};

} // namespace Scaleform

namespace {

struct Allocator {
    virtual void* slot00() = 0;
    virtual void* slot01() = 0;
    virtual void* slot02() = 0;
    virtual void* slot03() = 0;
    virtual void* slot04() = 0;
    virtual void* slot05() = 0;
    virtual void* slot06() = 0;
    virtual void* slot07() = 0;
    virtual void* slot08() = 0;
    virtual void* slot09() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void* slot12() = 0;
    virtual void* slot13() = 0;
    virtual void* Alloc(void* owner, unsigned size, const int* tag) = 0;
};

struct StateObj {
    Scaleform::RefCountImplCore core;
    float Left;
    float Top;
    float Right;
    float Bottom;
};

struct StateBagStub {};

struct EntryDataStub {
    char pad[0x40];
    StateBagStub bag;
};

struct RectStub {
    float Left;
    float Top;
    float Right;
    float Bottom;
};

struct TreeNodeStub {
    void Render_TreeNode_SetScale9Grid(const RectStub& rect);
};

} // namespace

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern char Render_Scale9State_InterfaceImpl[];
extern char DAT_142ec9530[];

extern void* ContextImpl_Entry_getWritableData(void* self, unsigned id);
extern void Render_StateBag_RemoveState(void* bag, int type);
extern void Render_StateBag_SetStateVoid(void* bag, void* iface, void* state);
extern void Scaleform_RefCountImpl_Release(void* state);

// src: PC_PDB_2019 0x1421cf7c0
void TreeNodeStub::Render_TreeNode_SetScale9Grid(const RectStub& rect)
{
    EntryDataStub* data = (EntryDataStub*)ContextImpl_Entry_getWritableData(this, 0x10000);
    if (rect.Right > rect.Left && rect.Bottom > rect.Top)
    {
        int tag = 0x47;
        void* mem = Scaleform_Memory_pGlobalHeap->Alloc(this, 0x20, &tag);
        if (!mem)
            return;
        StateObj* state = (StateObj*)mem;
        new (&state->core) Scaleform::RefCountImplCore();
        *(void**)state = DAT_142ec9530;
        state->Left = 0.0f;
        state->Top = 0.0f;
        state->Right = 0.0f;
        state->Bottom = 0.0f;
        float bottom = rect.Bottom;
        float right = rect.Right;
        float top = rect.Top;
        state->Left = rect.Left;
        state->Top = top;
        state->Right = right;
        state->Bottom = bottom;
        Render_StateBag_SetStateVoid(&data->bag, Render_Scale9State_InterfaceImpl, state);
        Scaleform_RefCountImpl_Release(state);
    }
    else
    {
        Render_StateBag_RemoveState(&data->bag, 2);
    }
}
}   // namespace f4m_1421cf7c0

// @f4 0x1421cf8d0
// Scaleform::Render::TreeNode::SetViewMatrix3D   render_treenode.cpp:340
namespace f4m_1421cf8e0 {
namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    __declspec(dllexport) virtual ~RefCountImplCore();
};

namespace Render {

template <class T> class Matrix3x4 {
public:
    T M[3][4];
};

class TreeNode {
public:
    void SetViewMatrix3D(const Matrix3x4<float>& mat3D);
};

} // namespace Render
} // namespace Scaleform

namespace {

struct RenderAllocator {
    virtual void* slot00() = 0;
    virtual void* slot01() = 0;
    virtual void* slot02() = 0;
    virtual void* slot03() = 0;
    virtual void* slot04() = 0;
    virtual void* slot05() = 0;
    virtual void* slot06() = 0;
    virtual void* slot07() = 0;
    virtual void* slot08() = 0;
    virtual void* slot09() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void* slot12() = 0;
    virtual void* slot13() = 0;
    virtual void* Alloc(void* owner, unsigned size, const int* tag) = 0;
};

struct VolatileInt { volatile int v; };

struct ViewMatrixState {
    Scaleform::RefCountImplCore core;
    Scaleform::Render::Matrix3x4<float> matrix;
};

struct StateBagStub {};
struct EntryDataStub {
    char pad[0xa];
    unsigned short flags;
    char rest[0x34];
    StateBagStub bag;
};

} // namespace

extern RenderAllocator* Scaleform_Memory_pGlobalHeap;
extern char Render_ViewMatrix3DState_InterfaceImpl[];
extern char DAT_142ec9540[];

extern void* ContextImpl_Entry_getWritableData(void* self, unsigned id);
extern void Render_StateBag_SetStateVoid(void* bag, void* iface, void* state);
extern void Scaleform_RefCountImpl_Release(void* state);

// src: PC_PDB_2019 0x1421cf8e0
void Scaleform::Render::TreeNode::SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float>& mat3D)
{
    EntryDataStub* data = (EntryDataStub*)ContextImpl_Entry_getWritableData(this, 0x80000);
    int tag = 2;
    ViewMatrixState* state = (ViewMatrixState*)Scaleform_Memory_pGlobalHeap->Alloc(this, 0x40, &tag);
    if (state)
    {
        memset(&state->matrix, 0, sizeof(state->matrix));
        for (int i = 0; i < 3; ++i)
            state->matrix.M[i][i] = 1.0f;
        new (&state->core) Scaleform::RefCountImplCore();
        *(void**)state = DAT_142ec9540;
    }
    else
        state = 0;
    const VolatileInt* src = (const VolatileInt*)&mat3D;
    VolatileInt* dst = (VolatileInt*)&state->matrix;
    dst[0].v = src[0].v;
    dst[1].v = src[1].v;
    dst[2].v = src[2].v;
    dst[3].v = src[3].v;
    dst[4].v = src[4].v;
    dst[5].v = src[5].v;
    dst[6].v = src[6].v;
    dst[7].v = src[7].v;
    dst[8].v = src[8].v;
    dst[9].v = src[9].v;
    dst[10].v = src[10].v;
    dst[11].v = src[11].v;
    Render_StateBag_SetStateVoid(&data->bag, Render_ViewMatrix3DState_InterfaceImpl, state);
    data->flags |= 0x800;
    Scaleform_RefCountImpl_Release(state);
}
}   // namespace f4m_1421cf8e0

// @f4 0x1421cf9f0
// Scaleform::Render::TreeRoot::SetViewport   render_treenode.cpp:1114
namespace f4m_1421cfa00 {
// src: PC_PDB_2019 0x1421cfa00

namespace Scaleform {
namespace Render {

class Viewport {
public:
    int32_t BufferWidth;
    int32_t BufferHeight;
    int32_t Left;
    int32_t Top;
    int32_t Width;
    int32_t Height;
    int32_t ScissorLeft;
    int32_t ScissorTop;
    int32_t ScissorWidth;
    int32_t ScissorHeight;
    uint32_t Flags;

    bool operator==(const Viewport& other) const {
        return BufferWidth == other.BufferWidth &&
               BufferHeight == other.BufferHeight &&
               Left == other.Left &&
               Top == other.Top &&
               Width == other.Width &&
               Height == other.Height &&
               ScissorLeft == other.ScissorLeft &&
               ScissorTop == other.ScissorTop &&
               ScissorWidth == other.ScissorWidth &&
               ScissorHeight == other.ScissorHeight &&
               Flags == other.Flags;
    }
};

namespace ContextImpl {

class EntryData {
public:
    uint64_t unk00[20];
    Viewport m_viewport;
};

struct PageData {
    uint64_t unk00[5];
    EntryData* Entries[1];
};

struct Entry;

struct Page {
    uint64_t unk00[4];
    PageData* pData;
    uint64_t unk28[2];
};

struct Entry {
    uint64_t unk00[7];

    const EntryData* getReadOnlyData() const {
        const Page* page = reinterpret_cast<const Page*>(reinterpret_cast<uintptr_t>(this) & ~0xFFFULL);
        const Entry* base = reinterpret_cast<const Entry*>(page + 1);
        size_t idx = static_cast<size_t>(this - base);
        return page->pData->Entries[static_cast<uint32_t>(idx)];
    }

protected:
    EntryData* getWritableData(unsigned int changeBits);
};

} // namespace ContextImpl

struct TreeRoot : public ContextImpl::Entry {
    void SetViewport(const Viewport& vp);
};

void TreeRoot::SetViewport(const Viewport& vp) {
    if (getReadOnlyData()->m_viewport == vp) {
        return;
    }
    ContextImpl::EntryData* data = getWritableData(0x1000);
    data->m_viewport = vp;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cfa00

// @f4 0x1421cfb30
// Scaleform::Render::TreeNode::SetVisible   render_treenode.cpp:292
namespace f4m_1421cfb40 {
namespace Scaleform { namespace Render
{
    typedef size_t UPInt;

    namespace ContextImpl
    {
        class Entry;
        struct EntryPage;

        class EntryData
        {
        public:
            uint64_t unk00;
            uint16_t unk08;
            uint16_t Flags;
        };

        struct SnapshotPage
        {
            uint64_t   unk00;
            uint64_t   unk08;
            uint64_t   unk10;
            uint64_t   unk18;
            uint64_t   unk20;
            EntryData* pData[1];
        };

        class Entry
        {
        public:
            enum { Page_Size = 4096 };

            EntryPage* getEntryPage() const
            {
                return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~UPInt(Page_Size - 1));
            }

            const EntryData* GetDisplayData() const;

            void addToPropagate()
            {
                if (!PNode.pNext)
                    addToPropagateImpl();
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
            void addToPropagateImpl();

        public:
            struct PropagateNode
            {
                Entry* pNext;
                Entry* pPrev;
            };

            Entry*        pPrev;
            Entry*        pNext;
            EntryData*    pNative;
            void*         pRenderer;
            Entry*        pParent;
            PropagateNode PNode;
        };

        struct EntryPage
        {
            uint64_t      unk00;
            uint64_t      unk08;
            uint64_t      unk10;
            uint64_t      unk18;
            SnapshotPage* pSnapshotPage;
            uint64_t      unk28;
            uint64_t      unk30;
            Entry         Entries[1];
        };

        inline const EntryData* Entry::GetDisplayData() const
        {
            EntryPage* page = getEntryPage();
            unsigned index = static_cast<unsigned>(this - page->Entries);
            return page->pSnapshotPage->pData[index];
        }
    }

    enum ChangeBits
    {
        Change_Visible = 0x4
    };

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
            enum { NF_Visible = 0x1 };

            bool IsVisible() const { return (Flags & NF_Visible) != 0; }
            void SetVisible(bool visible) { Flags &= ~NF_Visible; Flags |= visible ? NF_Visible : 0; }
        };

        const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(GetDisplayData()); }

        template<class D>
        D* GetWritableData(unsigned changeBits)
        {
            return static_cast<D*>(getWritableData(changeBits));
        }

        void SetVisible(bool visible);
    };

    // src: PC_PDB_2019 0x1421cfb40
    void TreeNode::SetVisible(bool visible)
    {
        if (GetReadOnlyData()->IsVisible() != visible)
        {
            NodeData* data = GetWritableData<NodeData>(Change_Visible);
            data->SetVisible(visible);
            if (pParent)
                pParent->addToPropagate();
        }
    }
} }
}   // namespace f4m_1421cfb40

// @f4 0x1421cfc00
// Scaleform::Render::TreeNodeArray::allocByCapacity   render_treenode.cpp:590
namespace f4m_1421cfc10 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Render_TreeNodeArray_allocByCapacity(uint64_t argument1,int64_t argument2,uint64_t argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)
           ((Callback4R)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x70)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1), (uint64_t)(argument2 * 8 + 0x10), (uint64_t)(0));
  if (value1 != (uint32_t *)0x0) {
    *value1 = 1;
    *(uint64_t *)(value1 + 2) = argument3;
  }
  return;
}
}   // namespace f4m_1421cfc10

// @f4 0x1421cfc40
// Scaleform::Render::TreeNode::appendAncestorMatrices   render_treenode.cpp:281
namespace f4m_1421cfc50 {
extern void Render_Matrix2x4_Append(uint64_t, uint64_t);

void Render_TreeNode_appendAncestorMatrices(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  for (value1 = *(uint64_t *)(argument1 + 0x20); value1 != 0; value1 = *(uint64_t *)(value1 + 0x20)) {
    Render_Matrix2x4_Append((uint64_t)(argument2), (uint64_t)(*(int64_t *)
                           (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
                           ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 &
                           0xffffffffU) * 8) + 0x10));
  }
  return;
}
}   // namespace f4m_1421cfc50

// @f4 0x1421cfd20
// Scaleform::Render::TreeNode::NodeData::expandByFilterBounds   render_treenode.cpp:41
namespace f4m_1421cfd30 {
extern "C" float ceilf(float);
extern "C" double fabs(double);
namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void Expand(T x, T y) {
    x1 -= x;
    x2 += x;
    y1 -= y;
    y2 += y;
  }
};
enum FilterType { Filter_Blur, Filter_Shadow, Filter_Glow, Filter_Bevel };
class RefCountBase {
public:
  virtual ~RefCountBase();
  long RefCount;
};
class Filter : public RefCountBase {
public:
  FilterType Type;
  bool Frozen;
};
struct BlurFilterParams {
  unsigned Mode, Passes;
  float BlurX, BlurY;
  struct {
    float x, y;
  } Offset;
};
class BlurFilterImpl : public Filter {
public:
  BlurFilterParams Params;
};
class FilterSet;

class FilterSet {
public:
  unsigned Render_FilterSet_GetFilterCount() const;
  const Filter *GetFilter(unsigned __int64) const;
};
class State {};
class FilterState : public State {
public:
  const FilterSet *GetFilters() const;
};
enum StateType { State_Filter = 3 };
class StateBag {
public:
  const State *GetState(StateType) const;
};
namespace ContextImpl {
class EntryData {
public:
  virtual ~EntryData();
  unsigned short Type, Flags;
};
} // namespace ContextImpl
class TreeNode {
public:
  class NodeData : public ContextImpl::EntryData {
  public:
    float M34[3][4];
    StateBag States;
    bool expandByFilterBounds(Rect<float> *, bool) const;
  };
};
void SnapRectToPixels(Rect<float> &, float);

// src: PC_PDB_2019 0x1421cfd30
bool TreeNode::NodeData::expandByFilterBounds(Rect<float> *bounds,
                                              bool boundsEmpty) const {
  if (boundsEmpty)
    return boundsEmpty;
  const FilterState *state =
      static_cast<const FilterState *>(States.GetState(State_Filter));
  if (state) {
    const FilterSet *filters = state->GetFilters();
    if (!filters)
      return false;
    for (unsigned i = 0; i < filters->Render_FilterSet_GetFilterCount(); ++i) {
      const Filter *filter = filters->GetFilter(i);
      if (!filter || unsigned(filter->Type) > Filter_Bevel)
        continue;
      float factor = filter->Type == Filter_Bevel ? 2.0f : 1.0f;
      const BlurFilterParams &p =
          static_cast<const BlurFilterImpl *>(filter)->Params;
      bounds->Expand((p.BlurX * 0.05f * 20.0f + 20.0f) * p.Passes * factor,
                     (p.BlurY * 0.05f * 20.0f + 20.0f) * p.Passes * factor);
      if (filter->Type == Filter_Shadow || filter->Type == Filter_Bevel) {
        float ox = p.Offset.x, oy = p.Offset.y;
        if (ox > 0) {
          bounds->x1 -= 0.0f;
          bounds->x2 += ceilf(float(fabs(ox)) * factor);
        } else {
          bounds->x1 -= ceilf(float(fabs(ox)) * factor);
          bounds->x2 += 0.0f;
        }
        if (oy > 0) {
          bounds->y1 -= 0.0f;
          bounds->y2 += ceilf(float(fabs(oy)) * factor);
        } else {
          bounds->y1 -= ceilf(float(fabs(oy)) * factor);
          bounds->y2 += 0.0f;
        }
      }
      SnapRectToPixels(*bounds, 0.5f);
    }
  }
  return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cfd30

// @f4 0x1421d0000
// Scaleform::Render::TreeNode::NodeData::expandByFilterBounds   render_treenode.cpp:62
namespace f4m_1421d0010 {
namespace Scaleform {
namespace Render {

class PointF {
public:
    float x;
    float y;
};

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;

    void Expand(T dx, T dy)
    {
        x1 -= dx;
        x2 += dx;
        y1 -= dy;
        y2 += dy;
    }
    void HExpand(T l, T r)
    {
        x1 -= l;
        x2 += r;
    }
    void VExpand(T t, T b)
    {
        y1 -= t;
        y2 += b;
    }
};

class Filter {
    char base[0x10];
public:
    unsigned int Type;  // +0x10
};

class BlurFilter {
    char base[0x1c];
public:
    unsigned int Passes; // +0x1c
    float BlurX;         // +0x20
    float BlurY;         // +0x24
    PointF Offset;       // +0x28
};

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline float PixelsToTwips(float x) { return x * 20.0f; }

extern "C" {
void Scaleform_Render_SnapRectToPixels(Rect<float>& rect, float scale);
}

namespace TreeNode {

class NodeData {
public:
    static void expandByFilterBounds(Filter const* filter, Rect<float>* bounds);
};

} // namespace TreeNode

// src: PC_PDB_2019 0x1421d0010
void TreeNode::NodeData::expandByFilterBounds(Filter const* filter, Rect<float>* bounds)
{
    if (!filter)
        return;

    switch (filter->Type)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        {
            const BlurFilter* blurFilter = (const BlurFilter*)filter;
            const BlurFilter& params = *blurFilter;

            float count = (filter->Type == 3) ? 2.0f : 1.0f;
            bounds->Expand(count * (PixelsToTwips(TwipsToPixels(params.BlurX) + 1) * params.Passes),
                           count * (PixelsToTwips(TwipsToPixels(params.BlurY) + 1) * params.Passes));

            if (filter->Type == 1 || filter->Type == 3)
            {
                float offsetX = params.Offset.x;
                float offsetY = params.Offset.y;
                if (offsetX > 0)
                    bounds->HExpand(0, ceilf(count * fabsf(offsetX)));
                else
                    bounds->HExpand(ceilf(count * fabsf(offsetX)), 0);
                if (offsetY > 0)
                    bounds->VExpand(0, ceilf(count * fabsf(offsetY)));
                else
                    bounds->VExpand(ceilf(count * fabsf(offsetY)), 0);
            }
            Scaleform_Render_SnapRectToPixels(*bounds, 0.5f);
            break;
        }
    default:
        break;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d0010

// @f4 0x1421d0220
// Scaleform::Render::TreeNode::removeThisAsMaskOwner   render_treenode.cpp:476
namespace f4m_1421d0230 {
struct AllocContext1421d0230_1421d0230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t allocator;
};

struct TableEntry1421d0230_1421d0230
{
    uint64_t unk00;
    uint64_t table;
};

struct Table1421d0230_1421d0230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t countSlot;
};

uint64_t* Render_StateBag_GetState(uint64_t* context, uint32_t type);
uint16_t* ContextImpl_Entry_getWritableData(uint64_t table, uint32_t size);
void Render_StateBag_RemoveState(uint64_t* flags, uint32_t mode);

bool Render_TreeNode_removeThisAsMaskOwner(AllocContext1421d0230_1421d0230* self)
{
    TableEntry1421d0230_1421d0230* entry = (TableEntry1421d0230_1421d0230*)Render_StateBag_GetState(&self->allocator, 4);
    bool result = false;

    if (entry != 0)
    {
        uint16_t* flags = (uint16_t*)ContextImpl_Entry_getWritableData(entry->table, 0x80);

        ((Table1421d0230_1421d0230*)entry->table)->countSlot = 0;
        flags[5] &= 0xffdf;
        Render_StateBag_RemoveState((uint64_t*)((char*)flags + 0x40), 9);
        result = true;
    }

    return result;
}
}   // namespace f4m_1421d0230

// @f4 0x1421d02b0
// Scaleform::Render::TreeNode::setThisAsMaskOwner   render_treenode.cpp:449
namespace f4m_1421d02c0 {
extern uint8_t Render_Internal_MaskOwnerState_InterfaceImpl[];
extern uint64_t ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
extern void Render_StateBag_SetStateVoid(uint64_t, uint64_t, uint64_t);

uint8_t Render_TreeNode_setThisAsMaskOwner(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  int64_t value1;

  value1 = ContextImpl_Entry_getWritableData((uint64_t)(argument3), (uint64_t)(0x80));
  *(uint64_t *)(argument3 + 0x20) = argument1;
  *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) | 0x20;
  Render_StateBag_SetStateVoid((uint64_t)(value1 + 0x40), (uint64_t)(Render_Internal_MaskOwnerState_InterfaceImpl), (uint64_t)(argument1));
  *(uint16_t *)(argument2 + 10) = *(uint16_t *)(argument2 + 10) | 0x10;
  return 1;
}
}   // namespace f4m_1421d02c0

// @f4 0x1421d0310
// Scaleform::Render::TreeContainer::NodeData::updateCache   render_treenode.cpp:1058
namespace f4m_1421d0320 {
namespace Scaleform {

template <class T>
class ListNode {
public:
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
public:
    ListNode<T> Root;
    List()
    {
        T* node = static_cast<T*>(&Root);
        Root.pPrev = node;
        Root.pNext = node;
    }
};

namespace Render {

class Renderer2DImpl;
class TreeCacheRoot;
class TreeCacheNode;

struct HeapAllocInfo {
    unsigned int Flags;
    unsigned short Extra;
};

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void* AllocAutoHeap(const void* addr, unsigned int size, const HeapAllocInfo* info);
};

class TreeNode {
public:
    class NodeData {
    public:
        uint16_t pad08;
        uint16_t Flags;
        virtual ~NodeData();
    };
    uint64_t pad00[3];
    TreeCacheNode* pRenderData;
    uint64_t pad20[4];
    Renderer2DImpl* pRenderer2D;
};

extern const char DAT_142ec9570[];   // TreeCacheContainer's virtual table

struct TreeCacheVirtualTable {
    const void* pVTable;
};

class TreeCacheNode : public TreeCacheVirtualTable, public ListNode<TreeCacheNode> {
public:
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer2D;
    TreeCacheNode* pParent;
    uint64_t Effects;
    TreeCacheNode* pMask;
    unsigned short Depth;
    unsigned short Flags;
    unsigned int UpdateFlags;
    TreeCacheNode* pNextUpdate;
    uint64_t pad58;
    float SortParentBounds[4];

    TreeCacheNode(TreeNode* node, Renderer2DImpl* renderer, unsigned int flags) throw();
    void UpdateInsertIntoParent(TreeCacheNode* parent, TreeCacheNode* insert, const TreeNode::NodeData* data, unsigned short depth) throw();
};

// Stands in for the point where the compiler stores TreeCacheContainer's virtual table: after the base
// constructor and before the members are constructed.
class TreeCacheContainerVirtuals : public TreeCacheNode {
public:
    __forceinline TreeCacheContainerVirtuals(TreeNode* node, Renderer2DImpl* renderer, unsigned int flags)
        : TreeCacheNode(node, renderer, flags)
    {
        pVTable = DAT_142ec9570;
    }
};

class TreeCacheContainer : public TreeCacheContainerVirtuals {
public:
    List<TreeCacheNode> Children;
    void* pFirstChild;
    void* pLastChild;
    unsigned int Flags2;

    __forceinline TreeCacheContainer(TreeNode* node, Renderer2DImpl* renderer, unsigned int flags)
        : TreeCacheContainerVirtuals(node, renderer, flags), pFirstChild(0), pLastChild(0), Flags2(0x80000000)
    {
    }
    void* operator new(size_t, void* where) throw() { return where; }
    void operator delete(void*, void*) {}
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace TreeContainer {
class NodeData : public TreeNode::NodeData {
public:
    virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeNode* pnode, unsigned short depth) const throw();
};

// src: PC_PDB_2019 0x1421d0320
TreeCacheNode* TreeContainer::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeNode* pnode, unsigned short depth) const throw()
{
    TreeCacheNode* cache = pnode->pRenderData;
    if (!cache)
    {
        unsigned int parentBits;
        if (pparent)
            parentBits = pparent->Flags & 0xc;
        else
            parentBits = 4;
        unsigned int mask;
        if (parentBits == 0xc)
            mask = parentBits;
        else
        {
            mask = Flags & 0xc;
            if (!mask)
                mask = parentBits;
        }
        unsigned int flags = (Flags & 1) | mask;
        if ((uint8_t)(Flags >> 5) & 1)
            flags |= 0x60;
        if ((uint8_t)(Flags >> 9) & 1)
            flags |= 0x200;

        HeapAllocInfo info;
        info.Flags = 0x47;
        void* mem = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pparent, 0xa0, &info);
        if (mem)
            cache = new (mem) TreeCacheContainer(pnode, pparent->pRenderer2D, flags);
        else
            cache = 0;
        pnode->pRenderData = cache;
        if (!cache)
            return 0;
    }
    cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
    return cache;
}

}
}
}
}   // namespace f4m_1421d0320

// @f4 0x1421d0460
// Scaleform::Render::TreeNode::NodeData::updateOriginalBoundState   render_treenode.cpp:102
namespace f4m_1421d0470 {
// src: PC_PDB_2019 0x1421d0470

namespace Scaleform {

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void* AllocAutoHeap(const void* thisPtr, uint64_t size, const AllocInfo* info);
};

extern const void* DAT_142d274a0[];
extern const void* DAT_142ec95e0[];

// Reference-count core; each constructor in the chain installs its own vtable pointer.
class RefCountImplCore {
protected:
    const void* const* pVtable;
    volatile int RefCount;

    void InitRefCount() {
        pVtable = DAT_142d274a0;
        RefCount = 1;
    }
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

namespace Render {

enum StateType {
    State_OrigNodeBounds = 10
};

template <class T>
struct RectData {
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
    bool operator==(const Rect& r) const {
        return this->x1 == r.x1 && this->x2 == r.x2 && this->y1 == r.y1 && this->y2 == r.y2;
    }
    bool operator!=(const Rect& r) const { return !operator==(r); }
};
typedef Rect<float> RectF;

class State;

namespace StateData {
    class Interface;
}

class StateBag {
public:
    void* pData;
    uint64_t Count;

    const State* GetState(StateType type) const;
    bool RemoveState(StateType type);
    void SetStateVoid(StateData::Interface* pi, void* data);
};

class OrigNodeBoundsState : public RefCountVImpl {
public:
    RectF Bounds;

    OrigNodeBoundsState() {
        InitRefCount();
        pVtable = DAT_142ec95e0;
    }

    void* operator new(size_t size, const void* heapAddr) {
        AllocInfo info(2);
        return GetGlobalHeap()->AllocAutoHeap(heapAddr, size, &info);
    }
    void operator delete(void*, const void*) {}

    static MemoryHeap* GetGlobalHeap();
};

}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern Scaleform::Render::StateData::Interface Render_OrigNodeBoundsState_InterfaceImpl;

inline Scaleform::MemoryHeap* Scaleform::Render::OrigNodeBoundsState::GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }

namespace Scaleform {
namespace Render {

class TreeNode {
public:
    class NodeData {
    public:
        uint8_t EntryData[0x10];
        float M34[12];
        StateBag States;
        float Cx[8];
        RectF AproxLocalBounds;
        RectF AproxParentBounds;

        void updateOriginalBoundState(const RectF& bounds);
    };
};

void TreeNode::NodeData::updateOriginalBoundState(const RectF& bounds)
{
    if (AproxLocalBounds != bounds) {
        OrigNodeBoundsState* pstate = new (this) OrigNodeBoundsState;
        pstate->Bounds = bounds;
        States.SetStateVoid(&Render_OrigNodeBoundsState_InterfaceImpl, pstate);
        pstate->Release();
    } else if (States.GetState(State_OrigNodeBounds)) {
        States.RemoveState(State_OrigNodeBounds);
    }
}

}
}
}   // namespace f4m_1421d0470

// @f4 0x142b1ae40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b1ae50 {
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
}   // namespace f4m_142b1ae50
