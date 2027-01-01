#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treeshape.h"

namespace Scaleform { namespace Render { class Bundle; class Image; class MeshBase; class MeshKey; class Renderer2DImpl; class ShapeMeshProvider; class SortKey; class TreeCacheContainer; class TreeCacheNode; struct Scale9GridData; struct TransformArgs; template <class T> class Matrix2x4; template <class T> class Matrix4x4; }}

namespace Scaleform {

namespace Render {

class TreeCacheShape : public Scaleform::Render::TreeCacheContainer {
public:
    TreeCacheShape(Scaleform::Render::TreeShape *, Scaleform::Render::Renderer2DImpl *, unsigned int);
    virtual ~TreeCacheShape();
    Scaleform::Render::TreeShape * GetNode() const;
    const Scaleform::Render::TreeShape::NodeData * GetNodeData() const;
    Scaleform::Render::ShapeMeshProvider * GetMeshProvider() const;
    float GetMorphRatio() const;
    virtual void HandleChanges(unsigned int);
    virtual void UpdateChildSubtree(const Scaleform::Render::TreeNode::NodeData *, unsigned short);
    virtual void UpdateTransform(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags);
};

class TreeCacheShapeLayer : public Scaleform::Render::TreeCacheMeshBase {
public:
    TreeCacheShapeLayer(Scaleform::Render::TreeShape *, const Scaleform::Render::SortKey &, unsigned int, Scaleform::Render::Renderer2DImpl *, unsigned int);
    virtual ~TreeCacheShapeLayer();
    bool IsComplexShape() const;
    bool HasParentShapeCache() const;
    const Scaleform::Render::TreeShape::NodeData * GetShapeNodeData() const;
    Scaleform::Render::ShapeMeshProvider * GetMeshProvider() const;
    float GetMorphRatio() const;
    static Scaleform::Render::TreeCacheNode * Create(Scaleform::Render::TreeCacheNode *, Scaleform::Render::ShapeMeshProvider *, unsigned int, unsigned int, Scaleform::Render::TreeShape *, float);
    static Scaleform::Render::SortKey CreateSortKey(Scaleform::Render::TreeCacheNode *, Scaleform::Render::ShapeMeshProvider *, unsigned int, unsigned int, Scaleform::Ptr<Scaleform::Render::Image> *, float);
    unsigned int calcMeshGenFlags() const;
    void getShapeMatrixFrom3D(const Scaleform::Render::TreeShape::NodeData *, Scaleform::Render::Matrix2x4<float> *, const Scaleform::Render::Matrix4x4<float> &) const;
    void updateSortKey();
    void updateSortKeyGradientMorph();
    void UpdateCache(Scaleform::Render::TreeCacheContainer *, unsigned short);
    virtual void HandleChanges(unsigned int);
    virtual void UpdateChildSubtree(const Scaleform::Render::TreeNode::NodeData *, unsigned short);
    virtual void UpdateTransform(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags);
    virtual void propagateMaskFlag(unsigned int);
    virtual void propagateScale9Flag(unsigned int);
    virtual void propagateEdgeAA(Scaleform::Render::EdgeAAMode);
    virtual void propagate3DFlag(unsigned int);
    virtual Scaleform::Render::MeshBase * GetMesh();
    virtual void RemoveMesh();
    Scaleform::Render::Bundle * GetBundle() const;
    virtual void forceUpdateImages();
private:
    unsigned int getLayer() const;
    unsigned int calcMeshKey(const Scaleform::Render::ShapeMeshProvider *, const Scaleform::Render::Matrix2x4<float> &, unsigned int, float *, Scaleform::Render::Scale9GridData *, float) const;
    bool updateMeshKey(Scaleform::Render::Renderer2DImpl *, Scaleform::Render::ShapeMeshProvider *, float, const Scaleform::Render::Matrix2x4<float> &, unsigned int, unsigned int *);
    void updateTexture0Matrix();
    Scaleform::Ptr<Scaleform::Render::MeshKey> pMeshKey;  // 0xb8
    Scaleform::Ptr<Scaleform::Render::Image> pGradient;  // 0xc0
    bool ComplexShape;  // 0xc8
    unsigned int Layer;  // 0xcc
};

}  // namespace Render

}  // namespace Scaleform
