#include "f4_common.h"


// @f4 0x1422667b0
// Scaleform::GFx::DrawingContext::DefPointTestLocal   gfx_drawingcontext.cpp:369
namespace f4m_1422667c0 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }

protected:
    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Render::Point<T>)
template <class T>
class Point
{
public:
    T x, y;
};
typedef Point<float> PointF;

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    bool Contains(const Point<T>& pt) const
    {
        return (pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1);
    }
};
typedef Rect<float> RectF;

// src: Scaleform SDK (Render::Matrix2x4<T>)
template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class ShapeDataInterface;

template <class M>
bool HitTestFill(const ShapeDataInterface& shape, const M& m, float x, float y);

// src: PC_PDB_2019 (Scaleform::Render::MeshProvider, the slots before GetIdentityBounds)
class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual RectF GetIdentityBounds() const;    // slot 5
};

// src: PC_PDB_2019 (Scaleform::Render::ShapeMeshProvider, reduced)
class ShapeMeshProvider
{
public:
    char unk00[0x10];
    MeshProvider Provider;              // 10
    char unk18[0x58 - 0x18];
    ShapeDataInterface* pShapeData;     // 58
};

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
    char unk00[0x38];
};
}

// src: PC_PDB_2019 (Scaleform::Render::TreeNode)
class TreeNode : public ContextImpl::Entry
{
};

// src: PC_PDB_2019 (Scaleform::Render::TreeShape)
class TreeShape : public TreeNode
{
public:
    // src: Scaleform SDK (TreeShape::NodeData, reduced)
    struct NodeData : public ContextImpl::EntryData
    {
        char unk00[0x90];
        ShapeMeshProvider* pMeshProvider;   // 90
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetDisplayDataBase(); }
};

// src: Scaleform SDK (the child list of a container: up to two nodes inline, else a tagged pointer to an array)
class NodeArray
{
public:
    struct ArrayData
    {
        UPInt RefCount;     // 00
        UPInt Size;         // 08
        TreeNode* Nodes[1]; // 10
    };

    UPInt GetSize() const
    {
        if (!Data[0])
            return 0;
        if (Data[0] & 1)
            return ((ArrayData*)(Data[0] & ~(UPInt)1))->Size;
        return Data[1] ? 2 : 1;
    }

    TreeNode* GetAt(UPInt i) const
    {
        TreeNode* const* nodes = (TreeNode* const*)Data;
        if (*(const unsigned char*)Data & 1)
            nodes = ((ArrayData*)(Data[0] & ~(UPInt)1))->Nodes;
        return nodes[i];
    }

    UPInt Data[2];
};

// src: PC_PDB_2019 (Scaleform::Render::TreeContainer)
class TreeContainer : public TreeNode
{
public:
    // src: Scaleform SDK (TreeContainer::NodeData, reduced)
    struct NodeData : public ContextImpl::EntryData
    {
        char unk00[0x90];
        NodeArray Children;     // 90
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetDisplayDataBase(); }
};
}

// The identity matrix (Scaleform::Render::Matrix2x4<float>::Identity).
extern const Render::Matrix2F Render_Matrix2x4_Identity;

namespace GFx
{
class DisplayObjectBase;

// src: PC_PDB_2019 (Scaleform::GFx::DrawingContext)
class DrawingContext
{
public:
    void UpdateRenderNode();
    bool DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const;

    char unk00[0x20];
    Ptr<Render::TreeContainer> pTreeContainer;  // 20
};

// src: PC_PDB_2019 0x1422667c0
bool DrawingContext::DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const
{
    const_cast<DrawingContext*>(this)->UpdateRenderNode();
    for (UPInt i = 0, n = pTreeContainer->GetReadOnlyData()->Children.GetSize(); i < n; ++i)
    {
        const Render::TreeShape* shape = (const Render::TreeShape*)pTreeContainer->GetReadOnlyData()->Children.GetAt(i);
        Render::ShapeMeshProvider* provider = shape->GetReadOnlyData()->pMeshProvider;
        Render::RectF bounds = provider->Provider.GetIdentityBounds();
        if (bounds.Contains(pt))
        {
            if (testShape)
                return Render::HitTestFill(*provider->pShapeData, Render_Matrix2x4_Identity, pt.x, pt.y);
            return true;
        }
    }
    return false;
}
}
}
}   // namespace f4m_1422667c0
