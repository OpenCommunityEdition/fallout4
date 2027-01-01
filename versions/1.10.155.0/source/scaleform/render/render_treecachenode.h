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
    TransformArgs(const Scaleform::Render::Rect<float> &, const Scaleform::Render::Matrix2x4<float> &, const Scaleform::Render::Matrix3x4<float> &, const Scaleform::Render::Cxform &);
    TransformArgs(const Scaleform::Render::TransformArgs &, const Scaleform::Render::Matrix3x4<float> &);
    TransformArgs(const Scaleform::Render::TransformArgs &, const Scaleform::Render::Matrix2x4<float> &);
    TransformArgs(const Scaleform::Render::TransformArgs &);
    void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4, const Scaleform::Render::Matrix3x4<float> &arMatrix3x42) {
        Mat3D.MultiplyMatrix(arMatrix3x4, arMatrix3x42);
    }
    void SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4) {
        Mat3D.M[0][0] = arMatrix3x4.M[0][0];
        Mat3D.M[0][1] = arMatrix3x4.M[0][1];
        Mat3D.M[0][2] = arMatrix3x4.M[0][2];
        Mat3D.M[0][3] = arMatrix3x4.M[0][3];
        Mat3D.M[1][0] = arMatrix3x4.M[1][0];
        Mat3D.M[1][1] = arMatrix3x4.M[1][1];
        Mat3D.M[1][2] = arMatrix3x4.M[1][2];
        Mat3D.M[1][3] = arMatrix3x4.M[1][3];
        Mat3D.M[2][0] = arMatrix3x4.M[2][0];
        Mat3D.M[2][1] = arMatrix3x4.M[2][1];
        Mat3D.M[2][2] = arMatrix3x4.M[2][2];
        Mat3D.M[2][3] = arMatrix3x4.M[2][3];
    }
    void AppendMatrix3D(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4) { Mat3D.Append(arMatrix3x4); }
    void PrependMatrix3D(const Scaleform::Render::Matrix3x4<float> &arMatrix3x4) { Mat3D.Prepend(arMatrix3x4); }
    void GetMatrix3D(Scaleform::Render::TransformFlags, Scaleform::Render::Matrix3x4<float> *) const;
    const Scaleform::Render::Matrix3x4<float> & GetMat3DDirect() const { return Mat3D; }
    const Scaleform::Render::Matrix4x4<float> & GetViewProj() const;
    void SetViewProj(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs *);
    void SetViewProj(const Scaleform::Render::ViewMatrix3DState *apViewMatrix3DState, const Scaleform::Render::ProjectionMatrix3DState *apProjectionMatrix3DState) {
        if (apViewMatrix3DState) {
            viewState = apViewMatrix3DState;
            bRecomputeViewProj = true;
        }
        if (apProjectionMatrix3DState) {
            projState = apProjectionMatrix3DState;
            bRecomputeViewProj = true;
        }
    }
private:
    Scaleform::Render::TransformArgs & operator=(const Scaleform::Render::TransformArgs &);
    void CopyViewProj(const Scaleform::Render::TransformArgs &arTransformArgs) {
        viewState = arTransformArgs.viewState;
        projState = arTransformArgs.projState;
        bRecomputeViewProj = arTransformArgs.bRecomputeViewProj;
        ViewProj.M[0][0] = arTransformArgs.ViewProj.M[0][0];
        ViewProj.M[0][1] = arTransformArgs.ViewProj.M[0][1];
        ViewProj.M[0][2] = arTransformArgs.ViewProj.M[0][2];
        ViewProj.M[0][3] = arTransformArgs.ViewProj.M[0][3];
        ViewProj.M[1][0] = arTransformArgs.ViewProj.M[1][0];
        ViewProj.M[1][1] = arTransformArgs.ViewProj.M[1][1];
        ViewProj.M[1][2] = arTransformArgs.ViewProj.M[1][2];
        ViewProj.M[1][3] = arTransformArgs.ViewProj.M[1][3];
        ViewProj.M[2][0] = arTransformArgs.ViewProj.M[2][0];
        ViewProj.M[2][1] = arTransformArgs.ViewProj.M[2][1];
        ViewProj.M[2][2] = arTransformArgs.ViewProj.M[2][2];
        ViewProj.M[2][3] = arTransformArgs.ViewProj.M[2][3];
        ViewProj.M[3][0] = arTransformArgs.ViewProj.M[3][0];
        ViewProj.M[3][1] = arTransformArgs.ViewProj.M[3][1];
        ViewProj.M[3][2] = arTransformArgs.ViewProj.M[3][2];
        ViewProj.M[3][3] = arTransformArgs.ViewProj.M[3][3];
    }
public:
    Scaleform::Render::Rect<float> CullRect;  // 0x0
private:
    Scaleform::Render::Matrix3x4<float> Mat3D;  // 0x10
    const Scaleform::Render::ViewMatrix3DState * viewState;  // 0x40
    const Scaleform::Render::ProjectionMatrix3DState * projState;  // 0x48
    Scaleform::Render::Matrix4x4<float> ViewProj;  // 0x50
    bool bRecomputeViewProj;  // 0x90
public:
    Scaleform::Render::Matrix2x4<float> Mat;  // 0xa0
    Scaleform::Render::Cxform Cx;  // 0xc0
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
    virtual bool GetPatternChain(Scaleform::Render::BundleEntryRange *, unsigned int);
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
    static Scaleform::Render::EdgeAAMode CalcEdgeAAMode(const Scaleform::Render::TreeNode::NodeData *, Scaleform::Render::EdgeAAMode);
    static Scaleform::Render::EdgeAAMode CalcEdgeAAMode(const Scaleform::Render::TreeNode::NodeData *, Scaleform::Render::TreeCacheNode *);
    Scaleform::Render::TreeNode * GetNode() const { return pNode; }
    const Scaleform::Render::TreeNode::NodeData * GetNodeData() const;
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
    TreeCacheContainer(Scaleform::Render::TreeNode *, Scaleform::Render::Renderer2DImpl *, unsigned int);
    virtual ~TreeCacheContainer();
    Scaleform::Render::TreeContainer * GetNode() const { return static_cast<Scaleform::Render::TreeContainer *>(pNode); }
    const Scaleform::Render::TreeContainer::NodeData * GetNodeData() const;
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
    TreeCacheRoot(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::HAL *, unsigned int, Scaleform::Render::TreeRoot *);
    virtual ~TreeCacheRoot();
    Scaleform::Render::TreeRoot * GetNode() const { return static_cast<Scaleform::Render::TreeRoot *>(pNode); }
    const Scaleform::Render::TreeRoot::NodeData * GetNodeData() const;
    Scaleform::Render::TreeCacheRoot * GetThis() { return this; }
    void ChainUpdatesByDepth();
    void ClearDepthUpdates();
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
    const Scaleform::Render::Matrix2x4<float> & GetMatrixSafe();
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

template <class T>
class FixedSizeArray {
protected:
    bool grow(unsigned __int64);
public:
    FixedSizeArray();
    ~FixedSizeArray();
    unsigned __int64 GetSize() const;
    const T & operator[](unsigned __int64) const;
    T & operator[](unsigned __int64);
    void PushBack(const T &);
    void Clear();
    // TODO DataReserve: its type differs between instantiations, such as unsigned char[1040]
protected:
    unsigned __int64 Size;
    unsigned __int64 Reserve;
    T * pData;
};

class FixedSizeArrayRectF : public Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect<float> > {
public:
    bool Intersects(const Scaleform::Render::Rect<float> &);
};

struct Rect2F {
    __m128 r0;  // 0x0
    __m128 r1;  // 0x10
};

class FixedSizeArrayRect2F : private Scaleform::Render::FixedSizeArray<Scaleform::Render::Rect2F> {
public:
    FixedSizeArrayRect2F();
    void PushBack(const Scaleform::Render::Rect<float> &);
    bool Intersects(const Scaleform::Render::Rect<float> &);
    void Clear();
private:
    bool HalfRect;  // 0x428
};

}  // namespace Render

}  // namespace Scaleform
