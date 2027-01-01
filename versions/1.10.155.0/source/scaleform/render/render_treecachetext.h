#pragma once
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_textmeshprovider.h"
#include "scaleform/render/render_treecachenode.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/render_treetext.h"

namespace Scaleform { namespace Render { class Bundle; class MeshBase; class Renderer2DImpl; class TreeCacheContainer; class TreeCacheText; struct TransformArgs; template <class T> class Matrix4x4; }}

namespace Scaleform {

namespace Render {

class TreeCacheText : public Scaleform::Render::TreeCacheMeshBase {
public:
    virtual void UpdateDistanceFieldUniforms();
    TreeCacheText(Scaleform::Render::TreeText *, Scaleform::Render::Renderer2DImpl *, unsigned int);
    virtual ~TreeCacheText();
    Scaleform::Render::TreeText * GetNode() const { return static_cast<Scaleform::Render::TreeText *>(pNode); }
    const Scaleform::Render::TreeText::NodeData * GetNodeData() const;
    void UpdateCache(Scaleform::Render::TreeCacheContainer *, unsigned short);
    virtual void UpdateChildSubtree(const Scaleform::Render::TreeNode::NodeData *, unsigned short);
    virtual void UpdateTransform(const Scaleform::Render::TreeNode::NodeData *, const Scaleform::Render::TransformArgs &, Scaleform::Render::TransformFlags);
    virtual void HandleChanges(unsigned int);
    virtual void propagateMaskFlag(unsigned int);
    virtual Scaleform::Render::MeshBase * GetMesh() { return 0; }
    virtual void RemoveMesh() {}
    Scaleform::Render::TextMeshProvider * GetMeshProvider();
    Scaleform::Render::TextMeshProvider * CreateMeshProvider();
    Scaleform::Render::Bundle * GetBundle() const { return SorterShapeNode.pBundle; }
protected:
    virtual void propagateEdgeAA(Scaleform::Render::EdgeAAMode);
    virtual void propagate3DFlag(unsigned int);
    void getMatrix4F(Scaleform::Render::Matrix4x4<float> *, const Scaleform::Render::Matrix4x4<float> &) const;
    unsigned int calcMeshGenFlags() const;
    virtual void forceUpdateImages();
public:
    Scaleform::Render::TreeCacheText * pNextNoBatch;  // 0xb8
protected:
    Scaleform::Render::TextMeshProvider TMProvider;  // 0xc0
};

}  // namespace Render

}  // namespace Scaleform
