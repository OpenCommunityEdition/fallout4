#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapemeshprovider.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_treenode.h"

namespace Scaleform { namespace Render { class ShapeMeshProvider; class TreeCacheNode; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class Context; class Entry; template <class T> struct NonlocalCloneArg; }}}

namespace Scaleform {

namespace Render {

class TreeShape : public Scaleform::Render::TreeNode {
public:
    class NodeData : public Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::TreeNode::NodeData> {
    public:
        typedef Scaleform::Render::ContextImpl::ContextData_ImplMixin<Scaleform::Render::TreeShape::NodeData, Scaleform::Render::TreeNode::NodeData> BaseClass;
        NodeData(Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData>);
        NodeData(Scaleform::Render::ShapeMeshProvider *);
        NodeData();
        virtual ~NodeData();
        virtual bool PropagateUp(Scaleform::Render::ContextImpl::Entry *) const;
        virtual Scaleform::Render::TreeCacheNode * updateCache(Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeCacheNode *, Scaleform::Render::TreeNode *, unsigned short) const;
        virtual Scaleform::Render::TreeNode * CloneCreate(Scaleform::Render::ContextImpl::Context *) const;
        Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> pMeshProvider;  // 0x90
        float MorphRatio;  // 0x98
    };
    Scaleform::Render::TreeShape::NodeData *GetWritableData(unsigned int auiValue) {
        return static_cast<Scaleform::Render::TreeShape::NodeData *>(getWritableData(auiValue));
    }
    const Scaleform::Render::TreeShape::NodeData * GetReadOnlyData() const;
    const Scaleform::Render::TreeShape::NodeData * GetDisplayData() const;
    Scaleform::Render::ShapeMeshProvider * GetShape() const;
    void SetShape(Scaleform::Render::ShapeMeshProvider *);
    float GetMorphRatio() const;
    void SetMorphRatio(float);
};

}  // namespace Render

}  // namespace Scaleform
