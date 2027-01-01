#pragma once
#include <xmmintrin.h>
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_cacheeffect.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { class BundleEntryRange; class Cxform; class HAL; class MeshBase; class PrimitiveFillManager; class ProjectionMatrix3DState; class Renderer2DImpl; class SortKey; class TreeCacheMeshBase; class TreeCacheNode; class TreeCacheRoot; class TreeNode; class ViewMatrix3DState; struct Rect2F; struct TransformArgs; template <class T> class Matrix2x4; template <class T> class Matrix3x4; template <class T> class Matrix4x4; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class MatrixPool; }}}

namespace Scaleform {

namespace Render {

enum TransformFlags {
    TF_None,
    TF_Matrix,
    TF_Cxform,
    TF_NeedCull = 16,
    TF_CullCxform = 32,
    TF_Has2D = 64,
    TF_Has3D = 128,
    TF_ParentFilter = 256,
    TF_ForceRecache = 512,
    TF_Matrix_Cxform = 3,
    TF_Matrix_NeedCull = 17,
    TF_Cxform_NeedCull,
    TF_Matrix_Cxform_NeedCull,
    TF_NeedCull_CullCxform = 48,
    TF_Matrix_Cxform_CullCxform = 35,
    TF_Matrix_NeedCull_CullCxform = 49,
    TF_Cxform_NeedCull_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform,
};

struct TransformArgs {
    // For a node that is drawn with the matrices of its parent.
    TransformArgs(const TransformArgs &args) :
        CullRect(args.CullRect), Mat3D(Matrix3x4<float>::NoInit), ViewProj(Matrix4x4<float>::NoInit), Mat(Matrix2x4<float>::NoInit),
        Cx(Cxform::NoInit) {
        CopyViewProj(args);
    }
    TransformArgs(const TransformArgs &args, const Matrix2x4<float> &mat) :
        CullRect(args.CullRect), Mat3D(Matrix3x4<float>::NoInit), ViewProj(Matrix4x4<float>::NoInit), Mat(mat), Cx(args.Cx) {
        CopyViewProj(args);
    }
    TransformArgs(const TransformArgs &args, const Matrix3x4<float> &mat3D) :
        CullRect(args.CullRect), Mat3D(mat3D), ViewProj(Matrix4x4<float>::NoInit), Mat(Matrix2x4<float>::Identity), Cx(args.Cx) {
        CopyViewProj(args);
    }
    TransformArgs(const Rect<float> &cullRect, const Matrix2x4<float> &mat, const Matrix3x4<float> &mat3D, const Cxform &cx) :
        CullRect(cullRect), Mat3D(mat3D), viewState(0), projState(0), ViewProj(Matrix4x4<float>::NoInit), bRecomputeViewProj(false),
        Mat(mat), Cx(cx) { }

    void SetMatrix3D(const Matrix3x4<float> &m0, const Matrix3x4<float> &m1) { Mat3D.MultiplyMatrix(m0, m1); }
    void SetMatrix3D(const Matrix3x4<float> &mat3D) { Mat3D = mat3D; }
    void AppendMatrix3D(const Matrix3x4<float> &m) { Mat3D.Append(m); }
    void PrependMatrix3D(const Matrix3x4<float> &m) { Mat3D.Prepend(m); }
    void GetMatrix3D(TransformFlags flags, Matrix3x4<float> *pmat) const {
        if (flags & TF_Has3D) {
            if (flags & TF_Has2D)
                pmat->MultiplyMatrix(Mat3D, Mat);
            else
                *pmat = Mat3D;
        } else
            *pmat = Matrix3x4<float>(Mat);
    }
    const Matrix3x4<float> &GetMat3DDirect() const { return Mat3D; }

    const Matrix4x4<float> &GetViewProj() const {
        if (bRecomputeViewProj) {
            if (viewState && projState) {
                Matrix3x4<float> view(*viewState->GetViewMatrix3D());
                Matrix4x4<float> proj(*projState->GetProjectionMatrix3D());
                ViewProj = Matrix4x4<float>(proj, view);
            } else
                ViewProj.SetIdentity();
            bRecomputeViewProj = false;
        }
        return ViewProj;
    }

    void SetViewProj(const TreeNode::NodeData *pdata, const TransformArgs *pargs) {
        if (pargs)
            CopyViewProj(*pargs);
        if (pdata) {
            const ViewMatrix3DState *pview = pdata->HasViewMatrix3D() ? pdata->GetState<ViewMatrix3DState>() : 0;
            const ProjectionMatrix3DState *pproj = pdata->HasProjectionMatrix3D() ? pdata->GetState<ProjectionMatrix3DState>() : 0;
            SetViewProj(pview, pproj);
        }
    }
    void SetViewProj(const ViewMatrix3DState *pview, const ProjectionMatrix3DState *pproj) {
            if (pview) {
                    viewState = pview;
            bRecomputeViewProj = true;
        }
            if (pproj) {
                    projState = pproj;
            bRecomputeViewProj = true;
        }
    }
private:
    TransformArgs &operator=(const TransformArgs &);

    void CopyViewProj(const TransformArgs &args) {
            viewState = args.viewState;
            projState = args.projState;
            bRecomputeViewProj = args.bRecomputeViewProj;
            ViewProj = args.ViewProj;
    }
public:
    Rect<float> CullRect;
private:
    Matrix3x4<float> Mat3D;
    const ViewMatrix3DState *viewState;
    const ProjectionMatrix3DState *projState;
    mutable Matrix4x4<float> ViewProj;
    mutable bool bRecomputeViewProj;
public:
    Matrix2x4<float> Mat;
    Cxform Cx;
};

class TreeCacheNode : public Scaleform::ListNode<Scaleform::Render::TreeCacheNode>, public Scaleform::NewOverrideBase<71> {
public:
    enum CacheableBoundResult {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible,
    };
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned int) = 0;
    virtual void UpdateChildSubtree(const Scaleform::Render::TreeNode::NodeData *, unsigned short);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags) = 0;
    virtual void propagateMaskFlag(unsigned int);
    virtual void propagateScale9Flag(unsigned int);
    virtual void propagateEdgeAA(Scaleform::Render::EdgeAAMode);
    virtual void propagate3DFlag(unsigned int);
    virtual void UpdateBundlePattern(unsigned int);
    virtual bool GetPatternChain(BundleEntryRange *pchain, unsigned) {
        pchain->Clear(Range_Empty);
        return false;
    }
    virtual bool IsPatternChainValid() const { return true; }
    virtual void forceUpdateImages() {}
    TreeCacheNode(Scaleform::Render::TreeNode *, Scaleform::Render::Renderer2DImpl *, unsigned int);
    unsigned int GetFlags() const { return Flags; }
    void SetFlags(unsigned int auiValue) { Flags = static_cast<unsigned short>(auiValue); }
    void ApplyFlags(unsigned int auiValue, unsigned int auiValue2) {
        Flags = (~static_cast<unsigned short>(auiValue) & Flags) | static_cast<unsigned short>(auiValue2);
    }
    bool IsMaskNode() const { return (Flags >> 5) & 1; }
    bool IsDrawn() const { return (Flags & 3) == 1 || (Flags & 0x40) != 0; }
    bool HasMask() const { return pMask != 0; }
    Scaleform::Render::TreeCacheNode * GetMask() const { return pMask; }
    void SetMask(Scaleform::Render::TreeCacheNode *apTreeCacheNode) {
        Flags |= 0x10;
        pMask = apTreeCacheNode;
    }
    void ClearMask() {
        pMask = 0;
        Flags &= ~0x10;
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData *pdata, EdgeAAMode parentMode) {
        if (parentMode == EdgeAA_Disable)
            return parentMode;
        EdgeAAMode mode = pdata->GetEdgeAAMode();
        return mode == EdgeAA_Inherit ? parentMode : mode;
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData *pdata, TreeCacheNode *pparent) {
        return CalcEdgeAAMode(pdata, pparent ? (EdgeAAMode)(pparent->GetFlags() & NF_EdgeAA_Mask) : EdgeAA_On);
    }
    Scaleform::Render::TreeNode * GetNode() const { return pNode; }
    const TreeNode::NodeData *GetNodeData() const { return pNode->GetDisplayData(); }
    void SetParent(Scaleform::Render::TreeCacheNode *apTreeCacheNode) { pParent = apTreeCacheNode; }
    Scaleform::Render::TreeCacheNode * GetParent() const { return pParent; }
    Scaleform::Render::HAL * GetHAL() const;
    Scaleform::Render::PrimitiveFillManager & GetPrimitiveFillManager() const;
    Scaleform::Render::MatrixPoolImpl::MatrixPool & GetMatrixPool() const;
    void UpdateInsertIntoParent(Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeCacheNode *, const Scaleform::Render::TreeNode::NodeData *, unsigned short);
    void RemoveFromParent();
    void updateMaskCache(const Scaleform::Render::TreeNode::NodeData *, unsigned short, bool);
    void updateMaskTransform(Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags);
    void updateEffectChain(Scaleform::Render::BundleEntryRange *);
    void addParentToDepthPatternUpdate();
    Scaleform::Render::TransformFlags updateCulling(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::Rect<float> *, Scaleform::Render::TransformFlags);
    void updateFilterCache(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags, Scaleform::Render::Rect<float> *, const Scaleform::Render::Matrix3x4<float> &, bool);
    void updateBlendCache(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags, Scaleform::Render::Rect<float> *, const Scaleform::Render::Matrix3x4<float> &, bool);
    bool calcChildMaskBounds(Scaleform::Render::Rect<float> *, Scaleform::Render::TreeCacheNode *);
    Scaleform::Render::MaskEffectState calcMaskBounds(Scaleform::Render::Rect<float> *, Scaleform::Render::Matrix2x4<float> *, const Scaleform::Render::Matrix3x4<float> &, const Scaleform::Render::Matrix4x4<float> &);
    Scaleform::Render::TreeCacheNode::CacheableBoundResult calcCacheableBounds(Scaleform::Render::Rect<float> *, Scaleform::Render::Matrix2x4<float> *, const Scaleform::Render::Matrix3x4<float> &, const Scaleform::Render::Matrix4x4<float> &, Scaleform::Render::Rect<float> *);
    void CalcViewMatrix(Scaleform::Render::Matrix3x4<float> *, Scaleform::Render::Matrix4x4<float> *) const;
    void CalcViewMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    void CalcCxform(Scaleform::Render::Cxform &) const;
    bool CalcFilterFlag() const;
    Scaleform::Render::Matrix4x4<float> GetViewProj() const;
    Scaleform::Render::TreeCacheNode * GetScale9GridNode();
    Scaleform::Render::TreeCacheRoot * pRoot;  // 0x18
    Scaleform::Render::TreeNode * pNode;  // 0x20
    Scaleform::Render::Renderer2DImpl * pRenderer2D;  // 0x28
    Scaleform::Render::TreeCacheNode * pParent;  // 0x30
    Scaleform::Render::CacheEffectChain Effects;  // 0x38
private:
    Scaleform::Render::TreeCacheNode * pMask;  // 0x40
public:
    unsigned short Depth;  // 0x48
private:
    unsigned short Flags;  // 0x4a
public:
    unsigned int UpdateFlags;  // 0x4c
    Scaleform::Render::TreeCacheNode * pNextUpdate;  // 0x50
    Scaleform::Render::Rect<float> SortParentBounds;  // 0x60
};

class TreeCacheContainer : public Scaleform::Render::TreeCacheNode {
public:
    TreeCacheContainer(TreeNode *pnode, Renderer2DImpl *prenderer, unsigned flags) :
        TreeCacheNode(pnode, prenderer, flags), CachedChildPattern(Range_Invalid) { }
    virtual ~TreeCacheContainer();
    Scaleform::Render::TreeContainer * GetNode() const { return static_cast<Scaleform::Render::TreeContainer *>(pNode); }
    const TreeContainer::NodeData *GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void HandleChanges(unsigned int);
    virtual void HandleRemoveNode();
    virtual void UpdateChildSubtree(const Scaleform::Render::TreeNode::NodeData *, unsigned short);
    virtual void UpdateTransform(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags);
    virtual void propagateMaskFlag(unsigned int);
    virtual void propagateScale9Flag(unsigned int);
    virtual void propagateEdgeAA(Scaleform::Render::EdgeAAMode);
    virtual void propagate3DFlag(unsigned int);
    void BuildChildPattern(Scaleform::Render::BundleEntryRange *, unsigned int);
    virtual void UpdateBundlePattern(unsigned int);
    virtual bool GetPatternChain(Scaleform::Render::BundleEntryRange *, unsigned int);
    virtual bool IsPatternChainValid() const;
    virtual void forceUpdateImages();
    Scaleform::List<Scaleform::Render::TreeCacheNode, Scaleform::Render::TreeCacheNode> Children;  // 0x70
    Scaleform::Render::BundleEntryRange CachedChildPattern;  // 0x80
};

class TreeCacheRoot : public Scaleform::Render::TreeCacheContainer {
public:
    TreeCacheRoot(Renderer2DImpl *prenderer, HAL *phal, unsigned flags, TreeRoot *pnode) :
        TreeCacheContainer((TreeNode *)pnode, prenderer, flags), pHAL(phal), ViewCullRect(0), pUpdateList(0),
        DepthUpdatesChained(false), DepthUpdates(Memory::GetHeapByAddress(GetThis())) {
        pRoot = this;
        CachedChildPattern.Clear(Range_Empty);
    }
    virtual ~TreeCacheRoot() {
        if (pPrev) {
            RemoveNode();
            pPrev = pNext = 0;
        }
    }
    Scaleform::Render::TreeRoot * GetNode() const { return static_cast<Scaleform::Render::TreeRoot *>(pNode); }
    const TreeRoot::NodeData *GetNodeData() const { return GetNode()->GetDisplayData(); }
    Scaleform::Render::TreeCacheRoot * GetThis() { return this; }
    void ChainUpdatesByDepth();
    void ClearDepthUpdates() {
        DepthUpdates.Clear();
        DepthUpdatesChained = false;
    }
    void AddToUpdate(Scaleform::Render::TreeCacheNode *, unsigned int);
    void AddToDepthUpdate(Scaleform::Render::TreeCacheNode *, unsigned int);
    virtual void HandleChanges(unsigned int);
    void UpdateTreeData();
    void Draw();
    Scaleform::Render::HAL * pHAL;  // 0x98
    Scaleform::Render::Rect<float> ViewCullRect;  // 0xa0
    bool ViewValid;  // 0xb0
    Scaleform::Render::TreeCacheNode * pUpdateList;  // 0xb8
    bool DepthUpdatesChained;  // 0xc0
    Scaleform::Render::DepthUpdateArrayPOD<Scaleform::Render::TreeCacheNode *> DepthUpdates;  // 0xc8
};

class TreeCacheMeshBase : public Scaleform::Render::TreeCacheNode {
protected:
    virtual void ComputeFinalMatrix(const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags);
public:
    virtual Scaleform::Render::MeshBase * GetMesh() = 0;
    virtual void RemoveMesh() = 0;
    Scaleform::Render::TreeCacheMeshBase * GetThis() { return this; }
    TreeCacheMeshBase(Scaleform::Render::TreeNode *, const Scaleform::Render::SortKey &, Scaleform::Render::Renderer2DImpl *, unsigned int);
    virtual ~TreeCacheMeshBase();
    const Matrix2x4<float> &GetMatrixSafe() {
        if (!pNode)
            return Matrix2x4<float>::Identity;
        return GetNodeData()->M2D();
    }
    virtual void HandleRemoveNode() {
        Scaleform::Render::TreeCacheNode::HandleRemoveNode();
        SorterShapeNode.Removed = true;
    }
    virtual void HandleChanges(unsigned int);
    virtual bool GetPatternChain(Scaleform::Render::BundleEntryRange *, unsigned int);
    virtual void UpdateBundlePattern(unsigned int);
    Scaleform::Render::BundleEntry SorterShapeNode;  // 0x70
    Scaleform::Render::MatrixPoolImpl::HMatrix M;  // 0xb0
};

inline void TreeCacheNode::addParentToDepthPatternUpdate() {
    if (pRoot && pParent)
        pRoot->AddToDepthUpdate(pParent, Update_Pattern);
}

// An array of which the first elements are in the object itself, aligned for SSE.
template <class T>
class FixedSizeArray {
    enum {
        DefaultReserve = 32,
        ItemAlignment = 16,
    };

protected:
    UByte DataReserve[DefaultReserve * sizeof(T) + ItemAlignment];
    UPInt Size;
    UPInt Reserve;
    T *pData;

    T *getReserve() { return (T *)(((UPInt)DataReserve + ItemAlignment - 1) & ~(UPInt)(ItemAlignment - 1)); }

    bool grow(UPInt newSize) {
        UPInt allocSize = (newSize + DefaultReserve - 1) & ~(UPInt)(DefaultReserve - 1);
        T *pnew = (T *)Memory::Alloc(allocSize * sizeof(T), ItemAlignment);
        if (!pnew)
            return false;
        memcpy(pnew, pData, Size * sizeof(T));
        if (pData != getReserve())
            Memory::Free(pData);
        pData = pnew;
        Reserve = allocSize;
        return true;
    }

public:
    FixedSizeArray() : Size(0), Reserve(DefaultReserve) { pData = getReserve(); }
    ~FixedSizeArray() {
        Size = 0;
        if (pData != getReserve())
            Memory::Free(pData);
    }

    UPInt GetSize() const { return Size; }
    const T &operator[](UPInt index) const { return pData[index]; }
    T &operator[](UPInt index) { return pData[index]; }

    void PushBack(const T &value) {
        if (Size == Reserve)
            grow(Size * 2);
        pData[Size++] = value;
    }

    void Clear() { Size = 0; }
};

class FixedSizeArrayRectF : public FixedSizeArray<Rect<float> > {
public:
    bool Intersects(const Rect<float> &);
};

struct Rect2F {
    __m128 r0;  // 0x0
    __m128 r1;  // 0x10
};

class FixedSizeArrayRect2F : private Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F> {
public:
    FixedSizeArrayRect2F() : HalfRect(false) { }
    void PushBack(const Scaleform::Render::Rect<float> &);
    bool Intersects(const Scaleform::Render::Rect<float> &);
    void Clear();
private:
    bool HalfRect;  // 0x428
};

}  // namespace Render

}  // namespace Scaleform
