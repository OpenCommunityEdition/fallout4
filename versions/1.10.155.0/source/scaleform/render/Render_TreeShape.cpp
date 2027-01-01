#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <string.h>

// @f4 0x1421dfbc0
// Scaleform::Render::ContextImpl::Context::CreateEntry<Scaleform::Render::TreeShape,Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> >   render_context.h:755
namespace f4m_1421dfbd0 {
struct Object_1421dfbd0 {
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
    virtual void* unk50(uint32_t size, uint32_t align);
};

struct Holder_1421dfbd0 {
    Object_1421dfbd0* allocator;
};

void TreeShape_NodeData_ctor(void* object, void** source);
void ContextImpl_Context_createEntryHelper(Holder_1421dfbd0* holder, void* object);

void ContextImpl_Context_CreateEntry(Holder_1421dfbd0* holder, void** source)
{
    void* object = holder->allocator->unk50(0xa0, 0);
    if (object)
    {
        void* value = *source;
        TreeShape_NodeData_ctor(object, &value);
    }
    ContextImpl_Context_createEntryHelper(holder, object);
}
}   // namespace f4m_1421dfbd0

// @f4 0x1421dfc60
// Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData,Scaleform::Render::TreeNode::NodeData>::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData,Scalef   render_context.h:962
namespace f4m_1421dfc70 {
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

extern unsigned char DAT_142eafed0[];
void TreeNode_NodeData_ctor(void*, void*);

void* ContextImpl_ContextData_ImplMixin_ctor(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    tmp = apArg2->m0;
    TreeNode_NodeData_ctor(apArg1, &tmp);
    apArg1->m0 = DAT_142eafed0;
    return apArg1;
}
}   // namespace f4m_1421dfc70

// @f4 0x1421dfd60
// Scaleform::Render::TreeShape::NodeData::NodeData   render_treeshape.h:50
namespace f4m_1421dfd70 {
namespace Scaleform {

// src: modding community (Scaleform::Ptr: a reference to a refcounted object)
template <class C>
class Ptr {
public:
    Ptr(const Ptr<C>& aSrc) {
        if (aSrc.pObject)
            aSrc.pObject->AddRef();
        pObject = aSrc.pObject;
    }

    C* pObject;
};

namespace Render {

// The vtable of TreeShape::NodeData.
extern const void* const DAT_142eaff20[];

// src: symbols (MeshProvider::AddRef and MeshProvider_RCImpl::AddRef are virtual)
class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

class MeshProvider_RCImpl : public MeshProvider {
public:
    virtual void AddRef();
    virtual void Release();

    int RefCount;
};

// The first base of the mesh provider (16 bytes, polymorphic); the refcount implementation follows at +0x10.
class ShapeMeshProviderHead {
public:
    virtual ~ShapeMeshProviderHead();

    void* pHeadData;
};

class ShapeMeshProvider : public ShapeMeshProviderHead, public MeshProvider_RCImpl {
public:
    virtual void AddRef();
    virtual void Release();
};

namespace ContextImpl {

// src: PC_PDB_2019 (NonlocalCloneArg<T>: pC at +0, 8 bytes)
template <class T>
struct NonlocalCloneArg {
    NonlocalCloneArg(const T& aC) : pC(&aC) {}
    NonlocalCloneArg(const NonlocalCloneArg<T>& aSrc) : pC(aSrc.pC) {}

    const T* pC;
};

template <class D, class B>
class ContextData_ImplMixin : public B {
public:
    ContextData_ImplMixin(NonlocalCloneArg<D> aSrc) : B(NonlocalCloneArg<B>(*aSrc.pC)) { this->pVTable = D::GetVTable(); }
};

}

class TreeNode {
public:
    // src: PC_PDB_2019 (TreeNode::NodeData: 0x90 bytes)
    class NodeData {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> aSrc);

        // The virtual function table pointer, kept as a field: the vtable of TreeShape::NodeData has no name in
        // the shared symbol map yet, so it is stored by address.
        const void* const* pVTable;
        char unk008[0x88];
    };
};

class TreeShape {
public:
    // src: PC_PDB_2019 (TreeShape::NodeData: pMeshProvider at +0x90, MorphRatio at +0x98)
    class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData> {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src);

        static const void* const* GetVTable() { return DAT_142eaff20; }

        Ptr<ShapeMeshProvider> pMeshProvider;
        float MorphRatio;
    };
};

// src: PC_PDB_2019 0x1421dfd70
TreeShape::NodeData::NodeData(ContextImpl::NonlocalCloneArg<NodeData> src)
    : ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>(src), pMeshProvider(src.pC->pMeshProvider),
      MorphRatio(src.pC->MorphRatio) {}

}
}
}   // namespace f4m_1421dfd70

// @f4 0x1421dfde0
// Scaleform::Render::Scale9GridData::Scale9GridData
namespace f4m_1421dfdf0 {
extern char DAT_142d274a0;
extern char DAT_142ec99a8;

struct Rect_1421dfdf0 { uint32_t x1; float y1, x2, y2; };
struct Matrix2x4_1421dfdf0 { float m[8]; };
struct Base_1421dfdf0 {
    void* volatile vptr;
    volatile uint32_t refCount;
    uint32_t pad0c;
};
struct Scale9GridData_1421dfdf0 : Base_1421dfdf0 {
    Rect_1421dfdf0 S9Rect;
    Rect_1421dfdf0 Bounds;
    Matrix2x4_1421dfdf0 ShapeMtx;
    Matrix2x4_1421dfdf0 Scale9Mtx;
    Matrix2x4_1421dfdf0 ViewMtx;
};
__forceinline void copyRect_1421dfdf0(Rect_1421dfdf0* dst, const Rect_1421dfdf0* src, uint32_t* p0)
{
    uint32_t r0 = src->x1;
    float r3 = src->y2;
    float r2 = src->x2;
    float r1 = src->y1;
    *p0 = r0;
    dst->y1 = r1;
    dst->x2 = r2;
    dst->y2 = r3;
}
// src: PC_PDB_2019 0x1421dfdf0
Scale9GridData_1421dfdf0* Render_Scale9GridData_ctor(Scale9GridData_1421dfdf0* self, const Scale9GridData_1421dfdf0& that)
{
    self->vptr = &DAT_142d274a0;
    self->refCount = 1;
    self->vptr = &DAT_142ec99a8;

    uint32_t* pS9 = &self->S9Rect.x1;
    uint32_t* pBd = &self->Bounds.x1;


    copyRect_1421dfdf0(&self->S9Rect, &that.S9Rect, &self->S9Rect.x1);
    copyRect_1421dfdf0(&self->Bounds, &that.Bounds, &self->Bounds.x1);
    for (int i = 0; i < 8; ++i) self->ShapeMtx.m[i] = that.ShapeMtx.m[i];
    for (int i = 0; i < 8; ++i) self->Scale9Mtx.m[i] = that.Scale9Mtx.m[i];
    for (int i = 0; i < 8; ++i) self->ViewMtx.m[i] = that.ViewMtx.m[i];
    return self;
}
}   // namespace f4m_1421dfdf0

// @f4 0x1421dfef0
// Scaleform::Render::Scale9GridData::Scale9GridData   render_primitive.h:152
namespace f4m_1421dff00 {
extern void* DAT_142ec99a8[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        volatile int RefCount;

        RefCountImplCore() { RefCount = 1; }
        virtual ~RefCountImplCore();
    };

    namespace Render
    {
        struct Scale9GridData : public RefCountImplCore
        {
            Scale9GridData();
        };

        // src: PC_PDB_2019 0x1421dff00
        Scale9GridData::Scale9GridData()
        {
            *(void**)this = DAT_142ec99a8;
        }
    }
}
}   // namespace f4m_1421dff00

// @f4 0x1421dff10
// Scaleform::Render::TransformArgs::TransformArgs   render_treecachenode.h:140
namespace f4m_1421dff20 {
struct Object_1421dff20;
struct Object2_1421dff20;
struct Object3_1421dff20;

struct Object_1421dff20
{
    int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    uint8_t pad10[0x30];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    unsigned char m90; // +0x90
    uint8_t pad91[0x2f];
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object2_1421dff20
{
    int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    uint8_t pad10[0x30];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    int ma0; // +0xa0
    int ma4; // +0xa4
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    int mb8; // +0xb8
    int mbc; // +0xbc
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object3_1421dff20
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


// src: PC_PDB_2019 0x1421dff20
Object2_1421dff20* Render_TransformArgs_ctor(Object2_1421dff20* apArg1, Object_1421dff20* apArg2, Object3_1421dff20* apArg3)
{
    int32_t value = apArg2->m0;
    float value2 = apArg2->mc;
    float value4 = apArg2->m8;
    float value3 = apArg2->m4;
    apArg1->m0 = value;
    apArg1->m4 = value3;
    apArg1->m8 = value4;
    apArg1->mc = value2;
    apArg1->ma0 = apArg3->m0;
    apArg1->ma4 = apArg3->m4;
    apArg1->ma8 = apArg3->m8;
    apArg1->mac = apArg3->mc;
    apArg1->mb0 = apArg3->m10;
    apArg1->mb4 = apArg3->m14;
    apArg1->mb8 = apArg3->m18;
    apArg1->mbc = apArg3->m1c;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->md0 = apArg2->md0;
    apArg1->md8 = apArg2->md8;
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m90 = apArg2->m90;
    apArg1->m50 = apArg2->m50;
    apArg1->m54 = apArg2->m54;
    apArg1->m58 = apArg2->m58;
    apArg1->m5c = apArg2->m5c;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = apArg2->m68;
    apArg1->m6c = apArg2->m6c;
    apArg1->m70 = apArg2->m70;
    apArg1->m74 = apArg2->m74;
    apArg1->m78 = apArg2->m78;
    apArg1->m7c = (&apArg2->m7c)[0];
    apArg1->m80 = apArg2->m80;
    apArg1->m84 = apArg2->m84;
    apArg1->m88 = apArg2->m88;
    apArg1->m8c = apArg2->m8c;
    return apArg1;
}
}   // namespace f4m_1421dff20

// @f4 0x1421e0060
// Scaleform::Render::TreeCacheShape::TreeCacheShape   render_treeshape.cpp:283
namespace f4m_1421e0070 {
// Render::TreeCacheContainer vftable
extern const void* const DAT_142ec9570[];
// Render::TreeCacheShape vftable
extern const void* const DAT_142ec99b0[];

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
        class TreeNode
        {
        };

        class TreeShape : public TreeNode
        {
        };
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
            TreeCacheContainer(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags)
                : TreeCacheNode(pnode, prenderer2D, flags),
                  Children((*reinterpret_cast<const void* const**>(this) = DAT_142ec9570, List<TreeCacheNode, TreeCacheNode>()))
            {
            }

            List<TreeCacheNode, TreeCacheNode> Children;
            BundleEntryRange CachedChildPattern;
        };

        // The game's TreeCacheShape vftable (DAT_142ec99b0) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) TreeCacheShape : public TreeCacheContainer
        {
        public:
            TreeCacheShape(TreeShape* pnode, Renderer2DImpl* prenderer2D, unsigned flags);
        };

        // src: PC_PDB_2019 0x1421e0070
        TreeCacheShape::TreeCacheShape(TreeShape* pnode, Renderer2DImpl* prenderer2D, unsigned flags)
            : TreeCacheContainer(pnode, prenderer2D, flags)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ec99b0;
        }
    }
}
}   // namespace f4m_1421e0070

// @f4 0x1421e00c0
// Scaleform::Render::TreeCacheShapeLayer::TreeCacheShapeLayer   render_treeshape.cpp:411
namespace f4m_1421e00d0 {
extern "C" void Render_TreeCacheMeshBase_ctor(void*, void*, void*, void*, unsigned int);
extern "C" char DAT_142ec9a20[];

struct TreeNode;
struct SortKey
{
    void* m_first;
};

struct Layer
{
    void* m_vptr;
    char m_pad[0xb0];
    void* m_b8;
    void* m_c0;
    char m_c8;
    char m_pad2[3];
    unsigned int m_cc;
};

// src: PC_PDB_2019 0x1421e00d0
Layer* Render_TreeCacheShapeLayer_ctor(Layer* self, TreeNode* node, SortKey* key, unsigned int id,
                     void* arg5, unsigned int arg6)
{
    Render_TreeCacheMeshBase_ctor(self, node, key, arg5, arg6);
    self->m_vptr = &DAT_142ec9a20;
    self->m_b8 = 0;
    self->m_c0 = 0;
    self->m_c8 = (*(int*)((char*)key->m_first + 8) == 2);
    self->m_cc = id;
    return self;
}
}   // namespace f4m_1421e00d0

// @f4 0x1421e01b0
// Scaleform::Render::TreeCacheShape::~TreeCacheShape   render_treeshape.cpp:287
namespace f4m_1421e01c0 {
// src: PC_PDB_2019 0x1421e01c0
// Destroys a TreeCacheShape by unlinking and deleting all child TreeCacheNode objects.

extern uint64_t DAT_142ec99b0;
extern void Render_TreeCacheContainer_dtor(void* self);

namespace Scaleform
{
    namespace Render
    {
        class TreeCacheNode;

        struct TreeCacheNodeListNode
        {
            TreeCacheNode* pPrev;
            TreeCacheNode* pNext;
        };

        class TreeCacheNode : public TreeCacheNodeListNode
        {
        public:
            virtual ~TreeCacheNode();

            uint64_t pad18;
            uint64_t pad20;
            uint64_t pad28;
            TreeCacheNode* pParent;

            void RemoveNode()
            {
                pPrev->pNext = pNext;
                pNext->pPrev = pPrev;
                pNext = reinterpret_cast<TreeCacheNode*>(-1);
                pPrev = 0;
            }
        };

        struct TreeCacheNodeList
        {
            TreeCacheNodeListNode Root;

            bool IsEmpty() const
            {
                return Root.pNext == static_cast<const TreeCacheNode*>(&Root);
            }

            TreeCacheNode* GetFirst() const
            {
                return Root.pNext;
            }
        };

        struct TreeCacheShapeData
        {
            void* vtable;
            uint8_t pad08[0x68];
            TreeCacheNodeList Children;

            void Render_TreeCacheShape_dtor();
        };

        void TreeCacheShapeData::Render_TreeCacheShape_dtor()
        {
            vtable = &DAT_142ec99b0;
            while (!Children.IsEmpty())
            {
                TreeCacheNode* p = Children.GetFirst();
                p->RemoveNode();
                p->pParent = 0;
                delete p;
            }
            Render_TreeCacheContainer_dtor(this);
        }
    }
}
}   // namespace f4m_1421e01c0

// @f4 0x1421e0240
// Scaleform::Render::TreeCacheShapeLayer::~TreeCacheShapeLayer   render_treeshape.cpp:415
namespace f4m_1421e0250 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    void* mb8; // +0xb8
    Object2* mc0; // +0xc0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ec9a20[];
void Render_TreeCacheMeshBase_dtor(void*);
void Render_MeshKey_Release(void*);

void Render_TreeCacheShapeLayer_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ec9a20;
    if (apArg1->mc0 != 0)
    {
        apArg1->mc0->vf2();
    }
    if (apArg1->mb8 != 0)
    {
        Render_MeshKey_Release(apArg1->mb8);
    }
    Render_TreeCacheMeshBase_dtor(apArg1);
}
}   // namespace f4m_1421e0250

// @f4 0x1421e0290
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,68>::operator new   sf_refcount.h:223
namespace f4m_1421e02a0 {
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
    tmp = 0x44;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421e02a0

// @f4 0x1421e02c0
// Scaleform::Ptr<Scaleform::Render::Scale9GridData>::operator=   sf_refcount.h:455
namespace f4m_1421e02d0 {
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
}   // namespace f4m_1421e02d0

// @f4 0x1421e0300
// Scaleform::Ptr<Scaleform::Render::MeshBase>::operator=   sf_refcount.h:462
namespace f4m_1421e0310 {
// src: PC_PDB_2019 0x1421e0310
namespace Scaleform
{
	class Unnamed_1421e0310;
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

	template class Ptr<Unnamed_1421e0310>;
}
}   // namespace f4m_1421e0310

// @f4 0x1421e0340
// Scaleform::Ptr<Scaleform::Render::MeshKey>::operator=   sf_refcount.h:462
namespace f4m_1421e0350 {
namespace Scaleform {

namespace Render {

class MeshKey {
public:
    void Release();
};

} // namespace Render

template <class C>
class Ptr {
public:
    C* pObject;

    const Ptr<C>& operator=(C& src);
};

// src: PC_PDB_2019 0x1421e0350
template <class C>
const Ptr<C>& Ptr<C>::operator=(C& src) {
    if (pObject) {
        pObject->Release();
    }
    pObject = &src;
    return *this;
}

template const Ptr<Render::MeshKey>& Ptr<Render::MeshKey>::operator=(Render::MeshKey& src);

} // namespace Scaleform
}   // namespace f4m_1421e0350

// @f4 0x1421e0380
// Scaleform::Ptr<Scaleform::Render::MeshKey>::operator=   sf_refcount.h:455
namespace f4m_1421e0390 {
struct RefCounted_1421e0390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t refCount;   
};

struct Holder_1421e0390
{
    RefCounted_1421e0390* target;   
};

void Render_MeshKey_Release(RefCounted_1421e0390* object);

Holder_1421e0390* Scaleform_Ptr_op_assign_2(Holder_1421e0390* holder, RefCounted_1421e0390* value)
{
    if (value != 0)
        ++value->refCount;

    RefCounted_1421e0390* current = holder->target;
    if (current != 0)
        Render_MeshKey_Release(current);

    holder->target = value;
    return holder;
}
}   // namespace f4m_1421e0390

// @f4 0x1421e03d0
// Scaleform::Render::SortKey::operator=   render_bundle.h:256
namespace f4m_1421e03e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};


void* Render_SortKey_op_assign(Object3* apArg1, Object* apArg2)
{
    apArg2->m0->vf1(apArg2->m8);
    apArg1->m0->vf2(apArg1->m8);
    apArg1->m0 = (Object4*)apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421e03e0

// @f4 0x1421e04f0
// Scaleform::RefCountBase<Scaleform::Render::Scale9GridData,2>::`scalar deleting destructor'
namespace f4m_1421e0500 {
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
}   // namespace f4m_1421e0500

// @f4 0x1421e0530
// Scaleform::Render::Scale9GridData::`scalar deleting destructor'
namespace f4m_1421e0540 {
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

void* Render_Scale9GridData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e0540

// @f4 0x1421e0570
// Scaleform::Render::TreeCacheShape::`scalar deleting destructor'
namespace f4m_1421e0580 {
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
void Render_TreeCacheShape_dtor(void*, int);

void* Render_TreeCacheShape_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Render_TreeCacheShape_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e0580

// @f4 0x1421e05b0
// Scaleform::Render::TreeCacheShapeLayer::`scalar deleting destructor'
namespace f4m_1421e05c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    void* mb8; // +0xb8
    Object2* mc0; // +0xc0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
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

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ec9a20[];
void Render_TreeCacheMeshBase_dtor(void*);
void Render_MeshKey_Release(void*);

void* Render_TreeCacheShapeLayer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec9a20;
    if (apArg1->mc0 != 0)
    {
        apArg1->mc0->vf2(apArg2);
    }
    if (apArg1->mb8 != 0)
    {
        Render_MeshKey_Release(apArg1->mb8);
    }
    Render_TreeCacheMeshBase_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e05c0

// @f4 0x1421e0640
// Scaleform::Ptr<Scaleform::Render::Bundle>::Clear   sf_refcount.h:521
namespace f4m_1421e0650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_Ptr_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1421e0650

// @f4 0x1421e0670
// Scaleform::Ptr<Scaleform::Render::MeshKey>::Clear   sf_refcount.h:521
namespace f4m_1421e0680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Render_MeshKey_Release(void*);

void Scaleform_Ptr_Clear_2(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Render_MeshKey_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1421e0680

// @f4 0x1421e0f30
// Scaleform::Render::TreeCacheShapeLayer::GetMeshProvider   render_treeshape.cpp:92
namespace f4m_1421e0f40 {
uint64_t Render_TreeCacheShapeLayer_GetMeshProvider(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x20);
  }
  return *(uint64_t *)
          ((*(uint64_t *)
             (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +
             ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8)
           & 0xfffffffffffffffe) + 0x90);
}
}   // namespace f4m_1421e0f40

// @f4 0x1421e0f90
// Scaleform::Render::TreeCacheShape::GetMorphRatio   render_treeshape.cpp:50
namespace f4m_1421e0fa0 {
struct HeapPageLookup_1421e0fa0;

struct HeapRegion_1421e0fa0 {
    uint8_t unk00[0x28];
    HeapPageLookup_1421e0fa0* lookup;  
};

struct HeapPageLookup_1421e0fa0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1421e0fa0 {
    uint8_t unk00[0x98];
    float value;                       
};

struct Holder_1421e0fa0 {
    uint8_t unk00[0x20];
    void* block;                       
};

float Render_TreeCacheShape_GetMorphRatio(Holder_1421e0fa0* holder)
{
    uintptr_t address = (uintptr_t)holder->block;
    HeapRegion_1421e0fa0* region = (HeapRegion_1421e0fa0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421e0fa0* owner = (HeapSlotOwner_1421e0fa0*)region->lookup->slots[(uint32_t)(index)];
    owner = (HeapSlotOwner_1421e0fa0*)((uintptr_t)owner & 0xfffffffffffffffeULL);
    return owner->value;
}
}   // namespace f4m_1421e0fa0

// @f4 0x1421e0fe0
// Scaleform::Render::TreeCacheShapeLayer::GetMorphRatio   render_treeshape.cpp:97
namespace f4m_1421e0ff0 {
struct HeapPageLookup_1421e0ff0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapRegion_1421e0ff0 {
    uint8_t unk00[0x20];
    void* block;                       
    HeapPageLookup_1421e0ff0* lookup;  
};

struct HeapSlotOwner_1421e0ff0 {
    uint8_t unk00[0x98];
    float value;                       
};

struct Object_1421e0ff0 {
    uint8_t unk00[0x20];
    void* block;                       
    uint8_t unk28[0x8];
    Object_1421e0ff0* parent;          
};

float Render_TreeCacheShapeLayer_GetMorphRatio(Object_1421e0ff0* object)
{
    void* block = object->block;
    if (block == 0)
        block = object->parent->block;

    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421e0ff0* region = (HeapRegion_1421e0ff0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421e0ff0* owner = (HeapSlotOwner_1421e0ff0*)((uintptr_t)region->lookup->slots[(uint32_t)index] & 0xfffffffffffffffeULL);
    return owner->value;
}
}   // namespace f4m_1421e0ff0

// @f4 0x1421e1040
// Scaleform::Render::OrigScale9ParentState::GetNode   render_states.h:214
namespace f4m_1421e1050 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Render_OrigScale9ParentState_GetNode();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Render_OrigScale9ParentState_GetNode()
{
    return form;
}
}   // namespace f4m_1421e1050

// @f4 0x1421e1050
// Scaleform::Render::TreeCacheNode::GetNode   render_treecachenode.h:307
namespace f4m_1421e1060 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Render_TreeCacheNode_GetNode();
};

// Render_TreeCacheNode_GetNode: returns the pointer stored at offset 0x20 of the object.
void * Object20::Render_TreeCacheNode_GetNode()
{
    return this->unk20;
}
}   // namespace f4m_1421e1060

// @f4 0x1421e1060
// Scaleform::Render::TreeCacheRoot::GetNode   render_treecachenode.h:514
namespace f4m_1421e1070 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Render_TreeCacheRoot_GetNode();
};

// Render_TreeCacheRoot_GetNode: returns the pointer stored at offset 0x20 of the object.
void * Object20::Render_TreeCacheRoot_GetNode()
{
    return this->unk20;
}
}   // namespace f4m_1421e1070

// @f4 0x1421e1070
// Scaleform::Render::TreeCacheShape::GetNode   render_treeshape.cpp:44
namespace f4m_1421e1080 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Render_TreeCacheShape_GetNode();
};

// Render_TreeCacheShape_GetNode: returns the pointer stored at offset 0x20 of the object.
void * Object20::Render_TreeCacheShape_GetNode()
{
    return this->unk20;
}
}   // namespace f4m_1421e1080

// @f4 0x1421e1080
// Scaleform::Render::TreeCacheNode::GetNodeData   render_treecachenode.h:308
namespace f4m_1421e1090 {
uint64_t Render_TreeCacheNode_GetNodeData(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;
  return *(uint64_t *)
          (*(int64_t *)(value1 + 0x28) + 0x28 +
          ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value1) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e1090

// @f4 0x1421e10c0
// Scaleform::Render::TreeCacheRoot::GetNodeData   render_treecachenode.h:515
namespace f4m_1421e10d0 {
uint64_t Render_TreeCacheRoot_GetNodeData(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;
  return *(uint64_t *)
          (*(int64_t *)(value1 + 0x28) + 0x28 +
          ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value1) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e10d0

// @f4 0x1421e1100
// Scaleform::Render::TreeCacheShape::GetNodeData   render_treeshape.cpp:45
namespace f4m_1421e1110 {
uint64_t Render_TreeCacheShape_GetNodeData(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;
  return *(uint64_t *)
          (*(int64_t *)(value1 + 0x28) + 0x28 +
          ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value1) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e1110

// @f4 0x1421e1140
// Scaleform::Render::TreeCacheNode::GetParent   render_treecachenode.h:311
namespace f4m_1421e1150 {
struct TargetObject {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
};

void* Render_TreeCacheNode_GetParent(TargetObject* self) { return self->field30; }
}   // namespace f4m_1421e1150

// @f4 0x1421e1150
// Scaleform::Render::Renderer2DImpl::GetPrimitiveFillManager   renderer2dimpl.h:113
namespace f4m_1421e1160 {
struct Object;

struct Object
{
    uint8_t pad0[0xd20];
    unsigned char md20; // +0xd20
};


void* Render_Renderer2DImpl_GetPrimitiveFillManager(Object* apArg1)
{
    return &apArg1->md20;
}
}   // namespace f4m_1421e1160

// @f4 0x1421e1160
// Scaleform::Ptr<Scaleform::Render::Bundle>::GetPtr   sf_refcount.h:530
namespace f4m_1421e1170 {
struct Obj_1421e1170
{
    void* f;
    void* Scaleform_Ptr_GetPtr();
};

void* Obj_1421e1170::Scaleform_Ptr_GetPtr()
{
    return f;
}
}   // namespace f4m_1421e1170

// @f4 0x1421e1170
// Scaleform::Ptr<Scaleform::Render::MeshBase>::GetPtr   sf_refcount.h:530
namespace f4m_1421e1180 {
struct Obj_1421e1180
{
    void* f;
    void* Scaleform_Ptr_GetPtr_2();
};

void* Obj_1421e1180::Scaleform_Ptr_GetPtr_2()
{
    return f;
}
}   // namespace f4m_1421e1180

// @f4 0x1421e1180
// Scaleform::Ptr<Scaleform::Render::PrimitiveFill>::GetPtr   sf_refcount.h:530
namespace f4m_1421e1190 {
struct Obj_1421e1190
{
    void* f;
    void* Scaleform_Ptr_GetPtr_3();
};

void* Obj_1421e1190::Scaleform_Ptr_GetPtr_3()
{
    return f;
}
}   // namespace f4m_1421e1190

// @f4 0x1421e1190
// Scaleform::Render::TreeCacheShapeLayer::GetShapeNodeData   render_treeshape.cpp:86
namespace f4m_1421e11a0 {
uint64_t Render_TreeCacheShapeLayer_GetShapeNodeData(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x20);
  }
  return *(uint64_t *)
          (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +
          ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) &
         0xfffffffffffffffe;
}
}   // namespace f4m_1421e11a0

// @f4 0x1421e11e0
// Scaleform::Render::SortKey::GetType   render_bundle.h:240
namespace f4m_1421e11f0 {
// src: PC_PDB_2019 0x1421e11f0
// SortKey::GetType: read the interface pointer stored at offset 0 of the key,
// then return the 32-bit SortKeyType value kept at offset 8 of that interface.
extern "C" int Render_SortKey_GetType(void* pThis)
{
    void* pImpl = *(void**)pThis;
    return *(const int*)((const char*)pImpl + 8);
}
}   // namespace f4m_1421e11f0

// @f4 0x1421e11f0
// Scaleform::Render::OrigScale9ParentState::GetType_Static   render_states.h:209
namespace f4m_1421e1200 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int Render_OrigScale9ParentState_GetType_Static()
{
    return 8;
}
}   // namespace f4m_1421e1200

// @f4 0x1421e13f0
// Scaleform::Render::TreeCacheShape::HandleChanges   render_treeshape.cpp:330
namespace f4m_1421e1400 {
namespace Scaleform {
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
    ListNode<T> Root;

public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* node) const { return node == static_cast<const T*>(&Root); }
};

namespace Render {
class TreeCacheNode;

enum EdgeAAMode { EdgeAA_Inherit = 0, EdgeAA_On = 4, EdgeAA_Off = 8, EdgeAA_Disable = 12 };

class ShapeMeshProvider {
    char ProviderState[0x80];
    bool HasGradientMorph;

public:
    bool GetHasGradientMorph() const { return HasGradientMorph; }
};

namespace ContextImpl {
class EntryData {
    char DataState[0xa];
    unsigned short Flags;

public:
    EdgeAAMode GetEdgeAA(EdgeAAMode inherited) const
    {
        const EdgeAAMode mode = static_cast<EdgeAAMode>(Flags & EdgeAA_Disable);
        return mode == EdgeAA_Inherit ? inherited : mode;
    }
};

struct EntryPage;
class Entry {
    char EntryState[0x38];

public:
    const EntryData* GetDisplayData() const;
    const EntryPage* GetPage() const;
    unsigned GetIndex(const EntryPage* page) const;
};

struct EntryDataPage {
    char PageState[0x28];
    uintptr_t Entries[1];

    const EntryData* GetEntry(unsigned index) const
    {
        return reinterpret_cast<const EntryData*>(Entries[index] & ~uintptr_t(1));
    }
};

struct EntryPage {
    char PageState[0x28];
    EntryDataPage* pDisplayPage;
    char PageEnd[8];
    Entry Entries[1];
};

inline const EntryPage* Entry::GetPage() const
{
    return reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
}

inline unsigned Entry::GetIndex(const EntryPage* page) const
{
    return static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
}

inline const EntryData* Entry::GetDisplayData() const
{
    const EntryPage* page = GetPage();
    return page->pDisplayPage->GetEntry(GetIndex(page));
}

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {};
};

class TreeShape : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
        char NodeState[0x84];

    public:
        ShapeMeshProvider* pMeshProvider;
    };
};

class TreeCacheNode;
class TreeCacheRoot {
public:
    void AddToUpdate(TreeCacheNode* node, unsigned flags);
};

struct TransformArgs;
enum TransformFlags : int;

class TreeCacheNode : public ListNode<TreeCacheNode> {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short flags);
    virtual void RemoveChild(TreeCacheNode* child);
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags);
    virtual void propagateMaskFlag(unsigned flags);
    virtual void propagateScale9Flag(unsigned flags);
    virtual void propagateEdgeAA(EdgeAAMode mode);

    EdgeAAMode GetEdgeAA() const { return static_cast<EdgeAAMode>(Flags & EdgeAA_Disable); }

protected:
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer;
    TreeCacheNode* pParent;
    char CacheState[0x12];
    unsigned short Flags;
    char CacheEnd[0x24];

public:
    const TreeNode* GetNode() const { return pNode; }
};

class TreeCacheShapeLayer : public TreeCacheNode {
public:
    const TreeShape::NodeData* GetShapeData() const
    {
        const TreeNode* node = pNode ? pNode : pParent->GetNode();
        return static_cast<const TreeShape::NodeData*>(node->GetDisplayData());
    }
    void updateSortKey();
};

class TreeCacheShape : public TreeCacheNode {
    enum { Change_MorphRatio = 0x10, Change_EdgeAA = 0x20, Update_Matrix = 1 };
    List<TreeCacheNode> Children;

public:
    virtual void HandleChanges(unsigned changes);
};

// src: PC_PDB_2019 0x1421e1400
void TreeCacheShape::HandleChanges(unsigned changes)
{
    if (changes & Change_EdgeAA) {
        const TreeCacheNode* parent = pParent;
        const TreeNode* node = pNode;
        const ContextImpl::EntryPage* page = node->GetPage();
        const unsigned index = node->GetIndex(page);
        EdgeAAMode inherited;
        EdgeAAMode mode;
        if (parent) {
            inherited = parent->GetEdgeAA();
            if (inherited == EdgeAA_Disable) {
                mode = inherited;
                goto propagate;
            }
        } else {
            inherited = EdgeAA_On;
        }
        mode = page->pDisplayPage->GetEntry(index)->GetEdgeAA(inherited);
    propagate:
        propagateEdgeAA(mode);
    }

    if ((changes & Change_MorphRatio) && pRoot) {
        pRoot->AddToUpdate(this, Update_Matrix);
        for (TreeCacheNode* child = Children.GetFirst(); !Children.IsNull(child); child = child->pNext) {
            TreeCacheShapeLayer* layer = static_cast<TreeCacheShapeLayer*>(child);
            if (layer->GetShapeData()->pMeshProvider->GetHasGradientMorph())
                layer->updateSortKey();
        }
    }
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421e1400

// @f4 0x1421e1540
// Scaleform::Render::TreeCacheShapeLayer::HandleChanges   render_treeshape.cpp:551
namespace f4m_1421e1550 {
struct Element_1421e1550
{
    uint64_t unk00;                  
    uint16_t unk08;                  
    uint16_t value;                  
};

struct BucketArray_1421e1550
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    Element_1421e1550* first;        
};

struct PageHeader_1421e1550
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    BucketArray_1421e1550* buckets;  
};

struct OtherObject_1421e1550
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint16_t unk48;                  
    uint16_t flags;                  
};

struct Object_1421e1550
{
    virtual void unk00();                    
    virtual void unk08();                    
    virtual void unk10();                    
    virtual void unk18();                    
    virtual void unk20();                    
    virtual void unk28();                    
    virtual void unk30();                    
    virtual void unk38(uint32_t value);      

    uint64_t unk08Data;                      
    uint64_t unk10Data;                      
    void* ptr18;                             
    void* ptr20;                             
    uint64_t unk28Data;                      
    OtherObject_1421e1550* other;            
};

void Render_TreeCacheRoot_AddToUpdate(void* target, Object_1421e1550* obj, uint32_t value);
void Render_TreeCacheShapeLayer_updateSortKeyGradientMorph(Object_1421e1550* obj);

void Render_TreeCacheShapeLayer_HandleChanges(Object_1421e1550* obj, uint32_t flags)
{
    if (flags & 0x20)
    {
        OtherObject_1421e1550* other = obj->other;
        uintptr_t raw = reinterpret_cast<uintptr_t>(obj->ptr20);
        uintptr_t pageAddr = raw & ~static_cast<uintptr_t>(0xfff);
        uint64_t delta = raw - pageAddr - 0x38;
        uint32_t index = static_cast<uint32_t>(static_cast<int64_t>(delta) / 56);

        uint32_t value;
        uint32_t fallback;
        bool direct = false;

        if (other != 0)
        {
            fallback = other->flags & 0xc;
            if (fallback == 0xc)
            {
                value = fallback;
                direct = true;
            }
        }
        else
        {
            fallback = 4;
        }

        if (!direct)
        {
            PageHeader_1421e1550* page = reinterpret_cast<PageHeader_1421e1550*>(pageAddr);
            BucketArray_1421e1550* buckets = page->buckets;
            Element_1421e1550* tagged = (&buckets->first)[index];
            Element_1421e1550* element = reinterpret_cast<Element_1421e1550*>(reinterpret_cast<uintptr_t>(tagged) & ~static_cast<uintptr_t>(1));
            value = element->value & 0xc;
            if (value == 0)
                value = fallback;
        }

        obj->unk38(value);
    }

    if (flags & 0x10)
    {
        void* target = obj->ptr18;
        if (target != 0)
        {
            Render_TreeCacheRoot_AddToUpdate(target, obj, 1);
            Render_TreeCacheShapeLayer_updateSortKeyGradientMorph(obj);
        }
    }
}
}   // namespace f4m_1421e1550

// @f4 0x1421e1600
// Scaleform::Render::TreeCacheMeshBase::HandleRemoveNode   render_treecachenode.h:595
namespace f4m_1421e1610 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};

void Render_TreeCacheNode_HandleRemoveNode(void*);

void Render_TreeCacheMeshBase_HandleRemoveNode(Object* apArg1)
{
    Render_TreeCacheNode_HandleRemoveNode(apArg1);
    apArg1->ma0 = 1;
}
}   // namespace f4m_1421e1610

// @f4 0x1421e1680
// Scaleform::Render::TreeCacheNode::IsPatternChainValid   render_treecachenode.h:417
namespace f4m_1421e1690 {
// Constant affirmative answer for the interior-cell world location query.
bool Render_TreeCacheNode_IsPatternChainValid()
{
    return true;
}
}   // namespace f4m_1421e1690

// @f4 0x1421e1690
// Scaleform::Render::NF_MaskNode_MapTo_PartOfMask   render_constants.h:103
namespace f4m_1421e16a0 {
// src: PC_PDB_2019 0x1421e16a0

namespace Scaleform
{
namespace Render
{

// Moves the tree-shape mask-node flag into its "part of mask" bit.
unsigned int NF_MaskNode_MapTo_PartOfMask(unsigned int flags)
{
    return (flags & 0x20) * 2;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace f4m_1421e16a0

// @f4 0x1421e18b0
// Scaleform::Render::TreeCacheShapeLayer::RemoveMesh   render_treeshape.cpp:886
namespace f4m_1421e18c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void Render_MeshKey_Release(void*);

void Render_TreeCacheShapeLayer_RemoveMesh(Object* apArg1)
{
    if (apArg1->mb8 != 0)
    {
        Render_MeshKey_Release(apArg1->mb8);
    }
    apArg1->mb8 = 0;
}
}   // namespace f4m_1421e18c0

// @f4 0x1421e19a0
// Scaleform::Render::MeshBase::SetScale9Grid   render_primitive.h:293
namespace f4m_1421e19b0 {
struct Holder_1421e19b0 {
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
    void* ptr;
};

void Scaleform_RefCountImpl_AddRef(void* pointer);
void Scaleform_RefCountImpl_Release(void* pointer);

void Render_MeshBase_SetScale9Grid(Holder_1421e19b0* holder, void* pointer) {
    if (pointer != 0)
        Scaleform_RefCountImpl_AddRef(pointer);

    void* previous = holder->ptr;
    if (previous != 0)
        Scaleform_RefCountImpl_Release(previous);

    holder->ptr = pointer;
}
}   // namespace f4m_1421e19b0

// @f4 0x1421e19f0
// Scaleform::Render::TreeCacheShape::UpdateChildSubtree   render_treeshape.cpp:368
namespace f4m_1421e1a00 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp, TreeCacheShape::UpdateChildSubtree
// src: PC_PDB_2019 0x1421e1a00

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned short UInt16;

enum { NF_Visible = 0x0001, NF_EdgeAA_Mask = 0x000C };

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

template<class T, class B = T> class List
{
public:
    ListNode<B> Root;
    const T* GetFirst() const { return (const T*)Root.pNext; }
    T* GetFirst() { return (T*)Root.pNext; }
    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    bool IsNull(const T* p) const { return p == (const T*)(const B*)&Root; }
    inline static T* GetNext(T* p) { return (T*)p->pNext; }
};

struct EntryData
{
    virtual ~EntryData();
    unsigned short Type;
    unsigned short Flags;
    char pad[4];
};

struct NodeData : public EntryData
{
    char body[0x80];
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual unsigned GetLayerCount() const;
};

class RefBase { public: virtual ~RefBase(); void* RefCount; };

class ShapeMeshProvider : public RefBase, public MeshProvider
{
};

struct ShapeNodeData2 : public NodeData
{
    ShapeMeshProvider* pMeshProvider;
    float MorphRatio;
};

struct Entry { char pad[56]; };

struct SnapshotPage
{
    char hdr[0x28];
    EntryData* pData[1];
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage
{
    char hdr[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[1];
};

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct TreeShape : public Entry
{
    typedef ShapeNodeData2 NodeData;
    const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheRoot;
class TreeCacheContainer;
class Renderer2DImpl;
class TreeNode;

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    TreeCacheRoot*  pRoot;
    TreeNode*       pNode;
    Renderer2DImpl* pRenderer2D;
    TreeCacheNode*  pParent;
    void*           Effects;
private:
    TreeCacheNode*  pMask;
public:
    UInt16          Depth;
private:
    UInt16          Flags;
public:
    unsigned        GetFlags() const { return Flags; }
    char            pad[0x70 - 0x4c];
    void Render_TreeCacheNode_UpdateChildSubtree(const NodeData* pdata, UInt16 depth);
    void Render_TreeCacheNode_UpdateInsertIntoParent(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeShape* pnode, UInt16 depth);
};

class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
};

class TreeCacheShapeLayer : public TreeCacheNode
{
public:
    inline void UpdateCache(TreeCacheContainer* pparent, UInt16 depth);
    static TreeCacheNode* Render_TreeCacheShapeLayer_Create(TreeCacheNode* pparent, ShapeMeshProvider* provider,
                                        unsigned drawLayer, unsigned flags, TreeShape* shapeNode,
                                        float morphRatio);
};

inline void TreeCacheShapeLayer::UpdateCache(TreeCacheContainer* pparent, UInt16 depth)
{
    Depth = depth;
    pRoot = pparent->pRoot;
}

class TreeCacheShape : public TreeCacheContainer
{
public:
    typedef TreeShape::NodeData NodeData;
    inline TreeShape* GetNode() const { return (TreeShape*)pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline float GetMorphRatio() const { return GetNodeData()->MorphRatio; }
    virtual void Render_TreeCacheShape_UpdateChildSubtree(const NodeData* pdata, UInt16 depth);
};

void TreeCacheShape::Render_TreeCacheShape_UpdateChildSubtree(const NodeData* pdata, UInt16 depth)
{
    TreeCacheNode::Render_TreeCacheNode_UpdateChildSubtree(pdata, depth);

    ShapeMeshProvider* meshProvider = static_cast<const NodeData*>(pdata)->pMeshProvider;
    unsigned layerCount = meshProvider->GetLayerCount();
    unsigned drawLayer  = 0;

    if (Children.IsEmpty())
    {
        TreeCacheNode* pnewInsert = Children.GetFirst()->pPrev;

        for (drawLayer = 0; drawLayer < layerCount; ++drawLayer)
        {
            unsigned flags = (GetFlags() & NF_EdgeAA_Mask) | NF_Visible;
            TreeCacheNode* cache =
                TreeCacheShapeLayer::Render_TreeCacheShapeLayer_Create(this, meshProvider, drawLayer, flags, 0, GetMorphRatio());
            if (cache)
            {
                cache->Render_TreeCacheNode_UpdateInsertIntoParent(this, pnewInsert, 0, depth);
                pnewInsert = cache;
            }
        }
    }
    else
    {
        TreeCacheNode* p = Children.GetFirst();
        while (!Children.IsNull(p))
        {
            ((TreeCacheShapeLayer*)p)->UpdateCache(this, depth);
            p = p->pNext;
        }
    }
}

}}
}   // namespace f4m_1421e1a00

// @f4 0x1421e1b60
// Scaleform::Render::TreeCacheShapeLayer::UpdateChildSubtree   render_treeshape.cpp:569
namespace f4m_1421e1b70 {
namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1421cb880
class State;
enum StateType
{
    State_Scale9 = 2 // src: reasoned from the inherited scale-nine flag
};

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

// src: PC_PDB_2019 0x1421e1b70
class ContextImpl
{
public:
    class EntryData
    {
    public:
        virtual ~EntryData();

        uint16_t Unknown08;
        uint16_t Flags; // src: reasoned from the node data flag test
        uint32_t Unknown0C;
    };
};

template <class T>
class Matrix3x4
{
public:
    T M[3][4]; // src: reasoned from the matrix dimensions
};

// src: PC_PDB_2019 0x1421e1b70
class TreeNode
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        Matrix3x4<float> M34;
        StateBag States;
    };
};

// src: PC_PDB_2019 0x1423658c0
class TreeCacheNode
{
public:
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateMaskCache(const TreeNode::NodeData* data, unsigned short depth, bool updateParent);

    // Unknown fields are named by their offsets pending layout identification.
    uint64_t Unknown08;
    uint64_t Unknown10;
    uint64_t Unknown18;
    uint64_t Unknown20;
    uint64_t Unknown28;
    TreeCacheNode* pParent; // src: reasoned from inheritance of the cached flags
    uint64_t Unknown38;
    uint64_t Unknown40;
    uint16_t Unknown48;
    uint16_t Flags; // src: reasoned from the sort key update
};

// src: PC_PDB_2019 0x1421e1b70
class TreeCacheMeshBase : public TreeCacheNode
{};

class TreeCacheShapeLayer : public TreeCacheMeshBase
{
public:
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateSortKey(); // src: PC_PDB_2019 0x1421e3040
};

// src: reasoned from mask, scale-nine and transform propagation
enum
{
    NF_MaskNode = 0x20,
    NF_PartOfMask = 0x40,
    NF_PartOfScale9 = 0x80,
    NF_Is3D = 0x200
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e1b70
void Scaleform::Render::TreeCacheShapeLayer::UpdateChildSubtree(const TreeNode::NodeData* data,
                                                              unsigned short depth)
{
    TreeCacheNode* parent = pParent;
    unsigned int flags = Flags;
    unsigned int inheritedFlags = parent->Flags;
    inheritedFlags |= (flags & NF_MaskNode) << 1;
    inheritedFlags &= NF_PartOfMask | NF_PartOfScale9;
    inheritedFlags |= flags & ~NF_PartOfMask;

    if (data)
    {
        if (data->States.GetState(State_Scale9))
            inheritedFlags |= NF_PartOfScale9;
        const uint8_t transformFlags = static_cast<uint8_t>(data->Flags >> 9);
        if (transformFlags & 1)
            inheritedFlags |= NF_Is3D;
    }

    if (inheritedFlags != Flags)
    {
        Flags = static_cast<unsigned short>(inheritedFlags);
        updateSortKey();
    }

    if (data)
        updateMaskCache(data, depth, true);
}
}   // namespace f4m_1421e1b70

// @f4 0x1421e2520
// Scaleform::Render::BundleEntry::clearBundlePtr   render_bundle.h:611
namespace f4m_1421e2530 {
struct Object;

struct Object
{
    uint8_t pad0[0x12];
    unsigned short m12; // +0x12
    uint8_t pad14[0x14];
    void* m28; // +0x28
};

void Scaleform_RefCountNTSImpl_Release(void*);

int Render_BundleEntry_clearBundlePtr(Object* apArg1)
{
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m28);
    }
    apArg1->m28 = 0;
    apArg1->m12 = 0;
    return 0;
}
}   // namespace f4m_1421e2530

// @f4 0x1421e2a10
// Scaleform::Render::TreeCacheShapeLayer::propagate3DFlag   render_treeshape.cpp:928
namespace f4m_1421e2a20 {
void Render_TreeCacheShapeLayer_updateSortKey();

void Render_TreeCacheShapeLayer_propagate3DFlag(void)
{
    Render_TreeCacheShapeLayer_updateSortKey();
    return;
}
}   // namespace f4m_1421e2a20

// @f4 0x1421e2a20
// Scaleform::Render::TreeCacheShapeLayer::propagateEdgeAA   render_treeshape.cpp:916
namespace f4m_1421e2a30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e2a30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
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
class MemoryHeap;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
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
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class RenderNotify
{
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
template <class T>
class RectRef : public Rect<T>, public RefCountBase<Rect<T>, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
};
class TreeCacheContainer : public TreeCacheNode
{
};
class TreeCacheMeshBase : public TreeCacheNode
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheShapeLayer : public TreeCacheMeshBase
{
public:
    void            updateSortKey();
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
void TreeCacheShapeLayer::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = parentEdgeAA;
    if (GetNode())
        edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) != (unsigned)edgeAA)
    {
        ApplyFlags(NF_EdgeAA_Mask, edgeAA);
        updateSortKey();
    }
}
}}
}   // namespace f4m_1421e2a30

// @f4 0x1421e2ab0
// Scaleform::Render::TreeCacheShapeLayer::propagateMaskFlag   render_treeshape.cpp:893
namespace f4m_1421e2ac0 {
void Render_TreeCacheShapeLayer_updateSortKey(void* self);

struct Object_1421e2ac0 {
    uint8_t pad0[0x4a];
    uint16_t flags;
};

void Render_TreeCacheShapeLayer_propagateMaskFlag(Object_1421e2ac0* self, uint32_t value) {
    uint32_t oldFlags = self->flags;
    uint32_t newFlags = (oldFlags & 0xffffffbf) | value;
    if (newFlags != oldFlags) {
        self->flags = (uint16_t)newFlags;
        Render_TreeCacheShapeLayer_updateSortKey(self);
    }
}
}   // namespace f4m_1421e2ac0

// @f4 0x1421e2ad0
// Scaleform::Render::TreeCacheShapeLayer::propagateScale9Flag   render_treeshape.cpp:903
namespace f4m_1421e2ae0 {
// src: PC_PDB_2019 0x1421e2ae0
namespace Scaleform {
namespace Render {

class State;
enum StateType { State_None, State_Internal, State_Scale9 };

class StateBag
{
public:
    const State* GetState(StateType state) const;
};

struct NodeData_1421e2ae0
{
    char pad[0x40];
    StateBag States;
};

struct SnapshotPage_1421e2ae0
{
    char pad[0x28];
    unsigned __int64 Data[1];
};

class TreeNode;

struct EntryPage_1421e2ae0
{
    char pad[0x28];
    SnapshotPage_1421e2ae0* pSnapshotPage;
    char pad30[8];
    struct Entry { char data[0x38]; } Entries[1];
};

class TreeNode
{
public:
    char data[0x38];
    const NodeData_1421e2ae0* GetDisplayData() const
    {
        EntryPage_1421e2ae0* page = (EntryPage_1421e2ae0*)((unsigned __int64)this & ~(unsigned __int64)0xFFF);
        unsigned int index = (unsigned int)((const EntryPage_1421e2ae0::Entry*)this - page->Entries);
        return (const NodeData_1421e2ae0*)(page->pSnapshotPage->Data[index] & ~(unsigned __int64)1);
    }
};

class TreeCacheShapeLayer
{
public:
    void* vtbl;
    char pad08[0x18];
    TreeNode* pNode;       // +0x20
    char pad28[0x22];
    unsigned short Flags;  // +0x4a

    void updateSortKey();
    void propagateScale9Flag(unsigned int partOfScale9);
};

void TreeCacheShapeLayer::propagateScale9Flag(unsigned int partOfScale9)
{
    if (pNode)
    {
        const NodeData_1421e2ae0* data = pNode->GetDisplayData();
        if (data->States.GetState(State_Scale9))
            partOfScale9 |= 0x80;
    }
    unsigned int newFlags = (Flags & ~0x80u) | partOfScale9;
    if (newFlags != Flags)
    {
        Flags = (unsigned short)newFlags;
        updateSortKey();
    }
}

}
}
}   // namespace f4m_1421e2ae0

// @f4 0x1421e3220
// Scaleform::Render::TreeCacheShapeLayer::updateSortKeyGradientMorph   render_treeshape.cpp:489
namespace f4m_1421e3230 {
extern void Render_TreeCacheShapeLayer_updateSortKey(uint64_t);

void Render_TreeCacheShapeLayer_updateSortKeyGradientMorph(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x20);
  }
  if (*(char *)(*(int64_t *)
                 ((*(uint64_t *)
                    (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +
                    ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU
                    ) * 8) & 0xfffffffffffffffe) + 0x90) + 0x80) == '\0') {
    return;
  }
  Render_TreeCacheShapeLayer_updateSortKey((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1421e3230

// @f4 0x142b1aec0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b1aed0 {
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
}   // namespace f4m_142b1aed0
