#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include <type_traits>
#include <string.h>
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14235ee10
// Scaleform::SIMD::SSE::InstructionSet::Constant<4294967295,4294967295,0,0>   sf_simd_sse.h:109
namespace f4m_14235ee20 {
extern const __m128 DAT_1438a04c0;

__m128 SSE_InstructionSet_Constant()
{
    return DAT_1438a04c0;
}
}   // namespace f4m_14235ee20

// @f4 0x14235ee20
// Scaleform::Render::CacheEffectChain::GetEffectOfType<Scaleform::Render::BlendModeEffect,1>   render_cacheeffect.h:125
namespace f4m_14235ee30 {
// A node of a singly linked list of typed entries: the type comes from the second virtual function.
struct ListEntry_14235ee30
{
	virtual ~ListEntry_14235ee30();
	virtual int GetType() const;

	ListEntry_14235ee30* m_next;  // 08
};

// The list: its first entry.
struct EntryList_14235ee30
{
	ListEntry_14235ee30* m_head;  // 00

	ListEntry_14235ee30* Render_CacheEffectChain_GetEffectOfType() const;
};

// Returns the first entry of type 1, or none.
ListEntry_14235ee30* EntryList_14235ee30::Render_CacheEffectChain_GetEffectOfType() const
{
	ListEntry_14235ee30* entry = m_head;
	while (entry && entry->GetType() != 1)
		entry = entry->m_next;
	return entry;
}
}   // namespace f4m_14235ee30

// @f4 0x14235ee50
// Scaleform::Render::CacheEffectChain::GetEffectOfType<Scaleform::Render::FilterEffect,3>   render_cacheeffect.h:125
namespace f4m_14235ee60 {
// A node of a singly linked list of typed entries: the type comes from the second virtual function.
struct ListEntry_14235ee30
{
	virtual ~ListEntry_14235ee30();
	virtual int GetType() const;

	ListEntry_14235ee30* m_next;  // 08
};

// The list: its first entry.
struct EntryList_14235ee60
{
	ListEntry_14235ee30* m_head;  // 00

	ListEntry_14235ee30* Render_CacheEffectChain_GetEffectOfType_2() const;
};

// Returns the first entry of type 3, or none.
ListEntry_14235ee30* EntryList_14235ee60::Render_CacheEffectChain_GetEffectOfType_2() const
{
	ListEntry_14235ee30* entry = m_head;
	while (entry && entry->GetType() != 3)
		entry = entry->m_next;
	return entry;
}
}   // namespace f4m_14235ee60

// @f4 0x14235ee80
// Scaleform::Render::CacheEffectChain::GetEffectOfType<Scaleform::Render::MaskEffect,4>   render_cacheeffect.h:125
namespace f4m_14235ee90 {
class ListNode
{
public:
	virtual void Unk00();
	virtual int32_t GetType() const;  // 08

	ListNode* next;  // 08
};

// src: reasoned - first node of type 4 in the list, or null.
struct NodeList
{
	ListNode* Render_CacheEffectChain_GetEffectOfType_3() const;

	ListNode* head;  // 00
};

ListNode* NodeList::Render_CacheEffectChain_GetEffectOfType_3() const
{
	ListNode* node = head;
	while (node && node->GetType() != 4)
		node = node->next;
	return node;
}
}   // namespace f4m_14235ee90

// @f4 0x14235f010
// Scaleform::Render::BundleEntry::BundleEntry   render_bundle.h:576
namespace f4m_14235f020 {
class Callback_14235f020
{
public:
    virtual void Unk00();
    virtual void Retain(void* argument);
};

struct CallbackRef_14235f020
{
    Callback_14235f020* callback;
    void* argument;
};

struct Task_14235f020
{
    void* first;                    // 0x00
    void* second;                   // 0x08
    uint32_t count;                 // 0x10
    Callback_14235f020* callback;   // 0x18
    void* argument;                 // 0x20
    void* pending;                  // 0x28
    bool done;                      // 0x30
    void* owner;                    // 0x38
};

Task_14235f020* Render_BundleEntry_ctor(Task_14235f020* self, void* owner, const CallbackRef_14235f020* ref)
{
    self->first = 0;
    self->second = 0;
    self->count = 0;
    self->callback = ref->callback;
    self->argument = ref->argument;
    self->callback->Retain(self->argument);
    self->pending = 0;
    self->owner = owner;
    self->done = false;
    return self;
}
}   // namespace f4m_14235f020

// @f4 0x14235f1e0
// Scaleform::Render::TransformArgs::TransformArgs   render_treecachenode.h:146
namespace f4m_14235f1f0 {
// src: PC_PDB_2019 0x14235f1f0

namespace Scaleform {
namespace Render {

struct RectData {
    float x1;
    float y1;
    float x2;
    float y2;
};

struct Matrix3x4Data {
    float M[3][4];
};
struct Matrix3x4 : Matrix3x4Data {};

struct ViewMatrix3DState;
struct ProjectionMatrix3DState;

struct Matrix4x4Data {
    float M[4][4];
};
struct Matrix4x4 : Matrix4x4Data {};

struct Matrix2x4Data {
    float M[2][4];
};
struct Matrix2x4 : Matrix2x4Data {};

struct Cxform {
    unsigned __int64 M[4];
};

struct TransformArgs {
    RectData CullRect;       // +0x00
    Matrix3x4 Mat3D;         // +0x10
    const ViewMatrix3DState* viewState;   // +0x40
    const ProjectionMatrix3DState* projState; // +0x48
    Matrix4x4 ViewProj;      // +0x50
    bool bRecomputeViewProj; // +0x90
    char pad91[0x0f];
    Matrix2x4 Mat;           // +0xa0
    Cxform Cx;               // +0xc0

    TransformArgs(const TransformArgs& copy, const Matrix3x4& mat);
};

} // namespace Render
} // namespace Scaleform

extern float Render_Matrix2x4_Identity;
extern float DAT_1436d4304;
extern float DAT_1436d4308;
extern float DAT_1436d430c;
extern float DAT_1436d4310;
extern float DAT_1436d4314;
extern float DAT_1436d4318;
extern float DAT_1436d431c;

Scaleform::Render::TransformArgs::TransformArgs(
    const Scaleform::Render::TransformArgs& other,
    const Scaleform::Render::Matrix3x4& matrix)
{
    float x2 = other.CullRect.x2;
    float y2 = other.CullRect.y2;
    float y1 = other.CullRect.y1;
    float x1 = other.CullRect.x1;
    CullRect.x1 = x1;
    CullRect.y1 = y1;
    CullRect.x2 = x2;
    CullRect.y2 = y2;

    Mat3D.M[0][0] = matrix.M[0][0];
    Mat3D.M[0][1] = matrix.M[0][1];
    Mat3D.M[0][2] = matrix.M[0][2];
    Mat3D.M[0][3] = matrix.M[0][3];
    Mat3D.M[1][0] = matrix.M[1][0];
    Mat3D.M[1][1] = matrix.M[1][1];
    Mat3D.M[1][2] = matrix.M[1][2];
    Mat3D.M[1][3] = matrix.M[1][3];
    Mat3D.M[2][0] = matrix.M[2][0];
    Mat3D.M[2][1] = matrix.M[2][1];
    Mat3D.M[2][2] = matrix.M[2][2];
    Mat3D.M[2][3] = matrix.M[2][3];

    Mat.M[0][0] = Render_Matrix2x4_Identity;
    Mat.M[0][1] = DAT_1436d4304;
    Mat.M[0][2] = DAT_1436d4308;
    Mat.M[0][3] = DAT_1436d430c;
    Mat.M[1][0] = DAT_1436d4310;
    Mat.M[1][1] = DAT_1436d4314;
    Mat.M[1][2] = DAT_1436d4318;
    Mat.M[1][3] = DAT_1436d431c;

    Cx.M[0] = other.Cx.M[0];
    Cx.M[1] = other.Cx.M[1];
    Cx.M[2] = other.Cx.M[2];
    Cx.M[3] = other.Cx.M[3];

    viewState = other.viewState;
    projState = other.projState;

    bRecomputeViewProj = other.bRecomputeViewProj;

    ViewProj.M[0][0] = other.ViewProj.M[0][0];
    ViewProj.M[0][1] = other.ViewProj.M[0][1];
    ViewProj.M[0][2] = other.ViewProj.M[0][2];
    ViewProj.M[0][3] = other.ViewProj.M[0][3];
    ViewProj.M[1][0] = other.ViewProj.M[1][0];
    ViewProj.M[1][1] = other.ViewProj.M[1][1];
    ViewProj.M[1][2] = other.ViewProj.M[1][2];
    ViewProj.M[1][3] = other.ViewProj.M[1][3];
    ViewProj.M[2][0] = other.ViewProj.M[2][0];
    ViewProj.M[2][1] = other.ViewProj.M[2][1];
    ViewProj.M[2][2] = other.ViewProj.M[2][2];
    ViewProj.M[2][3] = other.ViewProj.M[2][3];
    ViewProj.M[3][0] = other.ViewProj.M[3][0];
    ViewProj.M[3][1] = other.ViewProj.M[3][1];
    ViewProj.M[3][2] = other.ViewProj.M[3][2];
    ViewProj.M[3][3] = other.ViewProj.M[3][3];
}
}   // namespace f4m_14235f1f0

// @f4 0x14235f3b0
// Scaleform::Render::TransformArgs::TransformArgs   render_treecachenode.h:152
namespace f4m_14235f3c0 {
// src: PC_PDB_2019 0x14235f3c0 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::TransformArgs::TransformArgs(const Rect<float>&, const Matrix2x4<float>&, const Matrix3x4<float>&,
// const Cxform&) (symbols file)

namespace Scaleform {
namespace Render {

// Rect<float>
struct RectF14235f3c0
{
    float x1, y1, x2, y2;

    RectF14235f3c0(const RectF14235f3c0& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    void SetRect(float l, float t, float r, float b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};

// Matrix2x4<float>
struct Matrix2F14235f3c0
{
    float M[2][4];
};

// Matrix3x4<float>
struct Matrix3F14235f3c0
{
    float M[3][4];
};

// Matrix4x4<float> (left uninitialised here)
struct Matrix4F14235f3c0
{
    float M[4][4];
};

// Cxform: SIMD-aligned colour transform.
struct Cxform14235f3c0
{
    __m128 M[2];
};

// src: RTTI
struct TransformArgs
{
    TransformArgs(const RectF14235f3c0& cullRect, const Matrix2F14235f3c0& mat, const Matrix3F14235f3c0& mat3D,
                  const Cxform14235f3c0& cx);

    RectF14235f3c0 CullRect;            // 00
    Matrix3F14235f3c0 Mat3D;            // 10
    const void* pViewProj;              // 40
    const void* pPerspective;           // 48
    Matrix4F14235f3c0 ViewProj;         // 50
    bool ViewProjValid;                 // 90
    uint8_t unk91[0xf];                 // 91
    Matrix2F14235f3c0 Mat;              // A0
    Cxform14235f3c0 Cx;                 // C0
};

TransformArgs::TransformArgs(const RectF14235f3c0& cullRect, const Matrix2F14235f3c0& mat, const Matrix3F14235f3c0& mat3D,
                             const Cxform14235f3c0& cx)
    : CullRect(cullRect), Mat3D(mat3D), pViewProj(0), pPerspective(0), ViewProjValid(false), Mat(mat), Cx(cx)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14235f3c0

// @f4 0x14235f4b0
// Scaleform::Render::TreeCacheMeshBase::TreeCacheMeshBase   render_treecachenode.cpp:2026
namespace f4m_14235f4c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned short m48; // +0x48
    unsigned short m4a; // +0x4a
    int m4c; // +0x4c
    void* m50; // +0x50
    uint8_t pad58[0x8];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, Object2*, void*);
};

extern unsigned char DAT_142f00180[];
extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];

Object* Render_TreeCacheMeshBase_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, unsigned short apArg5)
{
    apArg1->m20 = apArg2;
    apArg1->m18 = 0;
    apArg1->m28 = apArg4;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m4a)[0] = apArg5;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x7e0000;
    apArg1->m50 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_142f00180;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    Object3* hoist1 = apArg3->m0;
    apArg1->m88 = hoist1;
    Object3* value = hoist1;
    void* hoist0 = apArg3->m8;
    apArg1->m90 = hoist0;
    value->vf1(hoist0, apArg3, apArg4);
    (&apArg1->m98)[0] = 0;
    apArg1->ma8 = apArg1;
    apArg1->ma0 = 0;
    (&apArg1->mb0)[0] = MatrixPoolImpl_HMatrix_NullHandle;
    return apArg1;
}
}   // namespace f4m_14235f4c0

// @f4 0x14235f5c0
// Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::~FixedSizeArray<Scaleform::Render::Rect2F>   render_treecachenode.h:641
namespace f4m_14235f5d0 {
class DispatchInterface14235f5d0_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Render_FixedSizeArray_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x420);
    *reinterpret_cast<uint64_t*>(arg1 + 0x410) = 0;
    if (value1 == (arg1 + 0xf & 0xfffffffffffffff0ULL)) {
        return (arg1 + 0xf & 0xfffffffffffffff0ULL);
    }
    const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
    return reinterpret_cast<DispatchInterface14235f5d0_29*>(value3)->Invoke(value1);
}
}   // namespace f4m_14235f5d0

// @f4 0x14235f5f0
// Scaleform::Render::BundleEntry::~BundleEntry   render_bundle.h:581
namespace f4m_14235f600 {
struct ScaleformResource
{
    const void* dispatch;
    uint32_t referenceCount;
};

struct ResourceEntry;
struct StorageOwner;

struct StorageDispatch
{
    void (*operations[2])();
    void (*release)(StorageOwner* owner, void* storage);
};

struct StorageOwner
{
    const StorageDispatch* dispatch;
};

void Scaleform_RefCountNTSImpl_Release(ScaleformResource* resource);

struct ResourceReference
{
    ScaleformResource* resource;

    void Retain() const
    {
        ++resource->referenceCount;
    }

    void Release() const
    {
        if (resource)
        {
            Scaleform_RefCountNTSImpl_Release(resource);
        }
    }
};

struct ResourceEntry
{
    std::aligned_storage<0x18, 8>::type entryState;
    StorageOwner* owner;
    void* storage;
    ResourceReference reference;
};

void Render_Bundle_RemoveEntry(ScaleformResource* resource, ResourceEntry* entry);

void Render_BundleEntry_dtor(ResourceEntry* entry)
{
    if (entry->reference.resource)
    {
        entry->reference.Retain();
        ResourceReference retained = entry->reference;
        Render_Bundle_RemoveEntry(retained.resource, entry);
        retained.Release();
    }
    entry->reference.Release();
    entry->owner->dispatch->release(entry->owner, entry->storage);
}
}   // namespace f4m_14235f600

// @f4 0x14235f7b0
// Scaleform::Render::TreeCacheNode::~TreeCacheNode   render_treecachenode.cpp:53
namespace f4m_14235f7c0 {
extern "C" void* DAT_142f00110;
extern "C" void Render_TreeCacheNode_RemoveFromParent(void* self);
extern "C" void Render_CacheEffectChain_dtor(void* self);

struct Cls_14235f7c0 {
    void* vtable;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" void Render_TreeCacheNode_dtor(Cls_14235f7c0* self)
{
    self->vtable = &DAT_142f00110;
    void* p = self->unk08;
    if (p != nullptr) {
        void* a = self->unk10;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(p) + 0x10) = a;
        void* d = self->unk10;
        void* b = self->unk08;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(d) + 8) = b;
        self->unk08 = reinterpret_cast<void*>(0xffffffffffffffffULL);
        self->unk10 = reinterpret_cast<void*>(0xffffffffffffffffULL);
    } else {
        void* q = self->unk30;
        if (q != nullptr) {
            *reinterpret_cast<void**>(static_cast<uint8_t*>(q) + 0x40) = nullptr;
            *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(q) + 0x4a) &= 0xffef;
        }
    }
    void* r = self->unk40;
    if (r != nullptr) {
        Render_TreeCacheNode_RemoveFromParent(r);
    }
    Render_CacheEffectChain_dtor(&self->unk38);
}
}   // namespace f4m_14235f7c0

// @f4 0x14235f910
// Scaleform::Render::TreeCacheRoot::AddToDepthUpdate   render_treecachenode.cpp:1721
namespace f4m_14235f920 {
namespace Scaleform { namespace Render {

class TreeCacheNode
{
public:
    char pad00[0x48];
    unsigned short Depth;               // 0x48
    unsigned short pad4a;
    unsigned int UpdateFlags;           // 0x4c
    TreeCacheNode* pNextUpdate;         // 0x50
};

template <class T>
class DepthUpdateArrayPOD
{
public:
    void Link(unsigned int depth, T* pnext, T pnode);
    char data[0x38];
};

class TreeCacheRoot
{
public:
    void AddToDepthUpdate(TreeCacheNode* pnode, unsigned int flags);

    char pad00[0xb8];
    TreeCacheNode* pUpdateList;                         // 0xb8
    bool DepthUpdatesChained;                           // 0xc0
    char pad41[7];
    DepthUpdateArrayPOD<TreeCacheNode*> DepthUpdates;   // 0xc8
};

// src: PC_PDB_2019 0x14235f920
void TreeCacheRoot::AddToDepthUpdate(TreeCacheNode* pnode, unsigned int flags)
{
    if (!(pnode->UpdateFlags & 0x80000000u))
    {
        if (DepthUpdatesChained)
        {
            DepthUpdates.Link(pnode->Depth, &pnode->pNextUpdate, pnode);
        }
        else
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
        }
        flags |= 0x80000000u;
    }
    pnode->UpdateFlags |= flags;
}

}}
}   // namespace f4m_14235f920

// @f4 0x14235f990
// Scaleform::Render::TreeCacheRoot::AddToUpdate   render_treecachenode.cpp:1709
namespace f4m_14235f9a0 {
struct DirtyNode
{
    uint8_t unk00[0x4c];
    uint32_t flags;
    DirtyNode* nextDirty;
};

struct DirtyList
{
    uint8_t unk00[0xb8];
    DirtyNode* firstDirty;

    void Render_TreeCacheRoot_AddToUpdate(DirtyNode* node, uint32_t changes);
};

// Marks the node with the given change bits; the first time, it is also linked into the dirty list.
void DirtyList::Render_TreeCacheRoot_AddToUpdate(DirtyNode* node, uint32_t changes)
{
    if (!(node->flags & 0x80000000)) {
        changes |= 0x80000000;
        node->nextDirty = firstDirty;
        firstDirty = node;
    }
    node->flags |= changes;
}
}   // namespace f4m_14235f9a0

// @f4 0x14235f9c0
// Scaleform::Render::BundleEntryRange::Append   render_bundle.h:475
namespace f4m_14235f9d0 {
struct List_14235f9d0 {
    void* head;
    void* tail;
    uint32_t count;
};

extern "C" void Render_BundleEntryRange_Append(List_14235f9d0* self, List_14235f9d0* other)
{
    void* head = other->head;
    if (head != nullptr) {
        if (self->head != nullptr) {
            *reinterpret_cast<void**>(self->tail) = head;
            self->tail = other->tail;
            self->count += other->count;
            return;
        }
        self->head = head;
        self->tail = other->tail;
        self->count += other->count;
    }
}
}   // namespace f4m_14235f9d0

// @f4 0x1423601a0
// Scaleform::Render::TreeCacheNode::CalcCxform   render_treecachenode.cpp:832
namespace f4m_1423601b0 {
// src: PC_PDB_2019 0x1423601b0
// void Scaleform::Render::TreeCacheNode::CalcCxform(Scaleform::Render::Cxform& dest) const

namespace Scaleform
{
namespace Render
{

__declspec(align(16)) class Cxform
{
public:
	float M[8];    // 32 bytes

	void Prepend(const Cxform& other);
};

class TreeNode
{
public:
	unsigned char Pad0[0x0a];
	unsigned short Flags;        // +0x0a
	unsigned char Pad1[0x50 - 0x0c];
	Cxform NodeCxform;           // +0x50
};

class TreeCacheRoot;
class Renderer2DImpl;
class CacheEffectChain;

class TreeCacheNode
{
public:
	unsigned char Base0[0x18];       // +0x00
	TreeCacheRoot* pRoot;            // +0x18
	TreeNode* pNode;                 // +0x20
	Renderer2DImpl* pRenderer2D;     // +0x28
	TreeCacheNode* pParent;          // +0x30

	void CalcCxform(Cxform& dest) const;
};

// Scaleform's paged handle table: the page base is the pointer rounded down to
// 4 KB, the slot index is (offset - 0x38) / 56, and the table of slots hangs off
// the descriptor stored at page + 0x28, with 0x28 bytes of header before the
// entries.
struct SlotTable
{
	unsigned char Pad[0x28];
	void* Slots[1];
};

inline TreeNode* ResolveNode(TreeNode* p)
{
	unsigned __int64 uiPage = (unsigned __int64)p & ~(unsigned __int64)0xfff;
	unsigned int uiIndex = (unsigned int)(((char*)p - (char*)uiPage - 0x38) / 56);
	return (TreeNode*)((unsigned __int64)(*(SlotTable**)((unsigned char*)uiPage + 0x28))->Slots[uiIndex] & ~(unsigned __int64)1);
}

} // namespace Render
} // namespace Scaleform

void Scaleform::Render::TreeCacheNode::CalcCxform(Scaleform::Render::Cxform& dest) const
{
	dest = ResolveNode(pNode)->NodeCxform;

	for (TreeCacheNode* p = pParent; p != 0; p = p->pParent)
	{
		bool bNoBlend = ((ResolveNode(p->pNode)->Flags >> 10) & 1) != 0;
		if (bNoBlend)
			break;

		dest.Prepend(ResolveNode(p->pNode)->NodeCxform);
	}
}
}   // namespace f4m_1423601b0

// @f4 0x142360330
// Scaleform::Render::TreeCacheNode::CalcViewMatrix   render_treecachenode.cpp:766
namespace f4m_142360340 {
void Render_Matrix2x4_Append(uint64_t, uint64_t);

void Render_TreeCacheNode_CalcViewMatrix(int64_t argument1,uint32_t *argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x30);

  value2 = *(uint64_t *)(argument1 + 0x20) & 0xfffffffffffff000;

  value2 = *(uint64_t *)

           (*(int64_t *)(value2 + 0x28) + 0x28 +

           ((int64_t)((*(uint64_t *)(argument1 + 0x20) - value2) + -0x38) / 0x38 & 0xffffffffU) * 8)

          & 0xfffffffffffffffe;

  *argument2 = *(uint32_t *)(value2 + 0x10);

  argument2[1] = *(uint32_t *)(value2 + 0x14);

  argument2[2] = *(uint32_t *)(value2 + 0x18);

  argument2[3] = *(uint32_t *)(value2 + 0x1c);

  argument2[4] = *(uint32_t *)(value2 + 0x20);

  argument2[5] = *(uint32_t *)(value2 + 0x24);

  argument2[6] = *(uint32_t *)(value2 + 0x28);

  argument2[7] = *(uint32_t *)(value2 + 0x2c);

  for (; value1 != 0; value1 = *(int64_t *)(value1 + 0x30)) {

    value2 = *(uint64_t *)(value1 + 0x20) & 0xfffffffffffff000;

    Render_Matrix2x4_Append((uint64_t)(argument2),(uint64_t)((*(uint64_t *)

                            (*(int64_t *)(value2 + 0x28) + 0x28 +

                            ((int64_t)((*(uint64_t *)(value1 + 0x20) - value2) + -0x38) / 0x38 &

                            0xffffffffU) * 8) & 0xfffffffffffffffe) + 0x10));

  }

  return;

}
}   // namespace f4m_142360340

// @f4 0x142360910
// Scaleform::Render::TreeCacheRoot::ChainUpdatesByDepth   render_treecachenode.cpp:1693
namespace f4m_142360920 {
struct PoolNode {
    uint8_t unk00[0x48];
    uint16_t index;
    uint8_t unk4a[6];
    PoolNode* next;
};

struct NodeTable {
    PoolNode** data;
    uint32_t count;
    uint32_t capacity;
};

bool Render_DepthUpdateArrayPOD_grow(NodeTable* table, uint32_t capacity);

struct NodeManager {
    void Render_TreeCacheRoot_ChainUpdatesByDepth();

    uint8_t unk00[0xb8];
    PoolNode* pending;
    bool dirty;
    uint8_t unkc1[7];
    NodeTable table;
};

// Moves every pending node into its table slot.
void NodeManager::Render_TreeCacheRoot_ChainUpdatesByDepth() {
    PoolNode* node = pending;
    pending = 0;
    if (node) {
        NodeTable* nodes = &table;
        do {
            uint32_t index = node->index;
            PoolNode* following = node->next;
            if (index < nodes->capacity || Render_DepthUpdateArrayPOD_grow(nodes, index + 1)) {
                node->next = nodes->data[index];
                nodes->data[index] = node;
                if (nodes->count < index + 1) {
                    nodes->count = index + 1;
                }
            }
            node = following;
        } while (node);
    }
    dirty = true;
}
}   // namespace f4m_142360920

// @f4 0x142360c40
// Scaleform::Render::TreeCacheRoot::Draw   render_treecachenode.cpp:2000
namespace f4m_142360c50 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20(__int64, __int64);
};

void Render_HAL_BeginDisplay(__int64, __int64, __int64);
void Render_HAL_EndDisplay(__int64);

void Render_TreeCacheRoot_Draw(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    unsigned int value;
    __int64 value2;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    unsigned int value3;
    __int64 ptr4;
    __int64 value4;
    int value5;
    __int64 value6;
    __int64 ptr5;
    __int64 value7;
    __int64 ptr6;
    value = *(unsigned short*)((char*)obj + 0x4a);
    if (((unsigned char)(unsigned int)(unsigned char)value & 3) != 1) {
        if (((unsigned char)value & 64) == 0) goto done;
    }
    value2 = *(__int64*)((char*)obj + 0x20);
    ptr = value2 & -4096;
    ptr2 = *(__int64*)((char*)*(__int64*)((char*)ptr + 0x28) + (__int64)(unsigned int)((value2 - ptr - 56) / 56) * 8 + 40) & -2;
    ptr3 = ptr2 + 160;
    if (*(int*)ptr3 != 0) {
        if (*(int*)((char*)ptr3 + 4) != 0) {
            value3 = *(int*)((char*)ptr2 + 0xcc);
            ptr4 = *(__int64*)((char*)obj + 0x28);
            value4 = (__int64)&value5;
            value5 = value3;
            Render_HAL_BeginDisplay(*(__int64*)((char*)ptr4 + 0x50), value4, ptr3);
        }
    }
    value6 = *(__int64*)((char*)obj + 0x80);
    ptr5 = *(__int64*)((char*)obj + 0x28);
    value7 = (__int64)&locals;
    ptr6 = *(__int64*)((char*)ptr5 + 0x50);
    locals.first = value6;
    locals.second = *(__int64*)((char*)obj + 0x88);
    *(__int64*)ptr6;
    ((VObject*)ptr6)->Unk_20(value7, ptr5);
    if (*(int*)ptr3 != 0) {
        if (*(int*)((char*)ptr3 + 4) != 0) {
            Render_HAL_EndDisplay(*(__int64*)((char*)*(__int64*)((char*)obj + 0x28) + 0x50));
        }
    }
    done:
    return;
}
}   // namespace f4m_142360c50

// @f4 0x142360e10
// Scaleform::Render::BundleEntryRange::GetLength   render_bundle.h:454
namespace f4m_142360e20 {
struct Unk142360E20 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int flags;
};

// Returns the flags word with its top bit cleared.
unsigned int Render_BundleEntryRange_GetLength(Unk142360E20* obj) {
    return (unsigned int)obj->flags & 0x7FFFFFFFu;
}
}   // namespace f4m_142360e20

// @f4 0x142360e30
// Scaleform::Render::TransformArgs::GetMatrix3D   render_treecachenode.h:159
namespace f4m_142360e40 {
namespace Scaleform {
namespace Render {

template<class T>
class Matrix2x4 {
public:
    T M[2][4];
};


template<class T>
class Matrix3x4 {
public:
    T M[3][4];

    void MultiplyMatrix(const Matrix3x4& m1, const Matrix2x4<T>& m2) throw();

    Matrix3x4(const Matrix2x4<T>& m) {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        _mm_store_ps(M[2], _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f));
    }
};

class MatrixState_142360e40 {
public:
    char pad00[0x10];
    Matrix3x4<float> M3D; // +0x10
    char pad40[0x60];
    Matrix2x4<float> M2D; // +0xa0

    void GetMatrix3D_142360e40(unsigned char flags, Matrix3x4<float>* out) const;
};

void MatrixState_142360e40::GetMatrix3D_142360e40(unsigned char flags, Matrix3x4<float>* out) const {
    if (flags & 0x80) {
        if (flags & 0x40) {
            out->MultiplyMatrix(M3D, M2D);
        } else {
            *out = M3D;
        }
    } else {
        *out = Matrix3x4<float>(M2D);
    }
}

}
}
}   // namespace f4m_142360e40

// @f4 0x142360fb0
// Scaleform::Render::TreeCacheContainer::GetNodeData   render_treecachenode.h:448
namespace f4m_142360fc0 {
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}
}   // namespace f4m_142360fc0

// @f4 0x142360ff0
// Scaleform::Render::TreeCacheContainer::GetPatternChain   render_treecachenode.cpp:1633
namespace f4m_142361000 {
// src: PC_PDB_2019 0x142361000 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        class BundleEntry;
        class TreeCacheNode;

        // src: PDB 1.10.155 (enum values)
        enum BundleRangeType
        {
            Range_Empty = 0,
            Range_Invalid = 0x80000000
        };

        // src: PDB 1.10.155 (enum values)
        enum TreeNodeFlags
        {
            NF_Visible = 1,
            NF_Culled = 2,
            NF_PartOfMask = 0x40
        };

        // src: PDB 1.10.155 (enum value)
        enum TreeChangeConstants
        {
            Change_State_Effect_Mask = 0x7e0000
        };

        // src: PDB 1.10.155 (members, Clear, IsEmpty, IsValid, GetLength, StripChainsByDepth)
        class BundleEntryRange
        {
        public:
            void Clear(BundleRangeType type)
            {
                pFirst = pLast = 0;
                Length = type;
            }

            bool IsEmpty() const { return pFirst == 0; }
            bool IsValid() const { return Length != Range_Invalid; }
            unsigned int GetLength() const { return static_cast<unsigned int>(Length & ~Range_Invalid); }

            void StripChainsByDepth(unsigned int depth);

            BundleEntry* pFirst;
            BundleEntry* pLast;
            unsigned long Length;
        };

        // src: PDB 1.10.155 (slots)
        class CacheEffect
        {
        public:
            virtual ~CacheEffect();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void GetRange(BundleEntryRange* chain) = 0;
        };

        // src: PDB 1.10.155 (member, GetRange, UpdateEffects)
        class CacheEffectChain
        {
        public:
            bool GetRange(BundleEntryRange* chain)
            {
                if (pEffect)
                {
                    pEffect->GetRange(chain);
                    return true;
                }
                return false;
            }

            bool UpdateEffects(TreeCacheNode* node, unsigned int changeBits);

            CacheEffect* pEffect;
        };

        // src: PDB 1.10.155 (slots, members, IsDrawn, updateEffectChain)
        class TreeCacheNode
        {
        public:
            virtual ~TreeCacheNode();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknownVirtual040();
            virtual void unknown048();
            virtual bool GetPatternChain(BundleEntryRange* range, unsigned int flags);

            bool IsDrawn() const { return (Flags & (NF_Visible | NF_Culled)) == NF_Visible || (Flags & NF_PartOfMask); }

            void updateEffectChain(BundleEntryRange* range);

            uint8_t unknown008[0x30];
            CacheEffectChain Effects;
            uint8_t unknown040[0x8];
            unsigned short Depth;
            unsigned short Flags;
            unsigned int UpdateFlags;
            uint8_t unknown050[0x20];
        };

        // src: PDB 1.10.155 (base, member, BuildChildPattern)
        class TreeCacheContainer : public TreeCacheNode
        {
        public:
            virtual bool GetPatternChain(BundleEntryRange* range, unsigned int flags);

            void BuildChildPattern(BundleEntryRange* range, unsigned int flags);

            uint8_t unknown070[0x10];
            BundleEntryRange CachedChildPattern;
        };

        bool TreeCacheContainer::GetPatternChain(BundleEntryRange* range, unsigned int flags)
        {
            if (!IsDrawn())
            {
                range->Clear(Range_Empty);
                return false;
            }

            bool chainValid = CachedChildPattern.IsValid();
            unsigned int effectChanges = UpdateFlags & Change_State_Effect_Mask;

            if (chainValid && !effectChanges)
            {
                if (!CachedChildPattern.IsEmpty())
                {
                    if (!Effects.GetRange(range))
                    {
                        *range = CachedChildPattern;
                    }
                    range->StripChainsByDepth(Depth);
                }
            }
            else
            {
                if (chainValid)
                {
                    CachedChildPattern.StripChainsByDepth(Depth);
                }
                else
                {
                    BuildChildPattern(&CachedChildPattern, flags);
                }
                *range = CachedChildPattern;

                if (effectChanges)
                {
                    Effects.UpdateEffects(this, effectChanges);
                    UpdateFlags &= ~Change_State_Effect_Mask;
                }
                if (!CachedChildPattern.IsEmpty())
                {
                    updateEffectChain(range);
                }
            }

            return range->GetLength() != 0;
        }
    }
}
}   // namespace f4m_142361000

// @f4 0x142361140
// Scaleform::Render::TreeCacheMeshBase::GetPatternChain   render_treecachenode.cpp:2076
namespace f4m_142361150 {
struct StreamResult_142361150
{
    void* begin;      
    void* end;        
    uint32_t count;   
};

struct Stream_142361150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;      
    uint16_t unk40;
    uint16_t unk42;
    uint16_t unk44;
    uint16_t unk46;
    uint16_t unk48;
    uint16_t unk4a;   
    uint32_t unk4c;   
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;    
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    uint8_t unk74;
    uint8_t unk75;
    uint8_t unk76;
    uint8_t unk77;
    uint64_t unk78;
    uint16_t unk80;
    uint16_t unk82;
    uint64_t unk88;
    uint64_t unk90;
    void* unk98;      
    uint8_t unkA0;    
};

void Render_CacheEffectChain_UpdateEffects(void* self, Stream_142361150* stream, uint32_t flags);
void Render_TreeCacheNode_updateEffectChain(Stream_142361150* stream, StreamResult_142361150* result);
void Render_BundleEntryRange_StripChainsByDepth(StreamResult_142361150* result, uint16_t value);

bool Render_TreeCacheMeshBase_GetPatternChain(Stream_142361150* stream, StreamResult_142361150* result)
{
    uint16_t flags = stream->unk4a;
    if ((flags & 3) != 1 && (flags & 0x40) == 0)
    {
        result->end = 0;
        result->begin = 0;
        result->count = 0;
        return false;
    }

    uint8_t* buffer = &stream->unk70;
    result->count = 1;
    result->end = buffer;
    result->begin = buffer;

    void* unk38 = stream->unk38;
    stream->unkA0 = 0;

    if (unk38 == 0 && (stream->unk4c & 0x7e0000) == 0)
    {
        void* unk98 = stream->unk98;
        if (unk98 != 0)
            *(uint8_t*)((uint8_t*)unk98 + 0x30) = 1;
        stream->unk78 = 0;
        stream->unk80 = 0;
        return true;
    }

    uint32_t mask = stream->unk4c & 0x7e0000;
    if (mask != 0)
    {
        Render_CacheEffectChain_UpdateEffects(&stream->unk38, stream, mask);
        Render_TreeCacheNode_updateEffectChain(stream, result);
        stream->unk4c &= 0xff81ffff;
    }
    else if (unk38 != 0)
    {
        void** vtable = *(void***)unk38;
        ((void (*)(void*))vtable[5])(unk38);
    }

    Render_BundleEntryRange_StripChainsByDepth(result, stream->unk48);
    return true;
}
}   // namespace f4m_142361150

// @f4 0x142361230
// Scaleform::Render::TreeCacheNode::GetPatternChain   render_treecachenode.h:409
namespace f4m_142361240 {
// A record of two pointers and a 32-bit count.
struct PairAndCount_142361240
{
	void* m_first;         // 00
	void* m_second;        // 08
	unsigned int m_count;  // 10
};

// Clears the record passed second; the first argument is not read.
void Render_TreeCacheNode_GetPatternChain(void* a_unused, PairAndCount_142361240* a_record)
{
	a_record->m_second = 0;
	a_record->m_first = 0;
	a_record->m_count = 0;
}
}   // namespace f4m_142361240

// @f4 0x142361660
// Scaleform::Render::TreeCacheContainer::HandleChanges   render_treecachenode.cpp:1060
namespace f4m_142361670 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheContainer::HandleChanges
// src: PC_PDB_2019 0x142361670

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned short UInt16;

enum
{
    NF_EdgeAA_Mask = 0xc,
    EdgeAA_On = 4,
    EdgeAA_Disable = 0xc,
    EdgeAA_Inherit = 0,
    Change_Matrix = 0x1,
    Change_CxForm = 0x2,
    Change_EdgeAAMode = 0x20,
    Change_ChildInsert = 0x100,
    Change_ChildRemove = 0x200,
    Update_Pattern = 0x01000000,
    Update_InList = 0x80000000
};
typedef unsigned EdgeAAMode;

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
    typedef T ValueType;
    ListNode<B> Root;
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }
    bool IsNull(const ValueType* p) const { return p == (const T*)(const B*)&Root; }
};

class TreeCacheNode;
class TreeNode;
class TreeCacheRoot;

class TreeNodeArray
{
public:
    enum { FixedStoreSize = 2, FirstNodeSize = 2 };
    struct ArrayData
    {
        int       RefCount;
        UPInt     Size;
        TreeNode* pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }

    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

struct Entry
{
    char           pad[0x18];
    TreeCacheNode* pRenderer;
    char           pad1[56 - 0x20];
    inline TreeCacheNode* GetRenderData() const { return pRenderer; }
};
struct EntryData {};
struct SnapshotPage
{
    char       pad[0x28];
    EntryData* pData[1];
    inline EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
struct EntryPage
{
    char          pad[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    char          pad1[8];
    Entry         Entries[1];
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(0x1000 - 1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct NodeData
{
    virtual ~NodeData();
    virtual void NSlot1();
    virtual void NSlot2();
    virtual void NSlot3();
    virtual void NSlot4();
    virtual void NSlot5();
    virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeNode* pnode, UInt16 depth);
    char     pad1[0xa - 0x8];
    UInt16   Flags;
    char     pad2[0x90 - 0xc];
    TreeNodeArray Children;
    inline EdgeAAMode GetEdgeAAMode() const { return Flags & NF_EdgeAA_Mask; }
};

class TreeNode : public Entry
{
public:
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    virtual void CSlot1();
    virtual void CSlot2();
    virtual void CSlot3();
    virtual void CSlot4();
    virtual void HandleChanges(unsigned changeBits);
    virtual void CSlot6();
    virtual void propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void CSlot8();
    virtual void CSlot9();
    virtual void CSlot10();
    virtual bool IsPatternChainValid() const;

    TreeCacheRoot*  pRoot;
    TreeNode*       pNode;
    void*           pRenderer2D;
    TreeCacheNode*  pParent;
    void*           Effects;
    TreeCacheNode*  pMask;
    UInt16          Depth;
    UInt16          Flags;
    unsigned        UpdateFlags;
    TreeCacheNode*  pNextUpdate;
    char            padSort[0x70 - 0x58];

    inline unsigned GetFlags() const { return Flags; }
    inline TreeCacheNode* GetParent() const { return pParent; }
    void RemoveFromParent();

    static EdgeAAMode CalcEdgeAAMode(const NodeData* node, TreeCacheNode* parent)
    {
        return CalcEdgeAAMode(node,
            (EdgeAAMode) (parent ? (parent->GetFlags() & NF_EdgeAA_Mask) : EdgeAA_On));
    }
    static EdgeAAMode CalcEdgeAAMode(const NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
};

class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void HandleChanges(unsigned changeBits);
    inline const NodeData* GetNodeData() const { return pNode->GetDisplayData(); }
};

class TreeCacheRoot : public TreeCacheContainer
{
public:
    char            padRoot[0xb8 - 0x80];
    TreeCacheNode*  pUpdateList;
    void AddToUpdate(TreeCacheNode* pnode, unsigned flags)
    {
        if (!(pnode->UpdateFlags & Update_InList))
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
            flags |= Update_InList;
        }
        pnode->UpdateFlags |= flags;
    }
};

// src: PC_PDB_2019 0x142361670
void TreeCacheContainer::HandleChanges(unsigned changeBits)
{
    if (changeBits & Change_EdgeAAMode)
        propagateEdgeAA(CalcEdgeAAMode(GetNodeData(), GetParent()));

    if (!(changeBits & (Change_ChildInsert|Change_ChildRemove)))
        return;

    bool            change = false;
    const NodeData* pdata = GetNodeData();
    UPInt           childCount = pdata->Children.GetSize();
    unsigned        index;
    TreeCacheNode*  pcache1 = Children.GetFirst();

    for(index = 0; index < childCount; index++)
    {
        TreeNode*      pnode0  = pdata->Children.GetAt(index);
        TreeCacheNode* pcache0 = (TreeCacheNode*)pnode0->GetRenderData();

        if (pcache0 == pcache1)
        {
            pcache1 = pcache1->pNext;
            continue;
        }

        if (!pcache0 || (pcache0->GetParent() != this) || !pcache0->pPrev)
        {
            if (pcache0 && pcache0->GetParent())
            {
                TreeCacheNode* oldParent = pcache0->GetParent();
                pcache0->RemoveFromParent();
                if (oldParent->pRoot)
                    oldParent->pRoot->AddToUpdate(oldParent, Update_Pattern);
            }

            TreeCacheNode* pinserted =
                const_cast<NodeData*>(pnode0->GetDisplayData())->updateCache(this, pcache1->pPrev, pnode0, Depth + 1);

            if (pinserted && pinserted->pRoot)
                pinserted->pRoot->AddToUpdate(pinserted, Change_Matrix | Change_CxForm);
            change = true;

            if (!Children.IsNull(pcache1) && (pcache1->GetParent() != this))
            {
                pcache1 = Children.GetFirst();
                index   = (unsigned)-1;
            }
            continue;
        }

        do {
            TreeCacheNode* pcache1Next = pcache1->pNext;
            pcache1->RemoveFromParent();
            pcache1 = pcache1Next;
        } while((pcache1 != pcache0) && !Children.IsNull(pcache1));

        change = true;
        index--;
    }

    while (!Children.IsNull(pcache1))
    {
        TreeCacheNode* pcache1Next = pcache1->pNext;
        pcache1->RemoveFromParent();
        pcache1 = pcache1Next;
        change = true;
    }

    if (change && IsPatternChainValid())
    {
        pRoot->AddToUpdate(this, Update_Pattern);
    }
}

}}
}   // namespace f4m_142361670

// @f4 0x1423619e0
// Scaleform::Render::TreeCacheRoot::HandleChanges   render_treecachenode.cpp:1741
namespace f4m_1423619f0 {
namespace Scaleform { namespace Render {
template<class T> class Rect { public: T Left, Top, Right, Bottom; };
class Viewport { public: bool GetCullRectF(Rect<float>* rect, bool clip) const; };
struct ShapeData { char pad[0xa0]; Viewport viewport; };
struct SnapshotPage { char pad[0x28]; ShapeData* pData[1]; };
struct EntryPage { char pad[0x28]; SnapshotPage* pSnapshotPage; };
class TreeNode;
class TreeCacheNode { public: virtual void vslot0() {} char pad08[0x18]; TreeNode* pNode; };
class TreeCacheContainer : public TreeCacheNode { public: char pad28[0x70]; virtual void HandleChanges(unsigned changeBits); };
class TreeCacheRoot : public TreeCacheContainer {
public:
    char pad98[8]; Rect<float> ViewCullRect; bool ViewValid;
    virtual void HandleChanges(unsigned changeBits);
    
    ShapeData* dataA() const {
        EntryPage* page = (EntryPage*)((uintptr_t)pNode & ~0xFFFull);
        unsigned int index = (unsigned int)(((int64_t)pNode - (int64_t)page - 0x38) / 56);
        return (ShapeData*)(((uintptr_t)page->pSnapshotPage->pData[index]) & ~1ULL);
    }
    ShapeData* dataB() const {
        uintptr_t node = (uintptr_t)pNode;
        EntryPage* page = (EntryPage*)((node >> 12) << 12);
        unsigned int index = (unsigned int)(((int64_t)node - (int64_t)page - 0x38) / 56);
        return (ShapeData*)(((uintptr_t)page->pSnapshotPage->pData[index]) & ~1ULL);
    }

};
void TreeCacheRoot::HandleChanges(unsigned changeBits) // src: PC_PDB_2019 0x1423619f0
{
    if (changeBits & 0x1000) {
        if (dataA()) ViewValid = dataB()->viewport.GetCullRectF(&ViewCullRect, false);
    }
    TreeCacheContainer::HandleChanges(changeBits & ~0x1000u);
}
} }
}   // namespace f4m_1423619f0

// @f4 0x142361ab0
// Scaleform::Render::TreeCacheContainer::HandleRemoveNode   render_treecachenode.cpp:1166
namespace f4m_142361ac0 {
struct Notifier {
    void** vtable;
};

struct ListNode {
    void** vtable;
    void* prev;
    ListNode* next;
};

struct ListLink {
    void* head;
    ListNode* first;
};

struct Owner {
    void* word0;
    void* word1;
    void* word2;
    void* cleared;
    void* word4;
    void* word5;
    void* word6;
    void* word7;
    Notifier* notifier;
    void* word9;
    void* word10;
    void* word11;
    void* word12;
    void* word13;
    ListLink list;
    void* data;
    void* size;
    uint32_t capacity;
};

struct ListIter {
    ListNode* cur;
    ListLink* list;
    ListIter(ListLink* l) : cur(l->first), list(l) {}
    ListNode* End() const { return list ? (ListNode*)((uint8_t*)list - 8) : 0; }
};

// Render_TreeCacheContainer_HandleRemoveNode: releases the notifier and destroys every list node.
void Render_TreeCacheContainer_HandleRemoveNode(Owner* self)
{
    self->cleared = 0;
    if (self->notifier)
        ((void (*)(Notifier*))self->notifier->vtable[3])(self->notifier);
    self->size = 0;
    self->data = 0;
    self->capacity = 0x80000000;
    ListIter it(&self->list);
    while (it.cur != it.End()) {
        ((void (*)(ListNode*))it.cur->vtable[3])(it.cur);
        it.cur = it.cur->next;
    }
}
}   // namespace f4m_142361ac0

// @f4 0x142361c40
// Scaleform::Render::FixedSizeArrayRect2F::Intersects   render_treecachenode.cpp:1312
namespace f4m_142361c50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, FixedSizeArrayRect2F::Intersects
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_SIMD_SSE.h (InstructionSet), Src/Render/Render_TreeCacheNode.h (FixedSizeArray)
// src: PC_PDB_2019 0x142361c50

extern "C" {
    extern unsigned int DAT_146591bd0;
    extern __m128 DAT_146591a60;
    extern __m128 c0000;
    extern __m128 DAT_1438a04c0;
    extern __m128 c1100;
    extern __m128 DAT_143871870;
    extern __m128 c0011;
}

namespace Scaleform {

typedef unsigned __int64 UPInt;

namespace SIMD { namespace SSE {

typedef __m128 Vector4f;
typedef __m128i Vector4i;

class InstructionSet
{
public:
    static Vector4f LoadAligned( const float * p )
    {
        return _mm_load_ps(p);
    }

    template <int f0, int f1, int f2, int f3>
    static Vector4f Shuffle( Vector4f r0, Vector4f r1 )
    {
        return _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(f3, f2, f1, f0));
    }

    static Vector4f And( Vector4f r0, Vector4f r1 )
    {
        return _mm_and_ps(r0, r1);
    }

    static Vector4f Or( Vector4f r0, Vector4f r1 )
    {
        return _mm_or_ps(r0, r1);
    }

    static Vector4f CompareGE( Vector4f r0, Vector4f r1 )
    {
        return _mm_cmpge_ps(r0, r1);
    }

    static bool CompareEQ_All( Vector4f r0, Vector4f r1 )
    {
        Vector4f result = _mm_cmpeq_ps(r0,r1);
        return (_mm_movemask_ps(result) & 0xF) == 0xF;
    }
};

}
typedef SSE::InstructionSet IS;
typedef SSE::Vector4f Vector4f;
}

namespace Render {

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};
template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

template<class T>
struct Rect : public RectData<T>
{
    inline bool IsEmpty() const    { return (this->x1 >= this->x2) || (this->y1 >= this->y2); }
};
typedef Rect<float> RectF;

struct Rect2F
{
    SIMD::Vector4f r0;
    SIMD::Vector4f r1;
};

template<class C>
class FixedSizeArray
{
protected:
    enum { DefSize = 32 };
    char DataReserve[DefSize * sizeof(C) + 16];
    UPInt Size;
    UPInt Reserve;
    C*    pData;
public:
    UPInt GetSize() const { return Size; }
    C& operator [] (UPInt index)             { return pData[index]; }
    const C& operator [] (UPInt index) const { return pData[index]; }
};

class FixedSizeArrayRect2F : private FixedSizeArray<Rect2F>
{
    bool HalfRect;
public:
    bool Intersects(const RectF& bounds);
};

bool FixedSizeArrayRect2F::Intersects(const RectF& bounds)
{
    using namespace Scaleform::SIMD;
    if (!bounds.IsEmpty())
    {
        if ((DAT_146591bd0 & 1) == 0)
        {
            DAT_146591bd0 |= 1;
            c0000 = DAT_146591a60;
        }
        if ((DAT_146591bd0 & 2) == 0)
        {
            DAT_146591bd0 |= 2;
            c1100 = DAT_1438a04c0;
        }
        if ((DAT_146591bd0 & 4) == 0)
        {
            DAT_146591bd0 |= 4;
            c0011 = DAT_143871870;
        }

        Vector4f bound_y2x2y1x1 = IS::LoadAligned(&bounds.x1);
        Vector4f b_y1x1y1x1 = IS::Shuffle<0,1,0,1>(bound_y2x2y1x1, bound_y2x2y1x1);
        Vector4f b_y2x2y2x2 = IS::Shuffle<2,3,2,3>(bound_y2x2y1x1, bound_y2x2y1x1);

        UPInt i = 0;
        UPInt count = GetSize();
        if (HalfRect)
            count--;

        for (; i<count; i++)
        {
            Rect2F* pr = &operator[](i);
            Vector4f r1_y1x1_r0_y1x1 = pr->r0;
            Vector4f r1_y2x2_r0_y2x2 = pr->r1;

            Vector4f compare0 = IS::CompareGE(r1_y1x1_r0_y1x1, b_y2x2y2x2);
            Vector4f compare1 = IS::CompareGE(b_y1x1y1x1, r1_y2x2_r0_y2x2);
            Vector4f compare2 = IS::Or(compare0, compare1);

            if ( IS::CompareEQ_All( IS::And(compare2, c1100), c0000) ||
                 IS::CompareEQ_All( IS::And(compare2, c0011), c0000) )
            {
                return true;
            }
        }

        if (HalfRect)
        {
            Rect2F* pr = &operator[](i);
            Vector4f r1_y1x1_r0_y1x1 = pr->r0;
            Vector4f r1_y2x2_r0_y2x2 = pr->r1;

            Vector4f compare0 = IS::CompareGE(r1_y1x1_r0_y1x1, b_y2x2y2x2);
            Vector4f compare1 = IS::CompareGE(b_y1x1y1x1, r1_y2x2_r0_y2x2);
            Vector4f compare2 = IS::Or(compare0, compare1);
            if ( IS::CompareEQ_All( IS::And(compare2, c1100), c0000) )
                return true;
        }
    }
    return false;
}

}}
}   // namespace f4m_142361c50

// @f4 0x142361e50
// Scaleform::Render::TreeCacheContainer::IsPatternChainValid   render_treecachenode.cpp:1675
namespace f4m_142361e60 {
bool Render_TreeCacheContainer_IsPatternChainValid(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x90) != 0x80000000u;
}
}   // namespace f4m_142361e60

// @f4 0x142361ee0
// Scaleform::Render::SortKey::MatchSingleItemOverlap   render_bundle.h:289
namespace f4m_142361ef0 {
struct Target
{
    uint8_t unknown000[0xc];
    uint32_t unknown00c;
};

struct Entry
{
    Target* unknown000;
    uint64_t unknown008;
};

bool Render_SortKey_MatchSingleItemOverlap(Entry* left, Entry* right)
{
    Target* target = left->unknown000;
    uint32_t flags = target->unknown00c;
    if (flags & 0x8000)
        return false;
    return left->unknown008 == right->unknown008 && target == right->unknown000 && (flags & 0x4000) != 0;
}
}   // namespace f4m_142361ef0

// @f4 0x142361f10
// Scaleform::Render::BundleEntryRangeMatcher::MergeMatchingChains   render_bundle.h:525
namespace f4m_142361f20 {
void Render_BundleEntryRangeMatcher_Match(void* first, void* second, const uint32_t* value);  // takes the value by address

// src: reasoned name (one instance of a template). Passes the value to 0x14081f940 by address.
void Render_BundleEntryRangeMatcher_MergeMatchingChains(void* first, void* second, uint32_t value)
{
    Render_BundleEntryRangeMatcher_Match(first, second, &value);
}
}   // namespace f4m_142361f20

// @f4 0x142361f50
// Scaleform::Render::FixedSizeArrayRect2F::PushBack   render_treecachenode.cpp:1284
namespace f4m_142361f60 {
namespace Scaleform {
namespace Render {

template <typename T>
struct RectData {
    T Left;
    T Top;
    T Right;
    T Bottom;
};

template <typename T>
struct Rect : RectData<T> {
};

struct Rect2F {
    float Left;
    float Top;
    float Right;
    float Bottom;
};

struct FixedSizeArrayRect2F {
    char pad0[0x410];
    size_t count;
    size_t capacity;
    Rect2F* data;
    bool HalfRect;

    void PushBack(Rect<float> const& r);
};

}
}

extern "C" bool Render_FixedSizeArray_grow(Scaleform::Render::FixedSizeArrayRect2F* obj, size_t n);

// src: PC_PDB_2019 0x142361f60
void Scaleform::Render::FixedSizeArrayRect2F::PushBack(Scaleform::Render::Rect<float> const& r)
{
    if (HalfRect) {
        __m128* p = reinterpret_cast<__m128*>(data) + (count - 1) * 2;
        __m128 a = p[0];
        __m128 b = p[1];
        __m128 x = *reinterpret_cast<const __m128*>(&r);
        p[0] = _mm_shuffle_ps(a, x, 0x44);
        p[1] = _mm_shuffle_ps(b, x, 0xe4);
        HalfRect = false;
        return;
    }

    if (count == capacity) {
        Render_FixedSizeArray_grow(this, count + count);
    }

    size_t idx = count;
    __m128* p = reinterpret_cast<__m128*>(data) + idx * 2;
    count = idx + 1;
    __m128 x = *reinterpret_cast<const __m128*>(&r);
    __m128 a = x;
    __m128 b = x;
    a = _mm_shuffle_ps(a, p[0], 0xe4);
    b = _mm_shuffle_ps(b, p[1], 0xee);
    p[0] = a;
    p[1] = b;
    HalfRect = true;
}
}   // namespace f4m_142361f60

// @f4 0x142362010
// Scaleform::Render::TreeCacheNode::RemoveFromParent   render_treecachenode.cpp:154
namespace f4m_142362020 {
struct Node_142362020
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(int arg);
    virtual void unk30(int arg);

    Node_142362020* prev;        
    Node_142362020* next;        
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    Node_142362020* owner;       
    uint64_t unk38;
    uint64_t unk40;
    uint16_t unk48;
    uint16_t flags;              
};

void Render_TreeCacheNode_RemoveFromParent(Node_142362020* node)
{
    Node_142362020* prev = node->prev;
    if (prev != 0)
    {
        prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = (Node_142362020*)-1;
        node->next = (Node_142362020*)-1;
    }
    else
    {
        Node_142362020* owner = node->owner;
        if (owner != 0)
        {
            owner->unk40 = 0;
            owner->flags &= 0xffef;
            node->flags &= 0xffdf;
        }
    }

    node->prev = 0;
    node->next = 0;
    node->owner = 0;
    node->unk48 = 0;

    if (node->flags & 0x40)
        node->unk28(0);
    if (node->flags & 0x80)
        node->unk30(0);

    node->unk18();
}
}   // namespace f4m_142362020

// @f4 0x142362120
// Scaleform::Render::TransformArgs::SetViewProj   render_treecachenode.h:202
namespace f4m_142362130 {
// src: PC_PDB_2019 0x142362130 (declaration types; members are read and written at byte offsets)

uint8_t* Render_StateBag_GetState(uint8_t*, int32_t);

void Render_TransformArgs_SetViewProj(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* r0;
    uint8_t* r1;
    if (((uint64_t)a2 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x40) = *(uint64_t*)(a2 + 0x40);
        *(uint64_t*)(self + 0x48) = *(uint64_t*)(a2 + 0x48);
        *(uint8_t*)(self + 0x90) = (uint8_t)*(uint8_t*)(a2 + 0x90);
        *(uint32_t*)(self + 0x50) = *(uint32_t*)(a2 + 0x50);
        *(uint32_t*)(self + 0x54) = *(uint32_t*)(a2 + 0x54);
        *(uint32_t*)(self + 0x58) = *(uint32_t*)(a2 + 0x58);
        *(uint32_t*)(self + 0x5c) = *(uint32_t*)(a2 + 0x5c);
        *(uint32_t*)(self + 0x60) = *(uint32_t*)(a2 + 0x60);
        *(uint32_t*)(self + 0x64) = *(uint32_t*)(a2 + 0x64);
        *(uint32_t*)(self + 0x68) = *(uint32_t*)(a2 + 0x68);
        *(uint32_t*)(self + 0x6c) = *(uint32_t*)(a2 + 0x6c);
        *(uint32_t*)(self + 0x70) = *(uint32_t*)(a2 + 0x70);
        *(uint32_t*)(self + 0x74) = *(uint32_t*)(a2 + 0x74);
        *(uint32_t*)(self + 0x78) = *(uint32_t*)(a2 + 0x78);
        *(uint32_t*)(self + 0x7c) = *(uint32_t*)(a2 + 0x7c);
        *(uint32_t*)(self + 0x80) = *(uint32_t*)(a2 + 0x80);
        *(uint32_t*)(self + 0x84) = *(uint32_t*)(a2 + 0x84);
        *(uint32_t*)(self + 0x88) = *(uint32_t*)(a2 + 0x88);
        *(uint32_t*)(self + 0x8c) = *(uint32_t*)(a2 + 0x8c);
    }
    if (((uint64_t)a1 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r0 = Render_StateBag_GetState((a1 + 0x40), (int32_t)(0 + 5));
            v0 = r0;
            v1 = r0;
        } else {
            v0 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xb);
            v1 = 0;
        }
        if (((uint8_t)((uint8_t)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r1 = Render_StateBag_GetState((a1 + 0x40), 6);
            v2 = r1;
            v3 = r1;
        } else {
            v2 = (uint8_t*)(uint16_t)((uint16_t)*(uint16_t*)(a1 + 0xa) >> (uint8_t)0xc);
            v3 = 0;
        }
        if (((uint64_t)v1 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x40) = (uint64_t)v1;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v4 = v1;
        } else {
            v4 = 0;
        }
        if (((uint64_t)v3 != (uint64_t)0)) {
            *(uint64_t*)(self + 0x48) = (uint64_t)v3;
            *(uint8_t*)(self + 0x90) = (uint8_t)0x1;
            v5 = v3;
        } else {
            v5 = 0;
        }
        v6 = a1;
    } else {
        v6 = 0;
    }
}
}   // namespace f4m_142362130

// @f4 0x142362440
// Scaleform::Render::TreeCacheContainer::UpdateBundlePattern   render_treecachenode.cpp:1573
namespace f4m_142362450 {
namespace Scaleform {
namespace Render {

class CacheEffect;
class TreeCacheNode;

class BundleEntry;

class BundleEntryRange {
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}
    explicit BundleEntryRange(uint32_t length) : pFirst(0), pLast(0), Length(length) {}

    uint32_t GetLength() const { return Length & 0x7FFFFFFF; }

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class CacheEffectChain {
public:
    void UpdateBundleChain(BundleEntryRange* chain, BundleEntryRange* maskChain)
    {
        if (pEffect) {
            updateBundleChain(pEffect, chain, maskChain);
        }
    }

    CacheEffect* pEffect;

private:
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* chain, BundleEntryRange* maskChain);
};

class TreeCacheRoot {
public:
    void AddToDepthUpdate(TreeCacheNode* node, uint32_t depthFlag);
};

class TreeCacheNode {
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
    virtual void GetPatternChain(BundleEntryRange* range, uint32_t context);
    virtual bool IsPatternChainNode();

    void AddParentToDepthUpdate()
    {
        if (pRoot && pParent) {
            pRoot->AddToDepthUpdate(pParent, 0x1000000);
        }
    }

    char pad08[0x18 - 0x08];
    TreeCacheRoot* pRoot;
    char pad20[0x30 - 0x20];
    TreeCacheNode* pParent;
    CacheEffectChain Effects;
    TreeCacheNode* pMask;
    char pad48[0x4A - 0x48];
    uint16_t Flags;
    uint32_t UpdateFlags;
    char pad50[0x70 - 0x50];
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateBundlePattern(uint32_t flags);
    void BuildChildPattern(BundleEntryRange* pattern, uint32_t flags);

    char Children[0x10];
    BundleEntryRange CachedChildPattern;
};

// src: PC_PDB_2019 0x142362450
void TreeCacheContainer::UpdateBundlePattern(uint32_t flags)
{
    if (!IsPatternChainNode()) {
        return;
    }

    BundleEntryRange pattern(0x80000000);
    BuildChildPattern(&pattern, flags);
    BundleEntryRange current;
    {
        uint64_t* src = reinterpret_cast<uint64_t*>(&pattern);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&current);
        dst[2] = src[2];
        dst[1] = src[1];
        dst[0] = src[0];
    }

    if (Effects.pEffect && current.pFirst) {
        BundleEntryRange chain = current;
        if (pMask) {
            BundleEntryRange maskChain;
            pMask->GetPatternChain(&maskChain, 0);
            Effects.UpdateBundleChain(&chain, &maskChain);
        } else {
            Effects.UpdateBundleChain(&chain, 0);
        }
    }

    if ((Flags & 3) == 1 || (Flags & 0x40)) {
        if (CachedChildPattern.GetLength() > 8 && pattern.GetLength() > 8 &&
            CachedChildPattern.pFirst == current.pFirst && CachedChildPattern.pLast == current.pLast) {
            if (CachedChildPattern.GetLength() != pattern.GetLength()) {
                if (pParent && pParent->IsPatternChainNode() && !(pParent->UpdateFlags & 0x3000000)) {
                    AddParentToDepthUpdate();
                }
            }
        } else {
            AddParentToDepthUpdate();
        }
    }

    CachedChildPattern = current;
}

}
}
}   // namespace f4m_142362450

// @f4 0x1423625e0
// Scaleform::Render::TreeCacheMeshBase::UpdateBundlePattern   render_treecachenode.cpp:2119
namespace f4m_1423625f0 {
struct Selection_1423625f0
{
    uint64_t first;
    uint64_t second;
    uint32_t count;

    Selection_1423625f0() throw() : first(0), second(0), count(0) {}
};

struct Options_1423625f0
{
    void* source;       // 0x00
    void* target;       // 0x08
    uint32_t mode;      // 0x10

    explicit Options_1423625f0(void* p) throw() { mode = 1; target = p; source = p; }
};

class Handler_1423625f0;

class Target_1423625f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void Collect(Selection_1423625f0* out, int flags);   // 0x50
};

struct Owner_1423625f0
{
    char pad00[0x38];
    Handler_1423625f0* handler;     // 0x38
    Target_1423625f0* target;       // 0x40
    char pad48[0x28];
    char optionsSource[8];          // 0x70

    void Render_TreeCacheMeshBase_UpdateBundlePattern();
};

void Render_CacheEffectChain_updateBundleChain(Handler_1423625f0** self, Handler_1423625f0* handler, Options_1423625f0* options, Selection_1423625f0* selection) throw();

void Owner_1423625f0::Render_TreeCacheMeshBase_UpdateBundlePattern()
{
    if (target && handler)
    {
        Options_1423625f0 options(optionsSource);
        Selection_1423625f0 selection;
        target->Collect(&selection, 0);
        if (handler)
            Render_CacheEffectChain_updateBundleChain(&handler, handler, &options, &selection);
    }
}
}   // namespace f4m_1423625f0

// @f4 0x142362670
// Scaleform::Render::TreeCacheContainer::UpdateChildSubtree   render_treecachenode.cpp:1184
namespace f4m_142362680 {
namespace Scaleform {
namespace Render {
class TreeCacheContainer;
class TreeCacheNode;
class TreeNodeArray;
namespace TreeNode {
class NodeData;
}
}
}
namespace Scaleform {
namespace Render {
class TreeCacheContainer {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth);
};
class TreeCacheNode {
public:
    virtual void UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const *, unsigned short);
};
class TreeNodeArray {
public:
    unsigned __int64 GetSize() const;
};
}
}

// src: PC_PDB_2019 0x142362680
void Scaleform::Render::TreeCacheContainer::UpdateChildSubtree(Scaleform::Render::TreeNode::NodeData const * pdata, unsigned short depth)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pdata;
    uint64_t v1;
    uint64_t _Var2;
    uint8_t *v3;
    uint64_t v4;
    int64_t *v5;
    uint8_t *this_00;
    uint64_t v6;

    ((Scaleform::Render::TreeCacheNode *)((uint8_t *)self))->Scaleform::Render::TreeCacheNode::UpdateChildSubtree((Scaleform::Render::TreeNode::NodeData const *)(a1), depth);
    this_00 = (uint8_t *)(a1 + 0x90);
    v4 = *(uint64_t *)(*(int64_t *)(self + 0x78) + 8);
    v6 = 0;
    _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
    if (_Var2 != 0) {
        do {
            v3 = this_00;
            v1 = *(uint64_t *)((((uint8_t)*this_00 & 1) != 0 ? (uint8_t *)((*(uint64_t *)this_00 & 0xfffffffffffffffe) + 0x10) : v3) + v6 * 8);
            v5 = (int64_t *)(*(uint64_t *)(*(int64_t *)((v1 & 0xfffffffffffff000) + 0x28) + 0x28 + ((int64_t)((v1 - (v1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8) & 0xfffffffffffffffe);
            v4 = (*(uint64_t (**)(int64_t *, uint8_t *, uint64_t, uint64_t, uint16_t))(*v5 + 0x30))(v5,self,v4,v1,depth);
            v6 = v6 + 1;
            _Var2 = ((Scaleform::Render::TreeNodeArray *)(this_00))->GetSize();
        } while (v6 < _Var2);
    }
    return;
}
}   // namespace f4m_142362680

// @f4 0x142362750
// Scaleform::Render::TreeCacheNode::UpdateChildSubtree   render_treecachenode.cpp:192
namespace f4m_142362760 {
namespace Scaleform { namespace Render {

class State;
enum StateType { State_None };

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        uint8_t pad00[0x0a];
        uint16_t Flags;          // 0x0a
        uint8_t pad0c[0x34];
        StateBag States;         // 0x40
    };
};

class TreeCacheNode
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
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth);
    void updateMaskCache(const TreeNode::NodeData* data, unsigned short depth, bool);

    uint8_t pad08[0x28];
    TreeCacheNode* pParent;      // 0x30
    uint8_t pad38[0x10];
    uint16_t Depth;              // 0x48
    uint16_t Flags;              // 0x4a
};

// src: PC_PDB_2019 0x142362760
void TreeCacheNode::UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short depth)
{
    unsigned old = Flags;
    unsigned flags = old ^ (((old << 1) ^ old) & 0x40);
    if (data->States.GetState((StateType)2))
        flags |= 0x80;
    if (pParent)
        flags |= pParent->Flags & 0xc0;
    if ((bool)((data->Flags >> 9) & 1))
        flags |= 0x200;
    Flags = (uint16_t)flags;
    updateMaskCache(data, depth, true);
}

}}
}   // namespace f4m_142362760

// @f4 0x1423627f0
// Scaleform::Render::TreeCacheNode::UpdateInsertIntoParent   render_treecachenode.cpp:93
namespace f4m_142362800 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::UpdateInsertIntoParent
// src: PC_PDB_2019 0x142362800

namespace Scaleform {

typedef unsigned short UInt16;

template<class T> class ListNode
{
public:
    T* pPrev;
    T* pNext;

    void InsertNodeAfter(T* p)
    {
        p->pPrev          = pNext->pPrev;
        p->pNext          = pNext;
        pNext->pPrev      = p;
        pNext             = p;
    }
};

namespace Render {

enum StateType { State_Scale9 = 2 };

enum NodeFlags
{
    NF_MaskNode         = 0x0020,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_EdgeAA_Mask      = 0x000C
};

enum TreeUpdateFlags
{
    Update_InList           = 0x80000000,
    Update_Pattern          = 0x01000000
};

enum EdgeAAMode { EdgeAA_Inherit = 0 };

class State { };
class Scale9State : public State
{
public:
    static StateType GetType_Static() { return State_Scale9; }
};

class StateBag
{
public:
    const State* Render_StateBag_GetState(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(Render_StateBag_GetState(S::GetType_Static()));
    }
    void* pData;
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        char      pad0[0xa];
        UInt16    Flags;
        char      pad1[0x40 - 0xc];
        StateBag  States;

        bool IsMaskNode() const { return (Flags & NF_MaskNode) != 0; }
        template<class S>
        const S* GetState() const { return States.GetState<S>(); }
    };
};

class TreeCacheNode;

class TreeCacheRoot
{
public:
    char           pad[0xb8];
    TreeCacheNode* pUpdateList;

    void AddToUpdate(TreeCacheNode* pnode, unsigned flags);
};

class CacheEffectChain { public: void* p; };

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    TreeCacheRoot*          pRoot;
    void*                   pNode;
    void*                   pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;

    unsigned    GetFlags() const { return Flags; }
    void        SetFlags(unsigned flags) { Flags = (UInt16) flags; }

    TreeCacheNode* GetMask() const { return pMask; }
    void        SetMask(TreeCacheNode* pmask)
    {
        pMask = pmask;
        SetFlags(GetFlags()|0x10);
    }
    void           SetParent(TreeCacheNode* p)  { pParent = p; }
    TreeCacheNode* GetParent() const            { return pParent; }

    virtual ~TreeCacheNode();
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform();
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
    virtual bool    GetPatternChain();
    virtual bool    IsPatternChainValid() const;

    void Render_TreeCacheNode_RemoveFromParent();
    void UpdateInsertIntoParent(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                const TreeNode::NodeData* nodeData, UInt16 depth);
};

inline void TreeCacheRoot::AddToUpdate(TreeCacheNode* pnode, unsigned flags)
{
    if (!(pnode->UpdateFlags & Update_InList))
    {
        pnode->pNextUpdate = pUpdateList;
        pUpdateList = pnode;
        flags |= Update_InList;
    }
    pnode->UpdateFlags |= flags;
}

void TreeCacheNode::UpdateInsertIntoParent(TreeCacheNode* pparent,
                                           TreeCacheNode* pinsert,
                                           const TreeNode::NodeData* nodeData,
                                           UInt16 depth)
{
    TreeCacheNode* oldParent = GetParent();
    if ((oldParent != pparent) ||
        (pinsert && pparent->GetMask() == this) ||
        (!pinsert && pparent->GetMask() != this))
    {
        if (oldParent)
        {
            Render_TreeCacheNode_RemoveFromParent();
            if (oldParent->pRoot && oldParent->IsPatternChainValid())
                oldParent->pRoot->AddToUpdate(oldParent, Update_Pattern);
        }

        if (pinsert)
            pinsert->InsertNodeAfter(this);
        if (nodeData)
        {
            if (nodeData->IsMaskNode())
            {
                if (pparent->GetMask() && (pparent->GetMask() != this))
                    pparent->GetMask()->Render_TreeCacheNode_RemoveFromParent();
                pparent->SetMask(this);
                SetFlags(GetFlags()|NF_MaskNode);
                propagateMaskFlag(NF_PartOfMask);
            }

            unsigned s9flag = pparent->GetFlags() & NF_PartOfScale9;
            if (nodeData->GetState<Scale9State>())
                s9flag |= NF_PartOfScale9;
            propagateScale9Flag(s9flag);

            propagateEdgeAA((EdgeAAMode)(pparent->GetFlags() & NF_EdgeAA_Mask));
        }
        SetParent(pparent);
    }

    Depth = depth;
    pRoot = pparent->pRoot;

    UpdateChildSubtree(nodeData, depth + 1);
}

}}
}   // namespace f4m_142362800

// @f4 0x1423638b0
// Scaleform::Render::VerifyPattern   render_treecachenode.cpp:1517
namespace f4m_1423638c0 {
extern unsigned char DAT_142f00200[];
extern unsigned char DAT_142f00220[];
extern unsigned char DAT_142f00250[];
extern unsigned char DAT_142f00288[];
extern unsigned char DAT_142f002a8[];
extern int BundlePatternFrameId;
__int64 printf_f(__int64, __int64, __int64);
__int64 printf_f(__int64, __int64, __int64, int);
__int64 printf_f(__int64, __int64, int);
__int64 printf_f(__int64, int, __int64, int);

void Scaleform_Render_VerifyPattern(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value2;
    __int64 ptr6;
    __int64 ptr = *(__int64*)obj;
    __int64 value = *(__int64*)((char*)obj + 8);
    unsigned int index = 0;
    if (ptr != 0) {
        do {
            ptr2 = *(__int64*)((char*)ptr + 0x38);
            ptr3 = ptr;
            if (*(__int64*)((char*)ptr2 + 0x18) == 0) {
                ptr4 = printf_f((__int64)DAT_142f00200, ptr, ptr2);
            }
            ptr5 = ptr + 8;
            value2 = 0;
            if (*(__int64*)ptr5 != value2) {
                do {
                    ptr4 = *(__int64*)((char*)ptr3 + 0x38);
                    if (*(__int64*)((char*)ptr4 + 0x18) == 0) {
                        ptr4 = printf_f((__int64)DAT_142f00220, ptr, *(__int64*)((char*)ptr + 0x38), (int)(unsigned int)value2);
                    }
                    ptr3 = *(__int64*)ptr5;
                    value2 = (unsigned int)value2 + 1;
                    ptr5 = ptr3 + 8;
                } while (*(__int64*)((char*)ptr3 + 8) != 0);
            }
            if (ptr != *(__int64*)((char*)obj + 8)) {
                if (*(__int64*)ptr == 0) {
                    printf_f((__int64)DAT_142f00250, (int)(unsigned int)BundlePatternFrameId, ptr, (int)index);
                    ptr6 = *(__int64*)((char*)ptr2 + 0x30);
                    ptr4 = printf_f((__int64)DAT_142f00288, ptr2, ptr6);
                    if (ptr6 != 0) {
                        do {
                            ptr4 = printf_f((__int64)DAT_142f002a8, ptr6, (int)(unsigned int)*(unsigned short*)((char*)ptr6 + 0x48));
                            ptr6 = *(__int64*)((char*)ptr6 + 0x30);
                        } while (ptr6 != 0);
                    }
                }
            }
            if (ptr == value) {
                value = 0;
                ptr = 0;
            } else {
                ptr = *(__int64*)ptr;
            }
            ++index;
        } while (ptr != 0);
    }
}
}   // namespace f4m_1423638c0

// @f4 0x142364910
// Scaleform::Render::TreeCacheContainer::forceUpdateImages   render_treecachenode.cpp:1680
namespace f4m_142364920 {
struct NodeBase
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
};

struct Node : NodeBase
{
    uint8_t unknown008[8];
    Node* next;
};

struct Object
{
    uint8_t unknown000[0x68];
    Node* unknown068;
    Node* unknown070;
    Node* first;
};

void Render_TreeCacheContainer_forceUpdateImages(Object* object)
{
    Node* current = object->first;
    Node** endSlot = &object->unknown070;
    while (current != (Node*)(endSlot ? endSlot - 1 : nullptr))
    {
        current->unknown060();
        current = current->next;
    }
}
}   // namespace f4m_142364920

// @f4 0x142364960
// Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *>::grow   render_containers.h:1044
namespace f4m_142364970 {
class Allocator_142364970
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(uint64_t size, uint32_t alignment);
};

class Freer_142364970
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

void* memcpy_f(void* dest, const void* src, size_t size);

extern Freer_142364970* Scaleform_Memory_pGlobalHeap;

struct SmallArray_142364970
{
    uint64_t* data;             // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0c
    Allocator_142364970* allocator; // 0x10
    uint64_t fill;              // 0x18
    uint64_t inlineData[4];     // 0x20

    bool Render_DepthUpdateArrayPOD_grow(uint32_t newCapacity);
};

bool SmallArray_142364970::Render_DepthUpdateArrayPOD_grow(uint32_t newCapacity)
{
    uint32_t rounded = (newCapacity + 31) & 0xffffffe0;
    uint64_t* block = (uint64_t*)allocator->Allocate((uint64_t)rounded * 8, 0);
    if (!block)
        return false;
    memcpy_f(block, data, (uint64_t)size * 8);
    uint32_t extra = rounded - size;
    for (uint32_t i = 0; i < extra; ++i)
        block[size + i] = fill;
    if (data != inlineData)
        Scaleform_Memory_pGlobalHeap->Free(data);
    data = block;
    capacity = newCapacity;
    return true;
}
}   // namespace f4m_142364970

// @f4 0x142364a10
// Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F>::grow   render_treecachenode.h:620
namespace f4m_142364a20 {
void* memcpy_f(void* dst, const void* src, uint64_t n);

namespace Scaleform
{
class MemoryHeap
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
    virtual void* Alloc(uint64_t size, uint64_t align, uint64_t info);
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render
{
struct Rect2F
{
    float x1, y1, x2, y2;
    float z[4];
};

template <class T>
class FixedSizeArray
{
protected:
    bool grow(uint64_t reserve);

    unsigned char DataReserve[1040];    // 0x000
    uint64_t Size;                      // 0x410
    uint64_t Reserve;                   // 0x418
    T* pData;                           // 0x420
};

// src: PC_PDB_2019 0x142364a20
template <class T>
bool FixedSizeArray<T>::grow(uint64_t reserve)
{
    reserve = (reserve + 31) & ~(uint64_t)31;
    T* pnew = (T*)Scaleform_Memory_pGlobalHeap->Alloc(reserve * sizeof(T), 16, 0);
    if (pnew)
    {
        memcpy_f(pnew, pData, Size * sizeof(T));
        if (pData != (T*)(((uintptr_t)DataReserve + 15) & ~(uintptr_t)15))
            Scaleform_Memory_pGlobalHeap->Free(pData);
        pData = pnew;
        Reserve = reserve;
        return true;
    }
    return false;
}

template bool FixedSizeArray<Rect2F>::grow(uint64_t);
}
}
}   // namespace f4m_142364a20

// @f4 0x142364ac0
// Scaleform::Render::TreeCacheContainer::propagate3DFlag   render_treecachenode.cpp:1247
namespace f4m_142364ad0 {
struct Listener_142364ad0;

struct Link_142364ad0
{
    void* prev;
    Listener_142364ad0* next;
};

struct Listener_142364ad0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Notify(uint32_t flags);

    Link_142364ad0 link;

    static Listener_142364ad0* FromLink(Link_142364ad0* l)
    {
        return l ? (Listener_142364ad0*)((char*)l - 8) : 0;
    }
};

struct Owner_142364ad0
{
    char pad[0x4a];
    uint16_t flags;
    char pad2[0x70 - 0x4c];
    Link_142364ad0 head;

    void Render_TreeCacheContainer_propagate3DFlag(uint32_t mask);
};

void Owner_142364ad0::Render_TreeCacheContainer_propagate3DFlag(uint32_t mask)
{
    uint32_t bit = flags & 0x200;
    if (mask == 0x200 && bit)
        return;
    mask |= bit;
    for (Listener_142364ad0* n = head.next; n != Listener_142364ad0::FromLink(&head); n = n->link.next)
        n->Notify(mask);
}
}   // namespace f4m_142364ad0

// @f4 0x142364b40
// Scaleform::Render::TreeCacheContainer::propagateEdgeAA   render_treecachenode.cpp:1232
namespace f4m_142364b50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364b50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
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
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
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
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class ViewMatrix3DState : public State
{
};
class ProjectionMatrix3DState : public State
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
enum TransformFlags
{
    TF_None             = 0,
    TF_Matrix           = Change_Matrix,
    TF_Cxform           = Change_CxForm,
    TF_NeedCull         = 0x00000010,
    TF_CullCxform       = 0x00000020,
    TF_Has2D            = 0x00000040,
    TF_Has3D            = 0x00000080,
    TF_ParentCacheable  = 0x00000100,
    TF_ForceRecache     = 0x00000200,
    TF_ParentLayerBlend = 0x00000400,
    TF_Matrix_Cxform   = TF_Matrix | TF_Cxform,
    TF_Matrix_NeedCull = TF_Matrix | TF_NeedCull,
    TF_Cxform_NeedCull = TF_Cxform | TF_NeedCull,
    TF_Matrix_Cxform_NeedCull = TF_Matrix_Cxform | TF_NeedCull,
    TF_NeedCull_CullCxform = TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_CullCxform   = TF_Matrix | TF_Cxform | TF_CullCxform,
    TF_Matrix_NeedCull_CullCxform = TF_Matrix | TF_NeedCull | TF_CullCxform,
    TF_Cxform_NeedCull_CullCxform = TF_Cxform | TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform = TF_Matrix_Cxform | TF_NeedCull | TF_CullCxform
};
struct TransformArgs
{
};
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
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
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
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
template<class C>
class FixedSizeArray
{
};
struct Rect2F
{
};
}}
namespace Scaleform { namespace Render {
void TreeCacheContainer::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) == (unsigned)edgeAA)
        return;
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
    TreeCacheNode* child = Children.GetFirst();
    while(!Children.IsNull(child))
    {
        child->propagateEdgeAA(edgeAA);
        child = child->pNext;
    }
}
}}
}   // namespace f4m_142364b50

// @f4 0x142364c10
// Scaleform::Render::TreeCacheNode::propagateEdgeAA   render_treecachenode.cpp:293
namespace f4m_142364c20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364c20
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
class MemoryHeap : public ListNode<MemoryHeap>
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
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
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
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
}}
namespace Scaleform { namespace Render {
void TreeCacheNode::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
}
}}
}   // namespace f4m_142364c20

// @f4 0x142364c90
// Scaleform::Render::TreeCacheContainer::propagateMaskFlag   render_treecachenode.cpp:1199
namespace f4m_142364ca0 {
namespace Scaleform {
namespace Render {

class TreeCacheNode;

struct ListLink {
    void* reserved;
    TreeCacheNode* next;
};

struct ShiftBits { unsigned char bits : 8; };

class TreeCacheNodeBase {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void propagateMaskFlag(unsigned int partOfMask) {}
};

class TreeCacheNode : public TreeCacheNodeBase, public ListLink {
public:
    unsigned char pad[0x32];
    unsigned short Mask;               // +0x4a
    unsigned char pad2[4];
};

// Singly-linked list whose end iterator is the sentinel base downcast to a node.
struct ChildList {
    ListLink head;

    TreeCacheNode* begin() const { return static_cast<TreeCacheNode*>(head.next); }
    TreeCacheNode* end() const { return static_cast<TreeCacheNode*>(const_cast<ListLink*>(&head)); }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    unsigned char pad3[0x20];
    ChildList Children;
    unsigned char pad4[0x10];

    void propagateMaskFlag(unsigned int partOfMask); // src: PC_PDB_2019 0x142364ca0
};

void TreeCacheContainer::propagateMaskFlag(unsigned int partOfMask) // src: PC_PDB_2019 0x142364ca0
{
    TreeCacheNode* node = Children.begin();
    Mask = static_cast<unsigned short>((Mask & ~0x40) | partOfMask);
    unsigned int savedMask = partOfMask;

    while (node != Children.end())
    {
        unsigned int low = *reinterpret_cast<unsigned char*>(&node->Mask);
        ShiftBits w;
        w.bits = low >> 5;
        if (!(w.bits & 1))
            node->propagateMaskFlag(savedMask);
        node = static_cast<TreeCacheNode*>(node->next);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142364ca0

// @f4 0x142364d10
// Scaleform::Render::TreeCacheContainer::propagateScale9Flag   render_treecachenode.cpp:1214
namespace f4m_142364d20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

// src: PC_PDB_2019 (class name).  An intrusive list node: previous and next.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

// src: PC_PDB_2019 (class name).  The list keeps a sentinel root; an element is "null" when it is the root.
template <class T, class B = T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == toElement(&Root); }
    static T* GetNext(const T* p) { return p->pNext; }

private:
    static T* toElement(const ListNode<B>* p) { return static_cast<T*>(static_cast<B*>(const_cast<ListNode<B>*>(p))); }
    ListNode<B> Root;
};

namespace Render {

    enum StateType {
        State_Scale9 = 2
    };

    class State;

    // src: PC_PDB_2019 (class name; GetState is bound in the shared symbol map)
    class StateBag {
    public:
        const State* GetState(StateType type) const;
    };

    // A node's render data.  Reasoned layout: its state bag.
    struct NodeData {
        char Unknown00[0x40];
        StateBag States;   // +0x40
    };

    // The table a page of entries reads its data from: one tagged pointer per entry.  Reasoned layout.
    struct EntryTable {
        char Unknown00[0x28];
        UPInt Data[1];   // +0x28
    };

    struct Entry;

    // Entries live in 4 KB pages; the page header names its table.  Reasoned layout.
    struct EntryPage {
        enum { PageSize = 0x1000 };

        char Unknown00[0x28];
        EntryTable* pTable;   // +0x28
        char Unknown30[0x08];
    };

    // src: PC_PDB_2019 (class name).  A 0x38-byte tree entry.
    struct Entry {
        char Unknown00[0x38];

        EntryPage* GetPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~(UPInt)(EntryPage::PageSize - 1)); }
        unsigned GetIndex() const
        {
            const Entry* pFirst = reinterpret_cast<const Entry*>(GetPage() + 1);
            return (unsigned)(this - pFirst);
        }
        const NodeData* GetReadOnlyData() const
        {
            return reinterpret_cast<const NodeData*>(GetPage()->pTable->Data[GetIndex()] & ~(UPInt)1);
        }
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class TreeCacheNode : public ListNode<TreeCacheNode> {
    public:
        enum {
            NF_PartOfScale9 = 0x80
        };

        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown18[0x08];
        const Entry* pNode;   // +0x20
        char Unknown28[0x22];
        UInt16 Flags;         // +0x4a
    };

    // src: PC_PDB_2019 (class name and member names)
    class TreeCacheContainer : public TreeCacheNode {
    public:
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown50[0x20];
        List<TreeCacheNode> Children;   // +0x70
    };

    // src: PC_PDB_2019 0x142364d20
    void TreeCacheContainer::propagateScale9Flag(unsigned partOfScale9)
    {
        if (pNode->GetReadOnlyData()->States.GetState(State_Scale9)) {
            partOfScale9 |= NF_PartOfScale9;
        }
        if ((Flags & NF_PartOfScale9) != partOfScale9) {
            Flags = (UInt16)((Flags & ~NF_PartOfScale9) | partOfScale9);
            for (TreeCacheNode* pChild = Children.GetFirst(); !Children.IsNull(pChild); pChild = List<TreeCacheNode>::GetNext(pChild)) {
                pChild->propagateScale9Flag(partOfScale9);
            }
        }
    }

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142364d20

// @f4 0x142364de0
// Scaleform::Render::TreeCacheNode::propagateScale9Flag   render_treecachenode.cpp:287
namespace f4m_142364df0 {
struct ChunkTable_142364df0
{
    uint8_t unk00[0x28];            
    uintptr_t slots[1];             
};

struct HeapRegion_142364df0
{
    uint8_t unk00[0x28];            
    ChunkTable_142364df0* table;    
};

struct State_142364df0
{
    uint8_t unk00[0x20];            
    void* chunk;                    
    uint8_t unk28[0x22];            
    uint16_t flags;                 
};

void* Render_StateBag_GetState(uintptr_t ptr, uint32_t arg);

void Render_TreeCacheNode_propagateScale9Flag(State_142364df0* state, uint32_t flags)
{
    uintptr_t address = (uintptr_t)state->chunk;
    HeapRegion_142364df0* region = (HeapRegion_142364df0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    uintptr_t slot = region->table->slots[(uint32_t)index];
    uintptr_t ptr = (slot & ~(uintptr_t)1) + 0x40;
    if (Render_StateBag_GetState(ptr, 2) != 0)
        flags |= 0x80;
    state->flags &= 0xff7f;
    state->flags |= flags;
}
}   // namespace f4m_142364df0

// @f4 0x142365690
// Scaleform::Render::TreeCacheNode::updateEffectChain   render_treecachenode.cpp:268
namespace f4m_1423656a0 {
namespace Scaleform { namespace Render {

class BundleEntry;
class CacheEffect;

class BundleEntryRange
{
public:
    BundleEntryRange() : pFirst(0), pLast(0), Length(0) {}

    BundleEntry* pFirst;
    BundleEntry* pLast;
    uint32_t Length;
};

class TreeCacheNode;

class CacheEffectChain
{
    friend class TreeCacheNode;
    void updateBundleChain(CacheEffect* effect, BundleEntryRange* contentChain, BundleEntryRange* maskChain);

public:
    CacheEffect* pFirst;
};

class TreeCacheNode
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
    virtual void updateMaskPattern(BundleEntryRange* range, void* unused);   // 0x50

    void updateEffectChain(BundleEntryRange* contentChain);

    char pad08[0x38 - 0x08];
    CacheEffectChain Effects;   // 0x38
    TreeCacheNode* pMask;       // 0x40
};

// src: PC_PDB_2019 0x1423656a0
void TreeCacheNode::updateEffectChain(BundleEntryRange* contentChain)
{
    if (pMask)
    {
        BundleEntryRange maskPattern;
        pMask->updateMaskPattern(&maskPattern, 0);
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, &maskPattern);
    }
    else
    {
        if (Effects.pFirst)
            Effects.updateBundleChain(Effects.pFirst, contentChain, 0);
    }
}

}}
}   // namespace f4m_1423656a0

// @f4 0x1423658b0
// Scaleform::Render::TreeCacheNode::updateMaskCache   render_treecachenode.cpp:210
namespace f4m_1423658c0 {
// src: PC_PDB_2019 0x1423658c0
// Scaleform::Render::TreeCacheNode::updateMaskCache

namespace Scaleform {
namespace Render {

class TreeNode;
class TreeCacheNode;

enum StateType
{
    State_MaskNode = 4
};

class State
{
public:
    const void* pInterface;
    void* pData;
};

class StateBag
{
public:
    const State* GetState(StateType type) const;

    void* pData;
    uint64_t count;
};

struct EntryTable
{
    uint8_t header[0x28];
    uintptr_t entries[1];
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        virtual ~NodeData();
        virtual void Unused08();
        virtual void Unused10();
        virtual void Unused18();
        virtual void Unused20();
        virtual void Unused28();
        virtual void updateCache(TreeCacheNode* parent, TreeCacheNode* insert, TreeNode* node, uint16_t depth) const;

        uint16_t type;
        uint16_t flags;
        uint32_t padding0C;
        float matrix[12];
        StateBag states;

        bool HasMask() const { return (static_cast<uint8_t>(flags >> 4) & 1) != 0; }
    };

    struct EntryPage
    {
        uint8_t header[0x28];
        EntryTable* table;
        uint64_t reserved30;
        TreeNode* firstEntry;
    };

    const NodeData* GetDisplayData() const
    {
        const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xfff));
        const TreeNode* entries = reinterpret_cast<const TreeNode*>(&page->firstEntry);
        const unsigned index = static_cast<unsigned>(this - entries);
        return reinterpret_cast<const NodeData*>(page->table->entries[index] & ~static_cast<uintptr_t>(1));
    }

    void* pNative;
    void* pParentNode;
    void* pNextNode;
    TreeCacheNode* pRenderCache;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
};

class TreeCacheRoot;

class TreeCacheNode
{
public:
    virtual ~TreeCacheNode();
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
    virtual bool IsPatternChainValid() const;

    void RemoveFromParent();
    void updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree);

    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    void* pRenderer2D;
    TreeCacheNode* pParent;
    void* Effects;
    TreeCacheNode* pMask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    TreeCacheNode* pNextUpdate;
};

class TreeCacheRoot
{
public:
    void AddToUpdate(TreeCacheNode* node, uint32_t changeBits)
    {
        if (!(node->UpdateFlags & 0x80000000))
        {
            node->pNextUpdate = pUpdateList;
            pUpdateList = node;
            changeBits |= 0x80000000;
        }
        node->UpdateFlags |= changeBits;
    }

    uint8_t nodeState[0xb8];
    TreeCacheNode* pUpdateList;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::Render::TreeCacheNode* TCN_This;
extern const Scaleform::Render::TreeNode::NodeData* TCN_ThisData;
extern Scaleform::Render::TreeNode* TCN_ChildNode;

namespace Scaleform {
namespace Render {

void TreeCacheNode::updateMaskCache(const TreeNode::NodeData* data, uint16_t depth, bool updateSubtree)
{
    TCN_This = this;
    TCN_ThisData = data;
    if (data->HasMask())
    {
        const State* maskState = data->states.GetState(State_MaskNode);
        TreeNode* maskNode = static_cast<TreeNode*>(maskState->pData);
        TCN_ChildNode = maskNode;
        if (updateSubtree)
        {
            maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
            return;
        }
        if (maskNode->pRenderCache == pMask && pMask)
            return;
        maskNode->GetDisplayData()->updateCache(this, 0, maskNode, depth);
    }
    else
    {
        if (!pMask)
            return;
        pMask->RemoveFromParent();
    }
    if (pRoot && IsPatternChainValid())
        pRoot->AddToUpdate(this, 0x1000000);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423658c0

// @f4 0x142365a30
// Scaleform::Render::TreeCacheNode::updateMaskTransform   render_treecachenode.cpp:255
namespace f4m_142365a40 {
struct Matrix2F {
    float m[2][4];

    void Render_Matrix2x4_Prepend(const Matrix2F& other);
};

struct Matrix3F {
    float m[3][4];

    void Render_Matrix3x4_Prepend(const Matrix3F& other);
};

struct NodeData {
    uint64_t unk00;
    uint64_t unk08;
    union {
        Matrix2F m2;
        Matrix3F m3;
    };  // +0x10
};

struct NodeDataTable {
    uint8_t unk00[0x28];
    uintptr_t data[1];  // +0x28, tagged NodeData pointers
};

struct PageEntry {
    uint8_t unk00[0x38];
};

// Entries live in 4 KB pages; the page header points at the table holding each entry's data.
struct EntryPage {
    uint8_t unk00[0x28];
    NodeDataTable* table;  // +0x28
    uint64_t unk30;
    PageEntry entries[1];  // +0x38
};

struct RenderState {
    uint8_t unk00[0x10];
    Matrix3F matrix3D;  // +0x10
    uint8_t unk40[0x60];
    Matrix2F matrix2D;  // +0xa0
};

struct TreeNode {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Draw(NodeData* data, RenderState* state, uint32_t flags);

    uint8_t unk08[0x18];
    PageEntry* entry;  // +0x20

    NodeData* GetData() const {
        EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(entry) & ~static_cast<uintptr_t>(0xfff));
        uint32_t index = static_cast<uint32_t>(entry - page->entries);
        return reinterpret_cast<NodeData*>(page->table->data[index] & ~static_cast<uintptr_t>(1));
    }
};

struct NodeOwner {
    uint8_t unk00[0x40];
    TreeNode* node;  // +0x40

    void Render_TreeCacheNode_updateMaskTransform(RenderState* state, uint32_t flags);
};

void NodeOwner::Render_TreeCacheNode_updateMaskTransform(RenderState* state, uint32_t flags) {
    if (node) {
        NodeData* data = node->GetData();
        if ((flags & 0x80) == 0)
            state->matrix2D.Render_Matrix2x4_Prepend(data->m2);
        else
            state->matrix3D.Render_Matrix3x4_Prepend(data->m3);
        node->Draw(data, state, flags);
    }
}
}   // namespace f4m_142365a40

// @f4 0x142b31720
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b31730 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31730()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31730

// @f4 0x142b31760
// `dynamic initializer for 'Scaleform::Render::Matrix4x4<float>::Identity''   sf_array.h:61
namespace f4m_142b31770 {
struct Matrix_142b24170 {
    float m[4][4];
};
extern Matrix_142b24170 Render_Matrix4x4_Identity;

// Sets the global matrix at 0x1465819b0 to the identity.
void init_Identity()
{
    memset(&Render_Matrix4x4_Identity, 0, sizeof(Render_Matrix4x4_Identity));
    Render_Matrix4x4_Identity.m[0][0] = 1.0f;
    Render_Matrix4x4_Identity.m[1][1] = 1.0f;
    Render_Matrix4x4_Identity.m[2][2] = 1.0f;
    Render_Matrix4x4_Identity.m[3][3] = 1.0f;
}
}   // namespace f4m_142b31770
