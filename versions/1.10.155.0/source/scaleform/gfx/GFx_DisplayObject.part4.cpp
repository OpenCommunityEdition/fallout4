#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <string.h>

// @f4 0x1421e4c90
// Scaleform::GFx::DisplayObjectBase::ConvertToTreeContainer   gfx_displayobject.cpp:77
namespace f4m_1421e4ca0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp, DisplayObjectBase::ConvertToTreeContainer
// src: PC_PDB_2019 0x1421e4ca0
extern "C" void* memset(void*, int, unsigned __int64);

typedef unsigned __int64 UPIntG;
inline void* operator new(UPIntG n, void* ptr) { return ptr; }
inline void operator delete(void*, void*) { }

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo);
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(C& r) { pObject = &r; }
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    template<class Y>
    Ptr<C>& operator = (const Ptr<Y>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T v) : x1(v), y1(v), x2(v), y2(v) {}
    Rect(T xx1, T yy1, T xx2, T yy2) : x1(xx1), y1(yy1), x2(xx2), y2(yy2) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
};
typedef Rect<float> RectF;

template<typename T>
class __declspec(align(16)) Matrix2x4
{
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

template<typename T>
class __declspec(align(16)) Matrix3x4
{
public:
    T M[3][4];
    Matrix3x4() { Clear(); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    void Clear() { memset(M, 0, sizeof(M)); }
};
typedef Matrix3x4<float> Matrix3F;

template<typename T>
class __declspec(align(16)) Matrix4x4
{
public:
    T M[4][4];
    Matrix4x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1; }
};
typedef Matrix4x4<float> Matrix4F;

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum BlendMode { Blend_None = 0 };

extern "C" const Matrix2F Render_Matrix2x4_Identity;
extern "C" const Matrix3F Render_Matrix3x4_Identity;
extern "C" const Cxform Render_Cxform_Identity;

namespace ContextImpl {

class EntryData
{
public:
    enum EntryType { ET_Base, ET_Root, ET_Container, ET_Shape, ET_Mesh, ET_Text };
    virtual ~EntryData();
    UInt16 Type;
    UInt16 Flags;
    char pad[4];
};

class Entry
{
public:
    Entry* pPrev;
    UPInt RefCount;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    char pad[0x38 - 0x28];

    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};

class Context
{
public:
    MemoryHeap* pHeap;
private:
    Entry* createEntryHelper(EntryData* pdata);
public:
    template<class T>
    T* CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }
};

}

struct EntryRef;

struct SnapshotPage { void* l0; void* l1; void* l2; void* l3; void* l4; void* pData[1]; };
struct EntryPage { void* l0; void* l1; void* l2; void* l3; SnapshotPage* pSnapshotPage; void* a; void* b; ContextImpl::Entry Entries[1]; };

struct EntryRef
{
    EntryPage* pPage;
    unsigned Index;
    EntryRef(const ContextImpl::Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    void* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
};

enum StateType { State_None, State_BlendMode, State_Scale9 };

class State
{
public:
    void* pInterface;
    union { void* pData; UPInt DataValue; };
    void* GetData() const { return pData; }
};

struct Scale9GridRect { char pad[0x10]; RectF Scale9; };

class Scale9State : public State
{
public:
    RectF GetRect() const
    {
        Scale9GridRect* sgrect = (Scale9GridRect*)GetData();
        return sgrect->Scale9;
    }
};

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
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

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        Matrix3F M34;
        char States[0x10];
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;
        NodeData(ContextImpl::EntryData::EntryType type);
        bool IsMaskNode() const { return (Flags & 0x20) != 0; }
        bool Is3D() const { return (Flags & 0x200) != 0; }
        const Cxform& GetCx() const { return Cx; }
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)EntryRef(this).GetData(); }
    NodeData* GetWritableData(unsigned bits) { return (NodeData*)getWritableData(bits); }

    void SetMatrix(const Matrix2F& m);
    void SetMatrix3D(const Matrix3F& m);
    void SetViewMatrix3D(const Matrix3F& m);
    void SetProjectionMatrix3D(const Matrix4F& m);
    void SetScale9Grid(const RectF& r);
    void SetBlendMode(BlendMode mode);
    void SetMaskNode(TreeNode* node);
    void SetVisible(bool visible);
    const State* GetState(StateType type) const;

    TreeNode* GetParent() const { return (TreeNode*)pParent; }
    bool Is3D() const { return GetReadOnlyData()->Is3D(); }
    bool IsMaskNode() const { return GetReadOnlyData()->IsMaskNode(); }

    void SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    const Cxform& GetCxform() const { return GetReadOnlyData()->Cx; }

    RectF GetScale9Grid() const
    {
        const Scale9State* state = (const Scale9State*)GetState(State_Scale9);
        return state ? state->GetRect() : RectF(0);
    }
    BlendMode GetBlendMode() const
    {
        const State* state = GetState(State_BlendMode);
        return state ? (BlendMode)state->DataValue : Blend_None;
    }
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData() : TreeNode::NodeData(ET_Container) { }
        TreeNodeArray Children;
        virtual ~NodeData();
    };

    UPInt GetSize() const;
    bool Add(TreeNode* node);
    bool Insert(UPInt index, TreeNode* pnode);
    void Remove(UPInt index, UPInt count);
    TreeNode* GetAt(UPInt index) const
    {
        return ((const NodeData*)GetReadOnlyData())->Children.GetAt(index);
    }
};

}

namespace GFx {

using Render::TreeNode;
using Render::TreeContainer;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
using Render::Cxform;
using Render::RectF;

class MovieImpl
{
public:
    char pad[0x2fe0];
    Render::ContextImpl::Context RenderContext;
    Render::ContextImpl::Context& GetRenderContext() { return RenderContext; }
};

struct ASMovieRootBase { void* vt; void* v8; MovieImpl* pMovieImpl; };

class DisplayObjectBase
{
public:
    virtual void v00();
    virtual void v01();
    virtual const Matrix2F& GetMatrix() const;
    virtual void v03();
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void v05();
    virtual bool GetProjectionMatrix3D(Matrix4F* m, bool b = false) const;
    virtual void v07();
    virtual void v08();
    virtual bool GetViewMatrix3D(Matrix3F* m, bool b = false) const;
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v3a();
    virtual bool GetVisible() const;

    char pad[0x20 - 8];
    ASMovieRootBase* pASRoot;
    char pad2[0x48 - 0x28];
    Ptr<TreeNode> pRenNode;

    TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    Render::ContextImpl::Context& GetRenderContext() const { return GetMovieImpl()->GetRenderContext(); }
    bool Is3D() const { return pRenNode && pRenNode->Is3D(); }
    const Cxform& GetCxform() const
    {
        if (pRenNode)
            return pRenNode->GetCxform();
        return Render::Render_Cxform_Identity;
    }

    TreeContainer* ConvertToTreeContainer();
};

TreeContainer* DisplayObjectBase::ConvertToTreeContainer()
{
    if (!pRenNode) GetRenderNode();

    TreeContainer* cont = static_cast<TreeContainer*>(pRenNode->GetParent());

    Ptr<TreeContainer> newnode = *GetRenderContext().CreateEntry<TreeContainer>();

    if (cont)
    {
        TreeNode* renNode = pRenNode;
        if (!renNode->IsMaskNode())
        {
            UPInt i = 0;
            for (UPInt n = cont->GetSize(); i < n; ++i)
            {
                TreeNode* nd = cont->GetAt(i);
                if (nd == renNode)
                    break;
            }

            cont->Remove(i, 1);
            cont->Insert(i, newnode.GetPtr());
        }
        else
        {
            cont->SetMaskNode(0);
            cont->SetMaskNode(newnode.GetPtr());
        }
    }
    if (Is3D())
    {
        newnode->SetMatrix3D(GetMatrix3D());
        Matrix4F m4;
        if (GetProjectionMatrix3D(&m4))
        {
            newnode->SetProjectionMatrix3D(m4);
        }
        Matrix3F m3;
        if (GetViewMatrix3D(&m3))
        {
            newnode->SetViewMatrix3D(m3);
        }
        pRenNode->SetMatrix3D(Render::Render_Matrix3x4_Identity);
    }
    else
    {
        newnode->SetMatrix(GetMatrix());
        pRenNode->SetMatrix(Render::Render_Matrix2x4_Identity);
    }

    newnode->SetCxform(GetCxform());
    pRenNode->SetCxform(Render::Render_Cxform_Identity);

    newnode->SetVisible(GetVisible());
    pRenNode->SetVisible(true);

    newnode->SetBlendMode(pRenNode->GetBlendMode());
    pRenNode->SetBlendMode(Render::Blend_None);

    RectF s9g = pRenNode->GetScale9Grid();
    if (!s9g.IsEmpty())
    {
        newnode->SetScale9Grid(s9g);
        pRenNode->SetScale9Grid(RectF(0));
    }

    newnode->Add(pRenNode);

    pRenNode = newnode;

    return newnode;
}

}}
}   // namespace f4m_1421e4ca0

// @f4 0x1421e5350
// Scaleform::GFx::DisplayObjectBase::CreateScale9Grid   gfx_displayobject.cpp:1560
namespace f4m_1421e5360 {
namespace Scaleform {

class MemoryHeap {
public:
    struct AllocInfo {
        unsigned StatId;
        explicit AllocInfo(unsigned statId) : StatId(statId) {}
    };

private:
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
public:
    virtual void Free(void*);

private:
    virtual void HeapSlot13();

public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T> class Ptr;

namespace Render {
template <class T> class Matrix2x4 {
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    Matrix2x4& Append(const Matrix2x4& matrix);
};

template <class T> class Rect {
public:
    enum Edge { Left, Top, Right, Bottom, EdgeCount };
    __declspec(align(16)) T Edges[EdgeCount];

    Rect() { _mm_store_ps(Edges, _mm_setzero_ps()); }
    Rect(const Rect& rect)
    {
        Edges[Left] = rect.Edges[Left];
        Edges[Top] = rect.Edges[Top];
        Edges[Right] = rect.Edges[Right];
        Edges[Bottom] = rect.Edges[Bottom];
    }
};

struct Scale9GridInfo {
    Scale9GridInfo(const Rect<float>& grid, const Matrix2x4<float>& gridMatrix,
                   const Matrix2x4<float>& shapeMatrix, const Rect<float>& bounds);

    void* operator new(size_t size, const void* owner, unsigned statId)
    {
        const MemoryHeap::AllocInfo info(statId);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, size, &info);
    }

    void operator delete(void* storage, const void*, unsigned)
    {
        Scaleform_Memory_pGlobalHeap->Free(storage);
    }

private:
    unsigned char gridData[0x1c0];
};

struct Scale9GridData {
    uintptr_t renderData[2];
    Rect<float> Rect;
};

enum StateType { State_Scale9 = 2 };
class State {
public:
    const void* pInterface;
    const void* DataValue;
};

class TreeNode {
public:
    const State* GetState(StateType type) const;
    Rect<float> GetScale9Grid() const
    {
        const State* state = GetState(State_Scale9);
        return state ? static_cast<const Scale9GridData*>(state->DataValue)->Rect : Rect<float>();
    }
};

template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Point;
enum BlendMode : int;
class FilterSet;
namespace ContextImpl { class Context; }
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Render::Point<float>);
    virtual Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void UnmodeledSlot60();
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>&) const;
    virtual Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>&) const;

    Render::Scale9GridInfo* CreateScale9Grid() const;
    bool HasScale9Grid() const;
    Render::TreeNode* GetRenderNode() const;

private:
    unsigned char objectState[0x30];
    DisplayObjectBase* pParentChar;
};

// src: PC_PDB_2019 0x1421e5360
Render::Scale9GridInfo* DisplayObjectBase::CreateScale9Grid() const
{
    const DisplayObjectBase* parent = pParentChar;
    Render::Matrix2x4<float> shapeMatrix(GetMatrix());
    for (; parent; parent = parent->pParentChar) {
        if (parent->HasScale9Grid()) {
            const Render::Rect<float> bounds = parent->GetRectBounds(Render::Matrix2x4<float>());
            return new (this, 0x47) Render::Scale9GridInfo(
                parent->GetRenderNode()->GetScale9Grid(), parent->GetMatrix(), shapeMatrix, bounds);
        }
        shapeMatrix.Append(parent->GetMatrix());
    }
    return 0;
}
}
}
}   // namespace f4m_1421e5360

// @f4 0x1421ea510
// Scaleform::GFx::DisplayObjectBase::SetViewMatrix3D   gfx_displayobject.cpp:253
namespace f4m_1421ea520 {
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4 {
public:
  __declspec(align(16)) T M[3][4];
  Matrix3x4() {
    memset(M, 0, sizeof(M));
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
  }
  static Matrix3x4 Translation(T x, T y, T z) {
    Matrix3x4 tr;
    tr.M[0][3] = x;
    tr.M[1][3] = y;
    tr.M[2][3] = z;
    return tr;
  }
  static Matrix3x4 Scaling(T x, T y, T z) {
    Matrix3x4 scale;
    scale.M[0][0] = x;
    scale.M[1][1] = y;
    scale.M[2][2] = z;
    return scale;
  }
  Matrix3x4(const Matrix3x4 &a, const Matrix3x4 &b) { MultiplyMatrix(a, b); }
  Matrix3x4 &operator=(const Matrix3x4 &other) {
    memcpy(&M[0][0], &other.M[0][0], sizeof(T));
    memcpy(&M[0][1], &other.M[0][1], sizeof(T));
    memcpy(&M[0][2], &other.M[0][2], sizeof(T));
    memcpy(&M[0][3], &other.M[0][3], sizeof(T));
    memcpy(&M[1][0], &other.M[1][0], sizeof(T));
    memcpy(&M[1][1], &other.M[1][1], sizeof(T));
    memcpy(&M[1][2], &other.M[1][2], sizeof(T));
    memcpy(&M[1][3], &other.M[1][3], sizeof(T));
    memcpy(&M[2][0], &other.M[2][0], sizeof(T));
    memcpy(&M[2][1], &other.M[2][1], sizeof(T));
    memcpy(&M[2][2], &other.M[2][2], sizeof(T));
    memcpy(&M[2][3], &other.M[2][3], sizeof(T));
    return *this;
  }

  void MultiplyMatrix(const Matrix3x4 &, const Matrix3x4 &);
};
typedef Matrix3x4<float> Matrix3F;
struct NodeData {
  char state[10];
  unsigned short Flags;
  bool Is3D() const { return (Flags >> 9) & 1; }
  bool HasViewMatrix3D() const { return (Flags >> 11) & 1; }
};
struct SnapshotPage {
  char pageLinks[40];
  NodeData *pData[72];
};
struct EntryPage;
class TreeNode {
public:
  char entryState[56];
  void SetViewMatrix3D(const Matrix3F &);
  const NodeData *GetReadOnlyData() const;
};
struct EntryPage {
  char links[32];
  SnapshotPage *pCurrent;
  char state[16];
  TreeNode Entries[72];
};
inline const NodeData *TreeNode::GetReadOnlyData() const {
  const EntryPage *page = reinterpret_cast<const EntryPage *>(
      reinterpret_cast<size_t>(this) & ~size_t(4095));
  return page->pCurrent->pData[static_cast<unsigned>(this - page->Entries)];
}
} // namespace Render
class MemoryHeap {
public:
  struct Methods {
    void *preceding[14];
    void *(*AllocAutoHeap)(MemoryHeap *, const void *, size_t,
                           const unsigned *);
  } *methods;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace GFx {
using Render::Matrix3F;
using Render::TreeNode;
class DisplayObjectBase;
struct MovieImpl {
  char movieState[88];
  struct LevelInfo {
    unsigned level;
    DisplayObjectBase *pSprite;
  } *MovieLevels;
  char levelStorage[40];
  TreeNode *pRenderRoot;
  void *hDisplayRoot;
  TreeNode *pTopMostRoot;
  struct {
    unsigned flags[4];
    int Width, Height;
    char viewSettings[56];
  } mViewport;
  struct Rect {
    float x1, y1, x2, y2;
    float Width() const { return x2 - x1; }
    float Height() const { return y2 - y1; }
  } VisibleFrameRect;
  float GetViewScaleX() const {
    return float(mViewport.Width) / VisibleFrameRect.Width();
  }
  float GetViewScaleY() const {
    return float(mViewport.Height) / VisibleFrameRect.Height();
  }
};
struct ASMovieRootBase {
  char rootState[16];
  MovieImpl *pMovieImpl;
};
class DisplayObjectBase {
public:
  struct PerspectiveDataType {
    double FieldOfView, FocalLength;
    float ProjectionCenter[2];
    Matrix3F ViewMatrix3D;
    PerspectiveDataType();
  };
  virtual void SetViewMatrix3D(const Matrix3F &);
  char refState[24];
  ASMovieRootBase *pASRoot;
  unsigned Id, Depth, CreateFrame;
  DisplayObjectBase *pParent;
  float LastHitTestX, LastHitTestY;
  TreeNode *pRenNode;
  void *pGeomData;
  PerspectiveDataType *pPerspectiveData;
  TreeNode *GetRenderNode() const;
};

// src: PC_PDB_2019 0x1421ea520
void DisplayObjectBase::SetViewMatrix3D(const Matrix3F &m) {
  bool hasView = pRenNode && pRenNode->GetReadOnlyData()->HasViewMatrix3D();
  if (pParent && pParent->pRenNode &&
      pParent->pRenNode->GetReadOnlyData()->Is3D() &&
      !pParent->pPerspectiveData && !hasView)
    return;
  if (!pPerspectiveData) {
    unsigned stat = 322;
    void *memory = Scaleform_Memory_pGlobalHeap->methods->AllocAutoHeap(
        Scaleform_Memory_pGlobalHeap, this, sizeof(PerspectiveDataType), &stat);
    pPerspectiveData = memory ? new (memory) PerspectiveDataType : 0;
  }
  pPerspectiveData->ViewMatrix3D = m;
  MovieImpl *movie = pASRoot->pMovieImpl;

  Matrix3F viewportInv(Matrix3F::Translation(movie->VisibleFrameRect.x1,
                                             movie->VisibleFrameRect.y1, 0.0f),
                       Matrix3F::Scaling(1.0f / movie->GetViewScaleX(),
                                         1.0f / movie->GetViewScaleY(), 1.0f));
  Matrix3F view(m, viewportInv);
  GetRenderNode()->SetViewMatrix3D(view);
  if (movie->MovieLevels[0].pSprite == this) {
    movie->pRenderRoot->SetViewMatrix3D(view);
    movie->pTopMostRoot->SetViewMatrix3D(view);
  }
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421ea520
